#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CanvasDecalObject.h"

#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include "BuildingBlocks/BuildingBlocks_JobManager.h"
#include "BuildingBlocks/BuildingBlocks_PreviewSceneService.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IRenderNode.h>
#include <Cry3DEngine/IStatObj.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <ICIGUI/IEntityComponentUICanvasDecal.h>
#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
const CBindingsURL s_kInvalidURL;
}

const Vec2_tpl<float> CBuildingBlocks_CanvasDecalObject::s_dummyCursorPos(-1.0f, -1.0f);

CBuildingBlocks_CanvasDecalObject::CBuildingBlocks_CanvasDecalObject(
	TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr,
	TComponentPtr<IEntityRenderProxy> renderProxyPtr)
	: m_vForcedResolution(1024, 0)
	, m_vForcedResolutionLastFrameRendered(0, 0)
	, m_pRootNode(nullptr)
	, m_pFlashService(nullptr)
	, m_pPreviewSceneService(new CBuildingBlocks_PreviewSceneService(nullptr, nullptr, nullptr))
	, m_hostAspectRatio(1.0f)
	, m_flashPlayerRenderDelay(0)
	, m_flashPlayerResetDelay(0)
	, m_renderingState(ERenderingState::eRS_Idle)
	, m_canvasStatus(IBuildingBlocksCanvasEnvironment::EStatus::Constructing)
	, m_flaggedForDeletion(false)
{
	m_vpCanvasDecalDesc.push_back(canvasDecalPtr);
	if (renderProxyPtr)
	{
		m_pInitialRenderProxyEntity = renderProxyPtr->GetComponentHostPtr();
	}

	CalculateAspectRatio();
	CreateRenderToTextureObject(m_vpCanvasDecalDesc.front(), renderProxyPtr);
	m_jobManager = std::make_unique<CBuildingBlocks_JobManager>();
}

CBuildingBlocks_CanvasDecalObject::~CBuildingBlocks_CanvasDecalObject()
{
	if (m_pFlashService != nullptr)
	{
		delete m_pFlashService;
		m_pFlashService = nullptr;
	}

	if (m_pPreviewSceneService != nullptr)
	{
		delete m_pPreviewSceneService;
		m_pPreviewSceneService = nullptr;
	}
}

void CBuildingBlocks_CanvasDecalObject::CalculateAspectRatio()
{
	m_hostAspectRatio = 1.0f;
	if (!m_pInitialRenderProxyEntity)
	{
		return;
	}

	const TComponentPtr<IEntityRenderProxy> pInitialRenderProxy =
		m_pInitialRenderProxyEntity->GetComponent<IEntityRenderProxy>();
	if (!pInitialRenderProxy)
	{
		return;
	}

	IRenderNode* const pRenderNode = pInitialRenderProxy->GetRenderNode();
	if (pRenderNode == nullptr)
	{
		return;
	}

	const _smart_ptr<IStatObj> pStatObj = pRenderNode->GetEntityStatObj(0, nullptr, 0, false);
	if (pStatObj == nullptr)
	{
		return;
	}

	const AABB& bounds = pStatObj->GetAABB();
	const Vec3_tpl<float> boundsSize = bounds.IsReset() ? Vec3_tpl<float>(0.0f, 0.0f, 0.0f) : bounds.GetSize();
	const float heightDimension = std::max(boundsSize.y, boundsSize.z);
	if (heightDimension > std::numeric_limits<float>::epsilon())
	{
		m_hostAspectRatio = boundsSize.x / heightDimension;
	}
}

IEntityComponentUIBindingsConsumer* CBuildingBlocks_CanvasDecalObject::GetBindingsConsumer() const
{
	if (m_vpCanvasDecalDesc.empty())
	{
		return nullptr;
	}

	return m_vpCanvasDecalDesc.front()->GetBindingsConsumer();
}

IBuildingBlocksFlashService* CBuildingBlocks_CanvasDecalObject::GetFlashService() const
{
	return m_pFlashService;
}

const SBuildingBlocks_CanvasDef& CBuildingBlocks_CanvasDecalObject::GetCanvasDef() const
{
	return m_vpCanvasDecalDesc.front()->GetCanvas();
}

TComponentPtr<IEntityComponentUICanvasDecal> CBuildingBlocks_CanvasDecalObject::GetDesc() const
{
	return m_vpCanvasDecalDesc.front();
}

Vec2_tpl<int> CBuildingBlocks_CanvasDecalObject::GetTargetResolution() const
{
	return m_vForcedResolution;
}

Vec2_tpl<int> CBuildingBlocks_CanvasDecalObject::GetCurrentResolution() const
{
	return m_vForcedResolutionLastFrameRendered;
}

bool CBuildingBlocks_CanvasDecalObject::NeedsRedrawing()
{
	if (!m_flaggedForDeletion)
	{
		if (m_pRTTObject != nullptr && m_pRTTObject->MT_IsStreamable())
		{
			if (m_pRTTObject->MT_IsStreamingUpdateRequested())
			{
				return m_renderingState == ERenderingState::eRS_Idle
					|| m_renderingState == ERenderingState::eRS_HasRendered;
			}
		}
		else if (m_vForcedResolutionLastFrameRendered.x != m_vForcedResolution.x
			|| m_vForcedResolutionLastFrameRendered.y != m_vForcedResolution.y)
		{
			return true;
		}
	}
	return false;
}

bool CBuildingBlocks_CanvasDecalObject::HasRendered()
{
	return m_renderingState == ERenderingState::eRS_HasRendered;
}

void CBuildingBlocks_CanvasDecalObject::Attach(
	IFlashPlayer* pFlashPlayer,
	std::shared_ptr<IFlashVariableObject> pViewController)
{
	if (m_flaggedForDeletion)
	{
		return;
	}

	if (m_pRTTObject != nullptr && pFlashPlayer != nullptr && pViewController != nullptr)
	{
		if (m_pFlashService != nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pFlashService == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasDecalObject.cpp:213;[CanvasDecalObject] Object already created");
		}

		m_pFlashService = new SBuildingBlocks_FlashService(pFlashPlayer, pViewController.get());
		m_pRTTObject->MT_SetFlashPlayer(pFlashPlayer->CreateWrapper(), 0u, false, false);
	}

	if (!m_flaggedForDeletion)
	{
		const SBuildingBlocks_CanvasDef& canvasDef = m_vpCanvasDecalDesc.front()->GetCanvas();
		if (const SBuildingBlocks_WidgetBaseDef* const pRootWidget = canvasDef.GetRootWidget())
		{
			if (m_pRootNode != nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pRootNode == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasDecalObject.cpp:347;[CanvasDecalObject] Error Detach() not called before UpdateCanvas");
			}

			const CBindingsURL emptyUrl;
			m_pRootNode = pRootWidget->Instantiate(*this, nullptr, emptyUrl);
			if (m_pRootNode != nullptr)
			{
				CalculateAspectRatio();
				BuildingBlocks_BuildStyleEntryElements(*this, m_styleEntryElements);
				m_pRootNode->SetAspectRatio(m_hostAspectRatio);
				m_canvasStatus = static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1);
				m_pRootNode->PrepareUpdate(true);
				m_pRootNode->Update(true);
			}
		}
	}

	m_renderingState = ERenderingState::eRS_Rendering;
	if (m_pRTTObject->MT_IsStreamable())
	{
		m_flashPlayerRenderDelay = 0;
		m_flashPlayerResetDelay = 0;
	}
	else
	{
		m_flashPlayerRenderDelay = 1;
		m_flashPlayerResetDelay = 4;
	}
}

void CBuildingBlocks_CanvasDecalObject::ProcessRendering()
{
	if (m_flaggedForDeletion)
	{
		return;
	}

	if (m_renderingState == ERenderingState::eRS_Rendering)
	{
		if (m_pRTTObject->MT_IsStreamable() && !m_pRTTObject->MT_IsStreamingUpdateRequested())
		{
			m_vForcedResolutionLastFrameRendered = m_vForcedResolution;
			m_renderingState = ERenderingState::eRS_WaitingToCleanup;
			return;
		}

		m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eTriggerStaticRenderUpdate, true);
		m_pFlashService->GetFlashPlayer()->Advance(0.0f);

		if (m_pRTTObject->MT_IsStreamable() && m_pInitialRenderProxyEntity)
		{
			if (const TComponentPtr<IEntityRenderProxy> pInitialRenderProxy =
				m_pInitialRenderProxyEntity->GetComponent<IEntityRenderProxy>())
			{
				if (IRenderNode* const pRenderNode = pInitialRenderProxy->GetRenderNode())
				{
					const SZoneHandle* const pZone = pRenderNode->GetZoneHandle();
					if (pZone != nullptr)
					{
						QuatTS_tpl<double> nodeTransform;
						gEnv->pZoneSystem->GetTransform(*pZone, nodeTransform, ETransformSpace::WORLD_SPACE);
						m_pRTTObject->MT_RequestStreamingUpdate(
							Vec2_tpl<float>(
								static_cast<float>(m_vForcedResolution.x),
								static_cast<float>(m_vForcedResolution.y)),
							Vec2_tpl<float>(32.0f, 32.0f),
							nodeTransform.t);
					}
				}
			}
		}

		m_canvasStatus = static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1);
		if (m_pRootNode != nullptr)
		{
			m_pRootNode->PrepareUpdate(true);
			m_pRootNode->Update(true);
		}

		if (!m_pRTTObject->MT_IsStreamable() && --m_flashPlayerRenderDelay <= 0)
		{
			m_vForcedResolutionLastFrameRendered = m_vForcedResolution;
			m_renderingState = ERenderingState::eRS_WaitingToCleanup;
		}
	}
	else if (m_renderingState == ERenderingState::eRS_WaitingToCleanup)
	{
		if (m_pRTTObject->MT_IsStreamable() || --m_flashPlayerResetDelay <= 0)
		{
			m_renderingState = ERenderingState::eRS_HasRendered;
		}
	}
}

void CBuildingBlocks_CanvasDecalObject::Detach()
{
	m_pRTTObject->MT_SetFlashPlayer(nullptr, 0u, false, false);
	m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Destructing;
	CBuildingBlocks_SceneNode::DeleteNode(m_pRootNode);

	if (m_pFlashService != nullptr)
	{
		m_pFlashService->DestroyAllObjects();
		delete m_pFlashService;
		m_pFlashService = nullptr;
	}

	if (m_renderingState != ERenderingState::eRS_HasRendered)
	{
		m_renderingState = ERenderingState::eRS_Idle;
	}
}

bool CBuildingBlocks_CanvasDecalObject::IsRedrawing()
{
	return m_renderingState != ERenderingState::eRS_Idle && m_renderingState != ERenderingState::eRS_HasRendered;
}

bool CBuildingBlocks_CanvasDecalObject::CreateRenderToTextureObject(
	TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr,
	TComponentPtr<IEntityRenderProxy> renderProxyPtr)
{
	if (m_pRTTObject != nullptr)
	{
		CryFatalError(
			"CBuildingBlocks_CanvasDecalObject memory leak. Trying to create a new render to texture object when one already exists.");
	}

	IRenderToTextureManager* const pRTTManager = gEnv->p3DEngine->GetRenderToTextureManager();
	if (pRTTManager != nullptr)
	{
		const bool useTextureStreaming = g_pCIGUICVars->ui_canvasDecalVars.useTextureStreaming > 0;
		const SBuildingBlocks_CanvasDef& canvasDef = canvasDecalPtr->GetCanvas();
		Vec2_tpl<int> targetRes(
			static_cast<int>(canvasDef.m_referenceSize.x),
			static_cast<int>(canvasDef.m_referenceSize.y));
		const int maxDim = std::max(targetRes.x, targetRes.y);
		float aspectRatio = 1.0f;

		if (targetRes.x > targetRes.y && m_hostAspectRatio > 0.0f)
		{
			aspectRatio = m_hostAspectRatio;
			targetRes.x = maxDim;
			targetRes.y = static_cast<int>(static_cast<float>(maxDim) / m_hostAspectRatio);
		}

		m_pRTTObject = pRTTManager->MT_CreateRenderToTextureObject(
			canvasDecalPtr->GetDevelopmentName(),
			IRenderToTextureObject::eDefault,
			useTextureStreaming,
			targetRes,
			32);

		if (m_pRTTObject != nullptr && renderProxyPtr)
		{
			m_pRTTObject->MT_LinkTargetRenderNode(renderProxyPtr->GetRenderNode());
			m_pRTTObject->MT_SetFlags(IRenderToTextureObject::eStaticContent, true);
			m_pRTTObject->MT_SetAspectRatio(aspectRatio);
			m_pRTTObject->MT_UpdateRenderType(IRenderToTextureObject::eForward);
		}
	}

	return m_pRTTObject != nullptr;
}

const DataCoreArray<SBuildingBlocks_StyleEntryDef>& CBuildingBlocks_CanvasDecalObject::GetEmbeddedStyles() const
{
	return GetCanvasDef().m_embeddedStyles;
}

const SBuildingBlocks_DefaultStylesDef& CBuildingBlocks_CanvasDecalObject::GetDefaultStyles() const
{
	return GetCanvasDef().m_defaultStyles;
}

const DataCoreArray<SBuildingBlocks_BrandStylesDef>& CBuildingBlocks_CanvasDecalObject::GetBrandStyles() const
{
	return GetCanvasDef().m_brandStyles;
}

const Vec2_tpl<float> CBuildingBlocks_CanvasDecalObject::GetCachedCursorPos() const
{
	return CBuildingBlocks_SceneNode::s_kInvalidNodePos;
}

void CBuildingBlocks_CanvasDecalObject::CalcForcedResolution()
{
	if (m_flaggedForDeletion || m_pRTTObject == nullptr)
	{
		return;
	}

	if (m_pRTTObject->MT_IsStreamable())
	{
		m_vForcedResolution = m_pRTTObject->MT_GetDesiredResolution();
		return;
	}

	const Vec2_tpl<int> currentRes = m_pRTTObject->MT_GetResolution();
	const int snappedWidth = (currentRes.x > 32)
		? static_cast<int>(std::pow(
			2.0,
			static_cast<int>(std::log2(static_cast<float>(currentRes.x)) + 0.5f)))
		: 32;

	float aspect = 1.0f;
	if (m_hostAspectRatio > 0.0f)
	{
		aspect = m_hostAspectRatio;
	}
	else
	{
		for (const TComponentPtr<IEntityComponentUICanvasDecal>& pDesc : m_vpCanvasDecalDesc)
		{
			if (pDesc->IsValid())
			{
				const Vec2_tpl<float> refSize = pDesc->GetCanvas().m_referenceSize;
				if (refSize.y > std::numeric_limits<float>::epsilon())
				{
					aspect = refSize.x / refSize.y;
				}
				break;
			}
		}
	}

	const int maxScreenWidth = gEnv->pRenderer->GetWidth();
	const int maxScreenHeight = gEnv->pRenderer->GetHeight();
	const float invAspect = (aspect > std::numeric_limits<float>::epsilon()) ? (1.0f / aspect) : 1.0f;
	const int computedHeight = static_cast<int>(static_cast<float>(snappedWidth) * invAspect);

	const int clampedWidth = std::min(maxScreenWidth, snappedWidth);
	const int clampedHeight = std::min(maxScreenHeight, computedHeight);
	if (m_vForcedResolution.x != clampedWidth || m_vForcedResolution.y != clampedHeight)
	{
		m_vForcedResolution = Vec2_tpl<int>(clampedWidth, clampedHeight);
		m_pRTTObject->MT_SetCustomResolution(m_vForcedResolution);
		m_pRTTObject->MT_SetAspectRatio((aspect > std::numeric_limits<float>::epsilon()) ? aspect : 1.0f);
	}
}

float CBuildingBlocks_CanvasDecalObject::GetHostAspectRatio() const
{
	return m_hostAspectRatio;
}

int CBuildingBlocks_CanvasDecalObject::GetDefaultRTTOID() const
{
	if (m_pRTTObject != nullptr)
	{
		return m_pRTTObject->GetId();
	}
	return -1;
}

IBindingsVariableService* CBuildingBlocks_CanvasDecalObject::GetVariableService() const
{
	if (m_vpCanvasDecalDesc.empty())
	{
		return nullptr;
	}

	IEntityComponentUIBindingsConsumer* const pBindingsConsumer = m_vpCanvasDecalDesc.front()->GetBindingsConsumer();
	return (pBindingsConsumer != nullptr) ? pBindingsConsumer->GetVariableService() : nullptr;
}

const CBindingsURL& CBuildingBlocks_CanvasDecalObject::GetExclusiveSelectionURL() const
{
	return s_kInvalidURL;
}

IBuildingBlocksCanvasEnvironment::EStatus CBuildingBlocks_CanvasDecalObject::GetCanvasStatus() const
{
	return m_canvasStatus;
}

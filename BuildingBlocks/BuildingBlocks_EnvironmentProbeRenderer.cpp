#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_EnvironmentProbeRenderer.h"

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_EnvironmentProbeSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "CIGUI.h"
#include "CIGUICVars.h"
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/ILightRenderNode.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/IRenderer.h>
#include <CryThreading/CryThread.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>
#include <cstring>
#include <limits>

CBuildingBlocks_EnvironmentProbeRenderer::CBuildingBlocks_EnvironmentProbeRenderer(
	const CBuildingBlocks_EnvironmentProbeSceneNode& rSceneNode,
	IEntityComponentUIEntityService& rEntityService)
	: CBuildingBlocks_BaseRenderer(rSceneNode)
	, m_rSceneNode(&rSceneNode)
	, m_lock()
	, m_diffuseTexturePtr(nullptr)
	, m_specularTexturePtr(nullptr)
	, m_rEntityService(&rEntityService)
	, m_pLight(nullptr)
	, m_parentTransform(IDENTITY)
	, m_updateRequested(0)
	, m_addedToRtt(false)
{
}

void CBuildingBlocks_EnvironmentProbeRenderer::OnActivate()
{
	if (m_pPreviewScene != nullptr)
	{
		m_pPreviewScene->GetRenderToTextureOwner();
	}

	IZone* pZone = gEnv->pZoneSystem->GetUniverseRootZone();
	if (m_pPreviewScene->IsAttachedToParent())
	{
		if (const IEntityPtr pHost = m_rEntityService->GetHost())
		{
			pZone = pHost->GetZone();
			m_parentTransform = pHost->GetZoneTM();
		}
	}

	ILightRenderNode::SCreateParams params;
	params.sName.Format("BuildingBlocks EnvProbe (%s)", m_rSceneNode->m_rDef->m_name.c_str());
	params.bDeferredCubemap = true;
	params.eLightType = eLT_EnvironmentProbe;
	params.nZoneID = pZone->GetZoneID();
	params.matrix_zs = Matrix34_tpl<double>(m_parentTransform);

	const SBuildingBlocks_EnvironmentProbeDef* const pDef = m_rSceneNode->m_rDef;
	IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->m_pProxyEnvironment != nullptr
		? m_rSceneNode->m_pProxyEnvironment
		: m_rSceneNode->m_pEnvironment;
	const ColorB probeColorB = pDef->m_probeColor.IsSet()
		? pDef->m_probeColor.Get().ResolveColor(pEnv)
		: SBuildingBlocks_ColorBaseDef::s_kDefaultColor;
	const float intensity = pDef->m_probeIntensity;

	params.fColor = ColorF(probeColorB) * intensity;
	params.vProbeExtents = Vec3(1.0f, 1.0f, 1.0f);
	params.fBoxWidth = 1.0f;
	params.fBoxHeight = 1.0f;

	m_pLight = static_cast<ILightRenderNode*>(gEnv->p3DEngine->CreateRenderNode(eERType_Light, &params));

	if (!m_rSceneNode->m_diffuseImagePath.empty())
	{
		g_pCIGUI->GetAssetManager()->AddTextureEntry(m_rSceneNode->m_diffuseImagePath.c_str(), this);
	}

	const char* const specularImagePath = m_rSceneNode->m_rDef->m_specularImagePath.c_str();
	if (specularImagePath != nullptr && specularImagePath[0] != '\0')
	{
		g_pCIGUI->GetAssetManager()->AddTextureEntry(specularImagePath, this);
	}

	UpdateActive();

	if (m_pPreviewScene->IsAttachedToParent())
	{
		m_rEntityService->AddListener(this);
	}
}

void CBuildingBlocks_EnvironmentProbeRenderer::OnDeactivate()
{
	if (!m_rSceneNode->m_diffuseImagePath.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_rSceneNode->m_diffuseImagePath.c_str(), this);
	}

	const char* const specularImagePath = m_rSceneNode->m_rDef->m_specularImagePath.c_str();
	if (specularImagePath != nullptr && specularImagePath[0] != '\0')
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(specularImagePath, this);
	}

	if (m_pPreviewScene->IsAttachedToParent())
	{
		m_rEntityService->RemoveListener(this);
	}

	if (m_pLight != nullptr)
	{
		if (m_addedToRtt)
		{
			if (m_pPreviewScene != nullptr)
			{
				if (IBuildingBlocksRenderToTextureOwner* const pRTTOwner = m_pPreviewScene->GetRenderToTextureOwner())
				{
					pRTTOwner->RemoveRenderNode(*m_pLight, true);
					m_addedToRtt = false;
				}
			}
		}

		gEnv->pZoneSystem->ToggleAsyncSpawnDespawnState(RENDERNODE, &m_pLight->m_asyncSpawnDespawnState, true, false);
		gEnv->p3DEngine->DeleteLightSource(m_pLight);
		m_pLight = nullptr;
	}
}

void CBuildingBlocks_EnvironmentProbeRenderer::PrepareUpdate()
{
	if (g_pCIGUICVars->ui_buildingBlocks.enableHelpers != 0)
	{
		RenderDebugHelpers();
	}

	if (m_updateRequested != 0 && m_pLight != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		uint64 flags = m_pLight->GetFlags();
		if (m_diffuseTexturePtr != nullptr && m_specularTexturePtr != nullptr)
		{
			flags |= 0x800uLL;
			m_pLight->UpdateDiffuseCubeMap(m_diffuseTexturePtr);
			m_pLight->UpdateSpecularCubemap(m_specularTexturePtr);
		}
		else
		{
			flags &= ~0x800uLL;
			m_pLight->UpdateDiffuseCubeMap(_smart_ptr<ITexture>(nullptr));
			m_pLight->UpdateSpecularCubemap(_smart_ptr<ITexture>(nullptr));
		}
		m_pLight->UpdateFlags(flags);
		m_updateRequested = 0;
	}
}

void CBuildingBlocks_EnvironmentProbeRenderer::Update()
{
	if (m_rSceneNode->IsDirty(2uLL))
	{
		UpdateActive();
	}

	if (m_rSceneNode->IsDirty(4uLL))
	{
		UpdateLightParams();
		UpdateTransform();
	}
}

void CBuildingBlocks_EnvironmentProbeRenderer::OnXForm(const QuatTS_tpl<double>& rZoneTransform)
{
	m_parentTransform = rZoneTransform;
	UpdateTransform();
	UpdateLightParams();
}

void CBuildingBlocks_EnvironmentProbeRenderer::OnMoveToZone(IZone* pZone)
{
	if (m_pLight != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		m_pLight->MoveToZone(pZone, QuatT_tpl<double>(IDENTITY), false, nullptr);
	}
}

void CBuildingBlocks_EnvironmentProbeRenderer::OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr)
{
	bool isDiffuse = false;
	if (texturePtr != nullptr)
	{
		const CryStackStringT<char, 512> filename(texturePtr->GetName());
		isDiffuse = (std::strstr(filename.c_str(), "_cm_diff") != nullptr);
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (isDiffuse)
	{
		m_diffuseTexturePtr = texturePtr;
	}
	else
	{
		m_specularTexturePtr = texturePtr;
	}
	m_updateRequested = 1;
}

void CBuildingBlocks_EnvironmentProbeRenderer::UpdateActive()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	const bool isVisible = (m_rSceneNode->m_boolFlags & 2u) != 0;
	if (m_addedToRtt == isVisible)
	{
		return;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock);
	IBuildingBlocksRenderToTextureOwner* const pRTTOwner = m_pPreviewScene != nullptr
		? m_pPreviewScene->GetRenderToTextureOwner()
		: nullptr;

	if (pRTTOwner != nullptr)
	{
		if (isVisible)
		{
			pRTTOwner->AddRenderNode(*m_pLight, _smart_ptr<IMaterial>(nullptr), true);
		}
		else
		{
			pRTTOwner->RemoveRenderNode(*m_pLight, true);
		}
	}
	else
	{
		m_pLight->Hide(!isVisible);
	}

	m_addedToRtt = isVisible;
}

void CBuildingBlocks_EnvironmentProbeRenderer::UpdateTransform()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	const Vec3& rCachedScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
	if (rCachedScale.GetLengthSquared() <= std::numeric_limits<float>::epsilon())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Called on zero scale object '%s'",
			"CBuildingBlocks_EnvironmentProbeRenderer::UpdateTransform",
			m_rSceneNode->m_rDef->m_name.c_str());
		return;
	}

	const Matrix34 localMat(rCachedScale, m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local), m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Local));
	const QuatTS_tpl<double> localTransform(localMat);
	const QuatTS_tpl<double> previewTransform = m_pPreviewScene->GetSceneTransform();
	const QuatTS_tpl<double> finalTransform = m_parentTransform * (previewTransform * localTransform);

	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_pLight->UpdateTransform(finalTransform);
}

void CBuildingBlocks_EnvironmentProbeRenderer::UpdateLightParams()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	const float radius = GetCalculatedScale() * m_rSceneNode->m_rDef->m_probeRadius;
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_pLight->UpdateRadius(radius);
	m_pLight->UpdateProbeExtends(Vec3(radius, radius, radius));
}

float CBuildingBlocks_EnvironmentProbeRenderer::GetCalculatedScale() const
{
	const float cachedScaleLen = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local).GetLength();
	const QuatTS_tpl<double> sceneTransform = m_pPreviewScene->GetSceneTransform();
	return static_cast<float>(static_cast<double>(cachedScaleLen) * m_parentTransform.s * sceneTransform.s);
}

void CBuildingBlocks_EnvironmentProbeRenderer::RenderDebugHelpers() const
{
	IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->m_pProxyEnvironment != nullptr
		? m_rSceneNode->m_pProxyEnvironment
		: m_rSceneNode->m_pEnvironment;
	const IEntityPtr pHost = pEnv->GetHostPtr();

	if (!DebugGUI_ShouldDebugDrawEntity(pHost) || !m_pPreviewScene->IsAttachedToParent())
	{
		return;
	}

	if ((m_rSceneNode->m_boolFlags & 2u) == 0 || !m_rSceneNode->ShouldRenderDebug())
	{
		return;
	}

	const Matrix34 localMat(
		m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local),
		m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local),
		m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Local));
	const QuatTS_tpl<double> localTransform(localMat);
	const QuatTS_tpl<double> zoneTransform = m_parentTransform * localTransform;

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 0x20) != 0)
	{
		IRenderAuxGeom* const pAuxGeom = gEnv->pRenderer->GetIRenderAuxGeom();
		const SAuxGeomRenderFlags prevRenderFlags = pAuxGeom->GetRenderFlags();
		const SAuxGeomRenderFlags debugRenderFlags(0x4000000u);
		pAuxGeom->SetRenderFlags(debugRenderFlags);

		const ColorB sphereColor(237u, 130u, 237u, 255u);
		const float radius = GetCalculatedScale() * m_rSceneNode->m_rDef->m_probeRadius;
		pAuxGeom->DrawSphere(zoneTransform.t, radius, sphereColor, false, -1);
		pAuxGeom->SetRenderFlags(prevRenderFlags);
	}
}

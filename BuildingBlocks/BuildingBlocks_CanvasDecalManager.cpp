#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CanvasDecalManager.h"

#include "BuildingBlocks/BuildingBlocks_CanvasDecalObject.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryCore/StringHash.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <ICIGUI/IEntityComponentUICanvasDecal.h>
#include <cmath>
#include <cstdlib>

CBuildingBlocks_CanvasDecalManager::CBuildingBlocks_CanvasDecalManager()
	: m_pBootStrapper(nullptr)
	, m_pFlashPlayer(nullptr)
	, m_pScreenController(nullptr)
	, m_pViewController(nullptr)
	, m_pObjectCurrentlyDrawing(nullptr)
{
	m_pBootStrapper = gEnv->pSystem->CreateFlashPlayerBootStrapper();
	if (m_pBootStrapper != nullptr)
	{
		if (m_pBootStrapper->Load("Data/UI/BuildingBlocks/assets/SWF/BuildingBlocks_root.swf"))
		{
			m_pFlashPlayer = m_pBootStrapper->CreatePlayerInstance(20u, 0);
			if (m_pFlashPlayer != nullptr)
			{
				m_pFlashPlayer->AddExternalInterfaceHandler(this);
				m_pFlashPlayer->Advance(0.0f);
				m_pFlashPlayer->SetBackgroundAlpha(0.0f);
			}
		}
		else
		{
			m_pBootStrapper->Release();
			m_pBootStrapper = nullptr;
		}
	}
}

CBuildingBlocks_CanvasDecalManager::~CBuildingBlocks_CanvasDecalManager()
{
	for (CBuildingBlocks_CanvasDecalObject* const pObject : m_vCanvasDecalObjects)
	{
		if (pObject != nullptr)
		{
			delete pObject;
		}
	}
	m_vCanvasDecalObjects.clear();
}

void CBuildingBlocks_CanvasDecalManager::Register(TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr)
{
	if (!canvasDecalPtr)
	{
		cigHandleCodeAssertStaticMessage(
			"canvasDecalPtr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasDecalManager.cpp:50;");
	}

	m_pendingRegistrations.Write()->insert(canvasDecalPtr);
}

void CBuildingBlocks_CanvasDecalManager::Unregister(TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr)
{
	if (!canvasDecalPtr)
	{
		cigHandleCodeAssertStaticMessage(
			"canvasDecalPtr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasDecalManager.cpp:60;");
	}

	m_pendingRegistrations.Write()->erase(canvasDecalPtr);

	CryAutoLock<CIGCriticalSection> lock(m_canvasDecalObjectLock);
	const TDecalCanvasDescID targetUid = canvasDecalPtr->GetUID();

	for (std::list<CBuildingBlocks_CanvasDecalObject*>::iterator it = m_vCanvasDecalObjects.begin();
		it != m_vCanvasDecalObjects.end();
		++it)
	{
		CBuildingBlocks_CanvasDecalObject* const pObject = *it;
		if (pObject->GetDesc()->GetUID() != targetUid)
		{
			continue;
		}

		for (std::vector<TComponentPtr<IEntityComponentUICanvasDecal>>::iterator descIt = pObject->m_vpCanvasDecalDesc.begin();
			descIt != pObject->m_vpCanvasDecalDesc.end();
			++descIt)
		{
			if (*descIt == canvasDecalPtr)
			{
				pObject->m_vpCanvasDecalDesc.erase(descIt);
				break;
			}
		}

		if (pObject->m_pRTTObject != nullptr)
		{
			if (IEntity* const pHostEntity = canvasDecalPtr->GetComponentHostPtr().get())
			{
				if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = pHostEntity->GetComponent<IEntityRenderProxy>())
				{
					pObject->m_pRTTObject->MT_UnlinkTargetRenderNode(pRenderProxy->GetRenderNode());
				}
			}
		}

		const bool shouldDelete =
			(pObject->m_pRTTObject == nullptr || pObject->m_pRTTObject->MT_GetNumRenderNodes() == 0)
			|| pObject->m_vpCanvasDecalDesc.empty();

		pObject->m_flaggedForDeletion = shouldDelete;
		if (shouldDelete)
		{
			if (m_pObjectCurrentlyDrawing == pObject)
			{
				pObject->Detach();
				m_pObjectCurrentlyDrawing = nullptr;
			}

			m_vCanvasDecalObjects.erase(it);
			delete pObject;
		}

		break;
	}
}

bool CBuildingBlocks_CanvasDecalManager::SortCDO(
	const CBuildingBlocks_CanvasDecalObject* pCDOLeft,
	const CBuildingBlocks_CanvasDecalObject* pCDORight)
{
	const Vec2_tpl<int> leftTarget = pCDOLeft->GetTargetResolution();
	const Vec2_tpl<int> leftCurrent = pCDOLeft->GetCurrentResolution();
	const int leftDelta = std::abs(
		(leftTarget.x * leftTarget.x)
		+ (leftTarget.y * leftTarget.y)
		- (leftCurrent.y * leftCurrent.y)
		- (leftCurrent.x * leftCurrent.x));

	const Vec2_tpl<int> rightTarget = pCDORight->GetTargetResolution();
	const Vec2_tpl<int> rightCurrent = pCDORight->GetCurrentResolution();
	const int rightDelta = std::abs(
		(rightTarget.x * rightTarget.x)
		+ (rightTarget.y * rightTarget.y)
		- (rightCurrent.y * rightCurrent.y)
		- (rightCurrent.x * rightCurrent.x));

	return leftDelta > rightDelta;
}

void CBuildingBlocks_CanvasDecalManager::Update()
{
	CIG_PROFILE_FUNCTION(PROFILE_UI_TECH);

	CryAutoLock<CIGCriticalSection> lock(m_canvasDecalObjectLock);

	{
		const LockedSet<TComponentPtr<IEntityComponentUICanvasDecal>>::WriteAccessor pendingRegistrations =
			m_pendingRegistrations.Write();
		for (const TComponentPtr<IEntityComponentUICanvasDecal>& canvasDecalPtr : *pendingRegistrations)
		{
			TComponentPtr<IEntityRenderProxy> renderProxyPtr;
			const IEntityPtr hostPtr = canvasDecalPtr->GetComponentHostPtr();
			if (hostPtr)
			{
				renderProxyPtr = hostPtr->GetComponent<IEntityRenderProxy>();
			}

			CBuildingBlocks_CanvasDecalObject* pMatchingObject = nullptr;
			const TDecalCanvasDescID targetUid = canvasDecalPtr->GetUID();
			for (CBuildingBlocks_CanvasDecalObject* const pExistingObject : m_vCanvasDecalObjects)
			{
				if (pExistingObject->GetDesc()->GetUID() == targetUid)
				{
					pMatchingObject = pExistingObject;
					break;
				}
			}

			if (pMatchingObject != nullptr)
			{
				bool hasBindings = false;
				if (hostPtr)
				{
					if (const TComponentPtr<IEntityComponentUIBindingsConsumer> pBindingsConsumer =
						hostPtr->GetComponent<IEntityComponentUIBindingsConsumer>())
					{
						hasBindings = pBindingsConsumer->HasBindings();
					}
				}

				if (pMatchingObject->m_pRTTObject != nullptr && renderProxyPtr)
				{
					if (hasBindings)
					{
						pMatchingObject->m_pInitialRenderProxyEntity = renderProxyPtr->GetComponentHostPtr();
						pMatchingObject->CalculateAspectRatio();
					}
					pMatchingObject->m_pRTTObject->MT_LinkTargetRenderNode(renderProxyPtr->GetRenderNode());
				}

				pMatchingObject->m_vpCanvasDecalDesc.push_back(canvasDecalPtr);
			}
			else
			{
				m_vCanvasDecalObjects.push_back(
					new CBuildingBlocks_CanvasDecalObject(canvasDecalPtr, renderProxyPtr));
			}
		}
		pendingRegistrations->clear();
	}

	m_vCanvasDecalObjects.sort(SortCDO);

	if (m_pObjectCurrentlyDrawing != nullptr)
	{
		m_pObjectCurrentlyDrawing->CalcForcedResolution();
		if (m_pObjectCurrentlyDrawing->m_renderingState != CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_HasRendered)
		{
			m_pObjectCurrentlyDrawing->ProcessRendering();
		}
		if (m_pObjectCurrentlyDrawing->m_renderingState == CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_HasRendered)
		{
			m_pObjectCurrentlyDrawing->Detach();
			m_pObjectCurrentlyDrawing = nullptr;
		}
	}

	for (CBuildingBlocks_CanvasDecalObject* const pObject : m_vCanvasDecalObjects)
	{
		if (m_pObjectCurrentlyDrawing == nullptr && !pObject->m_flaggedForDeletion)
		{
			bool needsRedraw = false;
			if (pObject->m_pRTTObject != nullptr && pObject->m_pRTTObject->MT_IsStreamable())
			{
				if (pObject->m_pRTTObject->MT_IsStreamingUpdateRequested())
				{
					needsRedraw =
						(pObject->m_renderingState == CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_Idle
						|| pObject->m_renderingState == CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_HasRendered);
				}
			}
			else if (pObject->m_vForcedResolutionLastFrameRendered.x != pObject->m_vForcedResolution.x
				|| pObject->m_vForcedResolutionLastFrameRendered.y != pObject->m_vForcedResolution.y)
			{
				needsRedraw = true;
			}

			if (needsRedraw)
			{
				if (pObject->m_renderingState == CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_Idle
					|| pObject->m_renderingState == CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_HasRendered)
				{
					pObject->Attach(m_pFlashPlayer, m_pViewController);
				}

				m_pObjectCurrentlyDrawing = pObject;
				pObject->CalcForcedResolution();
				if (m_pObjectCurrentlyDrawing->m_renderingState != CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_HasRendered)
				{
					m_pObjectCurrentlyDrawing->ProcessRendering();
				}
				if (m_pObjectCurrentlyDrawing->m_renderingState == CBuildingBlocks_CanvasDecalObject::ERenderingState::eRS_HasRendered)
				{
					m_pObjectCurrentlyDrawing->Detach();
					m_pObjectCurrentlyDrawing = nullptr;
				}
				continue;
			}
		}

		pObject->CalcForcedResolution();
	}
}

void CBuildingBlocks_CanvasDecalManager::HandleExternalInterfaceCall(
	const char* pMethodName,
	const SFlashVarValue* pArgs,
	uint32 numArgs)
{
	const CStringHash methodHash(pMethodName);

	if (methodHash == CStringHash("RegisterScreenControl"))
	{
		m_pScreenController.reset(pArgs[1].GetObject()->Clone());
		const SFlashVarValue loadScreenArg("CanvasDecal");
		SFlashVarValue returnArg;
		m_pScreenController->Invoke("LoadScreen", &loadScreenArg, 1u, &returnArg);
		return;
	}

	if (methodHash == CStringHash("RegisterView") && m_pViewController == nullptr)
	{
		m_pViewController = pArgs[2].GetObject();
		if (m_pBootStrapper != nullptr)
		{
			m_pViewController->SetMember(
				"_assetWidth",
				SFlashVarValue(static_cast<float>(m_pBootStrapper->GetWidth())));
			m_pViewController->SetMember(
				"_assetHeight",
				SFlashVarValue(static_cast<float>(m_pBootStrapper->GetHeight())));
		}
	}
}

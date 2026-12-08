#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include <CryCore/Assert/CigAssert.h>
#include <utility>

SBuildingBlocks_FlashService::SBuildingBlocks_FlashService(
	IFlashPlayer* rFlashPlayer,
	IFlashVariableObject* rViewController)
	: m_rFlashPlayer(rFlashPlayer)
	, m_rViewController(rViewController)
	, m_enableDestroy(true)
{
	m_rViewMetrics.m_assetWidth = 0.0f;
	m_rViewMetrics.m_assetHeight = 0.0f;
	m_rViewMetrics.m_screenScale = 0.0f;

	m_rFlashPlayer->SetDoAdvanceAsBackgroundJob(true);
	m_flashPlayerWrapper = m_rFlashPlayer->CreateWrapper();
	m_pSceneOrderingProfile.reset(new CBuildingBlocks_SceneOrderingProfile());

	SFlashVarValue val;
	if (m_rViewController->GetMember("_assetWidth", val))
	{
		m_rViewMetrics.m_assetWidth = val.GetFloat();
	}
	if (m_rViewController->GetMember("_assetHeight", val))
	{
		m_rViewMetrics.m_assetHeight = val.GetFloat();
	}
	if (m_rViewController->GetMember("_screenScale", val))
	{
		m_rViewMetrics.m_screenScale = val.GetFloat();
	}
}

SBuildingBlocks_FlashService::~SBuildingBlocks_FlashService()
{
	m_rFlashPlayer->SetDoAdvanceAsBackgroundJob(false);
	m_flashPlayerWrapper->ClearSource();
	m_flashPlayerWrapper = nullptr;
}

void SBuildingBlocks_FlashService::EnableDestroy(bool enable)
{
	FlushDestroyList();
	m_enableDestroy = enable;
}

void SBuildingBlocks_FlashService::DestroyObject(
	const std::shared_ptr<IFlashVariableObject>& pVarObj,
	int rttoId)
{
	if (m_enableDestroy && pVarObj != nullptr)
	{
		m_destroyList.push_back(pVarObj);
		DecrementRTTOIDObjectCount(rttoId);
	}
}

void SBuildingBlocks_FlashService::DestroyAll()
{
	m_pSceneOrderingProfile.reset(new CBuildingBlocks_SceneOrderingProfile());
	m_destroyList.clear();
	m_rFlashPlayer->RetainLock();
	DestroyAllObjects();
	m_rFlashPlayer->Advance(0.0f);
	m_rFlashPlayer->ReleaseLock();
}

void SBuildingBlocks_FlashService::FlushDestroyList()
{
	if (m_destroyList.empty())
	{
		return;
	}

	if (m_enableDestroy)
	{
		const std::shared_ptr<IFlashVariableObject> objectArrayPtr = m_rFlashPlayer->CreateArray();
		if (objectArrayPtr != nullptr)
		{
			const std::shared_ptr<IFlashVariableObject> rttoIdArrayPtr = m_rFlashPlayer->CreateArray();
			if (rttoIdArrayPtr != nullptr)
			{
				const uint32 destroyCount = static_cast<uint32>(m_destroyList.size());
				objectArrayPtr->SetArraySize(destroyCount);
				for (uint32 i = 0; i < destroyCount; ++i)
				{
					objectArrayPtr->SetElement(i, m_destroyList[i]);
				}

				std::unordered_map<int, uint16>::iterator it = m_rttoIdObjectCounts.begin();
				while (it != m_rttoIdObjectCounts.end())
				{
					if (it->second == 0)
					{
						rttoIdArrayPtr->PushBack(SFlashVarValue(it->first));
						it = m_rttoIdObjectCounts.erase(it);
					}
					else
					{
						++it;
					}
				}

				m_rFlashPlayer->RetainLock();
				const SFlashVarValue pArgs[2] =
				{
					SFlashVarValue(objectArrayPtr),
					(rttoIdArrayPtr->GetArraySize() != 0) ? SFlashVarValue(rttoIdArrayPtr) : SFlashVarValue::CreateUndefined()
				};
				m_rViewController->Invoke("Engine_DestroyObjectList_Flash", pArgs, 2u, nullptr);
				m_debugGUI_objectCount -= static_cast<int>(m_destroyList.size());
				m_rFlashPlayer->Advance(0.0f);
				m_rFlashPlayer->ReleaseLock();
			}
		}
	}

	m_destroyList.clear();
}

void SBuildingBlocks_FlashService::SetCanvasPickable(IPickableObject* pPickable)
{
	m_pickableCanvas2D = pPickable;
}

void SBuildingBlocks_FlashService::ReleaseDestroyList()
{
	m_destroyList.clear();
}

const _smart_ptr<IFlashPlayerWrapper>& SBuildingBlocks_FlashService::GetFlashPlayerWrapper() const
{
	return m_flashPlayerWrapper;
}

IBuildingBlocks_SceneOrderingProfile* SBuildingBlocks_FlashService::GetSceneOrderingProfile() const
{
	if (m_enableDestroy)
	{
		return m_pSceneOrderingProfile.get();
	}
	return nullptr;
}

void SBuildingBlocks_FlashService::CreateObject(
	const std::shared_ptr<IFlashVariableObject>& varObjParams,
	int rttoId,
	SFlashVarValue& rParent,
	const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
	SFlashVarValue& rResult)
{
	FlushDestroyList();

	const SFlashVarValue pArgs[4] =
	{
		SFlashVarValue(varObjParams),
		SFlashVarValue(rttoId),
		rParent,
		SFlashVarValue(rSceneOrderKey.m_depth)
	};
	m_rViewController->Invoke("Engine_CreateObject_Flash", pArgs, 4u, &rResult);

	const std::pair<std::unordered_map<int, uint16>::iterator, bool> inserted =
		m_rttoIdObjectCounts.emplace(rttoId, static_cast<uint16>(1));
	if (!inserted.second)
	{
		++inserted.first->second;
	}
	++m_debugGUI_objectCount;
}

void SBuildingBlocks_FlashService::CreateSubObject(
	SFlashVarValue& rParent,
	int rttoId,
	const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
	SFlashVarValue& rResult)
{
	FlushDestroyList();

	const SFlashVarValue pSubRootArgs[4] =
	{
		SFlashVarValue(rttoId),
		SFlashVarValue(static_cast<int>(rSceneOrderKey.m_layer)),
		rParent,
		SFlashVarValue(rSceneOrderKey.m_depth)
	};
	m_rViewController->Invoke("Engine_CreateSubRootObject_Flash", pSubRootArgs, 4u, &rResult);

	const std::pair<std::unordered_map<int, uint16>::iterator, bool> inserted =
		m_rttoIdObjectCounts.emplace(rttoId, static_cast<uint16>(1));
	if (!inserted.second)
	{
		++inserted.first->second;
	}
	++m_debugGUI_objectCount;
}

void SBuildingBlocks_FlashService::DestroyAllObjects()
{
	m_rViewController->Invoke("Engine_RemoveAll_Flash", nullptr, 0u, nullptr);
	m_rttoIdObjectCounts.clear();
	m_debugGUI_objectCount = 0;
}

void SBuildingBlocks_FlashService::DebugGUI_DumpObjects()
{
	m_rViewController->Invoke("Engine_DebugDumpObjects_Flash", nullptr, 0u, nullptr);
}

void SBuildingBlocks_FlashService::DecrementRTTOIDObjectCount(int rttoId)
{
	const std::unordered_map<int, uint16>::iterator it = m_rttoIdObjectCounts.find(rttoId);
	if (it == m_rttoIdObjectCounts.end())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_FlashService.cpp:222;[BuildingBlocks] %s : RTTO ID not found when trying to destroy object.",
			"SBuildingBlocks_FlashService::DecrementRTTOIDObjectCount");
		return;
	}

	if (it->second == 0)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"(*it).second > 0;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_FlashService.cpp:217;[BuildingBlocks] %s : RTTO object count mismatch.",
			"SBuildingBlocks_FlashService::DecrementRTTOIDObjectCount");
	}
	--it->second;
}

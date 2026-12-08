#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_PreviewSceneService.h"

#include "PickableObjects/PickableObjectBase.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryThreading/CryAtomics.h>
#include <cfloat>
#include <cmath>

unsigned int CBuildingBlocks_PreviewSceneService::s_uniqueIdCount = 0xFFFFFFFFu;

CBuildingBlocks_PreviewSceneService::CBuildingBlocks_PreviewSceneService(
	IPickableStorageNotifier* pPickableNotifier,
	const SBuildingBlocks_PreviewSceneBaseDef* pDefaultPreviewScene,
	IBuildingBlocksRenderToTextureOwner* pDefaultPreviewSceneRttOwner)
	: m_defaultPreviewSceneID(
		pDefaultPreviewScene != nullptr
			? static_cast<const IBuildingBlocks_PreviewSceneBaseDef*>(pDefaultPreviewScene)
			: SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance(),
		pDefaultPreviewSceneRttOwner)
	, m_pPickableNotifier(pPickableNotifier)
	, m_entityRootTransform(IDENTITY)
	, m_rttRootTransform(IDENTITY)
	, m_scaledRootTransform(IDENTITY)
{
	CreatePreviewScene(m_defaultPreviewSceneID);

	const SBuildingBlocksPreviewSceneID worldRootId(SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance(), nullptr);
	CreatePreviewScene(worldRootId);

	const SBuildingBlocksPreviewSceneID worldOriginId(SBuildingBlocks_PreviewSceneWorldOriginDef::GetInstance(), nullptr);
	CreatePreviewScene(worldOriginId);
}

void CBuildingBlocks_PreviewSceneService::SetRootParams(
	const AABB_tpl<float>& bounds,
	const QuatT_tpl<float>& offset,
	float scale,
	float sizeX,
	float sizeY,
	float cardStageRadius,
	const char* callerName)
{
	const Vec3 boundsSize = bounds.GetSize();
	if (boundsSize.x <= FLT_EPSILON)
	{
		cigHandleCodeAssertStaticMessage(
			"boundsSize.x <= 1.192092896e-07F;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_PreviewSceneService.cpp:54;[BuildingBlocks] Zero height (Z or Y axis) geometry bounds, please update the referenced geometry");
	}

	const float effectiveHeight = (boundsSize.z > FLT_EPSILON) ? boundsSize.z : boundsSize.y;
	const float uiScale = (sizeY > FLT_EPSILON && effectiveHeight > FLT_EPSILON) ? (effectiveHeight / sizeY) : 1.0f;

	const QuatTS_tpl<float> baseOffsetTransform(offset.q, offset.t, scale);
	m_entityRootTransform = QuatTS_tpl<float>(offset.q, offset.t, uiScale * scale);
	m_rttRootTransform = QuatTS_tpl<float>(Quat(IDENTITY), Vec3(ZERO), 1.0f / std::max(sizeY, 1.0f));
	m_scaledRootTransform = baseOffsetTransform;
	m_scaledRootTransform.s *= (cardStageRadius > FLT_EPSILON ? cardStageRadius : 1.0f);

	for (std::pair<const SBuildingBlocksPreviewSceneID, SPreviewScene>& entry : m_previewScenes)
	{
		IBuildingBlocksPreviewScene* const pScene = entry.second.m_scene.get();
		if (pScene == nullptr)
		{
			continue;
		}

		const int rootEffectType = static_cast<int>(pScene->GetRootEffectType());
		if (rootEffectType == 1)
		{
			pScene->SetSceneTransform(QuatTS_tpl<double>(m_scaledRootTransform));
		}
		else if (rootEffectType == 2)
		{
			const QuatTS_tpl<float>& chosenTransform = pScene->IsRenderToTexture() ? m_rttRootTransform : m_entityRootTransform;
			pScene->SetSceneTransform(QuatTS_tpl<double>(chosenTransform));
		}
	}
}

IBuildingBlocksPreviewScene* CBuildingBlocks_PreviewSceneService::CreatePreviewScene(const SBuildingBlocksPreviewSceneID& rUid)
{
	const std::map<SBuildingBlocksPreviewSceneID, SPreviewScene>::iterator it = m_previewScenes.find(rUid);
	if (it != m_previewScenes.end())
	{
		++it->second.m_refCount;
		return it->second.m_scene.get();
	}

	const unsigned int newId = static_cast<unsigned int>(_InterlockedIncrement(reinterpret_cast<volatile long*>(&s_uniqueIdCount)));
	IBuildingBlocksPreviewScene* const pScene = rUid.m_rPreviewSceneDef->CreatePreviewScene(newId, rUid.m_pRttOwner);
	if (pScene == nullptr)
	{
		return nullptr;
	}

	SPreviewScene& rEntry = m_previewScenes[rUid];
	rEntry.m_refCount = 1u;
	rEntry.m_scene.reset(pScene);

	const int rootEffectType = static_cast<int>(pScene->GetRootEffectType());
	if (rootEffectType == 1)
	{
		pScene->SetSceneTransform(QuatTS_tpl<double>(m_scaledRootTransform));
	}
	else if (rootEffectType == 2)
	{
		const QuatTS_tpl<float>& chosenTransform = pScene->IsRenderToTexture() ? m_rttRootTransform : m_entityRootTransform;
		pScene->SetSceneTransform(QuatTS_tpl<double>(chosenTransform));
	}

	if (m_pPickableNotifier != nullptr)
	{
		IPickableObject* const pPickable = pScene->GetPickableObject();
		if (pPickable != nullptr && pPickable->GetTag().IsValid())
		{
			m_pPickableNotifier->AddPickableObject(pPickable);
		}
	}

	return pScene;
}

void CBuildingBlocks_PreviewSceneService::DestroyPreviewScene(const SBuildingBlocksPreviewSceneID& rUid)
{
	const std::map<SBuildingBlocksPreviewSceneID, SPreviewScene>::iterator it = m_previewScenes.find(rUid);
	if (it == m_previewScenes.end())
	{
		return;
	}

	if (it->second.m_refCount-- == 1u)
	{
		if (m_pPickableNotifier != nullptr)
		{
			if (IBuildingBlocksPreviewScene* const pScene = it->second.m_scene.get())
			{
				IPickableObject* const pPickable = pScene->GetPickableObject();
				if (pPickable != nullptr && pPickable->GetTag().IsValid())
				{
					m_pPickableNotifier->RemovePickableObject(pPickable);
				}
			}
		}

		m_previewScenes.erase(it);
	}
}

IBuildingBlocksPreviewScene* CBuildingBlocks_PreviewSceneService::FindPreviewScene(const SBuildingBlocksPreviewSceneID& rUid) const
{
	const std::map<SBuildingBlocksPreviewSceneID, SPreviewScene>::const_iterator it = m_previewScenes.find(rUid);
	if (it == m_previewScenes.end())
	{
		return nullptr;
	}
	return it->second.m_scene.get();
}

const SBuildingBlocksPreviewSceneID CBuildingBlocks_PreviewSceneService::GetDefaultPreviewSceneID() const
{
	return m_defaultPreviewSceneID;
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_GeometryEntityRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_GeometryEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "EntityService_EntityWrapper.h"
#include <Cry3DEngine/IRenderNode.h>
#include <CryAnimation/ICryAnimation.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryString/CryPath.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <algorithm>
#include <cmath>
#include <cstring>

IUIEntityServiceSpawner* CBuildingBlocks_GeometryEntityRenderer::CreateEntitySpawner() const
{
	return new CBuildingBlocks_GeometryEntitySpawner(
		m_rSceneNode->GetField(EBuildingBlocksStringField::GeomEntityGeometryPath));
}

CryStringT<char> CBuildingBlocks_GeometryEntityRenderer::OnCalculateCacheKey() const
{
	return CBuildingBlocks_GeometryEntitySpawner::CreateCacheKey(
		m_rSceneNode->GetField(EBuildingBlocksStringField::GeomEntityGeometryPath));
}

bool CBuildingBlocks_GeometryEntityRenderer::GetShouldCreateWrapper() const
{
	return !m_rSceneNode->GetField(EBuildingBlocksStringField::GeomEntityGeometryPath).empty();
}

void CBuildingBlocks_GeometryEntityRenderer::OnSpawned(IEntity& rEntity)
{
	if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = rEntity.GetComponent<IEntityRenderProxy>())
	{
		if (IRenderNode* const pRenderNode = pRenderProxy->GetRenderNode())
		{
			pRenderNode->SetViewDistRatio(static_cast<int>(m_rGeometryNode->m_rGeometryDef->m_viewDistRatio));
			pRenderNode->SetLodCullDistMultiplier(static_cast<int>(m_rGeometryNode->m_rGeometryDef->m_lodCullDistMultiplier));
		}
	}

	RefreshGeometryPath(rEntity);
	RefreshAnimationPath(rEntity);
	RefreshAnimationTime(rEntity);
}

void CBuildingBlocks_GeometryEntityRenderer::OnUpdate()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
	if (!entityPtr)
	{
		return;
	}

	IEntity& rEntity = *entityPtr;
	if (m_rSceneNode->IsDirty(0x80uLL))
	{
		RefreshGeometryPath(rEntity);
		UpdateLocalBounds(rEntity);
	}

	if (m_rSceneNode->IsDirty(0x81000uLL))
	{
		RefreshAnimationPath(rEntity);
	}

	if (m_rSceneNode->IsDirty(0x82000uLL))
	{
		RefreshAnimationTime(rEntity);
	}
}

void CBuildingBlocks_GeometryEntityRenderer::RefreshAnimationPath(IEntity& rEntity)
{
	const CryStringT<char>& rAnimPath = m_rSceneNode->GetField(EBuildingBlocksStringField::GeomEntityAnimationPath);
	m_animationDuration = 0.0f;
	if (rAnimPath.empty())
	{
		return;
	}

	if (ICharacterInstance* const pCharacter = rEntity.GetCharacter(0))
	{
		if (ISkeletonAnim* const pSkeletonAnim = pCharacter->GetISkeletonAnim())
		{
			CryCharAnimationParams animParams;
			animParams.m_nLayerID = 0;
			animParams.m_nFlags = 5;
			pSkeletonAnim->ClearFIFOLayer(0u);
			if (pSkeletonAnim->StartAnimation(rAnimPath.c_str(), animParams))
			{
				m_animationDuration = pSkeletonAnim->GetAnimFromFIFO(0u, 0u)->m_expectedTotalDurationSeconds;
			}
		}
	}
}

void CBuildingBlocks_GeometryEntityRenderer::RefreshGeometryPath(IEntity& rEntity)
{
	const CryStringT<char>& rGeomPath = m_rSceneNode->GetField(EBuildingBlocksStringField::GeomEntityGeometryPath);
	if (m_geometryPath == rGeomPath)
	{
		return;
	}

	m_geometryPath = rGeomPath;
	if (rGeomPath.empty())
	{
		return;
	}

	const char* const ext = PathUtil::GetExt(rGeomPath.c_str());
	if (ext != nullptr && ext[0] != '\0')
	{
		if (_stricmp(ext, "chr") == 0
			|| _stricmp(ext, "skel") == 0
			|| _stricmp(ext, "cdf") == 0
			|| _stricmp(ext, "cga") == 0)
		{
			rEntity.LoadCharacter(0, rGeomPath.c_str(), 0, 0);
			return;
		}
		if (_stricmp(ext, "skin") != 0 && _stricmp(ext, "cgf") == 0)
		{
			rEntity.LoadGeometry(0, rGeomPath.c_str(), nullptr, 0);
			return;
		}
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[BuildingBlocks] Failed to change geometry because the extension isn't supported: '%s'",
		rGeomPath.c_str());
}

void CBuildingBlocks_GeometryEntityRenderer::RefreshAnimationTime(IEntity& rEntity)
{
	if (ICharacterInstance* const pCharacter = rEntity.GetCharacter(0))
	{
		if (ISkeletonAnim* const pSkeletonAnim = pCharacter->GetISkeletonAnim())
		{
			const bool wrapTime = m_rSceneNode->GetField(EBuildingBlocksBooleanField::GeomEntityAnimationWrapTime);
			const bool normalizeTime = m_rSceneNode->GetField(EBuildingBlocksBooleanField::GeomEntityAnimationNormalizeTime);
			float animTime = m_rSceneNode->GetField(EBuildingBlocksNumberField::GeomEntityAnimationTime);
			if (!normalizeTime)
			{
				animTime /= m_animationDuration;
			}

			const float clampedTime = wrapTime
				? std::abs(std::fmod(animTime, 1.0f))
				: std::clamp(animTime, 0.0f, 1.0f);

			pSkeletonAnim->SetLayerNormalizedTime(0u, clampedTime);
			return;
		}
	}

	m_animationDuration = 0.0f;
}

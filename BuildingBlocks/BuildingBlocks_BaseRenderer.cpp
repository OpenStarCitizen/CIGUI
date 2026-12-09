#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"

#include "CIGUICVars.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <cstring>

CBuildingBlocks_BaseRenderer::~CBuildingBlocks_BaseRenderer()
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene == nullptr, "[BuildingBlocks] %s : Activate/Deactivate call mismatch error", "CBuildingBlocks_BaseRenderer::~CBuildingBlocks_BaseRenderer");
}

void CBuildingBlocks_BaseRenderer::Activate(IBuildingBlocksPreviewScene& rPreviewScene)
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene == nullptr, "[BuildingBlocks] %s : Activate/Deactivate call mismatch error", "CBuildingBlocks_BaseRenderer::Activate");

	m_pPreviewScene = &rPreviewScene;
	OnActivate();
}

void CBuildingBlocks_BaseRenderer::Deactivate()
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene != nullptr, "[BuildingBlocks] %s : Activate/Deactivate call mismatch error", "CBuildingBlocks_BaseRenderer::Deactivate");

	OnDeactivate();
	m_pPreviewScene = nullptr;
}

bool CBuildingBlocks_BaseRenderer::DebugGUI_ShouldDebugDrawEntity(IEntityPtr entity) const
{
	if (!entity)
	{
		return false;
	}

	const char* const entityFilter = g_pCIGUICVars->ui_buildingBlocks.entityFilter;
	if (entityFilter == nullptr || *entityFilter == '\0')
	{
		return true;
	}

	return _stricmp(entity->GetName(), entityFilter) == 0;
}

IBuildingBlocksPreviewScene* CBuildingBlocks_BaseRenderer::GetPreviewScene() const
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene, "[BuildingBlocks] : Accessing scene before assigned");

	return m_pPreviewScene;
}

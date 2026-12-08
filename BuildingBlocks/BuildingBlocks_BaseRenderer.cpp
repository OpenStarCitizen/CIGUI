#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"

#include "CIGUICVars.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <cstring>

CBuildingBlocks_BaseRenderer::~CBuildingBlocks_BaseRenderer()
{
	if (m_pPreviewScene != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pPreviewScene == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:14;[BuildingBlocks] %s : Activate/Deactivate call mismatch error",
			"CBuildingBlocks_BaseRenderer::~CBuildingBlocks_BaseRenderer");
	}
}

void CBuildingBlocks_BaseRenderer::Activate(IBuildingBlocksPreviewScene& rPreviewScene)
{
	if (m_pPreviewScene != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pPreviewScene == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:19;[BuildingBlocks] %s : Activate/Deactivate call mismatch error",
			"CBuildingBlocks_BaseRenderer::Activate");
	}

	m_pPreviewScene = &rPreviewScene;
	OnActivate();
}

void CBuildingBlocks_BaseRenderer::Deactivate()
{
	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pPreviewScene != nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:27;[BuildingBlocks] %s : Activate/Deactivate call mismatch error",
			"CBuildingBlocks_BaseRenderer::Deactivate");
	}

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
	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	return m_pPreviewScene;
}

#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_ContextMenuPolicy.h"

#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksContextMenuEnvironment.h>

CBuildingBlocks_ContextMenuPolicy::CBuildingBlocks_ContextMenuPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_ContextMenuPolicyDef& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_rWidgetDef(rWidgetDef)
{
}

bool CBuildingBlocks_ContextMenuPolicy::PrepareUpdate()
{
	if (IBuildingBlocksContextMenuEnvironment* pContextMenuEnvironment = m_pEnvironment->GetContextMenuEnvironment())
	{
		pContextMenuEnvironment->UpdateContextMenuPos();
	}
	return true;
}

#include "StdAfx.h"
#include "Defs/BuildingBlocksTimeline_def.inl"

#include <CryDataCore/IDataCore.h>

const DataCoreArray<SBuildingBlocks_KeyframeDef>* SBuildingBlocks_TimelineTypeReferenceDef::GetKeyframes() const
{
	const SBuildingBlocks_TimelineDef* pTimeline = m_timelineRecord.GetRootStruct();
	if (pTimeline != nullptr)
	{
		return &pTimeline->m_timeline.m_keyframes;
	}
	return nullptr;
}

const DataCoreArray<SBuildingBlocks_KeyframeDef>* SBuildingBlocks_TimelineTypeEmbeddedDef::GetKeyframes() const
{
	return &m_keyframes;
}

DC_DECLARE_AUTO_REGISTER(BuildingBlocksTimeline_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_TimelineTypeBase", SBuildingBlocks_TimelineTypeBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TimelineTypeReference", SBuildingBlocks_TimelineTypeReferenceDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TimelineTypeEmbedded", SBuildingBlocks_TimelineTypeEmbeddedDef);
	DC_REGISTER_STRUCT("BuildingBlocks_Timeline", SBuildingBlocks_TimelineDef);
	DC_REGISTER_STRUCT("BuildingBlocks_Keyframe", SBuildingBlocks_KeyframeDef);
	DC_REGISTER_STRUCT("BuildingBlocks_KeyframeModifierData", SBuildingBlocks_KeyframeModifierDataDef);
}

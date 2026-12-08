#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_SceneOrderingProfile.h"

#include <CryCore/Assert/CigAssert.h>
#include <algorithm>

SBuildingBlocks_SceneOrderingProfileKey CBuildingBlocks_SceneOrderingProfile::InsertObject(uint8 layer)
{
	if (layer > s_kMaximumLayers)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"layer <= s_kMaximumLayers;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SceneOrderingProfile.cpp:15;[BuildingBlocks] %s : index %u out of range of max layers %u",
			"CBuildingBlocks_SceneOrderingProfile::InsertObject",
			layer,
			s_kMaximumLayers);
	}

	const uint8 clampedLayer = (layer >= s_kMaximumLayers) ? s_kMaximumLayers : layer;
	std::list<int>& rLayerList = m_layers[clampedLayer];
	const int depth = rLayerList.empty() ? 0 : (rLayerList.back() + 1);
	rLayerList.push_back(depth);

	SBuildingBlocks_SceneOrderingProfileKey result;
	result.m_layer = clampedLayer;
	result.m_depth = depth;
	return result;
}

void CBuildingBlocks_SceneOrderingProfile::RemoveObject(const SBuildingBlocks_SceneOrderingProfileKey& rKey)
{
	if (rKey.m_layer == 0xFFu)
	{
		return;
	}

	if (rKey.m_layer > s_kMaximumLayers)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"rKey.m_layer <= s_kMaximumLayers;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SceneOrderingProfile.cpp:37;[BuildingBlocks] %s : index %u out of range of max layers %u",
			"CBuildingBlocks_SceneOrderingProfile::RemoveObject",
			rKey.m_layer,
			s_kMaximumLayers);
	}

	const uint8 clampedLayer = (rKey.m_layer >= s_kMaximumLayers) ? s_kMaximumLayers : rKey.m_layer;
	std::list<int>& rLayerList = m_layers[clampedLayer];
	const std::list<int>::iterator it = std::find(rLayerList.begin(), rLayerList.end(), rKey.m_depth);
	if (it != rLayerList.end())
	{
		rLayerList.erase(it);
	}
	else
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SceneOrderingProfile.cpp:48;[BuildingBlocks] %s : Ordering key %u:%d not found",
			"CBuildingBlocks_SceneOrderingProfile::RemoveObject",
			rKey.m_layer,
			rKey.m_depth);
	}
}

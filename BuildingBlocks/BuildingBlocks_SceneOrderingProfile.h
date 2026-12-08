#pragma once

#include <CryCore/BaseTypes.h>
#include <array>
#include <list>

struct SBuildingBlocks_SceneOrderingProfileKey
{
	uint8 m_layer = 0xFFu;
	int m_depth = -1;
};

struct IBuildingBlocks_SceneOrderingProfile
{
	virtual ~IBuildingBlocks_SceneOrderingProfile() = default;
	virtual SBuildingBlocks_SceneOrderingProfileKey InsertObject(uint8 layer) = 0;
	virtual void RemoveObject(const SBuildingBlocks_SceneOrderingProfileKey& rKey) = 0;
};

class CBuildingBlocks_SceneOrderingProfile : public IBuildingBlocks_SceneOrderingProfile
{
public:
	static constexpr uint8 s_kMaximumLayers = 10u;

	CBuildingBlocks_SceneOrderingProfile() = default;
	virtual ~CBuildingBlocks_SceneOrderingProfile() override = default;

	virtual SBuildingBlocks_SceneOrderingProfileKey InsertObject(uint8 layer) override;
	virtual void RemoveObject(const SBuildingBlocks_SceneOrderingProfileKey& rKey) override;

private:
	std::array<std::list<int>, 11> m_layers;
};

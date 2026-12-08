#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Vector3.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <vector>

class CBuildingBlocks_DustVolumeSceneNode;
struct IEntityComponentUIPrimitiveRenderNode;

class CBuildingBlocks_DustVolumeRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	struct SDustVolumeParticle
	{
		SPrimitiveSegmentedQuad m_prim;
		Vec3 m_pos = Vec3(0.0f, 0.0f, 0.0f);
		float m_minDist = 0.0f;
		float m_untranslatedDist = 0.0f;
	};

	CBuildingBlocks_DustVolumeRenderer(
		CBuildingBlocks_DustVolumeSceneNode& rSceneNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService);
	virtual ~CBuildingBlocks_DustVolumeRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1414747460u;
	}

	virtual uint32 GetType() const override
	{
		return 1414747460u;
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "DustVolume";
	}

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;

private:
	void SyncPrimitives(uint16 count);
	Vec3 GetRandomPoint() const;

	const float m_alphaFadeOffMultiplier;
	const uint16 m_particleCount;
	std::vector<SDustVolumeParticle> m_dustParticles;
	Vec3 m_prevTranslationOffset = Vec3(0.0f, 0.0f, 0.0f);
	float m_prevZoomFactor = 0.0f;
};

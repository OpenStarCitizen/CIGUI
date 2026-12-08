#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Math.h>
#include <CryParticleSystem/IParticles.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>

class CBuildingBlocks_SceneNode;
struct IZone;

class CBuildingBlocks_ParticleEffectRenderer
	: public CBuildingBlocks_BaseRenderer
	, public IUIEntityServiceEventListener
{
public:
	explicit CBuildingBlocks_ParticleEffectRenderer(CBuildingBlocks_SceneNode& rSceneNode)
		: CBuildingBlocks_BaseRenderer(rSceneNode)
		, m_rSceneNode(&rSceneNode)
	{
	}

	virtual ~CBuildingBlocks_ParticleEffectRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279480912u;
	}

	virtual uint32 GetType() const override
	{
		return 1279480912u;
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "Particle";
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(0);
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void Update() override;

protected:
	virtual void OnXForm(const QuatTS_tpl<double>& rZoneTM) override;
	virtual void OnMoveToZone(IZone* pZone) override;

private:
	QuatTS_tpl<double> CalculateZoneTransform() const;
	void UpdateEmitterTransform();
	void ClearEmitter();

	const CBuildingBlocks_SceneNode* m_rSceneNode = nullptr;
	_smart_ptr<IParticleEmitter> m_pParticleEmitter;
};

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ParticleEffectRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryParticleSystem/IParticles.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>

void CBuildingBlocks_ParticleEffectRenderer::OnActivate()
{
	CBuildingBlocks_BaseRenderer::OnActivate();

	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	if (IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetEnvironment())
	{
		if (IEntityComponentUIEntityService* const pEntityService = pEnv->GetEntityService())
		{
			pEntityService->AddListener(this);
		}
	}

	ClearEmitter();

	const CryStringT<char>& particlePath = m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(29));
	if (!particlePath.empty() && gEnv != nullptr && gEnv->pParticleManager != nullptr)
	{
		if (IParticleEffect* const pEffect = gEnv->pParticleManager->FindEffect(particlePath.c_str(), ""))
		{
			const QuatTS_tpl<double> zoneTM = CalculateZoneTransform();
			m_pParticleEmitter = pEffect->Spawn(Matrix34(zoneTM));
			if (m_pParticleEmitter != nullptr)
			{
				m_pParticleEmitter->Activate(ShouldRedraw());
			}
		}
	}
}

void CBuildingBlocks_ParticleEffectRenderer::OnDeactivate()
{
	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	if (IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetEnvironment())
	{
		if (IEntityComponentUIEntityService* const pEntityService = pEnv->GetEntityService())
		{
			pEntityService->RemoveListener(this);
		}
	}

	ClearEmitter();
	CBuildingBlocks_BaseRenderer::OnDeactivate();
}

void CBuildingBlocks_ParticleEffectRenderer::Update()
{
	CBuildingBlocks_BaseRenderer::Update();

	if (m_rSceneNode->IsDirty(0x80000uLL))
	{
		ClearEmitter();

		if (m_pPreviewScene == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
		}

		const CryStringT<char>& particlePath = m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(29));
		if (!particlePath.empty() && gEnv != nullptr && gEnv->pParticleManager != nullptr)
		{
			if (IParticleEffect* const pEffect = gEnv->pParticleManager->FindEffect(particlePath.c_str(), ""))
			{
				const QuatTS_tpl<double> zoneTM = CalculateZoneTransform();
				m_pParticleEmitter = pEffect->Spawn(Matrix34(zoneTM));
				if (m_pParticleEmitter != nullptr)
				{
					m_pParticleEmitter->Activate(ShouldRedraw());
				}
				else
				{
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_WARNING,
						"[Building Blocks] Failed to spawn Particle Emitter for: %s",
						particlePath.c_str());
				}
			}
			else
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[Building Blocks] Failed to find Particle Effect: %s",
					particlePath.c_str());
			}
		}
	}

	if (m_rSceneNode->IsDirty(5uLL) && m_pParticleEmitter != nullptr)
	{
		m_pParticleEmitter->Activate(ShouldRedraw());
	}

	if (m_rSceneNode->IsDirty(4uLL) && m_pParticleEmitter != nullptr)
	{
		UpdateEmitterTransform();
	}
}

void CBuildingBlocks_ParticleEffectRenderer::OnXForm(const QuatTS_tpl<double>& rZoneTM)
{
	if (m_pParticleEmitter != nullptr)
	{
		UpdateEmitterTransform();
	}
}

void CBuildingBlocks_ParticleEffectRenderer::OnMoveToZone(IZone* pZone)
{
	if (m_pParticleEmitter != nullptr)
	{
		UpdateEmitterTransform();
	}
}

QuatTS_tpl<double> CBuildingBlocks_ParticleEffectRenderer::CalculateZoneTransform() const
{
	QuatTS_tpl<double> hostTransform(IDENTITY);
	if (IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetEnvironment())
	{
		if (IEntityComponentUIEntityService* const pEntityService = pEnv->GetEntityService())
		{
			if (const IEntityPtr pHost = pEntityService->GetHost())
			{
				hostTransform = pHost->GetZoneTM();
			}
		}
	}

	const Vec3 localTranslation = m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::World);
	const Quat localRotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::World);
	const Vec3 localScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::World);

	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	const QuatTS_tpl<double> previewTransform = (m_pPreviewScene != nullptr) ? m_pPreviewScene->GetTransform() : QuatTS_tpl<double>(IDENTITY);
	const QuatTS_tpl<double> nodeTransform(
		Quat_tpl<double>(localRotation),
		Vec3_tpl<double>(localTranslation),
		static_cast<double>(localScale.x));

	return hostTransform * previewTransform * nodeTransform;
}

void CBuildingBlocks_ParticleEffectRenderer::UpdateEmitterTransform()
{
	if (m_pParticleEmitter == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pParticleEmitter;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ParticleEffectRenderer.cpp:173;");
		return;
	}

	const QuatTS_tpl<double> zoneTM = CalculateZoneTransform();
	m_pParticleEmitter->SetMatrix(Matrix34(zoneTM));
}

void CBuildingBlocks_ParticleEffectRenderer::ClearEmitter()
{
	if (m_pParticleEmitter != nullptr)
	{
		if (m_pPreviewScene == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
		}
		m_pParticleEmitter->Activate(false);
		if (gEnv != nullptr && gEnv->pParticleManager != nullptr)
		{
			gEnv->pParticleManager->DeleteEmitter(m_pParticleEmitter);
		}
		m_pParticleEmitter = nullptr;
	}
}

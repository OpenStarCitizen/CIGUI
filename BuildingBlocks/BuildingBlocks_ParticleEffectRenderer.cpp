#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ParticleEffectRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <Cry3DEngine/I3DEngine.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryParticleSystem/IParticles.h>
#include <CrySystem/ISystem.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <algorithm>
#include <eastl/string_view.h>

void CBuildingBlocks_ParticleEffectRenderer::OnActivate()
{
	if (GetPreviewScene()->IsAttachedToParent())
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment() != nullptr
			? m_rSceneNode->GetProxyEnvironment()
			: m_rSceneNode->GetEnvironment();
		if (IEntityComponentUIEntityService* const pEntityService = pEnv->GetEntityService())
		{
			pEntityService->AddListener(this);
		}
	}
}

void CBuildingBlocks_ParticleEffectRenderer::OnDeactivate()
{
	ClearEmitter();

	if (GetPreviewScene()->IsAttachedToParent())
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment() != nullptr
			? m_rSceneNode->GetProxyEnvironment()
			: m_rSceneNode->GetEnvironment();
		if (IEntityComponentUIEntityService* const pEntityService = pEnv->GetEntityService())
		{
			pEntityService->RemoveListener(this);
		}
	}

	m_pPreviewScene = nullptr;
}

void CBuildingBlocks_ParticleEffectRenderer::Update()
{
	if (m_rSceneNode->IsDirty(0x80000uLL))
	{
		ClearEmitter();

		const CryStringT<char>& particlePath = m_rSceneNode->GetField(EBuildingBlocksStringField::ParticleEffectName);
		if (!particlePath.empty())
		{
			IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment() != nullptr
				? m_rSceneNode->GetProxyEnvironment()
				: m_rSceneNode->GetEnvironment();
			const IEntityPtr hostPtr = pEnv->GetHostPtr();
			if (hostPtr)
			{
				const char* const sourceName = m_rSceneNode->m_rDef->m_name.c_str();
				const SEffectIdentity effectIdentity(
					eastl::basic_string_view<char>(particlePath.c_str(), particlePath.length()),
					sourceName);
				_smart_ptr<IEffect> pEffect;
				gEnv->pEmitterManager->FindEffect(pEffect, effectIdentity, true, false);
				if (pEffect != nullptr)
				{
					const ColorB linearColor = BuildingBlocks_GammaToLinear(
						m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColor));
					QuatTS_tpl<double> zt = CalculateZoneTransform();
					ParticleSpawnParams spawnParams(GeomType_None, GeomForm_Surface);
					spawnParams.fSpeedScale = static_cast<float>(zt.s);
					spawnParams.cColor.x = static_cast<float>(linearColor.r) / 255.0f;
					spawnParams.cColor.y = static_cast<float>(linearColor.g) / 255.0f;
					spawnParams.cColor.z = static_cast<float>(linearColor.b) / 255.0f;
					spawnParams.fCountScale = m_rSceneNode->GetField(EBuildingBlocksNumberField::Alpha);
					zt.s = 1.0;

					m_pParticleEmitter = pEffect->Spawn(
						zt,
						hostPtr->GetZone(),
						hostPtr.get(),
						effectIdentity.m_source,
						0,
						spawnParams);
					if (m_pParticleEmitter != nullptr)
					{
						if (IBuildingBlocksRenderToTextureOwner* const pRTTOwner = GetPreviewScene()->GetRenderToTextureOwner())
						{
							pRTTOwner->AddRenderNode(*m_pParticleEmitter, _smart_ptr<IMaterial>(nullptr), false);
						}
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
	}

	if (m_pParticleEmitter != nullptr)
	{
		if (m_rSceneNode->IsDirty(0x113uLL))
		{
			const bool shouldShow = m_rSceneNode->HasBoolFlag(CBuildingBlocks_SceneNode::eCalculatedIsActive)
				&& m_rSceneNode->GetAlpha() > 0.0f;
			m_pParticleEmitter->Hide(!shouldShow);
		}

		if (m_rSceneNode->IsDirty(4uLL))
		{
			UpdateEmitterTransform();
		}

		if (m_rSceneNode->IsDirty(1uLL))
		{
			ParticleSpawnParams spawnParams(GeomType_None, GeomForm_Surface);
			m_pParticleEmitter->GetSpawnParams(spawnParams);
			spawnParams.fCountScale = m_rSceneNode->GetField(EBuildingBlocksNumberField::Alpha);
			m_pParticleEmitter->SetSpawnParams(spawnParams);
		}

		if (m_rSceneNode->IsDirty(0x100uLL))
		{
			const ColorB linearColor = BuildingBlocks_GammaToLinear(
				m_rSceneNode->GetField(EBuildingBlocksColorField::BackgroundColor));
			ParticleSpawnParams spawnParams(GeomType_None, GeomForm_Surface);
			m_pParticleEmitter->GetSpawnParams(spawnParams);
			spawnParams.cColor.x = static_cast<float>(linearColor.r) / 255.0f;
			spawnParams.cColor.y = static_cast<float>(linearColor.g) / 255.0f;
			spawnParams.cColor.z = static_cast<float>(linearColor.b) / 255.0f;
			m_pParticleEmitter->SetSpawnParams(spawnParams);
		}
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
	if (GetPreviewScene()->IsAttachedToParent())
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment() != nullptr
			? m_rSceneNode->GetProxyEnvironment()
			: m_rSceneNode->GetEnvironment();
		const IEntityPtr hostPtr = pEnv->GetHostPtr();
		if (hostPtr)
		{
			hostTransform = hostPtr->GetZoneTM();
		}
	}

	const Vec3 localTranslation = m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Local);
	const Quat localRotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local);
	const Vec3 localScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
	const float clampedScale = std::max(0.001f, localScale.x);

	const QuatTS_tpl<double> nodeTransform(
		Quat_tpl<double>(localRotation),
		Vec3_tpl<double>(localTranslation),
		static_cast<double>(clampedScale));
	const QuatTS_tpl<double> previewTransform = GetPreviewScene()->GetSceneTransform();
	return hostTransform * previewTransform * nodeTransform;
}

void CBuildingBlocks_ParticleEffectRenderer::UpdateEmitterTransform()
{
	CRY_ASSERT(m_pParticleEmitter);

	QuatTS_tpl<double> zt = CalculateZoneTransform();
	ParticleSpawnParams spawnParams(GeomType_None, GeomForm_Surface);
	m_pParticleEmitter->GetSpawnParams(spawnParams);

	const Vec3 size = m_rSceneNode->GetSize();
	const float minSize = std::min(std::min(size.z, size.y), size.x);
	const float sizeScale = static_cast<float>(static_cast<double>(minSize) * zt.s);
	if (spawnParams.fSizeScale != sizeScale)
	{
		spawnParams.fSizeScale = sizeScale;
		m_pParticleEmitter->SetSpawnParams(spawnParams);
	}

	zt.s = 1.0;
	m_pParticleEmitter->SetLocation(zt, ZoneSystem::ZONE_SPACE);
}

void CBuildingBlocks_ParticleEffectRenderer::ClearEmitter()
{
	if (m_pParticleEmitter != nullptr)
	{
		if (IBuildingBlocksRenderToTextureOwner* const pRTTOwner = GetPreviewScene()->GetRenderToTextureOwner())
		{
			pRTTOwner->RemoveRenderNode(*m_pParticleEmitter, false);
		}
		m_pParticleEmitter->Kill();
		m_pParticleEmitter = nullptr;
	}
}

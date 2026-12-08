#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_DustVolumeRenderer.h"

#include "BuildingBlocks/BuildingBlocks_DustVolumeSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryMath/Random.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <algorithm>
#include <cmath>
#include <limits>

CBuildingBlocks_DustVolumeRenderer::CBuildingBlocks_DustVolumeRenderer(
	CBuildingBlocks_DustVolumeSceneNode& rSceneNode,
	IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
	: CBuildingBlocks_BasePrimitiveRenderer(rSceneNode, rPrimitiveService, false)
	, m_alphaFadeOffMultiplier(
		rSceneNode.m_rDustVolumeDef->m_alphaFadeOffMultiplier > 0.0f
			? std::min(1.0f, rSceneNode.m_rDustVolumeDef->m_alphaFadeOffMultiplier)
			: 0.0f)
	, m_particleCount(rSceneNode.m_rDustVolumeDef->m_particleCount)
	, m_dustParticles()
	, m_prevTranslationOffset(0.0f, 0.0f, 0.0f)
	, m_prevZoomFactor(0.0f)
{
}

void CBuildingBlocks_DustVolumeRenderer::OnActivate()
{
	const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	const CryStringT<char>& materialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::PrimitiveMaterialPath);
	const char* const resolvedMaterial = materialPath.empty()
		? m_rPrimitiveService->GetDefaultMaterialName()
		: materialPath.c_str();

	m_slot = m_rPrimitiveService->AddSlot(
		resolvedMaterial,
		m_rSceneNode->m_rDef->m_layer,
		GetPreviewScene(),
		m_useUniqueSlot,
		static_cast<RuntimeImageSource::Enum>(0),
		0u,
		sortViaPivot,
		true);

	SyncPrimitives(static_cast<uint16>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::DustParticleCount)));
	m_prevZoomFactor = m_rSceneNode->GetField(EBuildingBlocksNumberField::DustZoomFactor);
}

void CBuildingBlocks_DustVolumeRenderer::OnDeactivate()
{
	SyncPrimitives(0u);
	m_rPrimitiveService->RemoveSlot(m_slot);
	m_prevZoomFactor = 0.0f;
}

void CBuildingBlocks_DustVolumeRenderer::OnUpdate()
{
	const float currentZoomFactor = m_rSceneNode->GetField(EBuildingBlocksNumberField::DustZoomFactor);
	const uint64 dirtyFlags = m_rSceneNode->GetDirtyFlags();

	if ((dirtyFlags & 0x20100uLL) != 0)
	{
		SPrimitiveColorN<1> baseColor;
		MakeColorF1(baseColor);

		const float vStart = m_rSceneNode->GetField(EBuildingBlocksNumberField::VStart);
		const float uStart = m_rSceneNode->GetField(EBuildingBlocksNumberField::UStart);
		const Vec2 uvSize = m_rSceneNode->GetUVSize();

		for (SDustVolumeParticle& rParticle : m_dustParticles)
		{
			rParticle.m_prim.m_vUvStart = Vec2(uStart, vStart);
			rParticle.m_prim.m_vUvSize = uvSize;

			SPrimitiveColorN<1> particleColor = baseColor;
			if (rParticle.m_minDist > std::numeric_limits<float>::epsilon())
			{
				const float fadeFactor = clamp_tpl((rParticle.m_untranslatedDist - rParticle.m_minDist) / m_alphaFadeOffMultiplier, 0.0f, 1.0f);
				particleColor.m_color.a *= fadeFactor;
			}
			rParticle.m_prim.SetColor(particleColor);
		}
	}

	if ((dirtyFlags & 0x300000uLL) != 0)
	{
		SPrimitiveColorN<1> baseColor;
		MakeColorF1(baseColor);

		const Vec3 offset(
			m_rSceneNode->GetField(EBuildingBlocksNumberField::DustParticleOffsetX),
			m_rSceneNode->GetField(EBuildingBlocksNumberField::DustParticleOffsetY),
			m_rSceneNode->GetField(EBuildingBlocksNumberField::DustParticleOffsetZ));

		const Vec3 deltaOffset = offset - m_prevTranslationOffset;
		const float deltaZoom = currentZoomFactor - m_prevZoomFactor;
		const EBuildingBlocks_DustParticleMovementRestriction::Enum restriction = m_rSceneNode->GetMovementRestrictionAsEnum();

		const bool hasZoomDelta = deltaZoom != 0.0f;
		const bool hasOffsetDelta = deltaOffset.x != 0.0f || deltaOffset.y != 0.0f || deltaOffset.z != 0.0f;
		const bool applyZoom = hasZoomDelta && (restriction != EBuildingBlocks_DustParticleMovementRestriction::TranslationExclusive || !hasOffsetDelta);
		const bool applyTranslation = hasOffsetDelta && (restriction != EBuildingBlocks_DustParticleMovementRestriction::ZoomExclusive || !hasZoomDelta);

		for (SDustVolumeParticle& rParticle : m_dustParticles)
		{
			if (applyZoom)
			{
				const float currentDist = rParticle.m_pos.GetLength();
				const float nextUntranslated = rParticle.m_untranslatedDist + deltaZoom;
				const float nextCurrent = currentDist + deltaZoom;
				const float minNext = std::min(nextUntranslated, nextCurrent);
				const float maxNext = std::max(nextUntranslated, nextCurrent);

				float updatedUntranslated = nextUntranslated;
				if (rParticle.m_minDist > minNext || maxNext >= 1.0f)
				{
					rParticle.m_pos = GetRandomPoint();
					const float newDist = rParticle.m_pos.GetLength();
					rParticle.m_minDist = newDist;

					const float span = 1.0f - newDist;
					const float wrapDistance = (maxNext >= 1.0f) ? (maxNext - 1.0f) : std::abs(newDist - minNext);
					const float modWrap = std::fmod(wrapDistance, span);
					const float targetDist = (maxNext >= 1.0f) ? (1.0f - modWrap) : (newDist + modWrap);

					const float lenSq = rParticle.m_pos.GetLengthSquared();
					if (lenSq > 1e-12f)
					{
						rParticle.m_pos = rParticle.m_pos * (targetDist / std::sqrt(lenSq));
					}
					updatedUntranslated = targetDist;
				}
				rParticle.m_untranslatedDist = updatedUntranslated;

				SPrimitiveColorN<1> particleColor = baseColor;
				if (rParticle.m_minDist > std::numeric_limits<float>::epsilon())
				{
					const float fadeFactor = clamp_tpl((rParticle.m_untranslatedDist - rParticle.m_minDist) / m_alphaFadeOffMultiplier, 0.0f, 1.0f);
					particleColor.m_color.a *= fadeFactor;
				}
				rParticle.m_prim.SetColor(particleColor);
			}

			if (applyTranslation)
			{
				const Vec3 candidatePos = rParticle.m_pos + deltaOffset;
				if (candidatePos.GetLength() >= 1.0f)
				{
					rParticle.m_pos = -rParticle.m_pos;
				}
				else
				{
					rParticle.m_pos = candidatePos;
				}
			}
		}

		m_prevTranslationOffset = offset;
		m_prevZoomFactor = currentZoomFactor;
	}

	if ((dirtyFlags & 0x80000uLL) != 0)
	{
		SyncPrimitives(static_cast<uint16>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::DustParticleCount)));
	}

	if ((dirtyFlags & 0x54uLL) != 0)
	{
		const float particleDiameter = m_rSceneNode->GetField(EBuildingBlocksNumberField::DustParticleDiameter);
		if (m_pPreviewScene == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
		}

		const Vec3& rCalcSize = m_rSceneNode->GetSize();
		const float volumeRadius = std::min(rCalcSize.z * 0.5f, std::min(rCalcSize.y * 0.5f, rCalcSize.x * 0.5f));
		const Vec3 particleSize(particleDiameter, particleDiameter, 0.0f);

		const QuatTS_tpl<double> sceneTransform = m_pPreviewScene->GetSceneTransform();
		const float sceneScale = static_cast<float>(sceneTransform.s);
		const Vec3 cachedScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
		const Quat cachedRot = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Local);
		const Vec3 calcPos = m_rSceneNode->GetCalculatedPosition();

		const Matrix34 sceneMat(Vec3(sceneScale), Quat(sceneTransform.q), Vec3(sceneTransform.t));
		const Matrix34 nodeMat(cachedScale, cachedRot, calcPos);
		const Matrix34 centerMat = Matrix34::CreateTranslationMat(rCalcSize * 0.5f);
		const Matrix34 tiltMat = Matrix34(Quat::CreateRotationXYZ(Ang3(-gf_PI * 0.25f, 0.0f, 0.0f)));
		const Matrix34 planeRotMat = sceneMat * nodeMat * centerMat * tiltMat;

		const Matrix33 planeOrient(planeRotMat);
		const Vec3 cornerOffset = planeOrient * Vec3(-particleDiameter * 0.5f, particleDiameter * 0.5f, 0.0f);

		for (SDustVolumeParticle& rParticle : m_dustParticles)
		{
			const Vec3 worldPos = planeRotMat.TransformPoint(rParticle.m_pos * volumeRadius);
			Matrix34 particleMat(planeRotMat);
			particleMat.SetTranslation(worldPos + cornerOffset);
			rParticle.m_prim.SetSimplePlane(particleMat, particleSize);
		}
	}
}

void CBuildingBlocks_DustVolumeRenderer::SyncPrimitives(uint16 count)
{
	SPrimitiveColorN<1> baseColor;
	MakeColorF1(baseColor);

	const float vStart = m_rSceneNode->GetField(EBuildingBlocksNumberField::VStart);
	const float uStart = m_rSceneNode->GetField(EBuildingBlocksNumberField::UStart);
	const Vec2 uvSize = m_rSceneNode->GetUVSize();

	const size_t currentSize = m_dustParticles.size();
	const uint16 clampedCount = std::min<uint16>(count, 10000u);

	if (m_dustParticles.empty() && clampedCount != 0u)
	{
		const uint16 initialReserve = std::max(clampedCount, std::min<uint16>(m_particleCount, 10000u));
		m_dustParticles.reserve(initialReserve);
	}

	if (currentSize >= clampedCount)
	{
		if (currentSize > clampedCount)
		{
			for (size_t i = clampedCount; i < currentSize; ++i)
			{
				m_rPrimitiveService->RemovePrimitive(m_slot, m_dustParticles[i].m_prim);
			}
			m_dustParticles.resize(clampedCount);
		}
	}
	else
	{
		bool reallocated = false;
		if (clampedCount > m_dustParticles.capacity())
		{
			reallocated = true;
			for (SDustVolumeParticle& rParticle : m_dustParticles)
			{
				m_rPrimitiveService->RemovePrimitive(m_slot, rParticle.m_prim);
			}
		}

		m_dustParticles.resize(clampedCount);

		for (size_t i = currentSize; i < clampedCount; ++i)
		{
			SDustVolumeParticle& rParticle = m_dustParticles[i];
			rParticle.m_prim.m_vUvStart = Vec2(uStart, vStart);
			rParticle.m_prim.m_vUvSize = uvSize;
			rParticle.m_prim.SetFlag(0x10u, true);
			rParticle.m_prim.SetFlag(0x80u, false);

			rParticle.m_pos = GetRandomPoint();
			const float initialDist = rParticle.m_pos.GetLength();
			const float randScale = GetRandomPoint().GetLength();
			const float minDist = randScale * initialDist;

			rParticle.m_minDist = minDist;
			rParticle.m_untranslatedDist = initialDist;

			SPrimitiveColorN<1> particleColor = baseColor;
			if (minDist > std::numeric_limits<float>::epsilon())
			{
				const float fadeFactor = clamp_tpl((initialDist - minDist) / m_alphaFadeOffMultiplier, 0.0f, 1.0f);
				particleColor.m_color.a *= fadeFactor;
			}
			rParticle.m_prim.SetColor(particleColor);

			if (!reallocated)
			{
				m_rPrimitiveService->AddPrimitive(m_slot, rParticle.m_prim);
			}
		}

		if (reallocated)
		{
			for (SDustVolumeParticle& rParticle : m_dustParticles)
			{
				m_rPrimitiveService->AddPrimitive(m_slot, rParticle.m_prim);
			}
		}
	}
}

Vec3 CBuildingBlocks_DustVolumeRenderer::GetRandomPoint() const
{
	const float phi = cry_frand() * 2.0f * gf_PI;
	const float theta = std::acos(cry_frand() * 2.0f - 1.0f);
	const float radius = std::cbrt(cry_frand());
	const float sinTheta = std::sin(theta);

	return Vec3(
		radius * sinTheta * std::cos(phi),
		radius * sinTheta * std::sin(phi),
		radius * std::cos(theta));
}

#include "StdAfx.h"
#include "PrimitiveRenderNode.h"

#include "CIGUICVars.h"
#include "PerformanceHelpers.h"

#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryMath/Cry_Camera.h>
#include <CryRenderer/IGen12Renderer.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

bool SScreenSpaceResolutionHelper::Calculate(size_t startVertex, Vec2_tpl<float>& rMaxResolution) const
{
	AABB_tpl<double> aabbWorldSpace(AABB_tpl<double>::RESET);
	Vec2_tpl<double> aabbDeviceMin(1e150, 1e150);
	Vec2_tpl<double> aabbDeviceMax(-1e150, -1e150);
	AABB_tpl<float> aabbTextureSpace(AABB_tpl<float>::RESET);

	const size_t vertexCount = m_rVertices->size();
	for (size_t i = startVertex; i < vertexCount; ++i)
	{
		const Vec3_tpl<float>& pos = (*m_rVertices)[i].xyz;
		const Vec4_tpl<double> clipPos = m_matCamWorld * Vec4_tpl<double>(static_cast<double>(pos.x), static_cast<double>(pos.y), static_cast<double>(pos.z), 1.0);
		Vec2_tpl<double> ndcPos(0.0, 0.0);
		if (clipPos.w != 0.0)
		{
			const double invW = 1.0 / clipPos.w;
			ndcPos.x = clipPos.x * invW;
			ndcPos.y = clipPos.y * invW;
		}
		aabbDeviceMin.x = std::min(aabbDeviceMin.x, ndcPos.x);
		aabbDeviceMin.y = std::min(aabbDeviceMin.y, ndcPos.y);
		aabbDeviceMax.x = std::max(aabbDeviceMax.x, ndcPos.x);
		aabbDeviceMax.y = std::max(aabbDeviceMax.y, ndcPos.y);

		const Vec3_tpl<double> worldPos = m_matWorld.TransformPoint(Vec3_tpl<double>(pos));
		aabbWorldSpace.Add(worldPos);

		const Vec2_tpl<float>& st = (*m_rVertices)[i].st;
		aabbTextureSpace.Add(Vec3_tpl<float>(st.x, st.y, 0.0f));
	}

	if (!m_rCamera->IsAABBVisible_E(aabbWorldSpace))
	{
		return false;
	}

	if (!aabbTextureSpace.IsReset())
	{
		const Vec3_tpl<float> texSize = aabbTextureSpace.GetSize();
		if (texSize.x <= FLT_EPSILON && texSize.y <= FLT_EPSILON)
		{
			return false;
		}
	}

	const float spanX = static_cast<float>(aabbDeviceMax.x - aabbDeviceMin.x);
	const float spanY = static_cast<float>(aabbDeviceMax.y - aabbDeviceMin.y);
	rMaxResolution.x = std::min(1.0f, spanX * 0.5f) * m_renderSize.x;
	rMaxResolution.y = std::min(1.0f, spanY * 0.5f) * m_renderSize.y;

	return rMaxResolution.x >= 1.0f && rMaxResolution.y >= 1.0f;
}

CPrimitiveRenderNode::CPrimitiveRenderNode(
	AsyncSpawnDespawnState asyncSpawnDespawnState,
	const AABB_tpl<float>& minimumBounds,
	float fMaxViewDistance,
	ZoneID zoneId,
	uint8 renderLayer)
	: IPrimitiveRenderNode(asyncSpawnDespawnState)
	, m_pForwardOrientation(nullptr)
	, m_localBounds(minimumBounds)
	, m_minimumBounds(minimumBounds)
	, m_pMaterial(nullptr)
	, m_pGPUMaterialPermutationCache(nullptr)
	, m_posOffset(ZERO)
	, m_fRenderRadius(0.0f)
	, m_fViewDistance(fMaxViewDistance)
	, m_fSortDistanceOverride(0.0f)
	, m_fFixedScaleMin(0.0f)
	, m_fFixedScaleMax(0.0f)
	, m_DebugGUIShouldRender(true)
	, m_renderLayer(renderLayer)
	, m_pShaderOptionalParams(nullptr)
{
	SetRndFlags(0x20000u);
	const uint32 currentFlags = GetRndFlags();
	const uint32 layerAdjustedFlags = (((1u << m_renderLayer) & 0x7F7AEu) != 0u) ? (currentFlags & 0x7FFFFFFFu) : (currentFlags | 0x80000000u);
	SetRndFlags(layerAdjustedFlags);

	SZoneObject zoneObject;
	zoneObject.nType = SZoneObject::EType::RENDERNODE;
	zoneObject.pObject = this;
	zoneObject.transformation_zs.SetIdentity();
	zoneObject.nVisAreaMode = SZoneObject::EVisAreaMode::REGISTER_AT_AABB_CENTER;
	const uint32 finalFlags = GetRndFlags();
	if ((finalFlags & 0x800u) != 0u)
	{
		zoneObject.nVisAreaMode = SZoneObject::EVisAreaMode::IGNORE_VISAREAS;
	}
	else if ((finalFlags & 0x4000u) != 0u)
	{
		zoneObject.nVisAreaMode = SZoneObject::EVisAreaMode::ENCLOSING_VISAREA;
	}

	if (minimumBounds.min.x <= minimumBounds.max.x)
	{
		zoneObject.localBounds = AABB_tpl<double>(minimumBounds);
	}
	else
	{
		zoneObject.localBounds.Reset();
	}

	zoneObject.fViewDistanceRatio = (m_ucViewDistRatio == 255) ? 10.0f : static_cast<float>(m_ucViewDistRatio) * 0.01f;
	zoneObject.nObjectType = static_cast<uint32>(eERType_UIPrimitive);
	zoneObject.nObjectFlags = finalFlags;
	zoneObject.pAsyncSpawnDespawnState = &m_asyncSpawnDespawnState;

	CRY_ASSERT(zoneId != ZoneID::INVALID);
	gEnv->pZoneSystem->InsertObjectIntoZone(zoneId, &m_zHandle, &zoneObject);
}

CPrimitiveRenderNode::~CPrimitiveRenderNode()
{
	if (gEnv && gEnv->p3DEngine)
	{
		gEnv->p3DEngine->UnregisterEntityDirect(this);
	}
}

bool CPrimitiveRenderNode::UpdateBounds(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform)
{
	SPrimitiveDrawEnvironment env;
	const QuatTS_tpl<double> zoneWorldTM = gEnv->pZoneSystem->GetTransform(m_zHandle, ZoneSystem::WORLD_SPACE);
	PopulateDrawEnvironment(env, *gEnv->pSystem->GetViewCamera(), zoneWorldTM);

	AABB_tpl<float> currBounds(AABB_tpl<float>::RESET);
	for (const IRenderPrimitive* pPrim : m_primitives)
	{
		currBounds.Add(pPrim->GetBBox(env));
	}

	if (currBounds.IsReset())
	{
		currBounds = m_minimumBounds;
	}

	const float radiusTolerance = (!m_localBounds.IsReset()) ? (m_localBounds.GetRadius() * 0.1f) : 0.0f;
	const float toleranceSq = radiusTolerance * radiusTolerance;
	if (currBounds.min.GetSquaredDistance(m_localBounds.min) <= toleranceSq && currBounds.max.GetSquaredDistance(m_localBounds.max) <= toleranceSq)
	{
		return false;
	}

	m_localBounds = currBounds;
	if ((GetRndFlags() & 0x10000000u) == 0u)
	{
		const float expandAmount = toleranceSq * 2.0f;
		currBounds.Expand(Vec3_tpl<float>(expandAmount, expandAmount, expandAmount));
		gEnv->pZoneSystem->UpdateLocalBounds(&m_zHandle, AABB_tpl<double>(currBounds), nullptr);
	}
	return true;
}

void CPrimitiveRenderNode::PopulateDrawEnvironment(
	SPrimitiveDrawEnvironment& rEnv,
	const CCamera& rCamera,
	const QuatTS_tpl<double>& rWorldTransform) const
{
	const QuatTS_tpl<double> qtsWorldTransformInv = rWorldTransform.GetInverted();
	rEnv.m_uScreenResX = gEnv->pRenderer->MT_GetRenderWidth();
	rEnv.m_uScreenResY = gEnv->pRenderer->MT_GetRenderHeight();
	rEnv.m_fRenderRadius = m_fRenderRadius;

	rEnv.m_matModel = Matrix34_tpl<double>(rWorldTransform);
	rEnv.m_matModelInv = Matrix34_tpl<double>(qtsWorldTransformInv);
	rEnv.m_matView = rCamera.GetViewMatrix();
	rEnv.m_matViewInv = rCamera.m_Matrix;
	rEnv.m_matProjection = rCamera.GetProjectionMatrix();

	const Matrix34_tpl<double> lookAtMat = rCamera.GetLookAtMatrix(false);
	rEnv.m_matWorldToClipSpace = Matrix44_tpl<double>(rEnv.m_matProjection) * Matrix44_tpl<double>(lookAtMat);
	rEnv.m_matClipToWorldSpace = rEnv.m_matWorldToClipSpace.GetInverted();

	rEnv.m_vPixelSizeInClipSpace.x = 2.0f / static_cast<float>(rEnv.m_uScreenResX);
	rEnv.m_vPixelSizeInClipSpace.y = 2.0f / static_cast<float>(rEnv.m_uScreenResY);
	rEnv.m_cameraDistance = static_cast<float>((rEnv.m_matModel.GetTranslation() - rEnv.m_matViewInv.GetTranslation()).GetLength());
	rEnv.m_fFixedScaleMin = m_fFixedScaleMin;
	rEnv.m_fFixedScaleMax = m_fFixedScaleMax;

	if (m_pForwardOrientation != nullptr)
	{
		const Quat_tpl<double> forwardQuat = qtsWorldTransformInv.q * Quat_tpl<double>(m_pForwardOrientation->q);
		rEnv.m_matForwardOrientation = QuatTS_tpl<float>(Quat_tpl<float>(forwardQuat), Vec3_tpl<float>(ZERO), m_pForwardOrientation->s);
	}
	else
	{
		const Quat_tpl<double> camOrientation(Matrix33_tpl<double>(rEnv.m_matViewInv));
		const Quat_tpl<double> forwardQuat = qtsWorldTransformInv.q * camOrientation;
		rEnv.m_matForwardOrientation = QuatTS_tpl<float>(Quat_tpl<float>(forwardQuat), Vec3_tpl<float>(ZERO), 1.0f);
	}

	rEnv.m_vPosOffset = m_posOffset;
}

void CPrimitiveRenderNode::UpdatePrimOffset(const QuatTS_tpl<double>& qtZone)
{
	const Vec3_tpl<float> oldOffset = m_posOffset;
	QuatTS_tpl<double> qtsWorldTMAdjusted = gEnv->pZoneSystem->GetTransform(&m_zHandle, ZoneSystem::WORLD_SPACE);
	qtsWorldTMAdjusted.t -= qtsWorldTMAdjusted.q * Vec3_tpl<double>(m_posOffset);

	SPrimitiveDrawEnvironment env;
	PopulateDrawEnvironment(env, *gEnv->pSystem->GetViewCamera(), qtsWorldTMAdjusted);

	AABB_tpl<float> bounds(AABB_tpl<float>::RESET);
	for (const IRenderPrimitive* pPrim : m_primitives)
	{
		bounds.Add(pPrim->GetBBox(env));
	}

	Vec3_tpl<float> newOffset(ZERO);
	if (!bounds.IsReset())
	{
		newOffset = m_posOffset + bounds.GetCenter();
	}

	if ((newOffset - oldOffset).GetLengthSquared() > 0.1f)
	{
		m_posOffset = newOffset;
		SetZoneTM(qtZone);
	}
}

void CPrimitiveRenderNode::DepthSortPrimitives(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform)
{
	struct SDepthPrimPair
	{
		const IRenderPrimitive* m_pPrim;
		double m_depth;
	};

	std::vector<SDepthPrimPair, TempAllocator<SDepthPrimPair>> prims;
	SPrimitiveDrawEnvironment env;
	PopulateDrawEnvironment(env, rCamera, rWorldTransform);

	const Matrix34_tpl<double> modelViewMat = env.m_matModel * env.m_matView;
	for (const IRenderPrimitive* pPrim : m_primitives)
	{
		const AABB_tpl<float> bbox = pPrim->GetBBox(env);
		const Vec3_tpl<double> center(bbox.GetCenter());
		const double depth = modelViewMat.TransformPoint(center).y;
		prims.push_back(SDepthPrimPair{pPrim, depth});
	}

	std::sort(prims.begin(), prims.end(), [](const SDepthPrimPair& a, const SDepthPrimPair& b)
	{
		return a.m_depth > b.m_depth;
	});

	m_primitives.clear();
	for (const SDepthPrimPair& pair : prims)
	{
		m_primitives.push_back(pair.m_pPrim);
	}
}

void CPrimitiveRenderNode::Render_Gen12(
	const SRenderingParams_IRenderNode& rRenderNodeRenderingParams,
	const SRenderingPassInfo& passInfo) const
{
	CIGUI_PROFILE_FUNCTION;
	CryAutoLock<CIGCriticalSection> lock(m_RenderLock);

	if (!m_DebugGUIShouldRender || !m_pMaterial || passInfo.IsShadowPass())
	{
		return;
	}

	const IMaterial* pOverrideMaterial = rRenderNodeRenderingParams.pOverrideMaterial;
	if (!passInfo.ApplyOverrides(
		reinterpret_cast<const SRenderObject*>(&m_dwRndFlags),
		m_renderLayer,
		rRenderNodeRenderingParams.bIsInOverridesList,
		rRenderNodeRenderingParams.pOverridesList,
		nullptr,
		&pOverrideMaterial,
		rRenderNodeRenderingParams.nRenderLayerGroup,
		nullptr))
	{
		return;
	}

	CCamera camera(passInfo.GetCamera());
	camera.SetPositionNoUpdate(passInfo.GetCameraWorldPosition(), passInfo.view.m_frame.nMainFrameID);
	camera.UpdateFrustum();

	const QuatTS_tpl<double> localToWorld(*rRenderNodeRenderingParams.pMatrix_ws);
	SPrimitiveDrawEnvironment env;
	PopulateDrawEnvironment(env, camera, localToWorld);

	float distance = rRenderNodeRenderingParams.fDistance;
	float depth = rRenderNodeRenderingParams.fDepthOfVolume;
	CalculateDepthDistance(localToWorld, camera, distance, depth);

	std::vector<SVF_P3F_C4B_T2F, TempAllocator<SVF_P3F_C4B_T2F>> vertices;
	std::vector<Vec4f16, TempAllocator<Vec4f16>> aaCoords;
	std::vector<uint16, TempAllocator<uint16>> indicies;

	Vec2_tpl<float> vMinResolution(FLT_MAX, FLT_MAX);
	Vec2_tpl<float> vMaxResolution(0.0f, 0.0f);
	bool hasCustomRTTResolution = false;

	if (m_pRTTLinks && m_pRTTLinks->HasRTTObject())
	{
		hasCustomRTTResolution = true;
		ID3DRenderToTextureManager* pRTTManager = gEnv->pRenderer->GetD3DRenderToTextureManager();
		int32 renderWidth = 0;
		int32 renderHeight = 0;
		if (pRTTManager != nullptr && pRTTManager->IsUpscalingSupported())
		{
			renderHeight = passInfo.GetHeightAfterTSR();
			renderWidth = passInfo.GetWidthAfterTSR();
		}
		else
		{
			renderHeight = gEnv->pRenderer->MT_GetRenderHeight();
			renderWidth = gEnv->pRenderer->MT_GetRenderWidth();
		}

		if (renderWidth <= 0 || renderHeight <= 0)
		{
			return;
		}

		const QuatTS_tpl<double> zoneTM = gEnv->pZoneSystem->GetTransform(&m_zHandle, 0, passInfo.view.m_frame.nMainFrameID);
		const Matrix34_tpl<double> matWorld(zoneTM);
		const CCamera& passCamera = passInfo.GetCamera();
		const Matrix34_tpl<double> lookAt = passCamera.GetLookAtMatrix(false);
		const Matrix44_tpl<double> matCamWorld = Matrix44_tpl<double>(passCamera.GetProjectionMatrix()) * Matrix44_tpl<double>(lookAt) * Matrix44_tpl<double>(matWorld);
		const Vec2_tpl<float> renderSize(static_cast<float>(renderWidth), static_cast<float>(renderHeight));

		const SScreenSpaceResolutionHelper resolutionHelper{&vertices, &passCamera, matWorld, matCamWorld, renderSize};
		size_t startVertex = 0;
		size_t startIndex = 0;
		for (const IRenderPrimitive* pPrim : m_primitives)
		{
			if (!pPrim->IsHidden())
			{
				pPrim->AddTriangles(env, vertices, indicies, aaCoords);
				Vec2_tpl<float> primResolution(0.0f, 0.0f);
				if (resolutionHelper.Calculate(startVertex, primResolution))
				{
					vMaxResolution.x = std::max(vMaxResolution.x, primResolution.x);
					vMaxResolution.y = std::max(vMaxResolution.y, primResolution.y);
					vMinResolution.x = std::min(vMinResolution.x, primResolution.x);
					vMinResolution.y = std::min(vMinResolution.y, primResolution.y);
					startVertex = vertices.size();
					startIndex = indicies.size();
				}
				else
				{
					vertices.resize(startVertex);
					indicies.resize(startIndex);
				}
			}
		}
	}
	else if (!passInfo.IsStreamingPass())
	{
		for (const IRenderPrimitive* pPrim : m_primitives)
		{
			if (!pPrim->IsHidden())
			{
				pPrim->AddTriangles(env, vertices, indicies, aaCoords);
			}
		}
	}

	const size_t numVertices = vertices.size();
	if (numVertices > 0xFFFFu)
	{
		CRY_ASSERT_MESSAGE(false, "CPrimitiveRenderNode: Too many vertices being submitted. Skipping drawcall. (%zu Vertices, Limit: %zu)", numVertices, static_cast<size_t>(0xFFFFu));
		return;
	}

	SRenderingParams_Polygon rPolygonRenderParams(rRenderNodeRenderingParams, passInfo.GetRenderFlags());
	IGPUMaterialPermutationCache* pCache = m_pGPUMaterialPermutationCache.get();
	if (pCache != nullptr)
	{
		IMaterial* pMaterial = pCache->GetMaterial();
		pMaterial->PrecacheMaterial(
			passInfo.GetStreamRequestSource(),
			passInfo.GetStreamingRoundId(),
			rRenderNodeRenderingParams.fDistance,
			camera.GetFOVScale(),
			rRenderNodeRenderingParams.fScale,
			passInfo.GetLODSettings().fScreenHeightRatio,
			1.0f);

		if (!vertices.empty() && !passInfo.IsStreamingPass())
		{
			rPolygonRenderParams.pMaterial = pCache;
			rPolygonRenderParams.fDistance = (m_fSortDistanceOverride != 0.0f) ? m_fSortDistanceOverride : distance;
			rPolygonRenderParams.fDepthOfVolume = depth;
			rPolygonRenderParams.bUseVertexData = true;
			rPolygonRenderParams.nVertexCount = static_cast<uint32>(vertices.size());
			rPolygonRenderParams.pVertexData = vertices.data();
			rPolygonRenderParams.pAACoordsData = aaCoords.data();
			rPolygonRenderParams.arrIndices = std::move(indicies);
			rPolygonRenderParams.pShaderOptionalParams = m_pShaderOptionalParams.get();
			rPolygonRenderParams.pVisualState = &m_visualState;

			if (hasCustomRTTResolution)
			{
				rPolygonRenderParams.RTTParams = m_pRTTLinks->GetRTTRenderParams();
				const Vec3_tpl<double> debugRTTPos(localToWorld.t.x, localToWorld.t.y, localToWorld.t.z);
				rPolygonRenderParams.RTTParams.CustomResolutionSubmit(
					passInfo,
					rRenderNodeRenderingParams.nWorkerID,
					distance,
					depth,
					rRenderNodeRenderingParams.fScale,
					&vMaxResolution,
					&vMinResolution,
					!vertices.empty(),
					&debugRTTPos);
			}

			gEnv->pGen12Renderer->SubmitPolygon(rPolygonRenderParams, passInfo);
			RenderDebug(*rRenderNodeRenderingParams.pMatrix_ws, passInfo, distance, depth);
		}
	}
}

void CPrimitiveRenderNode::GetContentPathsForResourceType(
	ERenderNodeStreamableResourceType type,
	std::vector<CryStringT<char>>& paths) const
{
	if (m_pMaterial != nullptr)
	{
		m_pMaterial->GetContentPathsForResourceType(type, paths);
	}
}

void CPrimitiveRenderNode::RenderDebug(
	const Matrix34_tpl<double>& rMatrix,
	const SRenderingPassInfo& passInfo,
	float distance,
	float depth) const
{
	if (g_pCIGUICVars->ui_primitiveRenderNode.debug != 0)
	{
		const IRenderToTextureObject* pRTTObject = m_pRTTLinks ? m_pRTTLinks->GetRTTObject(IRenderToTextureObject::eDefault) : nullptr;
		const float sortBias = m_pRTTLinks ? m_pRTTLinks->GetRTTTranspListDepthBias() : 0.0f;
		const ColorF textCol(1.0f, 1.0f, 1.0f, 1.0f);
		const char* pName = (pRTTObject != nullptr) ? pRTTObject->MT_GetName() : "";

		const Vec3_tpl<float> boundsCenter = m_localBounds.GetCenter();
		const Vec3_tpl<double> obbCenter = rMatrix.TransformPoint(Vec3_tpl<double>(boundsCenter));
		const double camDist = (passInfo.GetCameraWorldPosition() - obbCenter).GetLength();
		const float baseScale = static_cast<float>(std::pow(static_cast<double>(static_cast<float>(camDist)), 0.75));
		const CCamera& viewCamera = passInfo.GetCamera();
		const Vec3_tpl<double> camUpOffset = Vec3_tpl<double>(Vec3_tpl<float>(viewCamera.GetMatrix().GetColumn2())) * (static_cast<double>(baseScale) * 0.02);
		const Vec3_tpl<double> namePos = obbCenter + camUpOffset;
		const Vec3_tpl<double> sortPos = obbCenter - camUpOffset;
		const float fontSize = baseScale * 1.5f;

		gEnv->pRenderer->DrawLabelEx(namePos, fontSize, &textCol.r, false, true, "%s", pName);
		gEnv->pRenderer->DrawLabelEx(obbCenter, fontSize, &textCol.r, false, true, "Dist: %6.2f Depth: %6.2f", static_cast<double>(distance), static_cast<double>(depth));
		gEnv->pRenderer->DrawLabelEx(sortPos, fontSize, &textCol.r, false, true, "Sort bias: %.2f", static_cast<double>(sortBias));
	}

	if ((g_pCIGUICVars->ui_primitiveRenderNode.drawAABBs & 1) != 0)
	{
		const AABB_tpl<float> localBounds = GetLocalBounds();
		const AABB_tpl<float> adjustedBounds(localBounds.min + m_posOffset, localBounds.max + m_posOffset);
		const AABB_tpl<double> drawBounds = adjustedBounds.IsReset() ? AABB_tpl<double>(AABB_tpl<double>::RESET) : AABB_tpl<double>(adjustedBounds);
		const Color_tpl<uint8> localColor(255u, 255u, 0u, 255u);
		const EBoundingBoxDrawStyle drawStyle = eBBD_Faceted;
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawAABB(drawBounds, rMatrix, false, localColor, drawStyle);
	}

	if ((g_pCIGUICVars->ui_primitiveRenderNode.drawAABBs & 2) != 0)
	{
		const AABB_tpl<double> zoneBounds = gEnv->pZoneSystem->GetAABB(&m_zHandle, ZoneSystem::WORLD_SPACE);
		const Color_tpl<uint8> zoneColor(255u, 0u, 0u, 255u);
		const EBoundingBoxDrawStyle drawStyle = eBBD_Faceted;
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawAABB(zoneBounds, false, zoneColor, drawStyle);
	}
}

void CPrimitiveRenderNode::SetMaterial(const _smart_ptr<IMaterial>& pMat)
{
	m_pMaterial = pMat;
	if (m_pMaterial != nullptr)
	{
		SGPUMaterialPermutationCacheParams_Polygon createPSOCacheParams;
		createPSOCacheParams.pMaterial = m_pMaterial;
		m_pGPUMaterialPermutationCache = gEnv->pGen12Renderer->CreateGPUMaterialPermutationCache(createPSOCacheParams);
	}
	else
	{
		m_pGPUMaterialPermutationCache = nullptr;
	}
}

void CPrimitiveRenderNode::SetWorldTM(const QuatTS_tpl<double>& qtsWorldTM)
{
	QuatTS_tpl<double> qtsWorldTMAdjusted = qtsWorldTM;
	qtsWorldTMAdjusted.t += qtsWorldTM.q * Vec3_tpl<double>(m_posOffset);
	gEnv->pZoneSystem->UpdateTransform(&m_zHandle, &qtsWorldTMAdjusted, ZoneSystem::WORLD_SPACE);
}

void CPrimitiveRenderNode::SetZoneTM(const QuatTS_tpl<double>& qtsZoneTM)
{
	QuatTS_tpl<double> qtsZoneTMAdjusted = qtsZoneTM;
	qtsZoneTMAdjusted.t += qtsZoneTM.q * Vec3_tpl<double>(m_posOffset);
	gEnv->pZoneSystem->UpdateTransform(&m_zHandle, &qtsZoneTMAdjusted, ZoneSystem::ZONE_SPACE);
}

float CPrimitiveRenderNode::GetMaxViewDist() const
{
	return m_fViewDistance;
}

void CPrimitiveRenderNode::AddPrimitive(const IRenderPrimitive* pPrim)
{
	if (std::find(m_primitives.begin(), m_primitives.end(), pPrim) == m_primitives.end())
	{
		m_primitives.push_back(pPrim);
	}
}

void CPrimitiveRenderNode::RemovePrimitive(const IRenderPrimitive* pPrim)
{
	const std::vector<const IRenderPrimitive*>::const_iterator it = std::find(m_primitives.begin(), m_primitives.end(), pPrim);
	if (it != m_primitives.end())
	{
		m_primitives.erase(it);
	}
}

const IRenderPrimitive* CPrimitiveRenderNode::GetPrimitive(size_t index) const
{
	if (index >= m_primitives.size())
	{
		return nullptr;
	}
	return m_primitives[index];
}

void CPrimitiveRenderNode::SetRenderRadius(double renderRadius)
{
	m_fRenderRadius = static_cast<float>(renderRadius);
}

AABB_tpl<float> CPrimitiveRenderNode::GetLocalBounds() const
{
	if ((GetRndFlags() & 0x10000000u) != 0u)
	{
		return AABB_tpl<float>(0.0f);
	}
	return AABB_tpl<float>(m_localBounds.min - m_posOffset, m_localBounds.max - m_posOffset);
}

void CPrimitiveRenderNode::SetSortDistance(float distanceOverride)
{
	m_fSortDistanceOverride = distanceOverride;
}

void CPrimitiveRenderNode::SetFixedScaleLimits(float fixedScaleMin, float fixedScaleMax)
{
	m_fFixedScaleMin = fixedScaleMin;
	m_fFixedScaleMax = fixedScaleMax;
}

void CPrimitiveRenderNode::ForEachPrimitive(
	const CCamera& rCamera,
	const QuatTS_tpl<double>& rWorldTransform,
	const CigFunction<void(const IRenderPrimitive&, const Vec3_tpl<float>&, float, const Vec3_tpl<double>&)>& cb)
{
	SPrimitiveDrawEnvironment env;
	PopulateDrawEnvironment(env, rCamera, rWorldTransform);

	for (const IRenderPrimitive* pPrim : m_primitives)
	{
		const AABB_tpl<float> bbox = pPrim->GetBBox(env);
		const Vec3_tpl<float> centrePos = bbox.GetCenter();
		const Vec3_tpl<double> worldPos = env.m_matModel.TransformPoint(Vec3_tpl<double>(centrePos));
		float radius = 0.0f;
		if (!bbox.IsReset())
		{
			const Vec3_tpl<float> halfSize = (bbox.max - bbox.min) * 0.5f;
			radius = std::max(std::max(halfSize.x, halfSize.y), halfSize.z);
		}
		cb(*pPrim, centrePos, radius, worldPos);
	}
}

void CPrimitiveRenderNode::SetOptionalShaderParam(ERenderObjectParams param, const Vec4_tpl<float>& data)
{
	if (m_pShaderOptionalParams == nullptr)
	{
		m_pShaderOptionalParams.reset(new CShaderOptionalParams());
	}
	m_pShaderOptionalParams->SetParam(param, data, gEnv->_real_nMainFrameID);
}

Vec4_tpl<float> CPrimitiveRenderNode::GetOptionalShaderParam(ERenderObjectParams param) const
{
	if (m_pShaderOptionalParams != nullptr)
	{
		Vec4_tpl<float> dataOut(ZERO);
		m_pShaderOptionalParams->GetParam(param, &dataOut.x, gEnv->_real_nMainFrameID);
		return dataOut;
	}
	return Vec4_tpl<float>(0.0f, 0.0f, 0.0f, 0.0f);
}

bool& CPrimitiveRenderNode::DebugGUI_GetShouldRender()
{
	return m_DebugGUIShouldRender;
}

SVisualState& CPrimitiveRenderNode::GetVisualState()
{
	return m_visualState;
}

Vec3_tpl<double> CPrimitiveRenderNode::GetPos(const ECUSAccessType accessType) const
{
	return gEnv->pZoneSystem->GetPosition(&m_zHandle, 0);
}

AABB_tpl<double> CPrimitiveRenderNode::GetBBox(uint32 nMainFrameID) const
{
	return gEnv->pZoneSystem->GetAABB(&m_zHandle, 0, nMainFrameID);
}

AABB_tpl<double> CPrimitiveRenderNode::GetBBox() const
{
	return gEnv->pZoneSystem->GetAABB(&m_zHandle, 0);
}

QuatTS_tpl<double> CPrimitiveRenderNode::GetWorldTM() const
{
	return gEnv->pZoneSystem->GetTransform(&m_zHandle, ZoneSystem::WORLD_SPACE);
}

void CPrimitiveRenderNode::UnregisterRenderNodeFromExternalSystems()
{
	IRenderNode::UnregisterRenderNodeFromExternalSystems();
	if (m_pRTTLinks)
	{
		m_pRTTLinks->UnregisterRTTsFromExternalSystems(this);
	}
}

void CPrimitiveRenderNode::MoveToZone(
	IZone* pZone,
	const QuatT_tpl<double>& tm,
	bool bForce,
	std::vector<SZoneSystemEnterLeaveEvent, TempAllocator<SZoneSystemEnterLeaveEvent>>* pEvents)
{
	IRenderNode::MoveToZone(pZone, tm, bForce, pEvents);
}

void CPrimitiveRenderNode::SetFacingOrientation(const QuatTS_tpl<float>& q)
{
	if (m_pForwardOrientation == nullptr)
	{
		m_pForwardOrientation.reset(new QuatTS_tpl<float>(q));
	}
	else
	{
		*m_pForwardOrientation = q;
	}
}

void CPrimitiveRenderNode::ClearFacingOrientation()
{
	m_pForwardOrientation.reset();
}

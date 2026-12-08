#include "StdAfx.h"
#include "PaintRenderNode.h"

#include "CIGUICVars.h"
#include "Interfaces/IPaintRenderObject.h"
#include "PaintManager.h"
#include "PerformanceHelpers.h"
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryMath/Cry_Camera.h>
#include <CryRenderer/IGen12Renderer.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

CPaintRenderNode::CPaintRenderNode(
	AsyncSpawnDespawnState asyncSpawnDespawnState,
	const AABB_tpl<float>& localBounds,
	float fMaxViewDistance,
	ZoneID zoneId,
	uint8 renderLayer)
	: m_localBounds(localBounds)
	, m_minimumBounds(localBounds)
	, m_pTextureData(nullptr)
	, m_posOffset(ZERO)
	, m_fRenderRadius(0.0f)
	, m_fViewDistance(fMaxViewDistance)
	, m_fSortDistanceOverride(0.0f)
	, m_fFixedScaleMin(0.0f)
	, m_fFixedScaleMax(0.0f)
	, m_isDepthTested(true)
	, m_DebugGUIShouldRender(true)
	, m_renderLayer(renderLayer)
	, m_uniqueObjectCount(0)
{
	m_asyncSpawnDespawnState = asyncSpawnDespawnState;
	SetRndFlags(0x20000u);

	SZoneObject zoneObject;
	zoneObject.pObject = this;
	zoneObject.nType = SZoneObject::EType::RENDERNODE;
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

	if (localBounds.min.x <= localBounds.max.x)
	{
		zoneObject.localBounds = AABB_tpl<double>(localBounds);
	}
	else
	{
		zoneObject.localBounds.Reset();
	}

	zoneObject.fViewDistanceRatio = (m_ucViewDistRatio == 255) ? 10.0f : static_cast<float>(m_ucViewDistRatio) * 0.01f;
	zoneObject.nObjectType = static_cast<uint32>(eERType_UIPaint);
	zoneObject.nObjectFlags = finalFlags;
	zoneObject.pAsyncSpawnDespawnState = &m_asyncSpawnDespawnState;

	CRY_ASSERT(zoneId != ZoneID::INVALID);
	gEnv->pZoneSystem->InsertObjectIntoZone(zoneId, &m_zHandle, &zoneObject);

	SGPUMaterialPermutationCacheParams_SLUGPolygon createPSOCacheParams;
	m_pGPUMaterialPermutationCache = gEnv->pGen12Renderer->CreateGPUMaterialPermutationCache(createPSOCacheParams);
}

AABB_tpl<float> CPaintRenderNode::GetLocalBounds() const
{
	if ((GetRndFlags() & 0x10000000u) == 0u)
	{
		return m_localBounds;
	}
	return AABB_tpl<float>(0.0f);
}

const CRenderToTextureLinks* CPaintRenderNode::GetRenderToTextureLinks() const
{
	return m_pRTTLinks.get();
}

CRenderToTextureLinks* CPaintRenderNode::GetRenderToTextureLinks()
{
	return m_pRTTLinks.get();
}

CRenderToTextureLinks* CPaintRenderNode::GetOrCreateRenderToTextureLinks()
{
	return m_pRTTLinks.getOrCreate();
}

Vec3_tpl<double> CPaintRenderNode::GetPos(const ECUSAccessType eECUSAccessType) const
{
	return gEnv->pZoneSystem->GetPosition(&m_zHandle, ZoneSystem::WORLD_SPACE);
}

AABB_tpl<double> CPaintRenderNode::GetBBox() const
{
	return gEnv->pZoneSystem->GetAABB(&m_zHandle, ZoneSystem::WORLD_SPACE);
}

AABB_tpl<double> CPaintRenderNode::GetBBox(uint32 nMainFrameID) const
{
	return gEnv->pZoneSystem->GetAABB(&m_zHandle, ZoneSystem::WORLD_SPACE, nMainFrameID);
}

void CPaintRenderNode::Render_Gen12(const SRenderingParams_IRenderNode& rRenderNodeRenderingParams, const SRenderingPassInfo& passInfo) const
{
	CIG_PROFILE_FUNCTION();

	CryAutoLock<CIGCriticalSection> renderLock(m_RenderLock);

	if (!m_DebugGUIShouldRender || m_pMaterial == nullptr)
	{
		return;
	}

	if (m_pTextureData == nullptr
		|| m_pTextureData->m_pCurveTexture == nullptr
		|| m_pTextureData->m_pBandTexture == nullptr
		|| m_pTextureData->m_pCurveTexture->IsNoTexture()
		|| m_pTextureData->m_pBandTexture->IsNoTexture()
		|| passInfo.IsShadowPass())
	{
		return;
	}

	const IMaterial* pOverrideMat = rRenderNodeRenderingParams.pOverrideMaterial;
	if (!passInfo.ApplyOverrides(
			this,
			m_renderLayer,
			rRenderNodeRenderingParams.bIsInOverridesList,
			rRenderNodeRenderingParams.pOverridesList,
			nullptr,
			&pOverrideMat,
			rRenderNodeRenderingParams.nRenderLayerGroup,
			nullptr))
	{
		return;
	}

	const Matrix34_tpl<double> mMatrixWS = *rRenderNodeRenderingParams.pMatrix_ws;

	if (!passInfo.IsStreamingPass())
	{
		CCamera camera = passInfo.GetCamera();
		camera.SetPositionNoUpdate(passInfo.GetCameraWorldPosition(), gEnv->_real_nMainFrameID);
		camera.UpdateFrustum();

		const Vec2_tpl<float> vMinResolution(FLT_MAX, FLT_MAX);
		const Vec2_tpl<float> vMaxResolution(0.0f, 0.0f);

		std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>> vertices;
		std::vector<Vec4f16, TempAllocator<Vec4f16>> aaCoords;
		std::vector<uint16, TempAllocator<uint16>> indicies;

		CryAutoLock<CIGCriticalSection> objectLock(m_lock);
		for (const IPaintRenderObject* pObject : m_paintObjects)
		{
			vertices.clear();
			aaCoords.clear();
			indicies.clear();

			if (pObject->IsHidden())
			{
				continue;
			}

			const Vec3_tpl<float> scale = pObject->GetMatrix().GetScale();
			if (scale.x == 0.0f || scale.y == 0.0f || scale.z == 0.0f)
			{
				continue;
			}

			pObject->AddTriangles(vertices, indicies, aaCoords);
			const float sortValue = pObject->GetSortValue();
			const Matrix34_tpl<float>& rMatrixLocal = pObject->GetMatrix();
			SubmitPolygons_Gen12(
				rRenderNodeRenderingParams,
				vertices,
				aaCoords,
				indicies,
				passInfo,
				camera,
				mMatrixWS,
				rMatrixLocal,
				sortValue,
				false,
				vMinResolution,
				vMaxResolution);
		}
	}

	RenderDebug(mMatrixWS, passInfo, rRenderNodeRenderingParams.fDistance, rRenderNodeRenderingParams.fDepthOfVolume);
}

void CPaintRenderNode::SetMaterial(const _smart_ptr<IMaterial>& pMat)
{
	m_pMaterial = pMat;
	if (m_pMaterial != nullptr)
	{
		SGPUMaterialPermutationCacheParams_SLUGPolygon createPSOCacheParams;
		createPSOCacheParams.pMaterial = m_pMaterial;
		m_pGPUMaterialPermutationCache = gEnv->pGen12Renderer->CreateGPUMaterialPermutationCache(createPSOCacheParams);
	}
	else
	{
		m_pGPUMaterialPermutationCache = nullptr;
	}
}

void CPaintRenderNode::SetTextureData(const SSlugTextureData* pTextureData)
{
	m_pTextureData = pTextureData;
}

const char* CPaintRenderNode::GetTextureName() const
{
	return m_pTextureData->m_filename.c_str();
}

_smart_ptr<IMaterial> CPaintRenderNode::GetMaterial() const
{
	return m_pMaterial;
}

_smart_ptr<IMaterial> CPaintRenderNode::GetMaterialOverride() const
{
	return m_pMaterial;
}

float CPaintRenderNode::GetMaxViewDist() const
{
	return m_fViewDistance;
}

void CPaintRenderNode::MoveToZone(
	IZone* pTargetZone,
	const QuatT_tpl<double>& rCurrentToNewZoneTransform,
	bool bMoveAttachedObjects,
	std::vector<SZoneSystemEnterLeaveEvent, TempAllocator<SZoneSystemEnterLeaveEvent>>* pExternalQueuedZoneEvents)
{
	gEnv->pZoneSystem->MoveToZone(&m_zHandle, pTargetZone, pExternalQueuedZoneEvents);
}

void CPaintRenderNode::UnregisterRenderNodeFromExternalSystems()
{
	if (!m_asyncSpawnDespawnState.IsInAsyncSpawnOrDespawn())
	{
		gEnv->pZoneSystem->ToggleAsyncSpawnDespawnState(RENDERNODE, &m_asyncSpawnDespawnState, true, false);
	}
	IRenderNode::DeallocateWeakPtr();
	if (m_pRTTLinks != nullptr)
	{
		m_pRTTLinks->UnregisterRTTsFromExternalSystems(this);
	}
}

void CPaintRenderNode::RenderDebug(
	const Matrix34_tpl<double>& mMatrixWS,
	const SRenderingPassInfo& passInfo,
	float distance,
	float depth) const
{
	if (g_pCIGUICVars->ui_primitiveRenderNode.debug == 0)
	{
		return;
	}

	const IRenderToTextureObject* pRTTObject = m_pRTTLinks ? m_pRTTLinks->GetRTTObject(IRenderToTextureObject::eDefault) : nullptr;
	const float sortBias = m_pRTTLinks ? m_pRTTLinks->GetRTTTranspListDepthBias() : 0.0f;
	const ColorF textCol(1.0f, 1.0f, 1.0f, 1.0f);
	const char* pName = (pRTTObject != nullptr) ? pRTTObject->MT_GetName() : "";

	const Vec3_tpl<float> boundsCenter = m_localBounds.GetCenter();
	const Vec3_tpl<double> obbCenter = mMatrixWS.TransformPoint(Vec3_tpl<double>(boundsCenter));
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

void CPaintRenderNode::CalculateDepthDistance(
	const QuatTS_tpl<double>& rWorldTransform,
	const CCamera& rCamera,
	float& rOUT_distance,
	float& rOUT_depth) const
{
	if ((m_nInternalFlags & 0x20u) != 0u)
	{
		rOUT_distance = static_cast<float>((rCamera.GetPosition() - rWorldTransform.t).GetLength() * rWorldTransform.s);
		rOUT_depth = 0.0f;
		return;
	}

	const QuatTS_tpl<double> worldToLocal = rWorldTransform.GetInverted();
	const Vec3_tpl<double> camPosLocal = worldToLocal * rCamera.GetPosition();

	const double dMinX = std::max(static_cast<double>(m_localBounds.min.x) - camPosLocal.x, camPosLocal.x - static_cast<double>(m_localBounds.max.x));
	const double dMaxX = std::min(static_cast<double>(m_localBounds.min.x) - camPosLocal.x, camPosLocal.x - static_cast<double>(m_localBounds.max.x));
	const double dMinY = std::max(static_cast<double>(m_localBounds.min.y) - camPosLocal.y, camPosLocal.y - static_cast<double>(m_localBounds.max.y));
	const double dMaxY = std::min(static_cast<double>(m_localBounds.min.y) - camPosLocal.y, camPosLocal.y - static_cast<double>(m_localBounds.max.y));
	const double dMinZ = std::max(static_cast<double>(m_localBounds.min.z) - camPosLocal.z, camPosLocal.z - static_cast<double>(m_localBounds.max.z));
	const double dMaxZ = std::min(static_cast<double>(m_localBounds.min.z) - camPosLocal.z, camPosLocal.z - static_cast<double>(m_localBounds.max.z));

	const double nearSq = ((dMinX >= 0.0) ? (dMinX * dMinX) : 0.0)
		+ ((dMinY >= 0.0) ? (dMinY * dMinY) : 0.0)
		+ ((dMinZ >= 0.0) ? (dMinZ * dMinZ) : 0.0);

	const double farSq = ((dMaxX < 0.0) ? (dMaxX * dMaxX) : 0.0)
		+ ((dMaxY < 0.0) ? (dMaxY * dMaxY) : 0.0)
		+ ((dMaxZ < 0.0) ? (dMaxZ * dMaxZ) : 0.0);

	const double nearDist = std::sqrt(nearSq);
	const double farDist = std::sqrt(farSq);
	const double depthLocal = (farDist > nearDist) ? (farDist - nearDist) : 0.0;

	rOUT_distance = static_cast<float>(nearDist * rWorldTransform.s);
	rOUT_depth = static_cast<float>(depthLocal * rWorldTransform.s);
}

void CPaintRenderNode::SubmitPolygons_Gen12(
	const SRenderingParams_IRenderNode& rRenderNodeRenderingParams,
	std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& vertices,
	std::vector<Vec4f16, TempAllocator<Vec4f16>>& aaCoords,
	std::vector<uint16, TempAllocator<uint16>>& indicies,
	const SRenderingPassInfo& passInfo,
	const CCamera& camera,
	const Matrix34_tpl<double>& rMatrixWS,
	const Matrix34_tpl<float>& rMatrixLocal,
	float sortValue,
	bool hasRTTObject,
	const Vec2_tpl<float>& vMinResolution,
	const Vec2_tpl<float>& vMaxResolution) const
{
	const size_t vertexCount = vertices.size();
	if (vertexCount > 0xFFFFu)
	{
		CRY_ASSERT_MESSAGE(false, "CPaintRenderNode: Too many vertices being submitted. Skipping drawcall. (%zu Vertices, Limit: %zu)", vertexCount, static_cast<size_t>(0xFFFFu));
		return;
	}

	SRenderingParams_Polygon rPolygonRenderParams(rRenderNodeRenderingParams, passInfo.GetRenderFlags());
	IGPUMaterialPermutationCache* pCache = m_pGPUMaterialPermutationCache.get();
	if (pCache == nullptr)
	{
		return;
	}

	IMaterial* pMaterial = pCache->GetMaterial();
	pMaterial->PrecacheMaterial(
		passInfo.GetStreamRequestSource(),
		passInfo.GetStreamingRoundId(),
		rRenderNodeRenderingParams.fDistance,
		passInfo.GetZoomFactor(),
		rRenderNodeRenderingParams.fScale,
		passInfo.GetLODSettings().fScreenHeightRatio,
		1.0f);

	if (vertices.empty() || passInfo.IsStreamingPass())
	{
		return;
	}

	const Matrix34_tpl<double> worldTransform = rMatrixWS * Matrix34_tpl<double>(rMatrixLocal);
	float distance = rRenderNodeRenderingParams.fDistance;
	float depth = rRenderNodeRenderingParams.fDepthOfVolume;

	if (!hasRTTObject)
	{
		const Vec3_tpl<float> scale = rMatrixLocal.GetScale();
		Matrix34_tpl<float> signFlipMatrix(IDENTITY);
		signFlipMatrix.m00 = scale.x / std::abs(scale.x);
		signFlipMatrix.m11 = scale.y / std::abs(scale.y);
		signFlipMatrix.m22 = scale.z / std::abs(scale.z);
		const Matrix34_tpl<double> correctedWorldTransform = rMatrixWS * Matrix34_tpl<double>(rMatrixLocal * signFlipMatrix);
		const QuatTS_tpl<double> localToWorld(correctedWorldTransform);
		CalculateDepthDistance(localToWorld, camera, distance, depth);
	}

	rPolygonRenderParams.pMatrix_ws = &worldTransform;
	rPolygonRenderParams.pGPUMaterialPermutationCache = pCache;
	rPolygonRenderParams.eVertexFormatGeneral = eVF_SLUG;
	rPolygonRenderParams.arrVertexData[0] = vertices.data();
	rPolygonRenderParams.fDistance = (sortValue != 0.0f) ? sortValue : distance;
	rPolygonRenderParams.numVertices = static_cast<uint32>(vertices.size());
	rPolygonRenderParams.arrVertexData[8] = aaCoords.data();
	rPolygonRenderParams.fDepthOfVolume = depth;
	rPolygonRenderParams.arrIndices = indicies;
	rPolygonRenderParams.bNoDepthTest = !m_isDepthTested;
	rPolygonRenderParams.pSlugCurve = m_pTextureData->m_pCurveTexture.get();
	rPolygonRenderParams.pSlugBand = m_pTextureData->m_pBandTexture.get();
	rPolygonRenderParams.pShaderOptionalParams = m_pShaderOptionalParams.get();
	rPolygonRenderParams.pVisualState = &m_visualState;

	if (hasRTTObject)
	{
		rPolygonRenderParams.RTTParams = m_pRTTLinks->GetRTTRenderParams();
		const Vec3_tpl<double> worldPos = rMatrixWS.GetTranslation();
		rPolygonRenderParams.RTTParams.CustomResolutionSubmit(
			passInfo,
			rRenderNodeRenderingParams.nWorkerID,
			distance,
			depth,
			rRenderNodeRenderingParams.fScale,
			vMaxResolution,
			vMinResolution,
			!vertices.empty(),
			worldPos);
	}

	rPolygonRenderParams.nUniqueObjectId = reinterpret_cast<uint64>(this);
	gEnv->pGen12Renderer->SubmitPolygon(rPolygonRenderParams, passInfo);
}

void CPaintRenderNode::PopulateDrawEnvironment(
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

	Matrix44_tpl<double> invertedClipMatrix(IDENTITY);
	if (!rEnv.m_matWorldToClipSpace.GetInverted(invertedClipMatrix))
	{
		CRY_ASSERT_MESSAGE(0, "Matrix44 is almost singular. Verify a sensible epsilon for this use case, or manually use the version of the function which returns a bool and handle failure appropriately");
		invertedClipMatrix = Matrix44_tpl<double>(IDENTITY);
	}
	rEnv.m_matClipToWorldSpace = invertedClipMatrix;

	rEnv.m_vPixelSizeInClipSpace.x = static_cast<float>(2.0 / static_cast<double>(rEnv.m_uScreenResX));
	rEnv.m_vPixelSizeInClipSpace.y = static_cast<float>(2.0 / static_cast<double>(rEnv.m_uScreenResY));
	rEnv.m_cameraDistance = static_cast<float>((rEnv.m_matModel.GetTranslation() - rEnv.m_matViewInv.GetTranslation()).GetLength());
	rEnv.m_fFixedScaleMin = m_fFixedScaleMin;
	rEnv.m_fFixedScaleMax = m_fFixedScaleMax;

	if (m_pForwardOrientation != nullptr)
	{
		const Quat_tpl<float> forwardQuat = Quat_tpl<float>(qtsWorldTransformInv.q * Quat_tpl<double>(m_pForwardOrientation->q));
		rEnv.m_matForwardOrientation = QuatTS_tpl<float>(forwardQuat, Vec3_tpl<float>(ZERO), 1.0f);
	}
	else
	{
		const Quat_tpl<float> camOrientation = Quat_tpl<float>(Matrix33_tpl<double>(rEnv.m_matViewInv));
		const Quat_tpl<float> forwardQuat = Quat_tpl<float>(qtsWorldTransformInv.q) * camOrientation;
		rEnv.m_matForwardOrientation = QuatTS_tpl<float>(forwardQuat, Vec3_tpl<float>(ZERO), 1.0f);
	}

	rEnv.m_vPosOffset = m_posOffset;
}

QuatTS_tpl<double> CPaintRenderNode::GetWorldTM() const
{
	return gEnv->pZoneSystem->GetTransform(&m_zHandle, ZoneSystem::WORLD_SPACE);
}

void CPaintRenderNode::SetWorldTM(const QuatTS_tpl<double>& qtsWorldTM)
{
	QuatTS_tpl<double> qtsWorldTMAdjusted = qtsWorldTM;
	qtsWorldTMAdjusted.t += Matrix34_tpl<double>(qtsWorldTM).TransformVector(Vec3_tpl<double>(m_posOffset));
	gEnv->pZoneSystem->UpdateTransform(&m_zHandle, &qtsWorldTMAdjusted, ZoneSystem::WORLD_SPACE);
}

void CPaintRenderNode::SetZoneTM(const QuatTS_tpl<double>& qtsZoneTM)
{
	QuatTS_tpl<double> qtsZoneTMAdjusted = qtsZoneTM;
	qtsZoneTMAdjusted.t += Matrix34_tpl<double>(qtsZoneTM).TransformVector(Vec3_tpl<double>(m_posOffset));
	gEnv->pZoneSystem->UpdateTransform(&m_zHandle, &qtsZoneTMAdjusted, ZoneSystem::ZONE_SPACE);
}

void CPaintRenderNode::SetSortDistance(float distanceOverride)
{
	m_fSortDistanceOverride = distanceOverride;
}

float CPaintRenderNode::GetSortDistanceOverride() const
{
	return m_fSortDistanceOverride;
}

void CPaintRenderNode::SetFixedScaleLimits(float min, float max)
{
	m_fFixedScaleMin = min;
	m_fFixedScaleMax = max;
}

void CPaintRenderNode::EnableDepthTest(bool isEnabled)
{
	m_isDepthTested = isEnabled;
}

bool CPaintRenderNode::AddPaintObject(const IPaintRenderObject* paintPtr)
{
	CRY_ASSERT_MESSAGE(paintPtr, "[BuildingBlocks] PaintRenderObject being added is null");

	CryAutoLock<CIGCriticalSection> lock(m_lock);
	const std::vector<const IPaintRenderObject*>::const_iterator it = std::find(m_paintObjects.begin(), m_paintObjects.end(), paintPtr);
	if (it == m_paintObjects.end())
	{
		m_paintObjects.push_back(paintPtr);
		return true;
	}

	CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] PaintRenderObject was already added error");
	return false;
}

bool CPaintRenderNode::RemovePaintObject(const IPaintRenderObject* paintPtr)
{
	CRY_ASSERT_MESSAGE(paintPtr, "[BuildingBlocks] PaintRenderObject being removed is null");

	CryAutoLock<CIGCriticalSection> lock(m_lock);
	const std::vector<const IPaintRenderObject*>::const_iterator it = std::find(m_paintObjects.begin(), m_paintObjects.end(), paintPtr);
	if (it == m_paintObjects.end())
	{
		CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] PaintRenderObject was already removed or was never in the PaintRenderNode.");
		return false;
	}

	m_paintObjects.erase(it);
	return true;
}

void CPaintRenderNode::SetRenderRadius(double renderRadius)
{
	m_fRenderRadius = static_cast<float>(renderRadius);
}

size_t CPaintRenderNode::GetObjectCount() const
{
	return m_paintObjects.size();
}

void CPaintRenderNode::ForEachPaintObject(
	const CCamera& rCamera,
	const QuatTS_tpl<double>& rWorldTransform,
	const CigFunction<void(const IPaintRenderObject&, const Vec3_tpl<float>&, float, const Vec3_tpl<double>&)>& cb)
{
	SPrimitiveDrawEnvironment env;
	PopulateDrawEnvironment(env, rCamera, rWorldTransform);

	CryAutoLock<CIGCriticalSection> lock(m_lock);
	for (const IPaintRenderObject* pObject : m_paintObjects)
	{
		const AABB_tpl<float> bbox = pObject->GetBBox(env);
		const Vec3_tpl<float> centrePos = bbox.GetCenter();
		const Vec3_tpl<double> worldPos = env.m_matModel.TransformPoint(Vec3_tpl<double>(centrePos));

		float maxExtents = 0.0f;
		if (!bbox.IsReset())
		{
			const Vec3_tpl<float> halfSize = bbox.GetSize() * 0.5f;
			maxExtents = std::max(halfSize.x, std::max(halfSize.y, halfSize.z));
		}

		cb(*pObject, centrePos, maxExtents, worldPos);
	}
}

void CPaintRenderNode::DebugGUI_SetShouldRender(bool shouldRender)
{
	m_DebugGUIShouldRender = shouldRender;
}

bool CPaintRenderNode::UpdateBounds(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform)
{
	SPrimitiveDrawEnvironment env;
	const QuatTS_tpl<double> zoneWorldTM = gEnv->pZoneSystem->GetTransform(&m_zHandle, ZoneSystem::WORLD_SPACE);
	PopulateDrawEnvironment(env, gEnv->pSystem->GetViewCamera(), zoneWorldTM);

	AABB_tpl<float> currBounds(AABB_tpl<float>::RESET);
	for (const IPaintRenderObject* pObject : m_paintObjects)
	{
		currBounds.Add(pObject->GetBBox(env));
	}

	if (currBounds.IsReset())
	{
		currBounds = m_minimumBounds;
	}

	const float radiusTolerance = (!m_localBounds.IsReset()) ? (m_localBounds.GetRadius() * 0.1f) : 0.0f;
	const float toleranceSq = radiusTolerance * radiusTolerance;

	if (currBounds.min.GetSquaredDistance(m_localBounds.min) <= toleranceSq
		&& currBounds.max.GetSquaredDistance(m_localBounds.max) <= toleranceSq)
	{
		return false;
	}

	m_localBounds = currBounds;
	if ((GetRndFlags() & 0x10000000u) == 0u)
	{
		const float expandAmount = toleranceSq * 2.0f;
		currBounds.Expand(Vec3_tpl<float>(expandAmount, expandAmount, expandAmount));
		const AABB_tpl<double> updatedBounds = currBounds.IsReset() ? AABB_tpl<double>(AABB_tpl<double>::RESET) : AABB_tpl<double>(currBounds);
		gEnv->pZoneSystem->UpdateLocalBounds(&m_zHandle, updatedBounds, nullptr);
	}

	return true;
}

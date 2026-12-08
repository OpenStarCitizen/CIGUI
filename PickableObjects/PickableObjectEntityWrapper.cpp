#include "StdAfx.h"
#include "PickableObjects/PickableObjectEntityWrapper.h"
#include "CIGUICVars.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GrabControlsPolicy.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include "EntityService_EntityWrapper.h"
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryMath/Cry_GeoIntersect.h>
#include <CryMath/Cry_Math.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

CPickableObjectEntityWrapper::CPickableObjectEntityWrapper(EPickableSolid solidType, EPickableCollision collisionType, const IUIEntityServiceWrapper* rWrapper, IBuildingBlocksGrabControlsPolicy* pGrabPolicy, IEntityPtr hostPtr)
	: CPickableObjectBase3D(solidType, collisionType, false)
	, m_cachedGrabPoint(0.0, 0.0, 0.0)
	, m_pGrabPolicy(pGrabPolicy)
	, m_rWrapper(rWrapper)
	, m_hostPtr(hostPtr)
	, m_isSelected(false)
	, m_isRotating(false)
{
	m_debugInfo.m_hitTick = 0;
}

bool CPickableObjectEntityWrapper::GetGrabPoint(const Lineseg_tpl<double>& lineSeg, const Vec3d& objPos, const AABB_tpl<double>& objectBounds, Vec3d& newGrabPoint) const
{
	double radius = 0.0;
	if (!objectBounds.IsReset())
	{
		const Vec3d halfExtents = (objectBounds.max - objectBounds.min) * 0.5;
		radius = std::max(halfExtents.x, std::max(halfExtents.y, halfExtents.z));
	}
	const int grabBounds = static_cast<int>(m_pGrabPolicy->GetGrabBounds());
	if (grabBounds == 0)
	{
		const Sphere_tpl<double> detectionSphere(Vec3d(0.0, 0.0, 0.0), radius);
		Vec3d i1(NAN, NAN, NAN);
		uint8 hits = Intersect::Lineseg_Sphere(lineSeg, detectionSphere, newGrabPoint, i1, false);
		if (hits == 2)
		{
			newGrabPoint = i1;
			return true;
		}
		if (hits >= 1)
		{
			return true;
		}
		const Vec3d dir = (lineSeg.end - lineSeg.start).GetNormalizedSafe();
		const Vec3d projectedEnd = lineSeg.start + dir * static_cast<double>(static_cast<float>(lineSeg.start.GetLength()));
		const Lineseg_tpl<double> fallbackSeg(Vec3d(0.0, 0.0, 0.0), Vec3d(static_cast<double>(static_cast<float>(projectedEnd.x)), static_cast<double>(static_cast<float>(projectedEnd.y)), static_cast<double>(static_cast<float>(projectedEnd.z))));
		hits = Intersect::Lineseg_Sphere(fallbackSeg, detectionSphere, newGrabPoint, i1, false);
		if (hits == 2)
		{
			newGrabPoint = i1;
			return true;
		}
		return hits >= 1;
	}
	if (grabBounds == 1)
	{
		if (Intersect::Lineseg_AABB(lineSeg, objectBounds, newGrabPoint))
		{
			return true;
		}
		const Vec3d dir = (lineSeg.end - lineSeg.start).GetNormalizedSafe();
		const Vec3d projectedEnd = lineSeg.start + dir * static_cast<double>(static_cast<float>(lineSeg.start.GetLength()));
		const Lineseg_tpl<double> fallbackSeg(Vec3d(0.0, 0.0, 0.0), Vec3d(static_cast<double>(static_cast<float>(projectedEnd.x)), static_cast<double>(static_cast<float>(projectedEnd.y)), static_cast<double>(static_cast<float>(projectedEnd.z))));
		return Intersect::Lineseg_AABB(fallbackSeg, objectBounds, newGrabPoint) != 0;
	}
	return false;
}

bool CPickableObjectEntityWrapper::TryGrabRotate(const Vec3d& oldGrabPos, const Vec3d& newGrabPoint, const Vec3d& pivotPos, AngYPR& rOUT_Angle, float responsiveness) const
{
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (!entityPtr)
	{
		return false;
	}
	const Vec3d lerpedPoint = Vec3d::CreateLerp(oldGrabPos, newGrabPoint, static_cast<double>(responsiveness));
	const Vec3d v0 = (pivotPos - oldGrabPos).GetNormalizedSafe();
	const Vec3d v1 = (pivotPos - lerpedPoint).GetNormalizedSafe();
	CRY_ASSERT(v0.IsUnit());
	CRY_ASSERT(v1.IsUnit());
	const Quatd modRot = Quatd::CreateRotationV0V1(v0, v1);
	rOUT_Angle = AngYPR(modRot);
	return true;
}

Vec3d CPickableObjectEntityWrapper::TransformGrabPoint(const Vec3d& newGrabPoint) const
{
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (entityPtr)
	{
		const TComponentPtr<const IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
		if (pRenderProxy)
		{
			const QuatTSd qtsWorldTransform = entityPtr->GetWorldTM();
			const Vec3 slotScale = pRenderProxy->GetSlotScale(0);
			const Vec3d invScale(
				slotScale.x > FLT_EPSILON ? 1.0 / static_cast<double>(slotScale.x) : 0.0,
				slotScale.y > FLT_EPSILON ? 1.0 / static_cast<double>(slotScale.y) : 0.0,
				slotScale.z > FLT_EPSILON ? 1.0 / static_cast<double>(slotScale.z) : 0.0);
			const Matrix34d invTransform = Matrix34d::CreateScale(invScale) * Matrix34d(qtsWorldTransform.GetInverted());
			const Vec3d transformed = invTransform.TransformPoint(newGrabPoint);
			return Vec3d(static_cast<double>(static_cast<float>(transformed.x)), static_cast<double>(static_cast<float>(transformed.y)), static_cast<double>(static_cast<float>(transformed.z)));
		}
	}
	return Vec3d(0.0, 0.0, 0.0);
}

bool CPickableObjectEntityWrapper::IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const
{
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (!entityPtr)
	{
		return false;
	}
	const TComponentPtr<const IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
	if (!pRenderProxy)
	{
		return false;
	}
	const Vec3 slotScale = pRenderProxy->GetSlotScale(0);
	if (slotScale.x * slotScale.y * slotScale.z <= FLT_EPSILON)
	{
		return false;
	}
	AABB localBounds;
	pRenderProxy->GetLocalBounds(localBounds);
	const AABB_tpl<double> objectBounds(
		Vec3d(static_cast<double>(localBounds.min.x), static_cast<double>(localBounds.min.y), static_cast<double>(localBounds.min.z)),
		Vec3d(static_cast<double>(localBounds.max.x), static_cast<double>(localBounds.max.y), static_cast<double>(localBounds.max.z)));
	const QuatTSd qtsWorldTransform = entityPtr->GetWorldTM();
	const Vec3d invScale(
		1.0 / static_cast<double>(slotScale.x),
		1.0 / static_cast<double>(slotScale.y),
		1.0 / static_cast<double>(slotScale.z));
	const Matrix34d invTransform = Matrix34d::CreateScale(invScale) * Matrix34d(qtsWorldTransform.GetInverted());
	outLineResult.m_calculatedLine.start = invTransform.TransformPoint(wsStart);
	outLineResult.m_calculatedLine.end = invTransform.TransformPoint(wsEnd);
	const Vec3d localStart(
		static_cast<double>(static_cast<float>(outLineResult.m_calculatedLine.start.x)),
		static_cast<double>(static_cast<float>(outLineResult.m_calculatedLine.start.y)),
		static_cast<double>(static_cast<float>(outLineResult.m_calculatedLine.start.z)));
	const Vec3d localEnd(
		static_cast<double>(static_cast<float>(outLineResult.m_calculatedLine.end.x)),
		static_cast<double>(static_cast<float>(outLineResult.m_calculatedLine.end.y)),
		static_cast<double>(static_cast<float>(outLineResult.m_calculatedLine.end.z)));
	const Lineseg_tpl<double> lineSeg(localStart, localEnd);
	Vec3d esResult(NAN, NAN, NAN);
	if (Intersect::Lineseg_AABB(lineSeg, objectBounds, esResult) != 0)
	{
		const Matrix34d worldMat = Matrix34d(qtsWorldTransform) * Matrix34d::CreateScale(Vec3d(static_cast<double>(slotScale.x), static_cast<double>(slotScale.y), static_cast<double>(slotScale.z)));
		outResult = worldMat.TransformPoint(esResult);
		return true;
	}
	return false;
}

bool CPickableObjectEntityWrapper::TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult)
{
	IPickableObject::SIntersectsLineResult traceOutput;
	traceOutput.m_calculatedLine.start = Vec3d(NAN, NAN, NAN);
	traceOutput.m_calculatedLine.end = Vec3d(NAN, NAN, NAN);
	traceOutput.m_UV = Vec2(NAN, NAN);
	if (!IntersectsLine(osStart, osEnd, outResult, traceOutput))
	{
		ClearPickedObject();
		return false;
	}
	if (m_pGrabPolicy != nullptr)
	{
		const EGrabRotationMode::Enum mode = m_pGrabPolicy->GetGrabRotationMode();
		if (mode == EGrabRotationMode::Orbital)
		{
			const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
			const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
			AABB objectBounds;
			pRenderProxy->GetLocalBounds(objectBounds);
			const QuatTSd qtsWorldTransform = entityPtr->GetWorldTM();
			Vec3d newGrabPoint(NAN, NAN, NAN);
			const Vec3d objPos = entityPtr->GetWorldPos();
			AABB_tpl<double> boundsDouble(AABB_tpl<double>::RESET);
			if (objectBounds.min.x <= objectBounds.max.x)
			{
				boundsDouble.min = Vec3d(static_cast<double>(objectBounds.min.x), static_cast<double>(objectBounds.min.y), static_cast<double>(objectBounds.min.z));
				boundsDouble.max = Vec3d(static_cast<double>(objectBounds.max.x), static_cast<double>(objectBounds.max.y), static_cast<double>(objectBounds.max.z));
			}
			if (!GetGrabPoint(traceOutput.m_calculatedLine, objPos, boundsDouble, newGrabPoint))
			{
				ClearPoint();
				return false;
			}
			if (!m_isRotating)
			{
				const Vec3d worldPoint = qtsWorldTransform * newGrabPoint;
				m_cachedGrabPoint = Vec3d(
					static_cast<double>(static_cast<float>(worldPoint.x)),
					static_cast<double>(static_cast<float>(worldPoint.y)),
					static_cast<double>(static_cast<float>(worldPoint.z)));
			}
			else
			{
				const Vec3d worldGrabPoint = qtsWorldTransform * newGrabPoint;
				AngYPR tempModRot(NAN, NAN, NAN);
				if (TryGrabRotate(m_cachedGrabPoint, worldGrabPoint, objPos, tempModRot, m_pGrabPolicy->GetGrabResponsiveness()))
				{
					m_pGrabPolicy->AddDeltaRotation(tempModRot);
					m_cachedGrabPoint = worldGrabPoint;
				}
			}
		}
		else if (mode == static_cast<EGrabRotationMode::Enum>(1))
		{
			if (m_isRotating)
			{
				m_pGrabPolicy->AddPlanarDeltaRotation(osStart, m_pParent->GetViewCamera());
			}
			m_pGrabPolicy->CacheMousePos(osStart);
		}
	}
	m_debugInfo.m_hitTick = gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	m_pickableScratchStorage.clear();
	return TracePointChildren(Vec2(0.0f, 0.0f), m_pickableScratchStorage, true);
}

Vec3d CPickableObjectEntityWrapper::GetPosition() const
{
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (entityPtr)
	{
		return entityPtr->GetWorldTM().t;
	}
	return Vec3d(0.0, 0.0, 0.0);
}

float CPickableObjectEntityWrapper::GetBoundsRadius() const
{
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (entityPtr)
	{
		const TComponentPtr<const IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
		if (pRenderProxy)
		{
			AABB objectBounds;
			pRenderProxy->GetLocalBounds(objectBounds);
			const float radius = (objectBounds.min.x <= objectBounds.max.x) ? ((objectBounds.max - objectBounds.min).GetLength() * 0.5f) : 0.0f;
			return static_cast<float>(static_cast<double>(radius) * entityPtr->GetWorldTM().s);
		}
	}
	return 0.0f;
}

void CPickableObjectEntityWrapper::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_isOver = m_debugInfo.m_hitTick == gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	rResult.m_type = "Entity";
	rResult.m_hasChildren2D = !m_childPickable.empty();
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (entityPtr)
	{
		rResult.m_name = entityPtr->GetName();
	}
	else
	{
		rResult.m_name = "null";
	}
}

void CPickableObjectEntityWrapper::SetSelectedForRotation(bool bValue)
{
	m_isRotating = false;
	m_isSelected = bValue;
	if (g_pCIGUICVars->ui_buildingBlocks.grabControlsDebug != 0)
	{
		const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
		if (entityPtr)
		{
			const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
			if (pRenderProxy)
			{
				if (m_isSelected)
				{
					pRenderProxy->SetHUDSilhouettesParams(ColorF(1.0f, 0.314f, 0.4687f, 1.0f), ColorF(255.0f, 255.0f, 255.0f, 255.0f), false, 1.0f, true, true, true);
				}
				else
				{
					pRenderProxy->SetHUDSilhouettesParams(ColorF(0.0f, 0.0f, 0.0f, 0.0f), ColorF(0.0f, 0.0f, 0.0f, 0.0f), true, 1.0f, true, true, true);
				}
			}
		}
	}
}

void CPickableObjectEntityWrapper::StartStopRotating(bool bValue)
{
	m_isRotating = bValue;
}

bool CPickableObjectEntityWrapper::IsHolographic() const
{
	const IEntityPtr entityPtr = const_cast<IUIEntityServiceWrapper*>(m_rWrapper)->GetEntity();
	if (!entityPtr)
	{
		return false;
	}
	const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
	if (!pRenderProxy)
	{
		return false;
	}
	return pRenderProxy->IsHolographic();
}

IEntityPtr CPickableObjectEntityWrapper::GetEntityHost() const
{
	return m_hostPtr;
}

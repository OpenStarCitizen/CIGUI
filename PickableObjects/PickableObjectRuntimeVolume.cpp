#include "StdAfx.h"
#include "PickableObjects/PickableObjectRuntimeVolume.h"

#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include "PickableObjects/PickableObjectBase.h"

#include <algorithm>

CPickableObjectRuntimeVolume::CPickableObjectRuntimeVolume(const SPickableCreate_RuntimeVolume& rCreateParams)
	: CPickableObjectBase3D(rCreateParams.m_solidType, rCreateParams.m_collisionType, false)
	, m_pRenderNodeEntity(rCreateParams.m_pRuntimeVolumeRenderNodeEntity)
	, m_pCursorInteractor(rCreateParams.m_pCursorInteractor)
	, m_renderNodeSlot(rCreateParams.m_renderNodeSlot)
	, m_volumeType(rCreateParams.m_volumeType)
	, m_debugInfo{ 0, Vec2_tpl<float>(0.0f, 0.0f) }
{
	m_is3D = true;
	m_tag = rCreateParams.m_tag;
}

bool CPickableObjectRuntimeVolume::IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const
{
	IHoloProjectorVolumeRenderNode* pRenderNode = GetRenderNode();
	if (pRenderNode == nullptr)
	{
		return false;
	}

	const SHoloProjectorVolumeParams& params = pRenderNode->GetParams();
	if (!params.m_entityPtr)
	{
		return false;
	}

	outResult = osEnd;

	AABB_tpl<double> localBounds(AABB_tpl<double>::RESET);
	if (params.m_bounds.min.x <= params.m_bounds.max.x)
	{
		localBounds.min = Vec3_tpl<double>(params.m_bounds.min);
		localBounds.max = Vec3_tpl<double>(params.m_bounds.max);
	}

	QuatTS_tpl<double> transform_ws;
	gEnv->pZoneSystem->GetTransform(transform_ws, pRenderNode->m_zHandle, WORLD_SPACE);
	const QuatTS_tpl<double> invTransform = transform_ws.GetInverted();
	outLineToPoint.m_calculatedLine.end = invTransform * osEnd;
	outLineToPoint.m_calculatedLine.start = invTransform * osStart;

	Vec3_tpl<double> intersectPoint0(0.0, 0.0, 0.0);
	Vec3_tpl<double> intersectPoint1(0.0, 0.0, 0.0);
	int intersectionType = 0;

	if (m_volumeType == static_cast<EHoloVolumeType>(1))
	{
		const Vec3_tpl<double> halfExtents = (localBounds.max - localBounds.min) * 0.5;
		const double radius = std::max(halfExtents.x, std::max(halfExtents.y, halfExtents.z));
		const Sphere_tpl<double> detectionSphere((localBounds.min + localBounds.max) * 0.5, radius);
		const Ray_tpl<double> ray(outLineToPoint.m_calculatedLine.start, outLineToPoint.m_calculatedLine.end - outLineToPoint.m_calculatedLine.start);
		intersectionType = Intersect::Ray_Sphere<double>(ray, detectionSphere, intersectPoint0, intersectPoint1);
		if (intersectionType == 0)
		{
			if ((ray.origin - detectionSphere.center).GetLengthSquared() >= detectionSphere.radius * detectionSphere.radius)
			{
				return false;
			}
			intersectionType = 4;
		}
	}
	else if (m_volumeType == static_cast<EHoloVolumeType>(2))
	{
		const uint8 hit0 = Intersect::Lineseg_AABB<double>(outLineToPoint.m_calculatedLine, localBounds, intersectPoint0);
		if (hit0 != 0)
		{
			const Lineseg_tpl<double> reversedLine(outLineToPoint.m_calculatedLine.end, outLineToPoint.m_calculatedLine.start);
			const uint8 hit1 = Intersect::Lineseg_AABB<double>(reversedLine, localBounds, intersectPoint1);
			if (hit1 == 1)
			{
				if (hit0 == 1)
				{
					intersectionType = 3;
				}
				else if (hit0 == 2)
				{
					intersectionType = 2;
				}
				else
				{
					CRY_ASSERT_MESSAGE(false, "[Cry_GeoIntersect] %s: Something has gone wrong - it has both intersected and not intersected", "Intersect::Lineseg_AABB_EntryExit");
					CRY_ASSERT_MESSAGE(false, "[Cry_GeoIntersect] %s: Something has gone wrong - inconsistent results", "Intersect::Lineseg_AABB_EntryExit");
					intersectionType = 4;
				}
			}
			else if (hit1 == 2)
			{
				if (hit0 == 1)
				{
					intersectionType = 1;
				}
				else if (hit0 == 2)
				{
					intersectionType = 4;
				}
				else
				{
					CRY_ASSERT_MESSAGE(false, "[Cry_GeoIntersect] %s: Something has gone wrong - it has both intersected and not intersected", "Intersect::Lineseg_AABB_EntryExit");
					CRY_ASSERT_MESSAGE(false, "[Cry_GeoIntersect] %s: Something has gone wrong - inconsistent results", "Intersect::Lineseg_AABB_EntryExit");
					intersectionType = 4;
				}
			}
			else
			{
				intersectionType = 4;
			}
		}
		else
		{
			intersectionType = 4;
		}
	}
	else
	{
		return false;
	}

	if (intersectionType == 1)
	{
		outLineToPoint.m_calculatedLine.start = intersectPoint0;
	}
	else if (intersectionType == 2)
	{
		outLineToPoint.m_calculatedLine.end = intersectPoint1;
	}
	else if (intersectionType == 3)
	{
		outLineToPoint.m_calculatedLine.start = intersectPoint0;
		outLineToPoint.m_calculatedLine.end = intersectPoint1;
	}

	IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
	outLineToPoint.m_UV = pInputFocusManager->GetLastCursorPos();
	return true;
}

void CPickableObjectRuntimeVolume::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	if (m_pCursorInteractor != nullptr && !m_pCursorInteractor->ShouldPerformInteractions())
	{
		return;
	}

	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->SendCursorEvent(cursorEvent);
	}

	if (m_pCursorInteractor != nullptr)
	{
		const unsigned int button = static_cast<unsigned int>(cursorEvent.m_button);
		const IEntityPtr userPtr = gEnv->pGame->GetClientActor();
		switch (cursorEvent.m_state)
		{
		case SPickableCursorEvent::eCursorPressed:
			m_pCursorInteractor->OnCursorDown(button, Vec2_tpl<float>(0.0f, 0.0f), userPtr, cursorEvent.m_isDoubleClick);
			break;
		case SPickableCursorEvent::eCursorReleased:
			m_pCursorInteractor->OnCursorUp(button, Vec2_tpl<float>(0.0f, 0.0f), userPtr);
			break;
		case SPickableCursorEvent::eWheel:
			m_pCursorInteractor->OnCursorWheel(cursorEvent.m_wheelDelta, userPtr);
			break;
		default:
			break;
		}
	}
}

bool CPickableObjectRuntimeVolume::TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult)
{
	if (m_pCursorInteractor != nullptr && !m_pCursorInteractor->ShouldPerformInteractions())
	{
		return false;
	}

	IPickableObject::SIntersectsLineResult outHitUV;
	if (!IntersectsLine(osStart, osEnd, outResult, outHitUV))
	{
		if (m_pCursorInteractor != nullptr)
		{
			m_pCursorInteractor->OnCursorLeave();
		}
		for (IPickableObject* pPicked : m_pickedObjects)
		{
			pPicked->ClearPoint();
		}
		m_pickedObjects.clear();
		return false;
	}

	m_pickableScratchStorage.clear();
	IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
	m_debugInfo.m_hitTick = pInputFocusManager->DebugGUI_GetMoveTick();
	m_debugInfo.m_hitPos = outHitUV.m_UV;

	if (m_pCursorInteractor != nullptr)
	{
		m_pCursorInteractor->OnCursorEnter();
	}

	return TracePointChildren(outHitUV.m_UV, m_pickableScratchStorage, true) && m_collisionType != EPickableCollision::Transparent;
}

Vec3_tpl<double> CPickableObjectRuntimeVolume::GetPosition() const
{
	IHoloProjectorVolumeRenderNode* pRenderNode = GetRenderNode();
	if (pRenderNode != nullptr)
	{
		QuatTS_tpl<double> transform_ws;
		gEnv->pZoneSystem->GetTransform(transform_ws, pRenderNode->m_zHandle, WORLD_SPACE);
		return transform_ws.t;
	}
	return m_pParent->GetViewCamera().GetPosition();
}

void CPickableObjectRuntimeVolume::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
	const bool isOver = (m_debugInfo.m_hitTick == pInputFocusManager->DebugGUI_GetMoveTick());
	rResult.m_isOver = isOver;
	if (isOver)
	{
		rResult.m_name.Format("UV=(%.3f:%.3f) Name: %s", m_debugInfo.m_hitPos.x, m_debugInfo.m_hitPos.y, "RuntimeVolumeRenderNode");
	}
	rResult.m_type = "RuntimeVolume";
	rResult.m_is3D = true;
	rResult.m_hasChildren2D = !m_childPickable.empty();
}

IHoloProjectorVolumeRenderNode* CPickableObjectRuntimeVolume::GetRenderNode() const
{
	if (!m_pRenderNodeEntity)
	{
		return nullptr;
	}

	SEntitySlotInfo slotInfo;
	if (!m_pRenderNodeEntity->GetSlotInfo(m_renderNodeSlot, slotInfo) || slotInfo.pChildRenderNode == nullptr)
	{
		return nullptr;
	}

	return static_cast<IHoloProjectorVolumeRenderNode*>(slotInfo.pChildRenderNode);
}

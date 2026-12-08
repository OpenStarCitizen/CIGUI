#include "StdAfx.h"
#include "PickableObjects/PickableObjectHoloVolume.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRoot.h"
#include <Cry3DEngine/IHoloProjectorVolumeRenderNode.h>
#include <Cry3DEngine/IRenderToTextureObject.h>
#include <CryEntitySystem/IZoneSystem.h>
#include <CryGame/IGame.h>
#include <CryMath/Cry_GeoIntersect.h>
#include <CryRenderer/CCamera.h>
#include <algorithm>

CPickableObjectHoloVolume::CPickableObjectHoloVolume(const SPickableCreate_HoloVolume& rParams)
	: m_pCursorInteractor(rParams.m_pCursorInteractor)
	, m_pRenderNodeEntity(rParams.m_pHoloVolumeRenderNodeEntity)
	, m_renderNodeSlot(rParams.m_renderNodeSlot)
	, m_holoVolumeType(rParams.m_holoVolumeType)
{
	m_debugInfo.m_hitTick = 0;
	m_is3D = true;
	m_tag = rParams.m_tag;
}

Vec3d CPickableObjectHoloVolume::GetPosition() const
{
	if (IHoloProjectorVolumeRenderNode* pRenderNode = GetRenderNode())
	{
		Vec3d pos;
		pRenderNode->GetPos(pos, WithinGroup);
		return pos;
	}
	return m_pParent->GetViewCamera().GetPosition();
}

bool CPickableObjectHoloVolume::IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const
{
	IHoloProjectorVolumeRenderNode* pRenderNode = GetRenderNode();
	if (pRenderNode == nullptr || !pRenderNode->GetParams().pLinkedSourceVolume)
	{
		return false;
	}
	outResult = wsEnd;
	const AABB& paramBounds = pRenderNode->GetParams().localBounds;
	AABB_tpl<double> localBounds(AABB_tpl<double>::RESET);
	if (paramBounds.min.x <= paramBounds.max.x)
	{
		localBounds.min = Vec3d(static_cast<double>(paramBounds.min.x), static_cast<double>(paramBounds.min.y), static_cast<double>(paramBounds.min.z));
		localBounds.max = Vec3d(static_cast<double>(paramBounds.max.x), static_cast<double>(paramBounds.max.y), static_cast<double>(paramBounds.max.z));
	}
	QuatTSd localTransform;
	gEnv->pZoneSystem->GetTransform(localTransform, pRenderNode->m_zHandle, ZoneSystem::WORLD_SPACE);
	const QuatTSd localInvTransform = localTransform.GetInverted();
	outLineToPoint.m_calculatedLine.start = localInvTransform * wsStart;
	outLineToPoint.m_calculatedLine.end = localInvTransform * wsEnd;
	Vec3d intersectPoint0(0.0, 0.0, 0.0);
	Vec3d intersectPoint1(0.0, 0.0, 0.0);
	uint8 hitResult = 0;
	const int volumeType = static_cast<int>(m_holoVolumeType);
	if (volumeType == 0 || volumeType == 1)
	{
		double radius = 0.0;
		if (!localBounds.IsReset())
		{
			const Vec3d halfExtents = (localBounds.max - localBounds.min) * 0.5;
			radius = std::max(halfExtents.x, std::max(halfExtents.y, halfExtents.z));
		}
		const Sphere_tpl<double> detectionSphere((localBounds.min + localBounds.max) * 0.5, radius);
		const Ray_tpl<double> ray(outLineToPoint.m_calculatedLine.start, outLineToPoint.m_calculatedLine.end - outLineToPoint.m_calculatedLine.start);
		hitResult = Intersect::Ray_Sphere(ray, detectionSphere, intersectPoint0, intersectPoint1);
		if (hitResult == 0)
		{
			if ((outLineToPoint.m_calculatedLine.start - detectionSphere.center).GetLengthSquared() < detectionSphere.radius * detectionSphere.radius)
			{
			}
		}
	}
	else if (volumeType == 2)
	{
		hitResult = Intersect::Lineseg_AABB_EntryExit(outLineToPoint.m_calculatedLine, localBounds, intersectPoint0, intersectPoint1);
	}
	else
	{
		return false;
	}
	if (hitResult == 0)
	{
		return false;
	}
	if (hitResult == 1)
	{
		outLineToPoint.m_calculatedLine.start = intersectPoint0;
		return true;
	}
	if (hitResult == 2)
	{
		outLineToPoint.m_calculatedLine.end = intersectPoint1;
		return true;
	}
	if (hitResult == 3)
	{
		outLineToPoint.m_calculatedLine.start = intersectPoint0;
		outLineToPoint.m_calculatedLine.end = intersectPoint1;
		return true;
	}
	return true;
}

bool CPickableObjectHoloVolume::TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult)
{
	if (m_pCursorInteractor != nullptr && !m_pCursorInteractor->ShouldPerformInteractions())
	{
		return false;
	}
	IHoloProjectorVolumeRenderNode* pRenderNode = GetRenderNode();
	IPickableObject::SIntersectsLineResult traceData;
	traceData.m_UV = Vec2(NAN, NAN);
	traceData.m_calculatedLine.start = Vec3d(NAN, NAN, NAN);
	traceData.m_calculatedLine.end = Vec3d(NAN, NAN, NAN);
	if (!IntersectsLine(osStart, osEnd, outResult, traceData))
	{
		if (m_pCursorInteractor != nullptr)
		{
			m_pCursorInteractor->OnCursorLeave();
		}
		return false;
	}
	m_debugInfo.m_hitTick = gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	m_pPickedObjects.clear();
	QuatTSd sourceTransform;
	gEnv->pZoneSystem->GetTransform(sourceTransform, pRenderNode->GetParams().pLinkedSourceVolume->GetZoneHandle(), ZoneSystem::WORLD_SPACE);
	const Lineseg_tpl<double> lineSeg(sourceTransform * traceData.m_calculatedLine.start, sourceTransform * traceData.m_calculatedLine.end);
	bool reservedFromRoot = false;
	if (IRenderToTextureObject* pRTTO = pRenderNode->GetRTTO())
	{
		if ((pRTTO->GetFlags() & 0x10) != 0)
		{
			if (CPickableObjectRoot* pRoot = static_cast<CPickableObjectRoot*>(g_pCIGUI->GetInputFocusManager()->GetRootPickableObject()))
			{
				pRoot->m_isHolographicPass = true;
				std::vector<IPickableObject*> redirectedPickableScratchStorage;
				if (pRoot->TraceLineImpl(lineSeg.start, lineSeg.end, outResult, redirectedPickableScratchStorage) && !redirectedPickableScratchStorage.empty())
				{
					reservedFromRoot = true;
					m_pPickedObjects.reserve(m_childPickable.size() + redirectedPickableScratchStorage.size());
					for (IPickableObject* pRedirected : redirectedPickableScratchStorage)
					{
						m_pPickedObjects.push_back(pRedirected);
					}
				}
			}
		}
	}
	if (!reservedFromRoot)
	{
		m_pPickedObjects.reserve(m_childPickable.size());
	}
	SortPickables(m_childPickable, lineSeg.start);
	for (IPickableObject* pChild : m_childPickable)
	{
		bool block = false;
		const bool hit = pChild->TraceLine(lineSeg.start, lineSeg.end, outResult);
		if (hit || pChild->GetHasPickedObjects())
		{
			m_pPickedObjects.push_back(pChild);
			const EPickableCollision collision = pChild->GetCollisionType();
			if (collision == EPickableCollision::Cutout)
			{
				block = pChild->ChildHasBlockable();
			}
			else
			{
				block = (collision == EPickableCollision::Opaque);
			}
		}
		if (hit && block)
		{
			break;
		}
	}
	if (m_pCursorInteractor != nullptr)
	{
		m_pCursorInteractor->OnCursorEnter();
	}
	return true;
}

void CPickableObjectHoloVolume::AddChild(IPickableObject* pPickable)
{
	if (m_childPickable.empty())
	{
		CPickableObjectBase::SetParent(g_pCIGUI->GetInputFocusManager()->GetRootPickableObject());
	}
	if (std::find(m_childPickable.begin(), m_childPickable.end(), pPickable) == m_childPickable.end())
	{
		m_childPickable.push_back(pPickable);
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : already added", "CPickableObjectHoloVolume::AddChild");
	}
}

void CPickableObjectHoloVolume::RemoveChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr)
	{
		std::list<IPickableObject*>::iterator childIt = std::find(m_childPickable.begin(), m_childPickable.end(), pPickable);
		if (childIt != m_childPickable.end())
		{
			m_childPickable.erase(childIt);
		}
		std::vector<IPickableObject*>::iterator holoPickedIt = std::find(m_pPickedObjects.begin(), m_pPickedObjects.end(), pPickable);
		if (holoPickedIt != m_pPickedObjects.end())
		{
			m_pPickedObjects.erase(holoPickedIt);
		}
		std::vector<IPickableObject*>::iterator basePickedIt = std::find(m_pickedObjects.begin(), m_pickedObjects.end(), pPickable);
		if (basePickedIt != m_pickedObjects.end())
		{
			m_pickedObjects.erase(basePickedIt);
		}
		if (m_childPickable.empty())
		{
			CPickableObjectBase::SetParent(nullptr);
		}
	}
}

void CPickableObjectHoloVolume::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_type = "HoloVolume";
	rResult.m_is3D = true;
	rResult.m_hasChildren3D = !m_childPickable.empty();
	rResult.m_isOver = m_debugInfo.m_hitTick == gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	rResult.m_name = "RenderNode";
}

void CPickableObjectHoloVolume::DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const
{
	if (is3D)
	{
		for (const IPickableObject* pChild : m_childPickable)
		{
			cb(*pChild);
		}
	}
}

bool CPickableObjectHoloVolume::ChildHasBlockable() const
{
	for (const IPickableObject* pChild : m_childPickable)
	{
		const EPickableCollision collision = pChild->GetCollisionType();
		if (collision == EPickableCollision::Cutout || collision == EPickableCollision::Opaque)
		{
			return true;
		}
	}
	return false;
}

void CPickableObjectHoloVolume::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	if (m_pCursorInteractor != nullptr && !m_pCursorInteractor->ShouldPerformInteractions())
	{
		return;
	}
	bool blocked = false;
	for (IPickableObject* pPicked : m_pPickedObjects)
	{
		pPicked->SendCursorEvent(cursorEvent);
		blocked |= pPicked->ShouldBlockCursor();
	}
	if (m_pCursorInteractor != nullptr && !blocked)
	{
		const int button = static_cast<int>(cursorEvent.m_button);
		const IEntityPtr userPtr = gEnv->pGame->GetClientActor();
		switch (cursorEvent.m_state)
		{
		case SPickableCursorEvent::eCursorPressed:
			m_pCursorInteractor->OnCursorDown(button, Vec2(0.0f, 0.0f), userPtr, cursorEvent.m_isDoubleClick);
			break;
		case SPickableCursorEvent::eCursorReleased:
			m_pCursorInteractor->OnCursorUp(button, Vec2(0.0f, 0.0f), userPtr);
			break;
		case SPickableCursorEvent::eWheel:
			m_pCursorInteractor->OnCursorWheel(cursorEvent.m_wheelDelta, userPtr);
			break;
		default:
			break;
		}
	}
}

IPickableObject* CPickableObjectHoloVolume::GetPickedObjectToRotate()
{
	for (IPickableObject* pPicked : m_pPickedObjects)
	{
		if (IPickableObject* pRotateTarget = pPicked->GetPickedObjectToRotate())
		{
			return pRotateTarget;
		}
	}
	return nullptr;
}

IHoloProjectorVolumeRenderNode* CPickableObjectHoloVolume::GetRenderNode() const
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

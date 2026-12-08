#include "StdAfx.h"
#include "PickableObjects/PickableObjectBase.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <algorithm>
#include <cmath>
#include <utility>

CPickableObjectBase::CPickableObjectBase()
	: m_priority(0)
	, m_is3D(false)
	, m_isPickedThroughHoloVolume(false)
	, m_radialTransformOffset(0.0f)
	, m_stateAccess("m_stateAccess")
	, m_pParent(nullptr)
{
}

bool CPickableObjectBase::TracePointChildren(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, bool unpickClearPoint)
{
	bool hit = false;
	outIntersection.reserve(m_childPickable.size());
	for (IPickableObject* pChild : m_childPickable)
	{
		bool childHit = false;
		if ((!IsHeld() || pChild->IsHeld()) && pChild->TracePoint(uvPos))
		{
			hit = true;
			childHit = true;
		}
		else if (!pChild->GetHasPickedObjects())
		{
			continue;
		}
		outIntersection.push_back(pChild);
		if (childHit)
		{
			const EPickableCollision collision = pChild->GetCollisionType();
			if (collision == EPickableCollision::Opaque || (collision == EPickableCollision::Cutout && pChild->ChildHasBlockable()))
			{
				break;
			}
		}
	}
	UpdatePickedObjects(m_pickedObjects, outIntersection, unpickClearPoint);
	return hit;
}

const Color_tpl<float> CPickableObjectBase::DebugGUI_GetTextColor(DebugGuiUser::SPickableObject_Info& rResult) const
{
	const float rgb = rResult.m_isOver ? 1.0f : 0.502f;
	return Color_tpl<float>(rgb, rgb, rgb, 1.0f);
}

void CPickableObjectBase::UpdatePickedObjects(std::vector<IPickableObject*>& rPickedObjects, std::vector<IPickableObject*>& rNewPickedObjects, bool unpickedClearPoint)
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	for (IPickableObject* pOld : rPickedObjects)
	{
		if (unpickedClearPoint && std::find(rNewPickedObjects.begin(), rNewPickedObjects.end(), pOld) == rNewPickedObjects.end())
		{
			pOld->ClearPoint();
		}
	}
	rNewPickedObjects.shrink_to_fit();
	if (&rPickedObjects != &rNewPickedObjects)
	{
		std::swap(rPickedObjects, rNewPickedObjects);
	}
	rNewPickedObjects.clear();
}

CPickableObjectBase::~CPickableObjectBase()
{
	if (IInputFocusManager* pFocusManager = g_pCIGUI->GetInputFocusManager())
	{
		pFocusManager->ClearSelectedPickable(this);
	}
	SetParent(nullptr);
}

bool CPickableObjectBase::IsHeld() const
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	return !m_pickedObjects.empty() && m_pickedObjects.back()->IsHeld();
}

ECursor CPickableObjectBase::GetCursor() const
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	if (m_pickedObjects.empty())
	{
		return static_cast<ECursor>(120);
	}
	return m_pickedObjects.back()->GetCursor();
}

void CPickableObjectBase::ClearCursorDown()
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	for (IPickableObject* pChild : m_childPickable)
	{
		pChild->ClearCursorDown();
	}
}

const STag& CPickableObjectBase::GetTag() const
{
	return m_tag;
}

int CPickableObjectBase::GetPriority2D() const
{
	return m_priority;
}

bool CPickableObjectBase::GetHasPickedObjects() const
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	return !m_pickedObjects.empty();
}

IPickableObject* CPickableObjectBase::GetPickedObjectToRotate()
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		if (IPickableObject* pRotateTarget = pPicked->GetPickedObjectToRotate())
		{
			return pRotateTarget;
		}
	}
	return nullptr;
}

void CPickableObjectBase::SetParent(IPickableObject* pParent)
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	if (m_pParent != pParent)
	{
		if (m_pParent != nullptr)
		{
			m_pParent->RemoveChild(this);
		}
		m_pParent = pParent;
		if (m_pParent != nullptr)
		{
			m_pParent->AddChild(this);
		}
	}
}

void CPickableObjectBase::SortPickables(std::list<IPickableObject*>& rPickables, const Vec3_tpl<double>& sortOrigin)
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	if (rPickables.size() > 1)
	{
		std::vector<std::pair<double, IPickableObject*>, TempAllocator<std::pair<double, IPickableObject*>>> sorted;
		for (IPickableObject* pPickable : rPickables)
		{
			const Vec3d pos = pPickable->GetPosition();
			const double distSq = (sortOrigin - pos).GetLengthSquared();
			sorted.emplace_back(distSq, pPickable);
		}
		std::sort(
			sorted.begin(),
			sorted.end(),
			[](const std::pair<double, IPickableObject*>& a, const std::pair<double, IPickableObject*>& b) -> bool
			{
				return a.first < b.first;
			});
		rPickables.clear();
		for (const std::pair<double, IPickableObject*>& entry : sorted)
		{
			rPickables.push_back(entry.second);
		}
	}
}

bool CPickableObjectBase::HasHoverFriction(Vec3_tpl<float>& rOUT_elementSize, bool& rOUT_bHoverStateEnabled) const
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	for (std::vector<IPickableObject*>::const_reverse_iterator it = m_pickedObjects.rbegin(); it != m_pickedObjects.rend(); ++it)
	{
		IPickableObject* pPicked = *it;
		if (pPicked->CanInteractWith() && pPicked->HasHoverFriction(rOUT_elementSize, rOUT_bHoverStateEnabled))
		{
			return true;
		}
	}
	return false;
}

Vec3_tpl<double> CPickableObjectBase::GetLastIntersect() const
{
	return Vec3_tpl<double>(0.0, 0.0, 0.0);
}

Vec3_tpl<double> CPickableObjectBase::GetPosition() const
{
	return Vec3_tpl<double>(0.0, 0.0, 0.0);
}

Vec3_tpl<double> CPickableObjectBase::TransformGrabPoint(const Vec3_tpl<double>& newGrabPoint) const
{
	return Vec3_tpl<double>(0.0, 0.0, 0.0);
}

void CPickableObjectBase::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	CAutoExclusiveAccessCheck autoLock(m_stateAccess, false);
	for (IPickableObject* pChild : m_childPickable)
	{
		pChild->GetNavigableElements(rOUT_elements);
	}
}

IEntityPtr CPickableObjectBase::GetEntityHost() const
{
	return IEntityPtr();
}

Vec3_tpl<double> CPickableObjectBase::OnTransformObjectPosition(Vec3_tpl<double> objectPosition) const
{
	return objectPosition;
}

Vec3_tpl<double> CPickableObjectBase::TransformObjectPosition3D(Vec3_tpl<double> objectPosition) const
{
	return TransformObjectPosition(objectPosition);
}

void CPickableObjectBase::UpdateRadialTransformOffset(float newOffset, bool updateParent)
{
	m_radialTransformOffset = newOffset;
	if (updateParent && m_pParent != nullptr)
	{
		m_pParent->UpdateRadialTransformOffset(newOffset, false);
	}
}

Vec3_tpl<double> CPickableObjectBase::TransformObjectPosition(Vec3_tpl<double> objectPosition) const
{
	const Vec3_tpl<double> transformedPos = OnTransformObjectPosition(objectPosition);
	if (m_pParent != nullptr)
	{
		return m_is3D ? m_pParent->TransformObjectPosition3D(transformedPos) : m_pParent->TransformObjectPosition(transformedPos);
	}
	CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s PickableBaseObject has no parent, but is attempting to transform an Object Position. Something has gone very wrong", "CPickableObjectBase::TransformObjectPosition");
	return Vec3_tpl<double>(0.0, 0.0, 0.0);
}

void CPickableObjectBase::GetPointIntersectionRecursive(const Vec2_tpl<float>& point, std::vector<SPickableIntersection>& outPickablesUnderMouse) const
{
	IPickableObject::SIntersectsPointResult lineTrace;
	lineTrace.m_traceStart = Vec3d(NAN, NAN, NAN);
	lineTrace.m_traceEnd = Vec3d(NAN, NAN, NAN);
	std::vector<IPickableObject*> unused;
	if (IntersectsPoint(point, unused, lineTrace))
	{
		outPickablesUnderMouse.emplace_back(point, this);
		for (IPickableObject* pChild : m_childPickable)
		{
			pChild->GetPointIntersectionRecursive(point, outPickablesUnderMouse);
			pChild->GetLineIntersectionRecursive(lineTrace.m_traceStart, lineTrace.m_traceEnd, outPickablesUnderMouse);
		}
	}
}

void CPickableObjectBase::GetLineIntersectionRecursive(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, std::vector<SPickableIntersection>& outPickablesUnderMouse) const
{
	Vec3d unusedPos(NAN, NAN, NAN);
	IPickableObject::SIntersectsLineResult lineTrace;
	lineTrace.m_calculatedLine.start = Vec3d(NAN, NAN, NAN);
	lineTrace.m_calculatedLine.end = Vec3d(NAN, NAN, NAN);
	lineTrace.m_UV = Vec2(NAN, NAN);
	if (IntersectsLine(wsStart, wsEnd, unusedPos, lineTrace))
	{
		outPickablesUnderMouse.emplace_back(lineTrace.m_UV, this);
		for (IPickableObject* pChild : m_childPickable)
		{
			pChild->GetPointIntersectionRecursive(lineTrace.m_UV, outPickablesUnderMouse);
			pChild->GetLineIntersectionRecursive(wsStart, wsEnd, outPickablesUnderMouse);
		}
	}
}

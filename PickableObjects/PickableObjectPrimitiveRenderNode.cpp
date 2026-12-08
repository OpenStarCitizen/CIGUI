#include "StdAfx.h"
#include "PickableObjects/PickableObjectPrimitiveRenderNode.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include <ICIGUI/IPrimitiveRenderNode.h>
#include <CryMath/Cry_GeoIntersect.h>
#include <algorithm>

CPickableObjectPrimitiveRenderNode::CPickableObjectPrimitiveRenderNode(const IPrimitiveRenderNode* rRenderNode, IEntityPtr hostPtr)
	: m_rRenderNode(rRenderNode)
	, m_hostPtr(hostPtr)
{
	m_debugInfo.m_hitTick = 0;
	m_is3D = true;
}

void CPickableObjectPrimitiveRenderNode::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->SendCursorEvent(cursorEvent);
	}
}

void CPickableObjectPrimitiveRenderNode::ClearPoint()
{
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->ClearPoint();
	}
	m_pickedObjects.clear();
}

IPickableObject* CPickableObjectPrimitiveRenderNode::GetPickedObjectToRotate()
{
	if (m_pickedObjects.empty())
	{
		return nullptr;
	}
	return m_pickedObjects.back()->GetPickedObjectToRotate();
}

bool CPickableObjectPrimitiveRenderNode::IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const
{
	if (m_childPickable.empty())
	{
		return false;
	}
	AABB_tpl<double> aabb;
	m_rRenderNode->GetBBox(aabb);
	const Vec3d dir = wsEnd - wsStart;
	const Ray_tpl<double> ray(wsStart, dir.GetNormalizedSafe());
	return Intersect::Ray_AABB(ray, aabb, outResult) != 0;
}

bool CPickableObjectPrimitiveRenderNode::TraceLineChildren(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult, std::vector<IPickableObject*>& outIntersection)
{
	const QuatTSd qtsWorldToObject = m_rRenderNode->GetWorldTM();
	const QuatTSd qtsInv = qtsWorldToObject.GetInverted();
	const Vec3d lsStart = qtsInv * osStart;
	Vec3d currentlsEnd = qtsInv * osEnd;
	SortPickables(m_childPickable, lsStart);
	bool hit = false;
	const bool wasHeld = CPickableObjectBase::IsHeld();
	outIntersection.reserve(m_childPickable.size());
	for (IPickableObject* pChild : m_childPickable)
	{
		bool block = false;
		Vec3d resultPos = currentlsEnd;
		const bool childHit = (!wasHeld || pChild->IsHeld()) && pChild->TraceLine(lsStart, currentlsEnd, resultPos);
		hit |= childHit;
		if (hit || pChild->GetHasPickedObjects())
		{
			currentlsEnd = resultPos;
			outIntersection.push_back(pChild);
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
		if (childHit && block)
		{
			break;
		}
	}
	CPickableObjectBase::UpdatePickedObjects(m_pickedObjects, outIntersection, true);
	outResult = qtsWorldToObject * currentlsEnd;
	return hit;
}

bool CPickableObjectPrimitiveRenderNode::TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult)
{
	if (m_childPickable.empty())
	{
		UpdatePickedObjects(m_pickedObjects, m_pickableScratchStorage, true);
		return false;
	}
	AABB_tpl<double> aabb;
	m_rRenderNode->GetBBox(aabb);
	const Vec3d dir = osEnd - osStart;
	const Ray_tpl<double> ray(osStart, dir.GetNormalizedSafe());
	if (Intersect::Ray_AABB(ray, aabb, outResult) == 0)
	{
		UpdatePickedObjects(m_pickedObjects, m_pickableScratchStorage, true);
		return false;
	}
	m_debugInfo.m_hitTick = gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	return TraceLineChildren(osStart, osEnd, outResult, m_pickableScratchStorage);
}

Vec3d CPickableObjectPrimitiveRenderNode::GetPosition() const
{
	return m_rRenderNode->GetWorldTM().t;
}

void CPickableObjectPrimitiveRenderNode::AddChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr && pPickable->Is3D())
	{
		if (std::find(m_childPickable.begin(), m_childPickable.end(), pPickable) == m_childPickable.end())
		{
			m_childPickable.push_back(pPickable);
		}
		else
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : already added", "CPickableObjectPrimitiveRenderNode::AddChild");
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : bad object parameter", "CPickableObjectPrimitiveRenderNode::AddChild");
	}
}

void CPickableObjectPrimitiveRenderNode::RemoveChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr)
	{
		std::list<IPickableObject*>::iterator childIt = std::find(m_childPickable.begin(), m_childPickable.end(), pPickable);
		if (childIt != m_childPickable.end())
		{
			m_childPickable.erase(childIt);
		}
		else
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : already added", "CPickableObjectPrimitiveRenderNode::RemoveChild");
		}
		std::vector<IPickableObject*>::iterator pickedIt = std::find(m_pickedObjects.begin(), m_pickedObjects.end(), pPickable);
		if (pickedIt != m_pickedObjects.end())
		{
			m_pickedObjects.erase(pickedIt);
			pPickable->ClearPoint();
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : bad object parameter", "CPickableObjectPrimitiveRenderNode::RemoveChild");
	}
}

bool CPickableObjectPrimitiveRenderNode::ChildHasBlockable() const
{
	for (IPickableObject* pChild : m_childPickable)
	{
		if (pChild->GetCollisionType() == EPickableCollision::Cutout || pChild->ChildHasBlockable())
		{
			return true;
		}
	}
	return false;
}

bool CPickableObjectPrimitiveRenderNode::HasChildren() const
{
	return !m_childPickable.empty();
}

void CPickableObjectPrimitiveRenderNode::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_isOver = m_debugInfo.m_hitTick == gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	AABB_tpl<double> aabb;
	m_rRenderNode->GetBBox(aabb);
	rResult.m_name.Format("Prims=(%d)", m_rRenderNode->GetPrimCount());
	rResult.m_type.Format("RenderNode %3.1f:%3.1f:%3.1f %3.1f:%3.1f:%3.1f", aabb.min.x, aabb.min.y, aabb.min.z, aabb.max.x, aabb.max.y, aabb.max.z);
	rResult.m_is3D = true;
	rResult.m_hasChildren3D = !m_childPickable.empty();
}

void CPickableObjectPrimitiveRenderNode::DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const
{
	for (const IPickableObject* pChild : m_childPickable)
	{
		cb(*pChild);
	}
}

bool CPickableObjectPrimitiveRenderNode::IsHolographic() const
{
	return (m_rRenderNode->m_dwRndFlags & 0x10000000) != 0;
}

void CPickableObjectPrimitiveRenderNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	std::vector<SNavigableElement> tempElements;
	CPickableObjectBase::GetNavigableElements(tempElements);
	rOUT_elements.reserve(rOUT_elements.size() + tempElements.size());
	const QuatTSd worldTM = m_rRenderNode->GetWorldTM();
	for (const SNavigableElement& element : tempElements)
	{
		const Vec3d worldPos = worldTM * element.m_position;
		rOUT_elements.emplace_back(worldPos, element.m_node);
	}
}

Vec3d CPickableObjectPrimitiveRenderNode::OnTransformObjectPosition(Vec3d objectPosition) const
{
	return m_rRenderNode->GetWorldTM() * objectPosition;
}

IEntityPtr CPickableObjectPrimitiveRenderNode::GetEntityHost() const
{
	return m_hostPtr;
}

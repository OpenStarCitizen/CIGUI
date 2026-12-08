#include "StdAfx.h"
#include "PickableObjects/PickableObjectBase3D.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include <algorithm>

CPickableObjectBase3D::~CPickableObjectBase3D()
{
	while (!m_childPickable.empty())
	{
		m_childPickable.front()->SetParent(nullptr);
	}
}

void CPickableObjectBase3D::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->SendCursorEvent(cursorEvent);
	}
}

EPickableSolid CPickableObjectBase3D::GetInteractionRayType() const
{
	return m_solidType;
}

IPickableObject* CPickableObjectBase3D::GetPickedObjectToRotate()
{
	if (m_pickedObjects.empty())
	{
		return nullptr;
	}
	return m_pickedObjects.back()->GetPickedObjectToRotate();
}

EPickableCollision CPickableObjectBase3D::GetCollisionType() const
{
	return m_collisionType;
}

void CPickableObjectBase3D::DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const
{
	if (!is3D)
	{
		for (const IPickableObject* pChild : m_childPickable)
		{
			cb(*pChild);
		}
	}
}

void CPickableObjectBase3D::AddChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr && !pPickable->Is3D())
	{
		if (m_linkToRoot && m_childPickable.empty())
		{
			SetParent(g_pCIGUI->GetInputFocusManager()->GetRootPickableObject());
		}
		const int priority = pPickable->GetPriority2D();
		std::list<IPickableObject*>::iterator it = m_childPickable.begin();
		for (; it != m_childPickable.end(); ++it)
		{
			if (priority <= (*it)->GetPriority2D())
			{
				break;
			}
		}
		m_childPickable.insert(it, pPickable);
	}
}

void CPickableObjectBase3D::RemoveChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr)
	{
		std::list<IPickableObject*>::iterator childIt = std::find(m_childPickable.begin(), m_childPickable.end(), pPickable);
		if (childIt != m_childPickable.end())
		{
			m_childPickable.erase(childIt);
		}
		std::vector<IPickableObject*>::iterator pickedIt = std::find(m_pickedObjects.begin(), m_pickedObjects.end(), pPickable);
		if (pickedIt != m_pickedObjects.end())
		{
			m_pickedObjects.erase(pickedIt);
		}
		if (m_linkToRoot && m_childPickable.empty())
		{
			SetParent(nullptr);
		}
	}
}

bool CPickableObjectBase3D::ChildHasBlockable() const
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

void CPickableObjectBase3D::ClearPoint()
{
	ClearPickedObject();
}

void CPickableObjectBase3D::ClearPickedObject()
{
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->ClearPoint();
	}
	m_pickedObjects.clear();
}

#include "StdAfx.h"
#include "PickableObjects/PickableObjectAspectConstraint.h"
#include <CryRenderer/IRenderer.h>
#include <algorithm>

CPickableObjectAspectConstraint::CPickableObjectAspectConstraint(const char* debugName)
	: m_contentAspect(1.0f)
	, m_sourceAspect(1.0f)
{
	m_matTransform.SetIdentity();
	m_debugInfo.m_cursorPos = Vec2(0.0f, 0.0f);
	m_debugInfo.m_name = debugName;
}

void CPickableObjectAspectConstraint::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->SendCursorEvent(cursorEvent);
	}
}

bool CPickableObjectAspectConstraint::IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	const Vec3 transformed = m_matTransform.TransformPoint(Vec3(uvPos.x, uvPos.y, 0.0f));
	const Vec2 correctedPos(transformed.x, transformed.y);
	for (IPickableObject* pChild : m_childPickable)
	{
		if ((!IsHeld() || pChild->IsHeld()) && pChild->TracePoint(correctedPos))
		{
			return true;
		}
	}
	return false;
}

bool CPickableObjectAspectConstraint::TracePoint(const Vec2& uvPos)
{
	const Vec3 transformed = m_matTransform.TransformPoint(Vec3(uvPos.x, uvPos.y, 0.0f));
	const Vec2 correctedPos(transformed.x, transformed.y);
	const float displayWidth = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
	const float displayHeight = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
	m_sourceAspect = (displayHeight > 0.0f) ? (displayWidth / displayHeight) : 1.0f;
	m_matTransform.SetIdentity();
	if (m_contentAspect > 0.0f)
	{
	}
	m_debugInfo.m_cursorPos = correctedPos;
	return TracePointChildren(correctedPos, m_pickableScratchStorage, true);
}

void CPickableObjectAspectConstraint::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_name.Format("%d %s Cursor=(%.3f:%.3f)", m_priority, m_debugInfo.m_name.c_str(), m_debugInfo.m_cursorPos.x, m_debugInfo.m_cursorPos.y);
	rResult.m_type = "AspectConstraint";
	rResult.m_name.Format("%d", m_priority);
	rResult.m_hasChildren2D = !m_childPickable.empty();
	rResult.m_isOver = !m_pickedObjects.empty();
}

void CPickableObjectAspectConstraint::DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const
{
	if (!is3D)
	{
		for (const IPickableObject* pChild : m_childPickable)
		{
			cb(*pChild);
		}
	}
}

void CPickableObjectAspectConstraint::SetParams(float contentAspect, int priority)
{
	m_contentAspect = contentAspect;
	m_priority = priority;
}

void CPickableObjectAspectConstraint::AddChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr && !pPickable->Is3D())
	{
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
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : bad object parameter", "CPickableObjectAspectConstraint::AddChild");
	}
}

void CPickableObjectAspectConstraint::RemoveChild(IPickableObject* pPickable)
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
}

void CPickableObjectAspectConstraint::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	std::vector<SNavigableElement> tempElements;
	CPickableObjectBase::GetNavigableElements(tempElements);
	rOUT_elements.reserve(rOUT_elements.size() + tempElements.size());
	const Matrix34 invMat = m_matTransform.GetInverted();
	(void)invMat;
	for (const SNavigableElement& element : tempElements)
	{
		Vec3 pos(static_cast<float>(element.m_position.x), static_cast<float>(element.m_position.y), static_cast<float>(element.m_position.z));
		rOUT_elements.emplace_back(pos, element.m_node);
	}
}

Vec3d CPickableObjectAspectConstraint::OnTransformObjectPosition(Vec3d objectPosition) const
{
	const Matrix34 invMat = m_matTransform.GetInverted();
	(void)invMat;
	const Matrix34 identityMat(IDENTITY);
	const Vec3 transformed = identityMat.TransformVector(Vec3(static_cast<float>(objectPosition.x), static_cast<float>(objectPosition.y), static_cast<float>(objectPosition.z)));
	return Vec3d(static_cast<double>(transformed.x), static_cast<double>(transformed.y), static_cast<double>(transformed.z));
}

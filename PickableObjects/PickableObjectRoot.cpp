#include "StdAfx.h"
#include "PickableObjects/PickableObjectRoot.h"

#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include "PickableObjects/PickableObjectRoot.h"

#include <algorithm>
#include <cfloat>
#include <cmath>

ECursor CPickableObjectRoot::GetCursor() const
{
	ECursor result = static_cast<ECursor>(120);
	if (m_pLeftClickedObject != nullptr)
	{
		result = m_pLeftClickedObject->GetCursor();
	}
	if (m_pRightClickedObject != nullptr)
	{
		result = m_pRightClickedObject->GetCursor();
	}
	if (m_pGrabbedObject != nullptr)
	{
		result = m_pGrabbedObject->GetCursor();
	}
	if (static_cast<int>(result) == 120)
	{
		return CPickableObjectBase::GetCursor();
	}
	return result;
}

void CPickableObjectRoot::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);

	IPickableObject* pFirstPicked = m_pickedObjects.empty() ? nullptr : m_pickedObjects.front();
	IPickableObject* pLastPicked = m_pickedObjects.empty() ? nullptr : m_pickedObjects.back();
	bool bSendToPicked = true;

	if (cursorEvent.m_state == SPickableCursorEvent::eCursorPressed && !cursorEvent.m_isDoubleClick)
	{
		if (cursorEvent.m_button == SPickableCursorEvent::eLeft)
		{
			if (m_pLeftClickedObject != nullptr)
			{
				m_pLeftClickedObject->ClearCursorDown();
			}
			m_pLeftClickedObject = pLastPicked;
			m_grabMode = eGM_Rotation;
			if (m_pGrabbedObject != nullptr)
			{
				m_pGrabbedObject->StartStopPanning(false);
			}
			if (pFirstPicked != nullptr)
			{
				m_pGrabbedObject = pFirstPicked->GetPickedObjectToRotate();
				if (m_pGrabbedObject != nullptr)
				{
					m_pGrabbedObject->StartStopRotating(true);
				}
			}
			else
			{
				m_pGrabbedObject = nullptr;
			}
		}
		else if (cursorEvent.m_button == SPickableCursorEvent::eRight)
		{
			if (m_pRightClickedObject != nullptr)
			{
				m_pRightClickedObject->ClearCursorDown();
			}
			m_pRightClickedObject = pLastPicked;
			m_grabMode = eGM_Pan;
			if (m_pGrabbedObject != nullptr)
			{
				m_pGrabbedObject->StartStopRotating(false);
			}
			if (pFirstPicked != nullptr)
			{
				m_pGrabbedObject = pFirstPicked->GetPickedObjectToRotate();
				if (m_pGrabbedObject != nullptr)
				{
					m_pGrabbedObject->StartStopPanning(true);
				}
			}
			else
			{
				m_pGrabbedObject = nullptr;
			}
		}
	}
	else if (cursorEvent.m_state != SPickableCursorEvent::eCursorReleased && !cursorEvent.m_isDoubleClick)
	{
		if (cursorEvent.m_state == SPickableCursorEvent::eWheel)
		{
			if (m_pGrabbedObject != nullptr)
			{
				m_pGrabbedObject->StartStopZooming(false);
			}
			if (pFirstPicked != nullptr)
			{
				m_pGrabbedObject = pFirstPicked->GetPickedObjectToRotate();
				if (m_pGrabbedObject != nullptr)
				{
					m_pGrabbedObject->StartStopZooming(true);
				}
			}
			else
			{
				m_pGrabbedObject = nullptr;
			}
		}
	}
	else
	{
		if (pFirstPicked != nullptr)
		{
			IPickableObject* pRotateTarget = pFirstPicked->GetPickedObjectToRotate();
			if (pRotateTarget != nullptr)
			{
				if (cursorEvent.m_button == SPickableCursorEvent::eLeft)
				{
					if (m_pRightClickedObject == pLastPicked && pRotateTarget != m_pGrabbedObject)
					{
						m_pGrabbedObject = pRotateTarget;
					}
					if (m_pGrabbedObject != nullptr)
					{
						bSendToPicked = !m_pGrabbedObject->IsGrabActive();
					}
					m_pRightClickedObject = nullptr;
				}
				else if (cursorEvent.m_button == SPickableCursorEvent::eRight)
				{
					if (m_pLeftClickedObject == pLastPicked && pRotateTarget != m_pGrabbedObject)
					{
						m_pGrabbedObject = pRotateTarget;
					}
					if (m_pGrabbedObject != nullptr)
					{
						bSendToPicked = !m_pGrabbedObject->IsGrabActive();
						m_pGrabbedObject->SetSelectedForRotation(false);
					}
					m_pLeftClickedObject = nullptr;
					if (m_pGrabbedObject != nullptr && cursorEvent.m_isDoubleClick)
					{
						m_pGrabbedObject->SetRotationFocusToPickedChild();
					}
				}
			}
		}

		if (m_pGrabbedObject != nullptr)
		{
			if (cursorEvent.m_button == SPickableCursorEvent::eLeft)
			{
				m_pGrabbedObject->StartStopRotating(false);
			}
			else if (cursorEvent.m_button == SPickableCursorEvent::eRight)
			{
				m_pGrabbedObject->StartStopPanning(false);
			}
		}
	}

	if (bSendToPicked)
	{
		for (IPickableObject* pPicked : m_pickedObjects)
		{
			pPicked->SendCursorEvent(cursorEvent);
		}
	}
}

void CPickableObjectRoot::AddChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_listLock);

		if (pPickable->Is3D())
		{
			m_pickables3D.push_back(pPickable);
		}
		else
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
	}
}

void CPickableObjectRoot::RemoveChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_listLock);

		std::list<IPickableObject*>::iterator itChild = std::find(m_childPickable.begin(), m_childPickable.end(), pPickable);
		if (itChild != m_childPickable.end())
		{
			m_childPickable.erase(itChild);
		}

		std::list<IPickableObject*>::iterator it3D = std::find(m_pickables3D.begin(), m_pickables3D.end(), pPickable);
		if (it3D != m_pickables3D.end())
		{
			m_pickables3D.erase(it3D);
		}

		std::vector<IPickableObject*>::iterator itPicked = std::find(m_pickedObjects.begin(), m_pickedObjects.end(), pPickable);
		if (itPicked != m_pickedObjects.end())
		{
			m_pickedObjects.erase(itPicked);
			pPickable->ClearPoint();
		}

		if (m_pGrabbedObject == pPickable)
		{
			m_pGrabbedObject->SetSelectedForRotation(false);
			m_pGrabbedObject = nullptr;
		}
		if (m_pLeftClickedObject == pPickable)
		{
			m_pLeftClickedObject = nullptr;
		}
		if (m_pRightClickedObject == pPickable)
		{
			m_pRightClickedObject = nullptr;
		}
	}
}

bool CPickableObjectRoot::IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	CAutoExclusiveAccessCheck accessCheck(m_stateAccess, false);
	const bool bIsHeld = IsHeld();
	for (IPickableObject* pChild : m_childPickable)
	{
		if ((!bIsHeld || pChild->IsHeld()) && pChild->IntersectsPoint(uvPos, outIntersection, outPointToRay))
		{
			return true;
		}
	}
	return false;
}

bool CPickableObjectRoot::TracePoint(const Vec2_tpl<float>& uvPos)
{
	m_debugInfo.m_uvPos = uvPos;

	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	m_pickableScratchStorage.reserve(m_childPickable.size());

	bool bHit = false;
	const bool bIsHeld = IsHeld();
	for (IPickableObject* pChild : m_childPickable)
	{
		bool bChildHit = false;
		if ((!bIsHeld || pChild->IsHeld()) && pChild->TracePoint(uvPos))
		{
			bHit = true;
			bChildHit = true;
			m_pickableScratchStorage.push_back(pChild);
		}
		else if (pChild->GetHasPickedObjects())
		{
			m_pickableScratchStorage.push_back(pChild);
		}

		if (bChildHit)
		{
			const EPickableCollision collisionType = pChild->GetCollisionType();
			if (collisionType == EPickableCollision::Opaque || (collisionType == EPickableCollision::Cutout && pChild->ChildHasBlockable()))
			{
				break;
			}
		}
	}

	if (!m_pickableScratchStorage.empty())
	{
		UpdatePickedObjects(m_pickedObjects, m_pickableScratchStorage, true);
	}

	return bHit;
}

bool CPickableObjectRoot::TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult)
{
	m_debugInfo.m_worldStart = osStart;
	m_debugInfo.m_worldEnd = osEnd;

	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	SortPickables(m_pickables3D, osStart);
	m_pickableScratchStorage.reserve(m_pickables3D.size());

	const bool bTraced = TraceLineImpl(osStart, osEnd, outResult, m_pickableScratchStorage);
	UpdatePickedObjects(m_pickedObjects, m_pickableScratchStorage, true);

	if (m_pGrabbedObject != nullptr)
	{
		if (m_grabMode == eGM_Rotation)
		{
			m_pGrabbedObject->StandaloneGrabRotate(osStart, osEnd);
		}
		else if (m_grabMode == eGM_Pan)
		{
			m_pGrabbedObject->StandaloneGrabPan(osStart, osEnd);
		}
	}

	return bTraced || !m_pickedObjects.empty();
}

bool CPickableObjectRoot::IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const
{
	CAutoExclusiveAccessCheck accessCheck(m_stateAccess, false);
	for (IPickableObject* pPickable : m_pickables3D)
	{
		const bool bChildHolo = pPickable->IsHolographic();
		if (m_isHolographicPass != bChildHolo)
		{
			continue;
		}

		Vec3_tpl<double> resultPos;
		if (pPickable->IntersectsLine(osStart, osEnd, resultPos, outLineToPoint))
		{
			return true;
		}
	}
	return false;
}

bool CPickableObjectRoot::TraceLineImpl(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, std::vector<IPickableObject*>& rPickableScratchStorage)
{
	bool bHit = false;
	Vec3_tpl<double> currentEnd = osEnd;

	for (IPickableObject* pPickable : m_pickables3D)
	{
		const bool bChildHolo = pPickable->IsHolographic();
		if (m_isHolographicPass != bChildHolo)
		{
			continue;
		}

		Vec3_tpl<double> resultPos = currentEnd;
		if (pPickable->TraceLine(osStart, currentEnd, resultPos))
		{
			currentEnd = resultPos;
			rPickableScratchStorage.push_back(pPickable);
			bHit = true;
		}
		else if (pPickable->GetHasPickedObjects())
		{
			currentEnd = resultPos;
			rPickableScratchStorage.push_back(pPickable);
		}
	}

	outResult = currentEnd;
	m_isHolographicPass = false;
	return bHit;
}

EPickableSolid CPickableObjectRoot::GetInteractionRayType() const
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	if (m_pickedObjects.empty())
	{
		return static_cast<EPickableSolid>(0);
	}
	return m_pickedObjects.back()->GetInteractionRayType();
}

void CPickableObjectRoot::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_name.Format(
		"World=(%.1f:%1.f:%.1f - %.1f:%1.f:%.1f) UV=(%.3f:%.3f)",
		m_debugInfo.m_worldStart.x,
		m_debugInfo.m_worldStart.y,
		m_debugInfo.m_worldStart.z,
		m_debugInfo.m_worldEnd.x,
		m_debugInfo.m_worldEnd.y,
		m_debugInfo.m_worldEnd.z,
		m_debugInfo.m_uvPos.x,
		m_debugInfo.m_uvPos.y);
	rResult.m_type = "<root>";
	rResult.m_hasChildren2D = !m_childPickable.empty();
	rResult.m_hasChildren3D = !m_pickables3D.empty();
	rResult.m_isOver = true;
}

bool CPickableObjectRoot::HasPickedObjects() const
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	return !m_pickedObjects.empty();
}

void CPickableObjectRoot::ClearPickedObject()
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->ClearPoint();
	}
	m_pickedObjects.clear();
}

void CPickableObjectRoot::ClearSelectedPickable(const IPickableObject* pPickable)
{
	CRY_ASSERT(pPickable);
	if (m_pGrabbedObject == pPickable)
	{
		m_pGrabbedObject = nullptr;
	}
	if (m_pLeftClickedObject == pPickable)
	{
		m_pLeftClickedObject = nullptr;
	}
	if (m_pRightClickedObject == pPickable)
	{
		m_pRightClickedObject = nullptr;
	}

	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	std::vector<IPickableObject*>::iterator it = std::find(m_pickedObjects.begin(), m_pickedObjects.end(), pPickable);
	if (it != m_pickedObjects.end())
	{
		m_pickedObjects.erase(it);
	}
}

void CPickableObjectRoot::GetNavigableElements(std::vector<SNavigableElement>& rOUT_Elements) const
{
	const float displayWidth = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
	const float displayHeight = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
	if (displayWidth <= 0.0f || displayHeight <= 0.0f)
	{
		return;
	}

	CryAutoLock<CIGCriticalSection> lock(m_listLock);

	for (IPickableObject* pChild : m_childPickable)
	{
		pChild->GetNavigableElements(rOUT_Elements);
	}

	for (SNavigableElement& element : rOUT_Elements)
	{
		element.m_position.x *= static_cast<double>(displayWidth);
		element.m_position.y *= static_cast<double>(displayHeight);
	}

	std::vector<SNavigableElement> threeDNavigables;
	if (g_pCIGUI != nullptr)
	{
		IInputFocusManager* pInputFocusManager = g_pCIGUI->GetInputFocusManager();
		if (!pInputFocusManager->FocusListEmpty())
		{
			for (IPickableObject* pPickable3D : m_pickables3D)
			{
				const IEntityPtr hostEntity = pPickable3D->GetEntityHost();
				if (hostEntity)
				{
					if (pInputFocusManager->HasAccess(hostEntity))
					{
						pPickable3D->GetNavigableElements(threeDNavigables);
					}
				}
			}
		}
	}

	if (g_pCIGUICVars->ui_buildingBlocks.debugPadNavigation != 0)
	{
		IPersistentDebug* pPersistentDebug = gEnv->pGame->GetIGameFramework()->GetIPersistentDebug();
		pPersistentDebug->Begin("CInputFocusManager::OnNavigationEvent", false);
		for (const SNavigableElement& element : threeDNavigables)
		{
			pPersistentDebug->AddSphere(element.m_position, g_pCIGUICVars->ui_buildingBlocks.debugBoxSize, ColorF(0.0f, 0.0f, 1.0f, 1.0f), 0.3333f);
			pPersistentDebug->Add2DText(
				static_cast<float>(element.m_position.x + 16.0),
				static_cast<float>(element.m_position.y),
				2.0f,
				ColorF(0.502f, 0.502f, 0.502f, 1.0f),
				0.3333f,
				"%s",
				element.m_node->GetName());
		}
	}

	rOUT_Elements.reserve(rOUT_Elements.size() + threeDNavigables.size());
	const CCamera& renderingCamera = gEnv->p3DEngine->GetRenderingCamera();
	for (const SNavigableElement& element : threeDNavigables)
	{
		Vec3_tpl<float> pos;
		renderingCamera.Project(element.m_position, pos);
		rOUT_Elements.emplace_back(pos, element.m_node);
	}
}

Vec3_tpl<double> CPickableObjectRoot::TransformObjectPosition(Vec3_tpl<double> objectPosition) const
{
	const double displayWidth = static_cast<double>(gEnv->pRenderer->MT_GetDisplayWidth());
	const double displayHeight = static_cast<double>(gEnv->pRenderer->MT_GetDisplayHeight());
	return Vec3_tpl<double>(displayWidth * objectPosition.x, displayHeight * objectPosition.y, 0.0);
}

Vec3_tpl<double> CPickableObjectRoot::TransformObjectPosition3D(Vec3_tpl<double> worldPosition) const
{
	const CCamera& renderingCamera = gEnv->p3DEngine->GetRenderingCamera();
	Vec3_tpl<float> screenPosition;
	renderingCamera.Project(worldPosition, screenPosition);
	return Vec3_tpl<double>(static_cast<double>(screenPosition.x), static_cast<double>(screenPosition.y), static_cast<double>(screenPosition.z));
}

void CPickableObjectRoot::HandleDPadNavigation(Vec2_tpl<float> direction, Vec2_tpl<float> start)
{
	std::vector<SNavigableElement> navigables;
	GetNavigableElements(navigables);

	if (navigables.empty())
	{
		return;
	}

	m_currentNavRect.m_position = Vec3_tpl<double>(static_cast<double>(start.x), static_cast<double>(start.y), 0.0);

	float bestScore = 100000.0f;
	const float cosThreshold = cosf((g_pCIGUICVars->ui_buildingBlocks.navAngle * 3.1415927f) / 180.0f);
	const SNavigableElement* pBestElement = nullptr;

	for (const SNavigableElement& element : navigables)
	{
		if (m_currentNavRect.m_node == nullptr)
		{
			const Vec3_tpl<double> deltaStart(
				static_cast<double>(start.x) - element.m_position.x,
				static_cast<double>(start.y) - element.m_position.y,
				-element.m_position.z);
			if (deltaStart.GetLengthSquared() < 256.0)
			{
				m_currentNavRect = element;
			}
		}

		if (element.m_node != nullptr && element.m_node == m_currentNavRect.m_node && !element.m_node->CanMultiSelect())
		{
			continue;
		}

		if ((direction.x > 0.0f && element.m_position.x < m_currentNavRect.m_position.x)
			|| (direction.x < 0.0f && element.m_position.x > m_currentNavRect.m_position.x)
			|| (direction.y > 0.0f && element.m_position.y < m_currentNavRect.m_position.y)
			|| (direction.y < 0.0f && element.m_position.y > m_currentNavRect.m_position.y))
		{
			continue;
		}

		const Vec2_tpl<float> delta(
			static_cast<float>(element.m_position.x - m_currentNavRect.m_position.x),
			static_cast<float>(element.m_position.y - m_currentNavRect.m_position.y));
		const float length = delta.GetLength();
		if (length <= FLT_EPSILON)
		{
			continue;
		}

		const Vec2_tpl<float> normDelta = delta / length;
		if ((direction.x != 0.0f && fabsf(normDelta.x) < 0.2f) || (direction.y != 0.0f && fabsf(normDelta.y) < 0.2f))
		{
			continue;
		}

		const float dot = normDelta.x * direction.x + normDelta.y * direction.y;
		if (dot >= cosThreshold)
		{
			const float score = ((1.0f - dot) + g_pCIGUICVars->ui_buildingBlocks.navAngleWeight) * length;
			if (score < bestScore)
			{
				bestScore = score;
				pBestElement = &element;
			}
		}
	}

	if (pBestElement != nullptr)
	{
		if (m_currentNavRect.m_node != nullptr)
		{
			m_currentNavRect.m_node->NavigableClearFocus();
		}
		m_currentNavRect = *pBestElement;
	}
}

void CPickableObjectRoot::RemoveNavigable()
{
	if (m_currentNavRect.m_node != nullptr)
	{
		m_currentNavRect.m_node->NavigableClearFocus();
		m_currentNavRect.m_node = nullptr;
	}
}

void CPickableObjectRoot::DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	const std::list<IPickableObject*>& children = is3D ? m_pickables3D : m_childPickable;
	for (const IPickableObject* pChild : children)
	{
		cb(*pChild);
	}
}

bool CPickableObjectRoot::HasPickable2D() const
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	return !m_childPickable.empty();
}

bool CPickableObjectRoot::HasPickable3D() const
{
	CryAutoLock<CIGCriticalSection> lock(m_listLock);
	return !m_pickables3D.empty();
}

const CCamera& CPickableObjectRoot::GetViewCamera() const
{
	return gEnv->pSystem->GetViewCamera();
}

void CPickableObjectRoot::GetLineIntersectionRecursive(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, std::vector<SPickableIntersection>& outPickablesUnderMouse) const
{
	CAutoExclusiveAccessCheck accessCheck(m_stateAccess, false);
	IPickableObject::SIntersectsLineResult lineTrace;
	Vec3_tpl<double> unusedPos;
	if (IntersectsLine(wsStart, wsEnd, unusedPos, lineTrace))
	{
		outPickablesUnderMouse.emplace_back(lineTrace.m_UV, this);
		for (IPickableObject* pPickable : m_pickables3D)
		{
			pPickable->GetPointIntersectionRecursive(lineTrace.m_UV, outPickablesUnderMouse);
			pPickable->GetLineIntersectionRecursive(wsStart, wsEnd, outPickablesUnderMouse);
		}
	}
}

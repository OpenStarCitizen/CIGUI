#include "StdAfx.h"
#include "PickableObjects/PickableObjectRenderToTextureOwner.h"

#include "PickableObjects/PickableObjectRenderToTextureOwner.h"
#include <ICIGUI/IInputFocusManager.h>
#include <ICIGUI/ICIGUI.h>

#include <algorithm>
#include <cmath>
#include <limits>

CPickableObjectRenderToTextureOwner::CPickableObjectRenderToTextureOwner(const SPickableCreate_RenderToTextureOwner& rParams)
	: CPickableObjectBase()
	, m_cachedGrabPoint(0.0, 0.0, 0.0)
	, m_focusPoint(0.0, 0.0, 0.0)
	, m_uvPoint(0.0f, 0.0f)
	, m_rRTTOwner(rParams.m_pickableRTTOwner)
	, m_cameraRotationAxisObject(nullptr)
	, m_cameraGrabResponsiveness(1.0f)
	, m_canCameraRotate(false)
	, m_isGrabbableOutOfBounds(false)
	, m_grabCameraIsSelected(false)
	, m_grabCameraIsRotating(false)
	, m_debugInfo{ 0 }
{
	m_is3D = false;
	m_priority = 999;
	m_tag = rParams.m_tag;
	m_canCameraRotate = m_rRTTOwner->IsGrabCameraEnabled();
	m_isGrabbableOutOfBounds = m_rRTTOwner->IsGrabCameraGrabbableOutOfBounds();
}

void CPickableObjectRenderToTextureOwner::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	if (m_canCameraRotate && cursorEvent.m_state == SPickableCursorEvent::eWheel)
	{
		m_rRTTOwner->ApplyCameraZoom(cursorEvent.m_wheelDelta);
	}
	else
	{
		for (IPickableObject* pPicked : m_pickedObjects)
		{
			pPicked->SendCursorEvent(cursorEvent);
		}
	}
}

void CPickableObjectRenderToTextureOwner::AddChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr && pPickable->Is3D())
	{
		if (std::find(m_childPickable.begin(), m_childPickable.end(), pPickable) == m_childPickable.end())
		{
			m_childPickable.push_back(pPickable);
		}
		else
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : already added", "CPickableObjectRenderToTextureOwner::AddChild");
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : bad object parameter", "CPickableObjectRenderToTextureOwner::AddChild");
	}
}

void CPickableObjectRenderToTextureOwner::RemoveChild(IPickableObject* pPickable)
{
	if (pPickable != nullptr && pPickable->Is3D())
	{
		std::list<IPickableObject*>::iterator itChild = std::find(m_childPickable.begin(), m_childPickable.end(), pPickable);
		if (itChild == m_childPickable.end())
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : Pickable not a child of this object", "CPickableObjectRenderToTextureOwner::RemoveChild");
		}
		else
		{
			m_childPickable.erase(itChild);
		}

		std::vector<IPickableObject*>::iterator itPicked = std::find(m_pickedObjects.begin(), m_pickedObjects.end(), pPickable);
		if (itPicked != m_pickedObjects.end())
		{
			m_pickedObjects.erase(itPicked);
			pPickable->ClearPoint();
		}

		if (m_cameraRotationAxisObject == pPickable)
		{
			m_cameraRotationAxisObject->SetSelectedForRotation(false);
			m_cameraRotationAxisObject = nullptr;
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] %s : bad object parameter", "CPickableObjectRenderToTextureOwner::RemoveChild");
	}
}

bool CPickableObjectRenderToTextureOwner::IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	if (m_childPickable.empty())
	{
		return false;
	}

	if (!m_rRTTOwner->GetPickableIsActive())
	{
		return false;
	}

	const CCamera* pPickableCamera = m_rRTTOwner->GetPickableCamera();
	if (pPickableCamera == nullptr)
	{
		return false;
	}

	CCamera cam(*pPickableCamera);
	const Vec3_tpl<double> camPos = cam.GetPosition();
	const float aspect = m_rRTTOwner->GetPickableAspectRatio() / cam.GetProjRatio();
	const float u = ((uvPos.x - 0.5f) * aspect) + 0.5f;
	const float v = 1.0f - uvPos.y;
	const float screenX = static_cast<float>(cam.GetViewSurfaceX()) * u;
	const float screenY = static_cast<float>(cam.GetViewSurfaceZ()) * v;

	cam.SetPositionNoUpdate(Vec3_tpl<double>(0.0, 0.0, 0.0), gEnv->nMainFrameID);
	cam.UpdateFrustum();

	Vec3_tpl<double> vwPos0(0.0, 0.0, 0.0);
	Vec3_tpl<double> vwPos1(0.0, 0.0, 0.0);
	cam.Unproject(Vec3_tpl<float>(screenX, screenY, cam.GetNearPlane()), vwPos1);
	cam.Unproject(Vec3_tpl<float>(screenX, screenY, cam.GetFarPlane()), vwPos0);

	const Vec3_tpl<double> wsStart = camPos + vwPos0;
	const Vec3_tpl<double> rayDir = (vwPos1 - vwPos0).GetNormalizedSafe();
	const Vec3_tpl<double> wsEnd = wsStart + rayDir * static_cast<double>(cam.GetFarPlane() - cam.GetNearPlane());

	outPointToRay.m_calculatedLine.start = wsStart;
	outPointToRay.m_calculatedLine.end = wsEnd;

	for (IPickableObject* pChild : m_childPickable)
	{
		Vec3_tpl<double> unused;
		IPickableObject::SIntersectsLineResult unusedResult;
		if ((!CPickableObjectBase::IsHeld() || pChild->IsHeld()) && pChild->IntersectsLine(wsStart, wsEnd, unused, unusedResult))
		{
			return true;
		}
	}

	return false;
}

bool CPickableObjectRenderToTextureOwner::TracePoint(const Vec2_tpl<float>& uvPos)
{
	bool bHit = false;

	if (!m_childPickable.empty() && m_rRTTOwner->GetPickableIsActive())
	{
		const CCamera* pPickableCamera = m_rRTTOwner->GetPickableCamera();
		if (pPickableCamera != nullptr)
		{
			CCamera cam(*pPickableCamera);
			const Vec3_tpl<double> camPos = cam.GetPosition();
			const float aspect = m_rRTTOwner->GetPickableAspectRatio() / cam.GetProjRatio();
			const float u = ((uvPos.x - 0.5f) * aspect) + 0.5f;
			const float v = 1.0f - uvPos.y;
			const float screenX = static_cast<float>(cam.GetViewSurfaceX()) * u;
			const float screenY = static_cast<float>(cam.GetViewSurfaceZ()) * v;

			cam.SetPositionNoUpdate(Vec3_tpl<double>(0.0, 0.0, 0.0), gEnv->nMainFrameID);
			cam.UpdateFrustum();

			Vec3_tpl<double> vwPos0(0.0, 0.0, 0.0);
			Vec3_tpl<double> vwPos1(0.0, 0.0, 0.0);
			cam.Unproject(Vec3_tpl<float>(screenX, screenY, cam.GetNearPlane()), vwPos1);
			cam.Unproject(Vec3_tpl<float>(screenX, screenY, cam.GetFarPlane()), vwPos0);

			const Vec3_tpl<double> wsStart = camPos + vwPos0;
			const Vec3_tpl<double> rayDir = (vwPos1 - vwPos0).GetNormalizedSafe();
			const Vec3_tpl<double> wsEnd = wsStart + rayDir * static_cast<double>(cam.GetFarPlane() - cam.GetNearPlane());

			IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
			m_debugInfo.m_hitTick = pInputFocusManager->DebugGUI_GetMoveTick();

			SortPickables(m_childPickable, wsStart);
			const bool bIsHeld = CPickableObjectBase::IsHeld();
			Vec3_tpl<double> resultPos(0.0, 0.0, 0.0);
			m_pickableScratchStorage.reserve(m_childPickable.size());

			for (IPickableObject* pChild : m_childPickable)
			{
				bool bChildHit = false;
				if ((!bIsHeld || pChild->IsHeld()) && pChild->TraceLine(wsStart, wsEnd, resultPos))
				{
					bChildHit = true;
					bHit = true;
					m_pickableScratchStorage.push_back(pChild);
				}
				else if (pChild->GetHasPickedObjects())
				{
					m_pickableScratchStorage.push_back(pChild);
				}

				if (bChildHit)
				{
					const EPickableCollision collisionType = pChild->GetCollisionType();
					const bool bShouldBlock = (collisionType == EPickableCollision::Cutout) ? pChild->ChildHasBlockable() : (collisionType == EPickableCollision::Opaque);
					if (bShouldBlock)
					{
						break;
					}
				}
			}

			if (m_canCameraRotate)
			{
				GrabRotate(wsStart, wsEnd, resultPos);
			}
		}
	}

	UpdatePickedObjects(m_pickedObjects, m_pickableScratchStorage, true);
	m_uvPoint = uvPos;
	return bHit;
}

bool CPickableObjectRenderToTextureOwner::GetGrabPoint(Lineseg_tpl<float> lineSeg, const Vec3_tpl<double>& centerPos, float radius, Vec3_tpl<float>& newGrabPoint)
{
	const Sphere_tpl<float> detectionSphere(Vec3_tpl<float>(centerPos), radius);
	Vec3_tpl<float> i1;
	const uint8 intersectCount = Intersect::Lineseg_Sphere<float>(lineSeg, detectionSphere, newGrabPoint, i1);
	if (intersectCount == 2)
	{
		newGrabPoint = i1;
		return true;
	}
	if (intersectCount != 0)
	{
		return true;
	}
	if (!m_isGrabbableOutOfBounds)
	{
		return false;
	}

	const float distToCenter = static_cast<float>((Vec3_tpl<double>(lineSeg.start) - centerPos).GetLength());
	const Vec3_tpl<float> dir = (lineSeg.end - lineSeg.start).GetNormalizedFast();
	newGrabPoint = lineSeg.start + dir * distToCenter;
	lineSeg.start = newGrabPoint;
	lineSeg.end = Vec3_tpl<float>(centerPos);

	Vec3_tpl<float> i2;
	const uint8 retryCount = Intersect::Lineseg_Sphere<float>(lineSeg, detectionSphere, newGrabPoint, i2);
	if (retryCount == 2)
	{
		newGrabPoint = i2;
	}
	return retryCount != 0;
}

bool CPickableObjectRenderToTextureOwner::GrabRotate(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, Vec3_tpl<double>& hitPos)
{
	const CCamera* pCamera = m_rRTTOwner->GetPickableCamera();
	if (pCamera == nullptr)
	{
		return true;
	}

	const EGrabRotationMode::Enum rotationMode = m_rRTTOwner->GetGrabRotationMode();
	if (rotationMode == EGrabRotationMode::Orbital)
	{
		if (m_cameraRotationAxisObject == nullptr)
		{
			return true;
		}

		const Vec3_tpl<double> objPos = m_cameraRotationAxisObject->GetPosition();
		const Lineseg_tpl<float> lineSeg(Vec3_tpl<float>(wsStart), Vec3_tpl<float>(wsEnd));
		const float radius = m_cameraRotationAxisObject->GetBoundsRadius();
		Vec3_tpl<float> newGrabPoint;
		if (!GetGrabPoint(lineSeg, objPos, radius, newGrabPoint))
		{
			m_grabCameraIsRotating = false;
			return false;
		}

		if (m_grabCameraIsRotating)
		{
			AngYPR_tpl<float> modRot;
			if (m_cameraRotationAxisObject->TryGrabRotate(m_cachedGrabPoint, Vec3_tpl<double>(newGrabPoint), m_focusPoint, modRot, m_cameraGrabResponsiveness))
			{
				const AngYPR_tpl<double> negRot(-modRot.yaw, -modRot.pitch, -modRot.roll);
				const Quat_tpl<double> rotQuat = Quat_tpl<double>::CreateRotationYPR(negRot);
				m_rRTTOwner->ApplyCameraRotation(rotQuat);
			}
		}

		m_cachedGrabPoint = Vec3_tpl<double>(newGrabPoint);
		return true;
	}

	if (rotationMode == static_cast<EGrabRotationMode::Enum>(1))
	{
		const Quat_tpl<double> camQuat(Matrix33_tpl<double>(pCamera->GetMatrix()));
		const QuatT_tpl<double> camTransform(camQuat, pCamera->GetPosition());
		const Vec3_tpl<double> transformedMousePos = camTransform.GetInverted() * wsStart;

		if (m_grabCameraIsRotating)
		{
			const double tanHalfFov = static_cast<double>(tanf(pCamera->GetFov() * 0.5f));
			const Vec3_tpl<double> localDelta = ((m_cachedGrabPoint - transformedMousePos) * static_cast<double>(m_cameraGrabResponsiveness)) / tanHalfFov;
			const Vec3_tpl<double> wsDelta = camQuat * localDelta;
			if (wsDelta.GetLengthSquared() > std::numeric_limits<double>::epsilon())
			{
				const Vec3_tpl<double> viewDir = Vec3_tpl<double>(Vec3_tpl<float>(pCamera->GetViewdir()));
				const Vec3_tpl<double> rotAxis = viewDir.Cross(wsDelta).GetNormalized();
				const float rotAngle = static_cast<float>(wsDelta.GetLength());
				const Quat_tpl<double> rotQuat = Quat_tpl<double>::CreateRotationAA(static_cast<double>(rotAngle), rotAxis);
				m_rRTTOwner->ApplyCameraRotation(rotQuat);
			}
		}

		m_cachedGrabPoint = transformedMousePos;
	}

	return true;
}

void CPickableObjectRenderToTextureOwner::ClearPoint()
{
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->ClearPoint();
	}
	m_pickedObjects.clear();
	m_uvPoint = Vec2_tpl<float>(-1.0f, -1.0f);
}

void CPickableObjectRenderToTextureOwner::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
	rResult.m_isOver = (m_debugInfo.m_hitTick == pInputFocusManager->DebugGUI_GetMoveTick());
	rResult.m_type = "RTTOwner";
	rResult.m_hasChildren3D = !m_childPickable.empty();
}

Vec2_tpl<float> CPickableObjectRenderToTextureOwner::GetCursorUVPosition() const
{
	return m_uvPoint;
}

IPickableObject* CPickableObjectRenderToTextureOwner::GetPickedObjectToRotate()
{
	if (!m_pickedObjects.empty())
	{
		if (m_canCameraRotate)
		{
			if (m_cameraRotationAxisObject != nullptr)
			{
				m_cameraRotationAxisObject->SetSelectedForRotation(false);
			}
			m_cameraRotationAxisObject = m_pickedObjects.back();
			if (m_cameraRotationAxisObject != nullptr)
			{
				m_cameraRotationAxisObject->SetSelectedForRotation(true);
			}
			return this;
		}

		for (std::vector<IPickableObject*>::reverse_iterator it = m_pickedObjects.rbegin(); it != m_pickedObjects.rend(); ++it)
		{
			IPickableObject* pRotateTarget = (*it)->GetPickedObjectToRotate();
			if (pRotateTarget != nullptr)
			{
				return pRotateTarget;
			}
		}
	}

	if (m_canCameraRotate)
	{
		m_grabCameraIsSelected = true;
	}
	return nullptr;
}

void CPickableObjectRenderToTextureOwner::SetSelectedForRotation(bool bValue)
{
	m_grabCameraIsRotating = false;
	m_grabCameraIsSelected = bValue;
}

void CPickableObjectRenderToTextureOwner::SetRotationFocusToPickedChild()
{
	if (!m_pickedObjects.empty())
	{
		IPickableObject* pPicked = m_pickedObjects.back();
		if (pPicked != nullptr && m_canCameraRotate)
		{
			m_focusPoint = pPicked->GetPosition();
			m_rRTTOwner->SetCameraFocus(m_focusPoint, pPicked->GetBoundsRadius());
		}
	}
}

void CPickableObjectRenderToTextureOwner::StartStopRotating(bool bValue)
{
	m_grabCameraIsRotating = bValue;
}

const CCamera& CPickableObjectRenderToTextureOwner::GetViewCamera() const
{
	const CCamera* pCamera = m_rRTTOwner->GetPickableCamera();
	if (pCamera != nullptr)
	{
		return *pCamera;
	}
	return m_pParent->GetViewCamera();
}

void CPickableObjectRenderToTextureOwner::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	std::vector<SNavigableElement> tempElements;
	CPickableObjectBase::GetNavigableElements(tempElements);
	rOUT_elements.reserve(rOUT_elements.size() + tempElements.size());

	const CCamera* pCamera = m_rRTTOwner->GetPickableCamera();
	if (pCamera != nullptr)
	{
		const float aspect = m_rRTTOwner->GetPickableAspectRatio() / pCamera->GetProjRatio();
		for (const SNavigableElement& element : tempElements)
		{
			Vec3_tpl<float> pos;
			pCamera->Project(element.m_position, pos);
			pos.x = ((pos.x / static_cast<float>(pCamera->GetViewSurfaceX())) - 0.5f) / aspect + 0.5f;
			pos.y = pos.y / static_cast<float>(pCamera->GetViewSurfaceZ());
			rOUT_elements.emplace_back(pos, element.m_node);
		}
	}
}

Vec3_tpl<double> CPickableObjectRenderToTextureOwner::OnTransformObjectPosition(Vec3_tpl<double> objectPosition) const
{
	const CCamera* pCamera = m_rRTTOwner->GetPickableCamera();
	if (pCamera != nullptr)
	{
		const float aspect = m_rRTTOwner->GetPickableAspectRatio() / pCamera->GetProjRatio();
		Vec3_tpl<float> pos;
		pCamera->Project(objectPosition, pos);
		const float u = ((pos.x / static_cast<float>(pCamera->GetViewSurfaceX())) - 0.5f) / aspect + 0.5f;
		const float v = pos.y / static_cast<float>(pCamera->GetViewSurfaceZ());
		return Vec3_tpl<double>(static_cast<double>(u), static_cast<double>(v), static_cast<double>(pos.z));
	}

	CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s RenderToTexture pickable has no camera!", "CPickableObjectRenderToTextureOwner::OnTransformObjectPosition");
	return objectPosition;
}

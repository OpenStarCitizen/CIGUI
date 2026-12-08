#include "StdAfx.h"
#include "PickableObjects/PickableObjectVirtualVolume.h"

#include <ICIGUI/IPickableCameraController.h>
#include "VirtualVolumeCameraController.h"

#include <cfloat>

CPickableObjectVirtualVolume::CPickableObjectVirtualVolume(const SPickableCreate_VirtualVolume& rParams)
	: CPickableObjectBase()
	, m_cachedFrameTime(0)
	, m_grabCameraControlParams(static_cast<const SGrabCameraControlParams*>(DataCoreRecordRefBase::GetRootStruct(&rParams.m_grabControlParams)))
	, m_pCameraController(new CVirtualVolumeCameraController(m_grabCameraControlParams))
	, m_collisionType(rParams.m_collisionType)
	, m_pHostEntity(rParams.pEntityPtr)
	, m_zoomLevel(0.0f)
	, m_depthOffset(rParams.depthOffset)
	, m_viewDir(0.0, 0.0, 0.0)
	, m_cachedGrabPoint(0.0f, 0.0f, 0.0f)
	, m_isGrabPanEnabled(true)
	, m_isGrabRotHorizontalEnabled(true)
	, m_isGrabRotVerticalEnabled(true)
	, m_isGrabZoomEnabled(true)
	, m_grabCameraIsRotating(false)
	, m_grabCameraIsPanning(false)
	, m_grabCameraIsZooming(false)
	, m_isUpdatingGrabController(false)
	, m_isGrabRotationActive(false)
	, m_isGrabPanActive(false)
	, m_hasCachedMouse(false)
{
	m_is3D = true;
}

void CPickableObjectVirtualVolume::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	if (!m_pCameraController->IsAutomaticCameraUpdating()
		&& cursorEvent.m_state == SPickableCursorEvent::eWheel
		&& m_grabCameraIsZooming)
	{
		m_pCameraController->ApplyCameraZoom(cursorEvent.m_wheelDelta);
		m_isUpdatingGrabController = true;
		m_cachedFrameTime = gEnv->pTimer->GetFrameStartTime();
	}
}

bool CPickableObjectVirtualVolume::TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult)
{
	outResult = osEnd;
	return true;
}

bool CPickableObjectVirtualVolume::IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const
{
	outResult = osEnd;
	return true;
}

Vec3_tpl<double> CPickableObjectVirtualVolume::GetPosition() const
{
	const CCamera& viewCamera = m_pParent->GetViewCamera();
	if (m_pHostEntity)
	{
		return m_pHostEntity->GetWorldPos() + Vec3_tpl<double>(viewCamera.GetViewdir() * m_depthOffset);
	}
	return viewCamera.GetPosition();
}

bool CPickableObjectVirtualVolume::IsGrabActive() const
{
	return m_isGrabRotationActive || m_isGrabPanActive;
}

void CPickableObjectVirtualVolume::SetGrabVerticalRotationAbility(const bool isEnabled)
{
	m_isGrabRotVerticalEnabled = isEnabled;
}

void CPickableObjectVirtualVolume::SetGrabHorizontalRotationAbility(const bool isEnabled)
{
	m_isGrabRotHorizontalEnabled = isEnabled;
}

void CPickableObjectVirtualVolume::SetGrabPanAbility(const bool isEnabled)
{
	m_isGrabPanEnabled = isEnabled;
}

void CPickableObjectVirtualVolume::SetGrabZoomAbility(const bool isEnabled)
{
	m_isGrabZoomEnabled = isEnabled;
}

void CPickableObjectVirtualVolume::StartStopRotating(bool bValue)
{
	if (bValue && (m_isGrabRotHorizontalEnabled || m_isGrabRotVerticalEnabled))
	{
		m_grabCameraIsRotating = true;
		m_isGrabRotationActive = false;
		m_hasCachedMouse = false;
	}
	else
	{
		m_grabCameraIsRotating = false;
		m_isGrabRotationActive = false;
		m_hasCachedMouse = false;
		if (!bValue)
		{
			return;
		}
	}
	m_cachedFrameTime = gEnv->pTimer->GetFrameStartTime();
}

void CPickableObjectVirtualVolume::StartStopPanning(bool bValue)
{
	if (bValue && m_isGrabPanEnabled)
	{
		m_grabCameraIsPanning = true;
		m_isGrabPanActive = false;
		m_hasCachedMouse = false;
	}
	else
	{
		m_grabCameraIsPanning = false;
		m_isGrabPanActive = false;
		m_hasCachedMouse = false;
		if (!bValue)
		{
			return;
		}
	}
	m_cachedFrameTime = gEnv->pTimer->GetFrameStartTime();
}

void CPickableObjectVirtualVolume::StartStopZooming(bool bValue)
{
	m_grabCameraIsZooming = bValue && m_isGrabZoomEnabled;
}

void CPickableObjectVirtualVolume::StandaloneGrabRotate(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd)
{
	Vec3_tpl<float> screenMousePos(0.0f, 0.0f, 0.0f);
	gEnv->pHardwareMouse->GetHardwareMouseClientPosition(&screenMousePos.x, &screenMousePos.y, true);

	if (!m_pCameraController->IsAutomaticCameraUpdating() && m_grabCameraIsRotating && m_hasCachedMouse)
	{
		const float rotSpeed = m_grabCameraControlParams->rotationSpeed;
		Vec3_tpl<float> delta(
			(m_cachedGrabPoint.x - screenMousePos.x) * rotSpeed,
			(m_cachedGrabPoint.y - screenMousePos.y) * rotSpeed,
			(m_cachedGrabPoint.z - screenMousePos.z) * rotSpeed);
		if (!m_isGrabRotHorizontalEnabled)
		{
			delta.x = 0.0f;
		}
		if (!m_isGrabRotVerticalEnabled)
		{
			delta.y = 0.0f;
		}
		if (delta.GetLengthSquared() > FLT_EPSILON)
		{
			const Quat_tpl<double> rotQuat = Quat_tpl<double>::CreateRotationYPR(AngYPR_tpl<double>(delta.x, delta.y, delta.z));
			m_pCameraController->ApplyCameraRotation(rotQuat);
			m_isUpdatingGrabController = true;
			m_isGrabRotationActive = true;
		}
	}

	m_cachedGrabPoint = screenMousePos;
	m_hasCachedMouse = true;
}

void CPickableObjectVirtualVolume::StandaloneGrabPan(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd)
{
	Vec3_tpl<float> screenMousePos(0.0f, 0.0f, 0.0f);
	gEnv->pHardwareMouse->GetHardwareMouseClientPosition(&screenMousePos.x, &screenMousePos.y, true);

	if (!m_pCameraController->IsAutomaticCameraUpdating() && m_grabCameraIsPanning && m_hasCachedMouse)
	{
		const float panSpeed = m_grabCameraControlParams->panSpeed;
		const Vec3_tpl<float> delta(
			(m_cachedGrabPoint.x - screenMousePos.x) * panSpeed,
			(m_cachedGrabPoint.y - screenMousePos.y) * panSpeed,
			(m_cachedGrabPoint.z - screenMousePos.z) * panSpeed);
		if (delta.GetLengthSquared() > FLT_EPSILON)
		{
			m_pCameraController->ApplyCameraPan(Vec3_tpl<double>(delta));
			m_isUpdatingGrabController = true;
			m_isGrabPanActive = true;
		}
	}

	m_cachedGrabPoint = screenMousePos;
	m_hasCachedMouse = true;
}

bool CPickableObjectVirtualVolume::UpdateGrabControls()
{
	if (!m_isUpdatingGrabController || m_pCameraController->IsAutomaticCameraUpdating())
	{
		return false;
	}

	const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime();
	const float frameDelta = static_cast<float>((currentTime - m_cachedFrameTime).GetSeconds());
	if (m_pCameraController->GrabUpdate(frameDelta))
	{
		m_cachedFrameTime = currentTime;
	}
	else
	{
		m_isUpdatingGrabController = false;
	}
	return m_pCameraController->DoesGrabCameraNeedUpdating();
}

void CPickableObjectVirtualVolume::StopGrabControls()
{
	m_isUpdatingGrabController = false;
	m_pCameraController->StopGrabCamera();
}

IPickableCameraController* CPickableObjectVirtualVolume::GetCameraController() const
{
	return m_pCameraController;
}

void CPickableObjectVirtualVolume::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_isOver = true;
	rResult.m_type = "VirtualVolume";
	rResult.m_is3D = true;
	rResult.m_hasChildren3D = true;
}

EPickableCollision CPickableObjectVirtualVolume::GetCollisionType() const
{
	return m_collisionType;
}

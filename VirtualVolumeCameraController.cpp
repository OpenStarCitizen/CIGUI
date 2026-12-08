#include "StdAfx.h"
#include "VirtualVolumeCameraController.h"

#include "GrabCameraControlParams.h"

#include <algorithm>
#include <cfloat>
#include <cmath>

static void SlerpRotation(float t, const Quat_tpl<double>& currentOrientation, Quat_tpl<double>& targetOrientation, Quat_tpl<double>& outOrientation)
{
	if ((currentOrientation | targetOrientation) < -0.0001)
	{
		targetOrientation = -targetOrientation;
	}
	outOrientation.SetSlerpFixedArc(currentOrientation, targetOrientation, static_cast<double>(t));
}

CVirtualVolumeCameraController::CVirtualVolumeCameraController(const SGrabCameraControlParams* grabCameraControlParams)
	: m_rGrabCameraControlParams(grabCameraControlParams)
	, m_isUpdatingAutomaticCamera(false)
	, m_grabCameraNeedsUpdating(false)
	, m_pitchBounds{-1.5533431f, 1.5533431f}
	, m_yawBounds{-6.2831855f, 6.2831855f}
	, m_zoomSpeed(0.0)
	, m_minimumDistance(0.0)
	, m_currentViewDistance(0.0)
	, m_targetViewDistance(0.0)
	, m_minimumZoomDistance(1.0)
	, m_maximumZoomDistance(1.0)
	, m_viewDistance(1.0)
	, m_zoomMovementDuration(0.0f)
	, m_cachedZoomFrameTime(0)
	, m_grabAngleOffset(0.0f, 0.0f, 0.0f)
	, m_angularVelocity(0.0f, 0.0f, 0.0f)
	, m_currentFocusPoint(0.0, 0.0, 0.0)
	, m_targetFocusPoint(0.0, 0.0, 0.0)
	, m_focusPoint(0.0, 0.0, 0.0)
	, m_panVelocity(0.0, 0.0, 0.0)
	, m_panMovementDuration(0.0f)
	, m_cachedPanFrameTime(0)
	, m_currentOrientation(IDENTITY)
	, m_targetOrientation(IDENTITY)
	, m_orientation(IDENTITY)
	, m_currentFocusOrientation(IDENTITY)
	, m_targetFocusOrientation(IDENTITY)
	, m_focusOrientation(IDENTITY)
	, m_rotateMovementDuration(0.0f)
	, m_cachedRotateFrameTime(0)
{
}

void CVirtualVolumeCameraController::ResetCameraPan()
{
	m_focusPoint.zero();
}

const Vec3_tpl<double> CVirtualVolumeCameraController::GetCameraFocus() const
{
	return m_focusPoint;
}

const Vec3_tpl<double> CVirtualVolumeCameraController::GetPanVelocity() const
{
	return m_panVelocity;
}

const Quat_tpl<double> CVirtualVolumeCameraController::GetFocusOrientation() const
{
	return m_focusOrientation;
}

void CVirtualVolumeCameraController::SetOrientation(const Quat_tpl<double>& newOrientation)
{
	m_focusOrientation = newOrientation;
	m_orientation = newOrientation;
	m_grabAngleOffset.Set(0.0f, 0.0f, 0.0f);
}

void CVirtualVolumeCameraController::SetOrientation(const Quat_tpl<double>& planeOrientation, float pitchRad, float yawRad)
{
	m_grabAngleOffset.yaw = yawRad;
	m_grabAngleOffset.pitch = m_pitchBounds.Clamp(pitchRad);
	m_grabAngleOffset.roll = 0.0f;
	m_focusOrientation = planeOrientation;
	m_orientation = planeOrientation * Quat_tpl<double>::CreateRotationYPR(AngYPR_tpl<double>(m_grabAngleOffset));
}

void CVirtualVolumeCameraController::UpdateOrientation(const Quat_tpl<double>& newOrientation)
{
	m_focusOrientation = newOrientation;
	m_orientation = newOrientation * Quat_tpl<double>::CreateRotationYPR(AngYPR_tpl<double>(m_grabAngleOffset));
}

const Quat_tpl<double> CVirtualVolumeCameraController::GetOrientation() const
{
	return m_orientation;
}

const AngYPR_tpl<float> CVirtualVolumeCameraController::GetGrabAngleOffset() const
{
	return m_grabAngleOffset;
}

const AngYPR_tpl<float> CVirtualVolumeCameraController::GetAngularVelocity() const
{
	return m_angularVelocity;
}

void CVirtualVolumeCameraController::ResetViewDistance()
{
	m_viewDistance = m_minimumZoomDistance;
}

void CVirtualVolumeCameraController::SetViewDistance(double newViewDistance)
{
	m_viewDistance = clamp_tpl(newViewDistance, m_minimumZoomDistance, m_maximumZoomDistance);
}

double CVirtualVolumeCameraController::GetViewDistance() const
{
	return m_viewDistance;
}

void CVirtualVolumeCameraController::SetMinViewDistance(double minDistance)
{
	if (minDistance == -1.0)
	{
		minDistance = static_cast<double>(m_rGrabCameraControlParams->minimumZoomDistance);
	}
	m_minimumZoomDistance = minDistance;
}

void CVirtualVolumeCameraController::SetMaxViewDistance(double maxDistance)
{
	m_maximumZoomDistance = std::min(maxDistance, DBL_MAX);
}

void CVirtualVolumeCameraController::SetPitchBounds(float min, float max)
{
	m_pitchBounds.m_min = min;
	m_pitchBounds.m_max = max;
}

void CVirtualVolumeCameraController::SetYawBounds(float min, float max)
{
	m_yawBounds.m_min = min;
	m_yawBounds.m_max = max;
}

double CVirtualVolumeCameraController::GetMinViewDistance() const
{
	return m_minimumZoomDistance;
}

double CVirtualVolumeCameraController::GetMaxViewDistance() const
{
	return m_maximumZoomDistance;
}

const double CVirtualVolumeCameraController::GetZoomSpeed() const
{
	return m_zoomSpeed;
}

void CVirtualVolumeCameraController::BeginAutomaticRotateTimer(float movementDuration)
{
	CRY_ASSERT_MESSAGE(movementDuration > 0.0f, "CVirtualVolumeCameraController::BeginAutomaticRotateTimer: Duration to rotate the camera should never be zero.");
	m_rotateMovementDuration = movementDuration;
	m_cachedRotateFrameTime = gEnv->pTimer->GetFrameStartTime();
}

void CVirtualVolumeCameraController::BeginAutomaticZoomTimer(float movementDuration)
{
	CRY_ASSERT_MESSAGE(movementDuration > 0.0f, "CVirtualVolumeCameraController::BeginAutomaticZoomTimer: Duration to zoom the camera should never be zero.");
	m_zoomMovementDuration = movementDuration;
	m_cachedZoomFrameTime = gEnv->pTimer->GetFrameStartTime();
}

void CVirtualVolumeCameraController::BeginAutomaticPanTimer(float movementDuration)
{
	CRY_ASSERT_MESSAGE(movementDuration > 0.0f, "CVirtualVolumeCameraController::BeginAutomaticPanTimer: Duration to pan the camera should never be zero.");
	m_panMovementDuration = movementDuration;
	m_cachedPanFrameTime = gEnv->pTimer->GetFrameStartTime();
}

void CVirtualVolumeCameraController::SetAutomaticCamera(bool isUpdatingAutomaticCamera)
{
	m_isUpdatingAutomaticCamera = isUpdatingAutomaticCamera;
}

void CVirtualVolumeCameraController::SetPositionTarget(const Vec3_tpl<double>& currentPosition, const Vec3_tpl<double>& targetPosition)
{
	m_currentFocusPoint = currentPosition;
	m_targetFocusPoint = targetPosition;
}

void CVirtualVolumeCameraController::UpdatePositionStart(const Vec3_tpl<double>& startPosition)
{
	m_currentFocusPoint = startPosition;
}

void CVirtualVolumeCameraController::UpdatePositionTarget(const Vec3_tpl<double>& targetPosition)
{
	m_targetFocusPoint = targetPosition;
}

void CVirtualVolumeCameraController::SetOrientationTarget(const Quat_tpl<double>& targetOrientation, float initialPitchOffsetRad, float initialYawOffsetRad)
{
	m_grabAngleOffset.yaw = initialYawOffsetRad;
	m_grabAngleOffset.pitch = m_pitchBounds.Clamp(initialPitchOffsetRad);
	m_grabAngleOffset.roll = 0.0f;
	m_currentFocusOrientation = m_focusOrientation;
	m_targetFocusOrientation = targetOrientation;
	m_currentOrientation = m_orientation;
	m_targetOrientation = targetOrientation * Quat_tpl<double>::CreateRotationYPR(AngYPR_tpl<double>(m_grabAngleOffset));
}

void CVirtualVolumeCameraController::SetViewDistanceTarget(double targetDistance)
{
	m_currentViewDistance = m_viewDistance;
	m_targetViewDistance = clamp_tpl(targetDistance, m_minimumZoomDistance, m_maximumZoomDistance);
}

bool CVirtualVolumeCameraController::UpdateAutomaticCameraPan(Vec3_tpl<double>& newPosition)
{
	if (!m_isUpdatingAutomaticCamera || m_panMovementDuration <= 0.0f)
	{
		newPosition = m_focusPoint;
		return true;
	}

	const CTimeValue elapsed = gEnv->pTimer->GetFrameStartTime() - m_cachedPanFrameTime;
	const float normalizedTime = std::min(1.0f, static_cast<float>(elapsed.GetSeconds()) / m_panMovementDuration);
	const float doubledTime = normalizedTime * 2.0f;
	double easedFactor = 0.0;
	if (doubledTime >= 1.0f)
	{
		const float shifted = doubledTime - 2.0f;
		easedFactor = 0.5 * static_cast<double>(shifted * shifted * shifted + 2.0f);
	}
	else
	{
		easedFactor = 0.5 * static_cast<double>(doubledTime) * static_cast<double>(doubledTime) * static_cast<double>(doubledTime);
	}

	m_focusPoint = m_currentFocusPoint + (m_targetFocusPoint - m_currentFocusPoint) * easedFactor;
	newPosition = m_focusPoint;
	if (normalizedTime == 1.0f)
	{
		m_focusPoint.zero();
		return false;
	}
	return true;
}

bool CVirtualVolumeCameraController::UpdateAutomaticCameraRotate(Quat_tpl<double>& newOrientation)
{
	if (!m_isUpdatingAutomaticCamera || m_rotateMovementDuration <= 0.0f)
	{
		newOrientation = m_orientation;
		return true;
	}

	const CTimeValue elapsed = gEnv->pTimer->GetFrameStartTime() - m_cachedRotateFrameTime;
	const float normalizedTime = std::min(1.0f, static_cast<float>(elapsed.GetSeconds()) / m_rotateMovementDuration);
	SlerpRotation(normalizedTime, m_currentOrientation, m_targetOrientation, m_orientation);
	newOrientation = m_orientation;
	SlerpRotation(normalizedTime, m_currentFocusOrientation, m_targetFocusOrientation, m_focusOrientation);
	return normalizedTime != 1.0f;
}

bool CVirtualVolumeCameraController::UpdateAutomaticCameraZoom(double& newViewDistance)
{
	if (!m_isUpdatingAutomaticCamera || m_zoomMovementDuration <= 0.0f)
	{
		newViewDistance = m_viewDistance;
		return true;
	}

	const CTimeValue elapsed = gEnv->pTimer->GetFrameStartTime() - m_cachedZoomFrameTime;
	const float normalizedTime = std::min(1.0f, static_cast<float>(elapsed.GetSeconds()) / m_zoomMovementDuration);
	const float doubledTime = normalizedTime * 2.0f;
	double easedFactor = 0.0;
	if (doubledTime >= 1.0f)
	{
		const float shifted = doubledTime - 2.0f;
		easedFactor = 0.5 * static_cast<double>(shifted * shifted * shifted + 2.0f);
	}
	else
	{
		easedFactor = 0.5 * static_cast<double>(doubledTime) * static_cast<double>(doubledTime) * static_cast<double>(doubledTime);
	}

	m_viewDistance = m_currentViewDistance + (m_targetViewDistance - m_currentViewDistance) * easedFactor;
	newViewDistance = m_viewDistance;
	return normalizedTime != 1.0f;
}

void CVirtualVolumeCameraController::ApplyCameraPan(const Vec3_tpl<double>& modPan)
{
	if (!m_isUpdatingAutomaticCamera)
	{
		m_panVelocity += modPan;
	}
}

void CVirtualVolumeCameraController::ApplyCameraRotation(float deltaYaw, float deltaPitch)
{
	if (!m_isUpdatingAutomaticCamera)
	{
		m_angularVelocity.yaw += deltaYaw;
		m_angularVelocity.pitch += deltaPitch;
		m_angularVelocity.roll += 0.0f;
	}
}

void CVirtualVolumeCameraController::ApplyCameraZoom(float fZoomDelta)
{
	if (!m_isUpdatingAutomaticCamera)
	{
		const double maxZoomSpeed = static_cast<double>(m_rGrabCameraControlParams->maximumZoomSpeed);
		m_zoomSpeed -= static_cast<double>(m_rGrabCameraControlParams->zoomSpeed) * static_cast<double>(fZoomDelta);
		if (m_zoomSpeed > maxZoomSpeed || m_zoomSpeed < -maxZoomSpeed)
		{
			m_zoomSpeed = (m_zoomSpeed > 0.0) ? maxZoomSpeed : -maxZoomSpeed;
		}
	}
}

bool CVirtualVolumeCameraController::GrabUpdate(float frameTime)
{
	m_grabCameraNeedsUpdating = false;
	if (m_isUpdatingAutomaticCamera)
	{
		return false;
	}

	bool needsUpdate = false;
	if (std::abs(m_zoomSpeed) > static_cast<double>(FLT_EPSILON))
	{
		m_viewDistance += m_viewDistance * m_zoomSpeed * static_cast<double>(frameTime);
		if (m_viewDistance >= m_minimumZoomDistance && m_viewDistance <= m_maximumZoomDistance)
		{
			const float signedFrameTime = (m_zoomSpeed > 0.0) ? frameTime : -frameTime;
			const double decelerationRatio = static_cast<double>(signedFrameTime * m_rGrabCameraControlParams->zoomSlowdown) / m_zoomSpeed;
			m_zoomSpeed *= 1.0 - std::min(1.0, decelerationRatio);
			needsUpdate = true;
		}
		else
		{
			m_viewDistance = clamp_tpl(m_viewDistance, m_minimumZoomDistance, m_maximumZoomDistance);
			m_zoomSpeed = 0.0;
			needsUpdate = false;
		}
		m_grabCameraNeedsUpdating = true;
	}

	if (m_panVelocity.GetLengthSquared() > static_cast<double>(FLT_EPSILON))
	{
		const double panFactor = static_cast<double>(std::min(1.0f, frameTime * m_rGrabCameraControlParams->panSpeed));
		const Vec3_tpl<double> panDelta = m_panVelocity * panFactor;
		if (panDelta.GetLengthSquared() <= 0.000001)
		{
			m_panVelocity.zero();
		}
		else
		{
			m_focusPoint = panDelta;
			const double slowdownFactor = static_cast<double>(1.0f - std::min(1.0f, frameTime * m_rGrabCameraControlParams->panSlowdown));
			m_panVelocity *= slowdownFactor;
			needsUpdate = true;
		}
		m_grabCameraNeedsUpdating = true;
	}

	if (m_angularVelocity.GetLengthSquared() > FLT_EPSILON)
	{
		const float rotFactor = std::min(1.0f, frameTime * m_rGrabCameraControlParams->rotationSpeed);
		const AngYPR_tpl<float> angleDelta = m_angularVelocity * rotFactor;
		if (angleDelta.GetLengthSquared() <= 0.000001f)
		{
			m_angularVelocity.Set(0.0f, 0.0f, 0.0f);
		}
		else
		{
			m_grabAngleOffset += angleDelta;
			if (m_grabAngleOffset.yaw < -gf_PI)
			{
				m_grabAngleOffset.yaw += gf_PI2;
			}
			else if (m_grabAngleOffset.yaw > gf_PI)
			{
				m_grabAngleOffset.yaw -= gf_PI2;
			}
			m_grabAngleOffset.yaw = m_yawBounds.Clamp(m_grabAngleOffset.yaw);
			m_grabAngleOffset.pitch = m_pitchBounds.Clamp(m_grabAngleOffset.pitch);
			m_orientation = m_focusOrientation * Quat_tpl<double>::CreateRotationYPR(AngYPR_tpl<double>(m_grabAngleOffset));
			const float slowdownFactor = 1.0f - std::min(1.0f, frameTime * m_rGrabCameraControlParams->rotationSlowdown);
			m_angularVelocity *= slowdownFactor;
			needsUpdate = true;
		}
		m_grabCameraNeedsUpdating = true;
	}

	return needsUpdate;
}

void CVirtualVolumeCameraController::StopGrabCamera()
{
	m_grabCameraNeedsUpdating = false;
	m_zoomSpeed = 0.0;
	m_panVelocity.zero();
	m_angularVelocity.Set(0.0f, 0.0f, 0.0f);
}

bool CVirtualVolumeCameraController::DoesGrabCameraNeedUpdating() const
{
	return m_grabCameraNeedsUpdating;
}

#include "StdAfx.h"
#include "GrabCameraController.h"

#include <ICIGUI/SGrabCameraControlParams.h>

#include <algorithm>
#include <cfloat>
#include <cmath>

CGrabCameraController::CGrabCameraController(const SGrabCameraControlParams* grabCameraControlParams)
	: m_rGrabCameraControlParams(grabCameraControlParams)
	, m_orientation(IDENTITY)
	, m_deltaOrientation(IDENTITY)
	, m_focusPoint(ZERO)
	, m_panVelocity(ZERO)
	, m_zoomSpeed(0.0f)
	, m_distanceFactor(1.0f)
	, m_minimumDistance(0.0f)
	, m_cameraNeedsUpdating(false)
{
}

void CGrabCameraController::ApplyCameraRotation(const Quat_tpl<double>& modRot)
{
	m_deltaOrientation = modRot * m_deltaOrientation;
}

void CGrabCameraController::ResetCameraPan()
{
	m_focusPoint.zero();
}

void CGrabCameraController::SetDistanceFactor(float distance)
{
	m_distanceFactor = distance;
}

void CGrabCameraController::SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance)
{
	m_focusPoint = focusPoint;
	m_minimumDistance = minimumDistance;
}

float CGrabCameraController::GetDistanceFactor() const
{
	return m_distanceFactor;
}

void CGrabCameraController::ApplyCameraZoom(float zoomDelta)
{
	const float distanceRange = m_rGrabCameraControlParams->maxDistanceFactor - m_rGrabCameraControlParams->minDistanceFactor;
	const float normalizedDistance = (m_distanceFactor - m_rGrabCameraControlParams->minDistanceFactor) / distanceRange;
	const float speedScale = (m_rGrabCameraControlParams->maxZoomSpeed - 0.1f) * normalizedDistance * normalizedDistance * normalizedDistance + 0.1f;
	m_zoomSpeed -= speedScale * (zoomDelta * m_rGrabCameraControlParams->zoomSensitivity);
	if (m_zoomSpeed > m_rGrabCameraControlParams->maxZoomSpeed)
	{
		m_zoomSpeed = m_rGrabCameraControlParams->maxZoomSpeed;
	}
}

void CGrabCameraController::SetOrientation(const QuatT_tpl<double>& newOrientation)
{
	m_orientation = newOrientation.q;
}

bool CGrabCameraController::Update(float frameTime)
{
	m_cameraNeedsUpdating = false;

	const float rotFactor = std::min(1.0f, frameTime * m_rGrabCameraControlParams->rotationDamping);
	const Vec3_tpl<double> deltaRot = m_deltaOrientation.v * static_cast<double>(rotFactor);

	const float panFactor = std::min(1.0f, frameTime * m_rGrabCameraControlParams->panDamping);
	const Vec3_tpl<double> deltaPan = m_panVelocity * static_cast<double>(panFactor);

	if (m_zoomSpeed > FLT_EPSILON || m_zoomSpeed < -FLT_EPSILON)
	{
		m_distanceFactor += m_zoomSpeed * frameTime;
		m_distanceFactor = std::clamp(m_distanceFactor, m_rGrabCameraControlParams->minDistanceFactor, m_rGrabCameraControlParams->maxDistanceFactor);
		m_zoomSpeed *= std::max(0.0f, 1.0f - frameTime * m_rGrabCameraControlParams->zoomDamping);
		if (std::abs(m_zoomSpeed) <= FLT_EPSILON)
		{
			m_zoomSpeed = 0.0f;
		}
		m_cameraNeedsUpdating = true;
	}

	if (deltaPan.GetLengthSquared() > 1e-6)
	{
		m_focusPoint += deltaPan;
		m_panVelocity -= deltaPan;
		m_cameraNeedsUpdating = true;
	}
	else
	{
		m_panVelocity.zero();
	}

	if (deltaRot.GetLengthSquared() > 1e-6)
	{
		const Quat_tpl<double> stepQuat = Quat_tpl<double>::CreateRotationXYZ(Ang3_tpl<double>(deltaRot.x, deltaRot.y, deltaRot.z));
		m_orientation = (stepQuat * m_orientation).GetNormalized();
		m_deltaOrientation.v -= deltaRot;
		m_cameraNeedsUpdating = true;
	}
	else
	{
		m_deltaOrientation.SetIdentity();
	}

	return m_cameraNeedsUpdating;
}

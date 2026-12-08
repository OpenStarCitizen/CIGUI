#pragma once

#include "PickableCameraControllerBase.h"
#include <CrySystem/TimeValue.h>

struct SGrabCameraControlParams;

class CVirtualVolumeCameraController : public CPickableCameraControllerBase
{
public:
	struct SBounds1D
	{
		float Clamp(float input) const
		{
			return clamp_tpl(input, m_min, m_max);
		}

		float m_min;
		float m_max;
	};

	explicit CVirtualVolumeCameraController(const SGrabCameraControlParams* grabCameraControlParams);
	virtual ~CVirtualVolumeCameraController() override = default;

	virtual void ResetViewDistance() override;
	virtual void SetViewDistance(double newViewDistance) override;
	virtual void SetMinViewDistance(double minDistance) override;
	virtual void SetMaxViewDistance(double maxDistance) override;
	virtual void SetPitchBounds(float min, float max) override;
	virtual void SetYawBounds(float min, float max) override;
	virtual void ResetCameraPan() override;
	virtual void SetOrientation(const Quat_tpl<double>& newOrientation) override;
	virtual void SetOrientation(const Quat_tpl<double>& planeOrientation, float pitchRad, float yawRad) override;
	virtual void UpdateOrientation(const Quat_tpl<double>& newOrientation) override;
	virtual double GetViewDistance() const override;
	virtual double GetMinViewDistance() const override;
	virtual double GetMaxViewDistance() const override;
	virtual const double GetZoomSpeed() const override;
	virtual const Vec3_tpl<double> GetCameraFocus() const override;
	virtual const Vec3_tpl<double> GetPanVelocity() const override;
	virtual const AngYPR_tpl<float> GetAngularVelocity() const override;
	virtual const Quat_tpl<double> GetFocusOrientation() const override;
	virtual const Quat_tpl<double> GetOrientation() const override;
	virtual const AngYPR_tpl<float> GetGrabAngleOffset() const override;
	virtual void BeginAutomaticPanTimer(float movementDuration) override;
	virtual void BeginAutomaticRotateTimer(float movementDuration) override;
	virtual void BeginAutomaticZoomTimer(float movementDuration) override;
	virtual void SetAutomaticCamera(bool isUpdatingAutomaticCamera) override;
	virtual void SetPositionTarget(const Vec3_tpl<double>& currentPosition, const Vec3_tpl<double>& targetPosition) override;
	virtual void SetOrientationTarget(const Quat_tpl<double>& targetOrientation, float initialPitchOffsetRad, float initialYawOffsetRad) override;
	virtual void SetViewDistanceTarget(double targetDistance) override;
	virtual void UpdatePositionStart(const Vec3_tpl<double>& startPosition) override;
	virtual void UpdatePositionTarget(const Vec3_tpl<double>& targetPosition) override;
	virtual bool UpdateAutomaticCameraPan(Vec3_tpl<double>& newPosition) override;
	virtual bool UpdateAutomaticCameraRotate(Quat_tpl<double>& newOrientation) override;
	virtual bool UpdateAutomaticCameraZoom(double& newViewDistance) override;
	virtual bool IsAutomaticCameraUpdating() const override { return m_isUpdatingAutomaticCamera; }
	virtual void ApplyCameraPan(const Vec3_tpl<double>& modPan) override;
	virtual void ApplyCameraRotation(float deltaYaw, float deltaPitch) override;
	virtual void ApplyCameraZoom(float fZoomDelta) override;
	virtual bool GrabUpdate(float frameTime) override;
	virtual void StopGrabCamera() override;
	virtual bool DoesGrabCameraNeedUpdating() const override;

private:
	const SGrabCameraControlParams* m_rGrabCameraControlParams;
	bool m_isUpdatingAutomaticCamera;
	bool m_grabCameraNeedsUpdating;
	SBounds1D m_pitchBounds;
	SBounds1D m_yawBounds;
	double m_zoomSpeed;
	double m_minimumDistance;
	double m_currentViewDistance;
	double m_targetViewDistance;
	double m_minimumZoomDistance;
	double m_maximumZoomDistance;
	double m_viewDistance;
	float m_zoomMovementDuration;
	CTimeValue m_cachedZoomFrameTime;
	AngYPR_tpl<float> m_grabAngleOffset;
	AngYPR_tpl<float> m_angularVelocity;
	Vec3_tpl<double> m_currentFocusPoint;
	Vec3_tpl<double> m_targetFocusPoint;
	Vec3_tpl<double> m_focusPoint;
	Vec3_tpl<double> m_panVelocity;
	float m_panMovementDuration;
	CTimeValue m_cachedPanFrameTime;
	Quat_tpl<double> m_currentOrientation;
	Quat_tpl<double> m_targetOrientation;
	Quat_tpl<double> m_orientation;
	Quat_tpl<double> m_currentFocusOrientation;
	Quat_tpl<double> m_targetFocusOrientation;
	Quat_tpl<double> m_focusOrientation;
	float m_rotateMovementDuration;
	CTimeValue m_cachedRotateFrameTime;
};

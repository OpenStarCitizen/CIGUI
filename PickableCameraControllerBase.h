#pragma once

#include <ICIGUI/IPickableCameraController.h>

class CPickableCameraControllerBase : public IPickableCameraController
{
public:
	virtual ~CPickableCameraControllerBase() override = default;

	virtual void ResetViewDistance() override {}
	virtual void SetViewDistance(double newViewDistance) override {}
	virtual void SetMinViewDistance(double minDistance) override {}
	virtual void SetMaxViewDistance(double maxDistance) override {}
	virtual void SetPitchBounds(float min, float max) override {}
	virtual void SetYawBounds(float min, float max) override {}
	virtual void ResetCameraPan() override {}
	virtual void SetOrientation(const Quat_tpl<double>& newOrientation) override {}
	virtual void SetOrientation(const Quat_tpl<double>& planeOrientation, float pitchRad, float yawRad) override {}
	virtual void UpdateOrientation(const Quat_tpl<double>& newOrientation) override {}
	virtual double GetViewDistance() const override { return 0.0; }
	virtual double GetMinViewDistance() const override { return 0.0; }
	virtual double GetMaxViewDistance() const override { return 0.0; }
	virtual const double GetZoomSpeed() const override { return 0.0; }
	virtual const Vec3_tpl<double> GetCameraFocus() const override { return Vec3_tpl<double>(ZERO); }
	virtual const Vec3_tpl<double> GetPanVelocity() const override { return Vec3_tpl<double>(ZERO); }
	virtual const AngYPR_tpl<float> GetAngularVelocity() const override { return AngYPR_tpl<float>(0.0f, 0.0f, 0.0f); }
	virtual const Quat_tpl<double> GetFocusOrientation() const override { return Quat_tpl<double>(IDENTITY); }
	virtual const Quat_tpl<double> GetOrientation() const override { return Quat_tpl<double>(IDENTITY); }
	virtual const AngYPR_tpl<float> GetGrabAngleOffset() const override { return AngYPR_tpl<float>(0.0f, 0.0f, 0.0f); }
	virtual void BeginAutomaticPanTimer(float movementDuration) override {}
	virtual void BeginAutomaticRotateTimer(float movementDuration) override {}
	virtual void BeginAutomaticZoomTimer(float movementDuration) override {}
	virtual void SetAutomaticCamera(bool isUpdatingAutomaticCamera) override {}
	virtual void SetPositionTarget(const Vec3_tpl<double>& currentPosition, const Vec3_tpl<double>& targetPosition) override {}
	virtual void SetOrientationTarget(const Quat_tpl<double>& targetOrientation, float initialPitchOffsetRad, float initialYawOffsetRad) override {}
	virtual void SetViewDistanceTarget(double targetDistance) override {}
	virtual void UpdatePositionStart(const Vec3_tpl<double>& startPosition) override {}
	virtual void UpdatePositionTarget(const Vec3_tpl<double>& targetPosition) override {}
	virtual bool UpdateAutomaticCameraPan(Vec3_tpl<double>& newPosition) override { return false; }
	virtual bool UpdateAutomaticCameraRotate(Quat_tpl<double>& newOrientation) override { return false; }
	virtual bool UpdateAutomaticCameraZoom(double& newViewDistance) override { return false; }
	virtual bool IsAutomaticCameraUpdating() const override { return false; }
	virtual void ApplyCameraPan(const Vec3_tpl<double>& modPan) override {}
	virtual void ApplyCameraRotation(float deltaYaw, float deltaPitch) override {}
	virtual void ApplyCameraZoom(float fZoomDelta) override {}
	virtual bool GrabUpdate(float frameTime) override { return false; }
	virtual void StopGrabCamera() override {}
	virtual bool DoesGrabCameraNeedUpdating() const override { return false; }
};

#pragma once

#include <CryMath/Cry_Geo.h>

struct SGrabCameraControlParams;

class CGrabCameraController
{
public:
	explicit CGrabCameraController(const SGrabCameraControlParams* grabCameraControlParams);
	virtual ~CGrabCameraController() = default;

	void ApplyCameraRotation(const Quat_tpl<double>& modRot);
	void ResetCameraPan();
	void SetDistanceFactor(float distance);
	void SetCameraFocus(const Vec3_tpl<double>& focusPoint, float minimumDistance);
	float GetDistanceFactor() const;
	void ApplyCameraZoom(float zoomDelta);
	void SetOrientation(const QuatT_tpl<double>& newOrientation);
	virtual bool Update(float frameTime);

protected:
	const SGrabCameraControlParams* m_rGrabCameraControlParams;
	Quat_tpl<double> m_orientation;
	Quat_tpl<double> m_deltaOrientation;
	Vec3_tpl<double> m_focusPoint;
	Vec3_tpl<double> m_panVelocity;
	float m_zoomSpeed;
	float m_distanceFactor;
	float m_minimumDistance;
	bool m_cameraNeedsUpdating;
};

#pragma once

#include "PickableObjects/PickableObjectBase.h"

struct SGrabCameraControlParams;
struct SPickableCreate_VirtualVolume;

class CPickableObjectVirtualVolume : public CPickableObjectBase
{
public:
	explicit CPickableObjectVirtualVolume(const SPickableCreate_VirtualVolume& rParams);
	virtual ~CPickableObjectVirtualVolume() override = default;

	virtual void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	virtual bool TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult) override;
	virtual Vec3_tpl<double> GetPosition() const override;
	virtual void SetGrabVerticalRotationAbility(const bool isEnabled) override;
	virtual void SetGrabHorizontalRotationAbility(const bool isEnabled) override;
	virtual void SetGrabPanAbility(const bool isEnabled) override;
	virtual void SetGrabZoomAbility(const bool isEnabled) override;
	virtual void StartStopRotating(bool bValue) override;
	virtual void StartStopPanning(bool bValue) override;
	virtual void StartStopZooming(bool bValue) override;
	virtual bool IsGrabActive() const override;
	virtual IPickableObject* GetPickedObjectToRotate() override { return nullptr; }
	virtual bool UpdateGrabControls() override;
	virtual void StopGrabControls() override;
	virtual void StandaloneGrabRotate(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd) override;
	virtual void StandaloneGrabPan(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd) override;
	virtual EPickableCollision GetCollisionType() const override;
	virtual IPickableCameraController* GetCameraController() const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual bool ShouldBlockCursor() const override { return false; }
	virtual bool IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const override;

private:
	CTimeValue m_cachedFrameTime;
	const SGrabCameraControlParams* m_grabCameraControlParams;
	IPickableCameraController* m_pCameraController;
	EPickableCollision m_collisionType;
	IEntityPtr m_pHostEntity;
	float m_zoomLevel;
	float m_depthOffset;
	Vec3_tpl<double> m_viewDir;
	Vec3_tpl<float> m_cachedGrabPoint;
	bool m_isGrabPanEnabled;
	bool m_isGrabRotHorizontalEnabled;
	bool m_isGrabRotVerticalEnabled;
	bool m_isGrabZoomEnabled;
	bool m_grabCameraIsRotating;
	bool m_grabCameraIsPanning;
	bool m_grabCameraIsZooming;
	bool m_isUpdatingGrabController;
	bool m_isGrabRotationActive;
	bool m_isGrabPanActive;
	bool m_hasCachedMouse;
};

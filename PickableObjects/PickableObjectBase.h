#pragma once


#include "Multithreading/CigConcurrentAccessCheck.h"
#include "CryCore/Containers/CryTag.h"
#include <list>
#include <vector>

class CPickableObjectBase : public IPickableObject
{
public:
	CPickableObjectBase();
	~CPickableObjectBase() override;

	void SetParent(IPickableObject* pParent) override;
	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override {}
	ECursor GetCursor() const override;
	bool Is3D() const override { return m_is3D; }
	bool IsHeld() const override;
	void ClearPoint() override {}
	void ClearCursorDown() override;
	bool TracePoint(const Vec2_tpl<float>& uvPos) override { return false; }
	bool TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult) override { return false; }
	EPickableSolid GetInteractionRayType() const override { return static_cast<EPickableSolid>(0); }
	int GetPriority2D() const override;
	const STag& GetTag() const override;
	Vec3_tpl<double> GetPosition() const override;
	Vec2_tpl<float> GetCursorUVPosition() const override
	{
		return Vec2_tpl<float>(-1.0f, -1.0f);
	}
	float GetBoundsRadius() const override { return 0.0f; }
	bool GetHasPickedObjects() const override;
	bool HasChildren() const override { return false; }

	void SetSelectedForRotation(bool bValue) override {}
	void SetRotationFocusToPickedChild() override {}
	void SetRotationFocus(const Vec3_tpl<double>& focusPoint) override {}
	void SetGrabVerticalRotationAbility(const bool bAllowed) override {}
	void SetGrabHorizontalRotationAbility(const bool bAllowed) override {}
	void SetGrabPanAbility(const bool bAllowed) override {}
	void SetGrabZoomAbility(const bool bAllowed) override {}
	void StartStopRotating(bool bValue) override {}
	void StartStopPanning(bool bValue) override {}
	void StartStopZooming(bool bValue) override {}
	bool IsGrabActive() const override { return false; }
	IPickableObject* GetPickedObjectToRotate() override;
	bool TryGrabRotate(const Vec3_tpl<double>& oldGrabPos, const Vec3_tpl<double>& newGrabPoint, const Vec3_tpl<double>& pivotPos, AngYPR_tpl<float>& rOUT_Angle, float responsiveness) const override { return false; }
	Vec3_tpl<double> TransformGrabPoint(const Vec3_tpl<double>& newGrabPoint) const override;
	const CCamera& GetViewCamera() const override
	{
		return m_pParent->GetViewCamera();
	}
	bool CanInteractWith() const override { return true; }
	bool UpdateGrabControls() override { return true; }
	void StopGrabControls() override {}
	void StandaloneGrabRotate(const Vec3_tpl<double>& pos, const Vec3_tpl<double>& rot) override {}
	void StandaloneGrabPan(const Vec3_tpl<double>& pos, const Vec3_tpl<double>& delta) override {}
	bool IsHolographic() const override { return false; }
	EPickableCollision GetCollisionType() const override { return static_cast<EPickableCollision>(0); }
	IPickableCameraController* GetCameraController() const override { return nullptr; }
	void DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const override {}
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override {}
	const Color_tpl<float> DebugGUI_GetTextColor(DebugGuiUser::SPickableObject_Info& rResult) const override;
	void DebugGUI_DisplayBounds(bool display) const override {}
	bool ShouldBlockCursor() const override { return true; }
	bool HasHoverFriction(Vec3_tpl<float>& rOUT_elementSize, bool& rOUT_bHoverStateEnabled) const override;
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	IEntityPtr GetEntityHost() const override;
	bool ChildHasBlockable() const override { return false; }
	Vec3_tpl<double> GetLastIntersect() const override;
	const IPickableObject* GetParent() const override
	{
		return m_pParent;
	}
	bool IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override { return false; }
	bool IntersectsLine(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const override { return false; }
	void GetPointIntersectionRecursive(const Vec2_tpl<float>& point, std::vector<SPickableIntersection>& outPickablesUnderMouse) const override;
	void GetLineIntersectionRecursive(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, std::vector<SPickableIntersection>& outPickablesUnderMouse) const override;
	void RemoveNavigable() override {}
	Vec3_tpl<double> TransformObjectPosition(Vec3_tpl<double> objectPosition) const override;
	Vec3_tpl<double> TransformObjectPosition3D(Vec3_tpl<double> objectPosition) const override;
	bool GetCursorOver() const override { return false; }
	void UpdateRadialTransformOffset(float newOffset, bool updateParent) override;

protected:
	void AddChild(IPickableObject* pPickable) override {}
	void RemoveChild(IPickableObject* pPickable) override {}

	virtual bool TracePointChildren(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, bool unpickClearPoint);
	virtual Vec3_tpl<double> OnTransformObjectPosition(Vec3_tpl<double> objectPosition) const;

	void UpdatePickedObjects(std::vector<IPickableObject*>& rPickedObjects, std::vector<IPickableObject*>& rNewPickedObjects, bool unpickedClearPoint);
	void SortPickables(std::list<IPickableObject*>& rPickables, const Vec3_tpl<double>& sortOrigin);

	STag m_tag;
	std::list<IPickableObject*> m_childPickable;
	std::vector<IPickableObject*> m_pickedObjects;
	int m_priority;
	bool m_is3D;
	bool m_isPickedThroughHoloVolume;
	float m_radialTransformOffset;
	mutable CIGExclusiveAccessCheck m_stateAccess;
	IPickableObject* m_pParent;
};

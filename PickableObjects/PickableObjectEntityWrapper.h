#pragma once

#include "PickableObjects/PickableObjectBase3D.h"
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Geo.h>

struct IBuildingBlocksGrabControlsPolicy;
struct IUIEntityServiceWrapper;

class CPickableObjectEntityWrapper : public CPickableObjectBase3D
{
public:
	CPickableObjectEntityWrapper(EPickableSolid solidType, EPickableCollision collisionType, const IUIEntityServiceWrapper* rWrapper, IBuildingBlocksGrabControlsPolicy* pGrabPolicy, IEntityPtr hostPtr);
	~CPickableObjectEntityWrapper() override = default;

	bool TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult) override;
	Vec3d GetPosition() const override;
	float GetBoundsRadius() const override;
	void SetSelectedForRotation(bool bValue) override;
	void StartStopRotating(bool bValue) override;
	IPickableObject* GetPickedObjectToRotate() override { return this; }
	bool TryGrabRotate(const Vec3d& oldGrabPos, const Vec3d& newGrabPoint, const Vec3d& pivotPos, AngYPR& rOUT_Angle, float responsiveness) const override;
	Vec3d TransformGrabPoint(const Vec3d& newGrabPoint) const override;
	bool IsHolographic() const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	IEntityPtr GetEntityHost() const override;
	bool IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const override;

private:
	bool GetGrabPoint(const Lineseg_tpl<double>& lineSeg, const Vec3d& objPos, const AABB_tpl<double>& objectBounds, Vec3d& newGrabPoint) const;

	Vec3d m_cachedGrabPoint;
	IBuildingBlocksGrabControlsPolicy* m_pGrabPolicy;
	const IUIEntityServiceWrapper* m_rWrapper;
	IEntityPtr m_hostPtr;
	bool m_isSelected;
	bool m_isRotating;

	struct
	{
		uint32 m_hitTick;
	} m_debugInfo;
};

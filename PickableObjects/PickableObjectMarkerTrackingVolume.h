#pragma once

#include "PickableObjects/PickableObjectBase.h"

struct IMarkerTrackingVolume;
struct SPickableCreate_MarkerTrackingVolume;

class CPickableObjectMarkerTrackingVolume : public CPickableObjectBase
{
public:
	explicit CPickableObjectMarkerTrackingVolume(const SPickableCreate_MarkerTrackingVolume& rParams);
	~CPickableObjectMarkerTrackingVolume() override = default;

	bool TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult) override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	IEntityPtr GetEntityHost() const override;
	bool IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const override;

private:
	IMarkerTrackingVolume* m_rMarkerTrackingVolume;
};

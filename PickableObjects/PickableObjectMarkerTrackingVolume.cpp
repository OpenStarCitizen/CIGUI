#include "StdAfx.h"
#include "PickableObjects/PickableObjectMarkerTrackingVolume.h"
#include <IGameDll/UI/IMarkerTrackingVolume.h>
#include <CryEntitySystem/IEntity.h>

CPickableObjectMarkerTrackingVolume::CPickableObjectMarkerTrackingVolume(const SPickableCreate_MarkerTrackingVolume& rParams)
	: m_rMarkerTrackingVolume(rParams.m_rMarkerTrackingVolume)
{
	m_is3D = true;
}

void CPickableObjectMarkerTrackingVolume::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	const IEntityPtr entityPtr = m_rMarkerTrackingVolume->GetEntityPtr();
	const char* name = entityPtr ? entityPtr->GetName() : "unknown";
	rResult.m_name.Format("%s", name);
	rResult.m_type = "MarkerTracking";
}

bool CPickableObjectMarkerTrackingVolume::TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult)
{
	return m_rMarkerTrackingVolume->TraceLine(osStart, osEnd, outResult);
}

bool CPickableObjectMarkerTrackingVolume::IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const
{
	return m_rMarkerTrackingVolume->TraceLine(wsStart, wsEnd, outResult);
}

IEntityPtr CPickableObjectMarkerTrackingVolume::GetEntityHost() const
{
	return m_rMarkerTrackingVolume->GetEntityPtr();
}

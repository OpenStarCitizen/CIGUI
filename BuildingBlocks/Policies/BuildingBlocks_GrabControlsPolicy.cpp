#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GrabControlsPolicy.h"

#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Math/Cry_Camera.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <algorithm>
#include <limits>

CBuildingBlocks_GrabControlsPolicy::CBuildingBlocks_GrabControlsPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_GrabControlsPolicyDef& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_rWidgetDef(rWidgetDef)
	, m_currentRotation(0.0f, 0.0f, 0.0f)
	, m_deltaRotation(0.0f, 0.0f, 0.0f)
	, m_cachedMousePos(0.0, 0.0, 0.0)
	, m_isUpdateEnabled(false)
	, m_isRotationCapped(rWidgetDef.m_pitchRestrictions.get() != nullptr || rWidgetDef.m_yawRestrictions.get() != nullptr)
{
	m_cachedTimestamp = gEnv->pTimer->GetFrameStartTime();
}

EBuildingBlocks_GrabBounds::Enum CBuildingBlocks_GrabControlsPolicy::GetGrabBoundsShape() const
{
	return m_rWidgetDef.m_grabBounds;
}

float CBuildingBlocks_GrabControlsPolicy::GetGrabResponsiveness() const
{
	return m_rWidgetDef.m_grabResponsiveness;
}

void CBuildingBlocks_GrabControlsPolicy::AddDeltaRotation(const AngYPR_tpl<float>& deltaRot)
{
	m_deltaRotation += deltaRot;
	m_isUpdateEnabled = true;
}

void CBuildingBlocks_GrabControlsPolicy::AddPlanarDeltaRotation(const Vec3_tpl<double>& mousePos, const CCamera& cam)
{
	const Vec3_tpl<double> viewDir = Vec3_tpl<double>(Vec3(cam.GetViewdir()));
	const Vec3_tpl<double> moveDelta = mousePos - m_cachedMousePos;
	const Vec3_tpl<double> axis = viewDir.Cross(moveDelta).GetNormalized();
	const float angle = static_cast<float>((m_cachedMousePos - mousePos).GetLength()) * m_rWidgetDef.m_grabResponsiveness;
	if ((m_cachedMousePos - mousePos).GetLengthSquared() > std::numeric_limits<double>::epsilon())
	{
		const Quat_tpl<double> newDeltaRot = Quat_tpl<double>::CreateRotationAA(static_cast<double>(angle), axis);
		AddDeltaRotation(AngYPR_tpl<float>(newDeltaRot));
		return;
	}
	const Quat_tpl<double> newDeltaRot = Quat_tpl<double>::CreateRotationAA(static_cast<double>(angle), axis);
	AddDeltaRotation(AngYPR_tpl<float>(newDeltaRot));
}

void CBuildingBlocks_GrabControlsPolicy::CacheMousePos(const Vec3_tpl<double>& mousePos)
{
	m_cachedMousePos = mousePos;
}

EGrabRotationMode::Enum CBuildingBlocks_GrabControlsPolicy::GetGrabRotationMode() const
{
	return m_rWidgetDef.m_grabRotationMode;
}

Quat_tpl<double> CBuildingBlocks_GrabControlsPolicy::GetCurrentRotation() const
{
	return Quat_tpl<double>::CreateRotationYPR(AngYPR_tpl<double>(m_currentRotation));
}

bool CBuildingBlocks_GrabControlsPolicy::PrepareUpdate()
{
	const CTimeValue currentTimestamp = gEnv->pTimer->GetFrameStartTime();
	if (!m_isUpdateEnabled)
	{
		m_cachedTimestamp = currentTimestamp;
		return true;
	}

	const float deltaTime = static_cast<float>((currentTimestamp - m_cachedTimestamp).GetSeconds());
	const float rotationSpeedScale = deltaTime * m_rWidgetDef.m_grabRotationSpeed;
	const AngYPR_tpl<float> appliedDelta = (rotationSpeedScale < 1.0f)
		? (m_deltaRotation * rotationSpeedScale)
		: m_deltaRotation;

	const Quat_tpl<float> appliedQuat = Quat_tpl<float>::CreateRotationYPR(appliedDelta);
	if ((1.0f - appliedQuat.w) > 1.0e-6f)
	{
	}

	const float slowdownFactor = 1.0f - std::min(1.0f, deltaTime * m_rWidgetDef.m_grabRotationSlowdown);
	m_deltaRotation = m_deltaRotation * slowdownFactor;

	const Quat_tpl<float> remainingQuat = Quat_tpl<float>::CreateRotationYPR(m_deltaRotation);
	if (1.0 - static_cast<double>(remainingQuat.w) <= 1.0e-6)
	{
		m_deltaRotation = AngYPR_tpl<float>(0.0f, 0.0f, 0.0f);
		m_isUpdateEnabled = false;
	}

	m_cachedTimestamp = currentTimestamp;
	return true;
}

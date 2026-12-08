#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include "Defs/BindingsOperations_def.h"

#include <CryCore/Math/Cry_AngYPR.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CrySystem/TimeValue.h>

class CBuildingBlocks_SceneNode;
class CCamera;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_GrabControlsPolicyDef;

class CBuildingBlocks_GrabControlsPolicy
	: public CBuildingBlocks_PolicyBase
	, public IBuildingBlocksGrabControlsPolicy
{
public:
	CBuildingBlocks_GrabControlsPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_GrabControlsPolicyDef& rWidgetDef);
	virtual ~CBuildingBlocks_GrabControlsPolicy() override = default;

	virtual bool PrepareUpdate() override;
	virtual uint32 GetType() const override { return 1111577159u; }

	virtual EBuildingBlocks_GrabBounds::Enum GetGrabBoundsShape() const override;
	virtual float GetGrabResponsiveness() const override;
	virtual void AddDeltaRotation(const AngYPR_tpl<float>& deltaRot) override;
	virtual Quat_tpl<double> GetCurrentRotation() const override;
	virtual void AddPlanarDeltaRotation(const Vec3_tpl<double>& mousePos, const CCamera& cam) override;
	virtual void CacheMousePos(const Vec3_tpl<double>& mousePos) override;
	virtual EGrabRotationMode::Enum GetGrabRotationMode() const override;

private:
	const SBuildingBlocks_GrabControlsPolicyDef& m_rWidgetDef;
	AngYPR_tpl<float> m_currentRotation;
	AngYPR_tpl<float> m_deltaRotation;
	Vec3_tpl<double> m_cachedMousePos;
	bool m_isUpdateEnabled;
	bool m_isRotationCapped;
	CTimeValue m_cachedTimestamp;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Vector2.h>
#include <CrySystem/TimeValue.h>
#include <ICIGUI/IBuildingBlocksTooltipPolicy.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_TooltipPolicyDef;

class CBuildingBlocks_TooltipPolicy
	: public CBuildingBlocks_PolicyBase
	, public IBuildingBlocksTooltipPolicy
{
public:
	CBuildingBlocks_TooltipPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_TooltipPolicyDef& rWidgetDef);
	virtual ~CBuildingBlocks_TooltipPolicy() override = default;

	virtual bool PrepareUpdate() override;
	virtual uint32 GetType() const override { return 1347701844u; }

	virtual void UpdateCursorPos(const Vec2_tpl<float>& cursorPos) override;
	virtual void SetCursorOver(bool bCursorOver) override;

	void TerminateActiveTooltip();
	void UpdateTooltipLabel();

private:
	virtual const CLocString& GetLocalizationField(EBuildingBlocksLocalizationField::Enum field) const override;

	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_canvas;
	CTimeValue m_hoverStartTime;
	Vec2_tpl<float> m_tooltipPos;
	Vec2_tpl<float> m_cachedTooltipPos;
	bool m_active;
	const CLocString m_defaultLocalizedString;
	const SBuildingBlocks_TooltipPolicyDef& m_rWidgetDef;
	bool m_isCursorOver;
};

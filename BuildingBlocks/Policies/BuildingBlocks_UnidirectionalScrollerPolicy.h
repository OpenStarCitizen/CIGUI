#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Vector3.h>
#include <CrySystem/TimeValue.h>
#include <ICIGUI/IBuildingBlocksScrollBarListener.h>
#include <ICIGUI/IBuildingBlocksScrollPolicy.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksScrollBarComponent;
struct SBuildingBlocks_UnidirectionalScroller;

class CBuildingBlocks_UnidirectionalScrollerPolicy
	: public CBuildingBlocks_PolicyBase
	, public IBuildingBlocksScrollPolicy
	, public IBuildingBlocksScrollBarListener
{
public:
	CBuildingBlocks_UnidirectionalScrollerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_UnidirectionalScrollerPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_UnidirectionalScroller& rWidgetDef);
	virtual ~CBuildingBlocks_UnidirectionalScrollerPolicy() override = default;

	virtual bool PrepareUpdate() override;
	virtual uint32 GetType() const override { return 1280459603u; }

	virtual void OnLayoutUpdated() override;
	virtual void ScrollToElementIndex(uint16 index) override;
	virtual void ScrollByIncrement(Vec3_tpl<int> increments, bool anim) override;
	virtual void UpdateScrollIndex() override;
	virtual void HandleMouseWheel(float scrollVal, IEntityPtr userPtr) override;
	virtual void RegisterScrollBar(IBuildingBlocksScrollBarComponent& rScrollBarComponent) override;
	virtual uint64 GetVirtualIndex() const override { return m_virtualPosition.m_index; }
	virtual Vec3_tpl<float> GetAbsoluteOffsets() const override;
	virtual Vec3_tpl<float> GetOffsets() const override;
	virtual float GetAlphaOverride() const override;
	virtual bool GetMouseWheelSelection() const override;
	virtual bool IsThrottled() const override;
	virtual void SetThrottleTime() override;

	virtual void UnregisterScrollBar(IBuildingBlocksScrollBarComponent& rScrollBarComponent) override;
	virtual void SetScrollPosition(float ratio) override;
	virtual void IncrementScrollPosition(int incr) override;
	virtual void UpdateSize() override;

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;

private:
	void ScrollToPixelPosition(float pos, bool anim);
	void ScrollByItemIncrement(int incr, bool anim);
	void UpdateAutoScroll();
	float GetRatioFromPos(float pos) const;
	EBuildingBlocks_ScrollBehavior::Enum GetScrollBehavior() const;
	EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum GetAutoScrollBehavior() const;
	EBuildingBlocks_UnidirectionalScrollDirection::Enum GetScrollDirection() const;
	AABB_tpl<float> GetTotalBounds() const;

	IBuildingBlocksScrollBarComponent* m_pScrollBarNode;
	CTimeValue m_scrollStartTime;
	SBuildingBlocks_VirtualScrollPosition m_virtualPosition;
	const SBuildingBlocks_UnidirectionalScroller* const m_pWidgetDef;
	float m_currentScrollOffset;
	float m_targetScrollOffset;
	float m_scrollOffsetDiff;
	float m_negativeOffset;
	float m_alphaOverride;
	uint32 m_audioId;
	CTimeValue m_scrollThrottleTimestamp;
	bool m_mouseWheelSelection;
	uint16 m_scrollIndex;
};

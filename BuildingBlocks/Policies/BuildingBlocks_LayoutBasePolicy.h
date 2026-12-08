#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/Math/Cry_Vector4.h>
#include <CrySystem/TimeValue.h>
#include <ICIGUI/IBuildingBlocksLayoutPolicy.h>
#include <vector>

class CBindingsURL;
struct SBuildingBlocks_LayoutPolicyBase;
struct SBuildingBlocks_WidgetBaseDef;

class CBuildingBlocks_LayoutBasePolicy
	: public CBuildingBlocks_PolicyBase
	, public IBuildingBlocksLayoutPolicy
{
public:
	struct SBoundsOrderPair
	{
		int64 m_order = 0;
		Vec4_tpl<float> m_bounds;
		bool m_isDropTarget = false;
	};

	struct SItemBoundsCaptureItem
	{
		Vec4_tpl<float> m_bounds;
		bool m_isDropTarget = false;
	};

	struct SNodeOrderPair
	{
		int64 m_order = 0;
		CBuildingBlocks_SceneNode* m_pNode = nullptr;
	};

	CBuildingBlocks_LayoutBasePolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_LayoutPolicyBase& rWidgetDef);
	virtual ~CBuildingBlocks_LayoutBasePolicy() override = default;

	virtual bool PrepareUpdate() override;

	virtual uint32 GetType() const override
	{
		return 0x4142594Cu;
	}

	virtual void ProcessLayout(uint8 autoSizeComputePass) override {}
	virtual void SetRequiresSort(bool requiresSort) override;
	virtual AABB_tpl<float> GetTotalBounds() const override;

	virtual EBuildingBlocks_UnidirectionalScrollDirection::Enum GetImpliedScrollDirection() const override
	{
		return EBuildingBlocks_UnidirectionalScrollDirection::DeriveFromLayout;
	}

	virtual uint16 GetStampOrderIndex() const override;
	virtual void CreateDragStamp(const SBuildingBlocks_WidgetBaseDef& rStampDef, const CBindingsURL& rNamespace) override;
	virtual void MoveDragStamp(const Vec3_tpl<float>& cursorPos) override;
	virtual void RemoveDragStamp() override;
	virtual SBuildingBlocks_VirtualScrollPosition CalculateVirtualScrollPosition(const Vec3_tpl<float>& absoluteScrollPos) const override;
	virtual uint64 CalculateVisualElementCount() const override;

protected:
	virtual uint16 GetReorderIndexFromBounds(const Vec4_tpl<float>& bounds, const Vec3_tpl<float>& cursorPos, uint16 boundsIdx) const;

	void CheckRequiresSort();
	void CaptureItemBounds();
	void UnsetPendingReorder();
	bool UseCustomSort(std::vector<SNodeOrderPair, TempAllocator<SNodeOrderPair>>& nodeStorage);

	std::vector<SItemBoundsCaptureItem> m_itemBoundsCapture;
	CTimeValue m_orderTimer;
	AABB_tpl<float> m_layoutBounds;
	uint16 m_stampIdx;
	uint16 m_pendingStampIdx;
	uint16 m_stampOrderIdx;
	bool m_requiresSort;
	bool m_orderPending;
	bool m_deleteStamp;
};

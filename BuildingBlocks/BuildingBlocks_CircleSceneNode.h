#pragma once

#include "BuildingBlocks/BuildingBlocks_ShapeSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgetShape_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreStructPtr.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMovie/IUIAnimationSystem.h>
#include <vector>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPaintRenderNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct SBuildingBlocks_WidgetBaseDef;

struct SBuildingBlocks_WidgetCircleDef : public SBuildingBlocks_WidgetShapeDef
{
	virtual ~SBuildingBlocks_WidgetCircleDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetCircle";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetShapeDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetShapeDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocksWidgetType GetWidgetType() const override
	{
		return eWT_Circle;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Circle";
	}

	virtual void ClearCloneTarget() override;
	virtual void GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const override;

	uint8 m_segments = 6;
	float m_gapAngle = 0.0f;
	bool m_parallelGaps = false;
	float m_startAngle = 0.0f;
	float m_progress = 1.0f;
	float m_minProgressClamp = 0.0f;
	float m_maxProgressClamp = 1.0f;
	float m_minMeterClamp = 0.0f;
	float m_maxMeterClamp = 1.0f;
	EBuildingBlocks_SegmentProgressBehavior::Enum m_segmentProgressBehavior = EBuildingBlocks_SegmentProgressBehavior::Clip;
	UIAnimation::EEaseType m_segmentEasing = static_cast<UIAnimation::EEaseType>(0);
	bool m_flip = false;
	bool m_fillStroke = false;
	float m_fillStrokeWidth = 0.0f;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_startAngleWidget;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_progressAngleWidget;
	bool m_rotateStartAngleWidget = false;
	bool m_pivotStartAngleWidget = false;
	bool m_radialUV = false;
	bool m_rotateProgressAngleWidget = false;
	bool m_pivotProgressAngleWidget = false;
};

class CBuildingBlocks_CircleSceneNode : public CBuildingBlocks_ShapeSceneNode
{
public:
	CBuildingBlocks_CircleSceneNode(
		const SBuildingBlocks_WidgetCircleDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CircleSceneNode() override = default;

	static void StaticInitialize();

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

protected:
	virtual void OnSizeChange() override;
	virtual void OnPostInitialize() override;
	virtual void OnPostUpdate() override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rRenderNode) override;

private:
	void CreateNodes();

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

	const SBuildingBlocks_WidgetCircleDef* m_rCircleDef = nullptr;
	float m_localGapAngle = 0.0f;
	float m_localProgress = 1.0f;
	float m_localMinProgressClamp = 0.0f;
	float m_localMaxProgressClamp = 1.0f;
	float m_localMinMeterClamp = 0.0f;
	float m_localMaxMeterClamp = 0.0f;
	float m_localFillStrokeWidth = 0.0f;
	float m_localStartAngle = 0.0f;
	int64 m_localSegments = 6;
	int64 m_localSegmentProgressBehavior = 0;
	int64 m_localSegmentEasing = 0;
	bool m_localParallelGaps = false;
	bool m_localFlip = false;
	bool m_localFillStroke = false;
	bool m_localRotateStartAngleWidget = false;
	bool m_localPivotStartAngleWidget = false;
	bool m_localRotateProgressAngleWidget = false;
	bool m_localPivotProgressAngleWidget = false;
	CBuildingBlocks_SceneNode* m_pStartAngleWidget = nullptr;
	CBuildingBlocks_SceneNode* m_pProgressAngleWidget = nullptr;
};

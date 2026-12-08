#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Color.h>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_WidgetShapeDef;

class CBuildingBlocks_ShapeSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_ShapeSceneNode(
		const SBuildingBlocks_WidgetShapeDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_ShapeSceneNode() override = default;

	static void StaticInitialize();

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

protected:
	ColorB m_localFillColor = ColorB(255u, 66u, 255u, 255u);
	ColorB m_localStrokeColor = ColorB(255u, 66u, 255u, 255u);
	float m_localStrokeWidth = 1.0f;
	int64 m_localStrokeCapStyle = 0;
	int64 m_localStrokeJointStyle = 0;
	int64 m_localStrokeAlignment = 0;
	bool m_localDoFill = true;
	bool m_localDoStroke = false;
};

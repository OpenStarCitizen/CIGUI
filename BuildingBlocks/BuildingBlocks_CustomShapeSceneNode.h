#pragma once

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCorePrimitives.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Color.h>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_ColorBaseDef;

struct SBuildingBlocks_WidgetCustomShapeDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	virtual ~SBuildingBlocks_WidgetCustomShapeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetCustomShape";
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
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocksWidgetType GetWidgetType() const override
	{
		return eWT_CustomShape;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Custom Shape";
	}

	bool m_renderShape = true;
	bool m_flipHorizontal = false;
	bool m_flipVertical = false;
	DCString m_svgPath;
	bool m_enableColorOverlay = false;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	EBuildingBlocks_SVGScalingBehavior::Enum m_scalingBehavior = EBuildingBlocks_SVGScalingBehavior::Contain;
	float m_containPositionX = 0.5f;
	float m_containPositionY = 0.5f;
	bool m_enableNineSliceRect = false;
	SBuildingBlocks_TRBL m_nineSliceRect;
	float m_nineSliceScale = 1.0f;
	float m_strokeExtent = 1.0f;
	float m_playhead = 0.0f;
};

class CBuildingBlocks_CustomShapeSceneNode
	: public CBuildingBlocks_SceneNode
	, public IBuildingBlocksSVGUpdateListener
{
public:
	CBuildingBlocks_CustomShapeSceneNode(
		const SBuildingBlocks_WidgetCustomShapeDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CustomShapeSceneNode() override;

	static void StaticInitialize();

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	bool GetBooleanField_deprecated(EBuildingBlocksBooleanField::Enum field) const;
	int64 GetIntegerField_deprecated(EBuildingBlocksIntegerField::Enum field) const;
	float GetNumberField_deprecated(EBuildingBlocksNumberField::Enum field) const;
	const CryStringT<char>& GetStringField_deprecated(EBuildingBlocksStringField::Enum field) const;
	const Color_tpl<uint8>& GetColorField_deprecated(EBuildingBlocksColorField::Enum field) const;

protected:
	virtual void OnSVGUpdateEvent() override;
	virtual void OnKilled() override;
	virtual void OnRevived() override;

private:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

	ColorB m_localColor = ColorB(0xFFFFFFFFu);
	CryStringT<char> m_localSVGPath;
	float m_localContainPositionX = 0.5f;
	float m_localContainPositionY = 0.5f;
	float m_localNineSliceTop = 0.0f;
	float m_localNineSliceRight = 0.0f;
	float m_localNineSliceBottom = 0.0f;
	float m_localNineSliceLeft = 0.0f;
	float m_localNineSliceScale = 1.0f;
	float m_localStrokeExtent = 1.0f;
	float m_localPlayhead = 0.0f;
	int64 m_localScalingBehavior = 0;
	bool m_localRenderShape = true;
	bool m_localFlipHorizontal = false;
	bool m_localFlipVertical = false;
	bool m_localEnableColorOverlay = false;
	bool m_localEnableNineSliceRect = false;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetManufacturerLogoDef : public SBuildingBlocks_WidgetCanvasDef
{
	bool m_doOverrideColor = false;
	DataCoreOptional<SBuildingBlocks_ColorStyleDef> m_style;

	virtual ~SBuildingBlocks_WidgetManufacturerLogoDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetManufacturerLogo";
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
		return SBuildingBlocks_WidgetCanvasDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Widget - Manufacturer Logo";
	}
};

class CBuildingBlocks_ManufacturerLogoWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
	friend class _CBuildingBlocks_ManufacturerLogoWidgetSceneNode_AutoRegister;

public:
	CBuildingBlocks_ManufacturerLogoWidgetSceneNode(
		const SBuildingBlocks_WidgetManufacturerLogoDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);

protected:
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kColorFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kLocalizationFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kStringFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kNumberFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kIntegerFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kBooleanFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual void OnCallFunction(uint8 funcId) override;
	virtual void OnInitializeIntrinsicInputs() override;

private:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_WidgetManufacturerLogoDef* m_rComponentDef;
	int64 m_localColorStyle;
	Color_tpl<uint8> m_localColor;
};

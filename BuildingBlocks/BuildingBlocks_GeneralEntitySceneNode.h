#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEntitySceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>

struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIEntityService;
struct SCEntityClass;
struct SItemPreview_Config;

struct SBuildingBlocks_GeneralEntityDef : public SBuildingBlocks_WidgetBaseEntityDef
{
	DataCoreRecordRef<SCEntityClass> m_class;
	DataCoreRecordRef<SItemPreview_Config> m_previewConfig;

	virtual ~SBuildingBlocks_GeneralEntityDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_GeneralEntityWidget";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetBaseEntityDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetBaseEntityDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual const char* DebugGUI_GetTypeName() const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_GeneralEntity;
	}
};

class CBuildingBlocks_GeneralEntitySceneNode : public CBuildingBlocks_BaseEntitySceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_GeneralEntitySceneNode(
		const SBuildingBlocks_GeneralEntityDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_BaseEntitySceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rGeneralEntityDef(&rDef)
	{
	}

	virtual ~CBuildingBlocks_GeneralEntitySceneNode() override = default;

	virtual Vec3_tpl<float> GetInitialAutosizeCalculation() override;

protected:
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_BaseEntitySceneNode::s_kColorFieldUpdaterSettings[field];
		if (rBaseSettings.IsValid())
		{
			return rBaseSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_BaseEntitySceneNode::s_kLocalizationFieldUpdaterSettings[field];
		if (rBaseSettings.IsValid())
		{
			return rBaseSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_BaseEntitySceneNode::s_kStringFieldUpdaterSettings[field];
		if (rBaseSettings.IsValid())
		{
			return rBaseSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_BaseEntitySceneNode::s_kNumberFieldUpdaterSettings[field];
		if (rBaseSettings.IsValid())
		{
			return rBaseSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_BaseEntitySceneNode::s_kIntegerFieldUpdaterSettings[field];
		if (rBaseSettings.IsValid())
		{
			return rBaseSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_BaseEntitySceneNode::s_kBooleanFieldUpdaterSettings[field];
		if (rBaseSettings.IsValid())
		{
			return rBaseSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rService) override;

public:
	const SBuildingBlocks_GeneralEntityDef* m_rGeneralEntityDef = nullptr;
	CryStringT<char> m_localClassName;
};

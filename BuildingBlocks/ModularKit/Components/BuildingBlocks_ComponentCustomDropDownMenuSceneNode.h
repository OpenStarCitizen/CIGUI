#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryEntitySystem/IEntity.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Math.h>

class CBuildingBlocks_SceneNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_WidgetBaseDef;

struct SBuildingBlocks_ComponentCustomDropDownMenuDef : public SBuildingBlocks_WidgetCanvasDef
{
	DCString m_expandedVariable;
	CLocIdentifier m_text;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_content;
	EBuildingBlocks_DropdownAlignment::Enum m_expand = static_cast<EBuildingBlocks_DropdownAlignment::Enum>(0);

	virtual ~SBuildingBlocks_ComponentCustomDropDownMenuDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentCustomDropDownMenu";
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
		return "Component - Custom Dropdown Menu";
	}

	virtual const char* Development_GetURLDescriptor(uint64 index) const override
	{
		return (index == 0) ? m_expandedVariable.c_str() : nullptr;
	}
};

class CBuildingBlocks_CustomDropDownMenuComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_CustomDropDownMenuComponentSceneNode(
		const SBuildingBlocks_ComponentCustomDropDownMenuDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CustomDropDownMenuComponentSceneNode() override = default;

	virtual void PostCreateBindingsOperations() override;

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

	virtual void OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnSetFocused(bool focused) override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnInitializeIntrinsicInputs() override;

private:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_ComponentCustomDropDownMenuDef* m_rComponentDef;
	CBindingsURL m_expandedURL;
	bool m_isExpanded = false;
};

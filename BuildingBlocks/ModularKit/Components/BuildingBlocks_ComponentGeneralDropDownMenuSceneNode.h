#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/DataCore/DataCoreString.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/StringHash.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryLocalization/ILocalizationManager.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_WidgetBaseDef;
struct SDCTag;

struct SBuildingBlocks_ComponentGeneralDropDownMenuDef : public SBuildingBlocks_WidgetCanvasDef
{
	CLocIdentifier m_placeholderText;
	DCString m_arrayVariable;
	DCString m_selectedVariable;
	DCString m_hoverVariable;
	DCString m_gamepadNavVariable;
	DCString m_expandedVariable;
	DCString m_nameVariable;
	DataCoreRecordRef<SDCTag> m_closeDDMSoundTag;
	DataCoreRecordRef<SDCTag> m_openDDMSoundTag;
	float m_minListWidth = 0.0f;
	float m_maxListHeight = 0.0f;
	bool m_collapseAlways = false;
	EBuildingBlocks_DropdownAlignment::Enum m_expand = static_cast<EBuildingBlocks_DropdownAlignment::Enum>(0);

	SBuildingBlocks_ComponentGeneralDropDownMenuDef() = default;
	virtual ~SBuildingBlocks_ComponentGeneralDropDownMenuDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentGeneralDropDownMenu";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentGeneralDropDownMenu").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual CBuildingBlocks_CanvasSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual const char* Development_GetURLDescriptor(uint64 index) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);
};

class CBuildingBlocks_GeneralDropDownMenuComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_GeneralDropDownMenuComponentSceneNode(
		const SBuildingBlocks_ComponentGeneralDropDownMenuDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
		, m_pHeadingDef(nullptr)
		, m_selectedIndex(0xFFFF)
		, m_isExpanded(false)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("35d25b63-77c4-40e4-b709-182bb154401c"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("ffeffe33-97c8-4eb2-adf2-d39869bc28bf"), static_cast<EFieldModifyReason::Enum>(1));
	}

	virtual ~CBuildingBlocks_GeneralDropDownMenuComponentSceneNode() override = default;

protected:
	virtual void PostCreateBindingsOperations() override;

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

	virtual void OnCallFunction(uint8 funcId) override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnPreUpdate() override;
	virtual void OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnInitializeIntrinsicInputs() override;
	virtual void OnSetupVariableTokens() override;
	virtual void OnSetFocused(bool focused) override;
	virtual void OnUIAction(EGameActions::Enum actionId, int activationMode, float value) override;

	void SetExpandedState(bool expanded, IEntityPtr userPtr);
	void CanvasReferenceChanged();
	void SelectionChanged();

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_ComponentGeneralDropDownMenuDef* m_rComponentDef = nullptr;
	const SBuildingBlocks_WidgetBaseDef* m_pHeadingDef = nullptr;
	CBindingsURL m_expandedURL;
	CBindingsURL m_arrayURL;
	CBindingsURL m_selectedURL;
	CBindingsURL m_currentArrayURL;
	uint16 m_selectedIndex = 0xFFFF;
	bool m_isExpanded = false;
};

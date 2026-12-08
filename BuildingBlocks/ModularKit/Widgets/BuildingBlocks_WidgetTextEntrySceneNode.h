#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetTextEntryDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	EBuildingBlocks_TextAlignment::Enum m_textAlignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);
	EBuildingBlocks_VerticalTextAlignment::Enum m_verticalTextAlignment = static_cast<EBuildingBlocks_VerticalTextAlignment::Enum>(0);
	DCString m_variableName;
	DCString m_confirmTrigger;
	uint16 m_charLimit = 0;
	bool m_isSingleLine = false;
	bool m_allowSpaces = false;
	bool m_confirmDeselects = false;
	bool m_hiddenText = false;
	bool m_confirmEnabled = false;
	bool m_cancelEnabled = false;
	CLocIdentifier m_helperString;
	CLocIdentifier m_prefixString;
	bool m_bindingsAuthoritative = false;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_selectionBackgroundColor;
	DCString m_svgPath;
	float m_iconHeight = 0.0f;
	float m_iconWidth = 0.0f;

	SBuildingBlocks_WidgetTextEntryDef() = default;
	virtual ~SBuildingBlocks_WidgetTextEntryDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetTextEntry";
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
		return "Widget - Text Entry";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);
};

class CBuildingBlocks_TextEntryWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_TextEntryWidgetSceneNode(
		const SBuildingBlocks_WidgetTextEntryDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("655c1682-3225-4bfe-b4c1-b5d8ced817e1"));
		SetField(
			EBuildingBlocksStringField::CanvasReferenceRecord,
			CryStringT<char>("653a3935-53b5-4bda-8623-2258d9a9c160"),
			static_cast<EFieldModifyReason::Enum>(1));
	}

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetTextEntryDef* m_rComponentDef;
};

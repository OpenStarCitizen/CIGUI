#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetTextFieldDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	EBuildingBlocks_TextAlignment::Enum m_textAlignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);
	EBuildingBlocks_VerticalTextAlignment::Enum m_verticalTextAlignment = static_cast<EBuildingBlocks_VerticalTextAlignment::Enum>(0);
	DataCoreOptional<SBuildingBlocks_ColorStyleDef> m_colorStyleOverride;
	bool m_fitToParent = false;

	virtual ~SBuildingBlocks_WidgetTextFieldDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetTextField";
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
		return "Widget - Text Field";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_WidgetTextFieldDef> creator;
		static SDataCoreFieldDesc defs[6] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_WidgetTextFieldDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("textAlignment", offsetof(SBuildingBlocks_WidgetTextFieldDef, m_textAlignment)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_VerticalTextAlignment::Enum>("verticalTextAlignment", offsetof(SBuildingBlocks_WidgetTextFieldDef, m_verticalTextAlignment)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorStyleDef>>("colorStyleOverride", offsetof(SBuildingBlocks_WidgetTextFieldDef, m_colorStyleOverride)),
			SDataCoreFieldDesc::Create<bool>("fitToParent", offsetof(SBuildingBlocks_WidgetTextFieldDef, m_fitToParent)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			5u,
			"BuildingBlocks_WidgetCanvas",
			bDoPostLoad,
			sizeof(SBuildingBlocks_WidgetTextFieldDef));
	}
};

class CBuildingBlocks_TextFieldWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_TextFieldWidgetSceneNode(
		const SBuildingBlocks_WidgetTextFieldDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("655c1682-3225-4bfe-b4c1-b5d8ced817e1"));
		SetField(
			EBuildingBlocksStringField::CanvasReferenceRecord,
			CryStringT<char>("ed45b6af-31ab-4726-893b-bea64fb91a49"),
			static_cast<EFieldModifyReason::Enum>(1));
	}

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetTextFieldDef* m_rComponentDef;
};

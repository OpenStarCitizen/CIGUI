#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetTextEntrySceneNode.h"

#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetTextEntryDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_TextEntryWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

void SBuildingBlocks_WidgetTextEntryDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetTextEntryDef> creator;
	static SDataCoreFieldDesc defs[20] =
	{
		SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_labelProperties)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("textAlignment", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_textAlignment)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_VerticalTextAlignment::Enum>("verticalTextAlignment", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_verticalTextAlignment)),
		SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_variableName)),
		SDataCoreFieldDesc::Create<DCString>("confirmTrigger", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_confirmTrigger)),
		SDataCoreFieldDesc::Create<uint16>("characterLimit", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_charLimit)),
		SDataCoreFieldDesc::Create<bool>("isSingleLine", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_isSingleLine)),
		SDataCoreFieldDesc::Create<bool>("allowSpaces", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_allowSpaces)),
		SDataCoreFieldDesc::Create<bool>("confirmDeselects", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_confirmDeselects)),
		SDataCoreFieldDesc::Create<bool>("hiddenText", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_hiddenText)),
		SDataCoreFieldDesc::Create<bool>("confirmEnabled", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_confirmEnabled)),
		SDataCoreFieldDesc::Create<bool>("cancelEnabled", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_cancelEnabled)),
		SDataCoreFieldDesc::Create<CLocIdentifier>("helperString", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_helperString)),
		SDataCoreFieldDesc::Create<CLocIdentifier>("prefixString", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_prefixString)),
		SDataCoreFieldDesc::Create<bool>("bindingsAuthoritative", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_bindingsAuthoritative)),
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("selectionBackgroundColor", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_selectionBackgroundColor)),
		SDataCoreFieldDesc::Create<DCString>("svgPath", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_svgPath)),
		SDataCoreFieldDesc::Create<float>("iconHeight", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_iconHeight)),
		SDataCoreFieldDesc::Create<float>("iconWidth", offsetof(SBuildingBlocks_WidgetTextEntryDef, m_iconWidth)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		19u,
		"BuildingBlocks_WidgetCanvas",
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetTextEntryDef));
}

class BuildingBlocks_TextEntryWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv->pSystem;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = gEnv->pSystem->GetIDataCore();
		SBuildingBlocks_WidgetTextEntryDef::Register("BuildingBlocks_WidgetTextEntry", pDC, false);
	}
};

static BuildingBlocks_TextEntryWidgetSceneNode_AutoRegister s__BuildingBlocks_TextEntryWidgetSceneNode_AutoRegister;

void CBuildingBlocks_TextEntryWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_textAlignment);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, static_cast<int64>(m_rComponentDef->m_verticalTextAlignment));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput0, CryStringT<char>(m_rComponentDef->m_variableName.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput1, CryStringT<char>(m_rComponentDef->m_confirmTrigger.c_str()));
	InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput2, CryStringT<char>(m_rComponentDef->m_svgPath.c_str()));
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_iconHeight);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_iconWidth);
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput1, CLocString(m_rComponentDef->m_helperString));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput2, CLocString(m_rComponentDef->m_prefixString));
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_charLimit);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_focusIndex);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_isSingleLine);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_allowSpaces);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_bindingsAuthoritative);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_confirmDeselects);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_hiddenText);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput6, m_rComponentDef->m_confirmEnabled);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput7, m_rComponentDef->m_cancelEnabled);

	if (m_rComponentDef->m_selectionBackgroundColor.HasValue())
	{
		InitializeColorParamField(
			EBuildingBlocksComponentParameter::ParamInput0,
			m_rComponentDef->m_selectionBackgroundColor.Get().AsSolidColor(*m_pEnvironment, 0));
	}
}

#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetManufacturerLogoSceneNode.h"

#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kStringFieldUpdaterSettings[57];

CBuildingBlocks_ManufacturerLogoWidgetSceneNode::CBuildingBlocks_ManufacturerLogoWidgetSceneNode(
	const SBuildingBlocks_WidgetManufacturerLogoDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
	, m_localColor(0xFFFFFFFFu)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("d852003b-ea8d-4f3c-a916-a3eeed8e81ab"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("8ae4ab04-2d66-4366-980d-d80cc0467d83"),
		static_cast<EFieldModifyReason::Enum>(1));
	m_localColor = m_rComponentDef->m_style.HasValue()
		? m_rComponentDef->m_style.Get().AsSolidColor(rEnvironment, 0)
		: Color_tpl<uint8>(0xFFFFFFFFu);
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetManufacturerLogoDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ManufacturerLogoWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

class _CBuildingBlocks_ManufacturerLogoWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_ManufacturerLogoWidgetSceneNode::s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::FillColor] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_ManufacturerLogoWidgetSceneNode, m_localColor),
				0,
				0,
				0,
				0,
				20,
				0);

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
		static SRecordCreator<SBuildingBlocks_WidgetManufacturerLogoDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<bool>("overrideColor", offsetof(SBuildingBlocks_WidgetManufacturerLogoDef, m_doOverrideColor)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorStyleDef>>("colorStyle", offsetof(SBuildingBlocks_WidgetManufacturerLogoDef, m_style)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetManufacturerLogo",
			&creator,
			defs,
			2u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_WidgetManufacturerLogoDef));
	}
};

static _CBuildingBlocks_ManufacturerLogoWidgetSceneNode_AutoRegister s___CBuildingBlocks_ManufacturerLogoWidgetSceneNode_AutoRegister;

void CBuildingBlocks_ManufacturerLogoWidgetSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 20)
	{
		UpdateColorField(
			EBuildingBlocksColorField::ParamInput0,
			GetField(EBuildingBlocksColorField::FillColor));
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_ManufacturerLogoWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		m_rComponentDef->m_doOverrideColor);
	InitializeColorParamField(
		EBuildingBlocksComponentParameter::ParamInput0,
		GetField(EBuildingBlocksColorField::FillColor));
}

#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetCinematicLabel.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

void SBuildingBlocks_WidgetCinematicLabelDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetCinematicLabelDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<CLocIdentifier>("title", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_titleText)),
		SDataCoreFieldDesc::Create<CLocIdentifier>("body", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_bodyText)),
		SDataCoreFieldDesc::Create<float>("constantScale", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_constantScale)),
		SDataCoreFieldDesc::Create<float>("connectingLineLength", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_connectingLineLength)),
		SDataCoreFieldDesc::Create<bool>("faceCamera", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_faceCamera)),
		SDataCoreFieldDesc::Create<bool>("hasBacking", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_hasBacking)),
		SDataCoreFieldDesc::Create<bool>("isShowing", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_isShowing)),
		SDataCoreFieldDesc::Create<int>("animationStage", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_animationStage)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_ColorStyle::Enum>("bodyBackgroundColorStyle", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_bodyBackgroundColorStyle)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_ColorStyle::Enum>("bodyTextColorStyle", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_bodyTextColorStyle)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_ColorStyle::Enum>("titleBackgroundColorStyle", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_titleBackgroundColorStyle)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_ColorStyle::Enum>("titleTextColorStyle", offsetof(SBuildingBlocks_WidgetCinematicLabelDef, m_titleTextColorStyle)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		12u,
		"BuildingBlocks_WidgetCanvas",
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetCinematicLabelDef));
}

class BuildingBlocks_WidgetCinematicLabel_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_WidgetCinematicLabelDef::Register("BuildingBlocks_WidgetCinematicLabel", pDC, false);
	}
};

static BuildingBlocks_WidgetCinematicLabel_AutoRegister s__BuildingBlocks_WidgetCinematicLabel_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetCinematicLabelDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CinematicLabelWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CinematicLabelWidgetSceneNode::CBuildingBlocks_CinematicLabelWidgetSceneNode(
	const SBuildingBlocks_WidgetCinematicLabelDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("b2a5c413-af77-4db9-ad99-bdbe1a13232e"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("7515e1f5-d6e9-461c-b638-760f88b52c9b"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_CinematicLabelWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_titleText));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput1, CLocString(m_rComponentDef->m_bodyText));
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_constantScale);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_connectingLineLength);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_faceCamera);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_hasBacking);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_isShowing);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_animationStage);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_bodyBackgroundColorStyle);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_bodyTextColorStyle);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_titleBackgroundColorStyle);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_titleTextColorStyle);
}

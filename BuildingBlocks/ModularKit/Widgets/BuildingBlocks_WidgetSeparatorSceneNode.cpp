#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetSeparatorSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetSeparatorDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_SeparatorWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

class BuildingBlocks_SeparatorWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetSeparatorDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_AxisDirection::Enum>("direction", offsetof(SBuildingBlocks_WidgetSeparatorDef, m_direction)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_SeparatorStyle::Enum>("style", offsetof(SBuildingBlocks_WidgetSeparatorDef, m_style)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_FlipDirection::Enum>("flip", offsetof(SBuildingBlocks_WidgetSeparatorDef, m_flip)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetSeparator",
			&creator,
			defs,
			3u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_WidgetSeparatorDef));
	}
};

static BuildingBlocks_SeparatorWidgetSceneNode_AutoRegister s__BuildingBlocks_SeparatorWidgetSceneNode_AutoRegister;

CBuildingBlocks_SeparatorWidgetSceneNode::CBuildingBlocks_SeparatorWidgetSceneNode(
	const SBuildingBlocks_WidgetSeparatorDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("0d2bfb00-7f97-451b-bd76-a05827c1e374"));

	const char* const directionTagGUID = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
		? "97b7c650-2d90-4810-8b5e-ec7f43091216"
		: "4a4d8540-64fd-4be5-82c5-c21bf1129d34";
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID(directionTagGUID));

	const char* verticalCanvasGUID = nullptr;
	const char* horizontalCanvasGUID = nullptr;
	if (m_rComponentDef->m_style == EBuildingBlocks_SeparatorStyle::Primary)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("2f96c664-ba91-4681-a1cf-fc9679a38abd"));
		verticalCanvasGUID = "8ff37f6e-be2c-41a9-8ac5-6fcf98c2b273";
		horizontalCanvasGUID = "a904bf3a-0269-4781-b445-398296373e70";
	}
	else if (m_rComponentDef->m_style == EBuildingBlocks_SeparatorStyle::Secondary)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("8eedf83b-e296-4cb2-a834-4fc171ca7929"));
		verticalCanvasGUID = "849bd5a1-b0db-41c4-b981-33d41b3c71cb";
		horizontalCanvasGUID = "3486e4ee-96a7-4478-b186-ac917e847438";
	}
	else
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("283a55e3-5607-4d4d-8742-71026b92633c"));
		verticalCanvasGUID = "2ee72e6d-684b-4602-a96d-81db8b6db33c";
		horizontalCanvasGUID = "a5c65213-49b9-4091-800f-352d25e11052";
	}

	const char* const canvasGUID = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
		? verticalCanvasGUID
		: horizontalCanvasGUID;
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>(canvasGUID),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_SeparatorWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	const EBuildingBlocks_FlipDirection::Enum flip = m_rComponentDef->m_flip;
	const bool flipHorizontal = (flip == EBuildingBlocks_FlipDirection::Both || flip == EBuildingBlocks_FlipDirection::Horizontal);
	const bool flipVertical = (flip == EBuildingBlocks_FlipDirection::Both || flip == EBuildingBlocks_FlipDirection::Vertical);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, flipHorizontal);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, flipVertical);
}

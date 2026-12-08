#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetLinearProgressMeterSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

class BuildingBlocks_LinearProgressMeterWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetLinearProgressMeterDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_AxisDirection::Enum>("direction", offsetof(SBuildingBlocks_WidgetLinearProgressMeterDef, m_direction)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ProgressMeterState::Enum>("meterState", offsetof(SBuildingBlocks_WidgetLinearProgressMeterDef, m_meterState)),
			SDataCoreFieldDesc::Create<float>("progress", offsetof(SBuildingBlocks_WidgetLinearProgressMeterDef, m_progress)),
			SDataCoreFieldDesc::Create<bool>("reverseDirection", offsetof(SBuildingBlocks_WidgetLinearProgressMeterDef, m_reverseDirection)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetLinearProgressMeter",
			&creator,
			defs,
			4u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_WidgetLinearProgressMeterDef));
	}
};

static BuildingBlocks_LinearProgressMeterWidgetSceneNode_AutoRegister s__BuildingBlocks_LinearProgressMeterWidgetSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetLinearProgressMeterDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LinearProgressMeterWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_LinearProgressMeterWidgetSceneNode::CBuildingBlocks_LinearProgressMeterWidgetSceneNode(
	const SBuildingBlocks_WidgetLinearProgressMeterDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("de46ba5d-dd84-4603-8d6a-12d85bf78381"));

	const char* pCanvasRecordGUID = nullptr;
	if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("29eae641-74bb-4648-a179-586ccc720211"));
		pCanvasRecordGUID = "671ba73f-2adb-4aa2-b4cd-5055cf6cb2dd";
	}
	else
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("9862b0b1-0bcf-4e2a-93a8-3d9dcb611102"));
		pCanvasRecordGUID = "a9a89ebe-8da3-4ea9-bc81-6a00aec78f9b";
	}

	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>(pCanvasRecordGUID),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_LinearProgressMeterWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_meterState);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_progress);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_reverseDirection);
}

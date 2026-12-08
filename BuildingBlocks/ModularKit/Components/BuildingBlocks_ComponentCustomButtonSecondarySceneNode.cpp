#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentCustomButtonSecondarySceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

class BuildingBlocks_CustomButtonSecondaryComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentCustomButtonSecondaryDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FillStyle::Enum>("fillStyle", offsetof(SBuildingBlocks_ComponentCustomButtonSecondaryDef, m_fillStyle)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentCustomButtonSecondary",
			&creator,
			defs,
			1u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_ComponentCustomButtonSecondaryDef));
	}
};

static BuildingBlocks_CustomButtonSecondaryComponentSceneNode_AutoRegister s__BuildingBlocks_CustomButtonSecondaryComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentCustomButtonSecondaryDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CustomButtonSecondaryComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CustomButtonSecondaryComponentSceneNode::CBuildingBlocks_CustomButtonSecondaryComponentSceneNode(
	const SBuildingBlocks_ComponentCustomButtonSecondaryDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("5ed348c8-3af2-417a-9d35-189ff482e6b7"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("df535a3e-5a2d-4919-aa41-a78328371108"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_CustomButtonSecondaryComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_fillStyle);
}

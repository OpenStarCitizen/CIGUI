#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentCustomButtonSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <cstddef>

class BuildingBlocks_CustomButtonComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_ComponentCustomButtonDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_FillStyle::Enum>("fillStyle", offsetof(SBuildingBlocks_ComponentCustomButtonDef, m_fillStyle)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentCustomButton",
			&creator,
			defs,
			1u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_ComponentCustomButtonDef));
	}
};

static BuildingBlocks_CustomButtonComponentSceneNode_AutoRegister s__BuildingBlocks_CustomButtonComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentCustomButtonDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CustomButtonComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CustomButtonComponentSceneNode::CBuildingBlocks_CustomButtonComponentSceneNode(
	const SBuildingBlocks_ComponentCustomButtonDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("d7680210-ea70-4a7a-9d6e-333cbe57d043"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("6c7a8430-1d41-4620-9eee-d5c5f9e7abba"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_CustomButtonComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_fillStyle);
}

#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetContainerSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

class BuildingBlocks_WidgetContainer_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetContainerDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ContainerModeBaseDef>>("containerMode", offsetof(SBuildingBlocks_WidgetContainerDef, m_containerMode)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetContainer",
			&creator,
			defs,
			1u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_WidgetContainerDef));
	}
};

static BuildingBlocks_WidgetContainer_AutoRegister s__BuildingBlocks_WidgetContainer_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetContainerDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_WidgetContainerSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_WidgetContainerSceneNode::CBuildingBlocks_WidgetContainerSceneNode(
	const SBuildingBlocks_WidgetContainerDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("1a1eecba-9228-47d1-9ce1-cda1dc02ef5e"));

	if (const SBuildingBlocks_ContainerModeBaseDef* const pContainerMode = m_rComponentDef->m_containerMode.GetPtr())
	{
		const char* pCanvasRecordGUID = nullptr;
		switch (pContainerMode->GetType())
		{
		case 1:
			pCanvasRecordGUID = "22d09dce-820e-4ed6-b748-2e518d287836";
			break;
		case 2:
			pCanvasRecordGUID = "277ded80-1e1b-4683-a19e-0418d75ec924";
			break;
		default:
			break;
		}

		if (pCanvasRecordGUID != nullptr)
		{
			SetField(
				EBuildingBlocksStringField::CanvasReferenceRecord,
				CryStringT<char>(pCanvasRecordGUID),
				static_cast<EFieldModifyReason::Enum>(1));
		}
	}
}

void CBuildingBlocks_WidgetContainerSceneNode::OnInitializeIntrinsicInputs()
{
	if (const SBuildingBlocks_ContainerModeBaseDef* const pContainerMode = m_rComponentDef->m_containerMode.GetPtr())
	{
		pContainerMode->InitializeParamFields(*this);
	}
}

#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentCustomListItemSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>

class BuildingBlocks_CustomListItemComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_ComponentCustomListItemDef> creator;
		static SDataCoreFieldDesc defs[1] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentCustomListItem",
			&creator,
			defs,
			0u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_ComponentCustomListItemDef));
	}
};

static BuildingBlocks_CustomListItemComponentSceneNode_AutoRegister s__BuildingBlocks_CustomListItemComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentCustomListItemDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CustomListItemComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CustomListItemComponentSceneNode::CBuildingBlocks_CustomListItemComponentSceneNode(
	const SBuildingBlocks_ComponentCustomListItemDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("64a6886a-fd36-442a-b5fd-1207ca7a6489"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("40df7f96-8d3d-4c53-a49d-700b5f2be254"),
		static_cast<EFieldModifyReason::Enum>(1));
}

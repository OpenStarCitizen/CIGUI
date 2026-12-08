#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetCheckboxControlSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>

class BuildingBlocks_CheckboxControlWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetCheckboxControlDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetCheckboxControl",
			&creator,
			defs,
			0u,
			"BuildingBlocks_TogglerBase",
			false,
			sizeof(SBuildingBlocks_WidgetCheckboxControlDef));
	}
};

static BuildingBlocks_CheckboxControlWidgetSceneNode_AutoRegister s__BuildingBlocks_CheckboxControlWidgetSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetCheckboxControlDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CheckboxControlWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_CheckboxControlWidgetSceneNode::CBuildingBlocks_CheckboxControlWidgetSceneNode(
	const SBuildingBlocks_WidgetCheckboxControlDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("9dcdeaf7-e5bf-4004-9655-cc6a61241886"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("8e1629dd-38f1-46b3-9b07-3b4ebe503216"),
		static_cast<EFieldModifyReason::Enum>(1));
}

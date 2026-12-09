#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetRadioControlSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetRadioControlDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_RadioControlWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

class BuildingBlocks_RadioControlWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv->pSystem;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetRadioControlDef> creator;
		static SDataCoreFieldDesc defs[1] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetRadioControl",
			&creator,
			defs,
			0,
			"BuildingBlocks_TogglerBase",
			false,
			sizeof(SBuildingBlocks_WidgetRadioControlDef));
	}
};

static BuildingBlocks_RadioControlWidgetSceneNode_AutoRegister s__BuildingBlocks_RadioControlWidgetSceneNode_AutoRegister;

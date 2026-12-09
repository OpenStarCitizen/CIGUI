#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetLoadingIndicatorSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetLoadingIndicatorDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LoadingIndicatorWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

class BuildingBlocks_WidgetLoadingIndicator_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv->pSystem;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetLoadingIndicatorDef> creator;
		static SDataCoreFieldDesc defs[1] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetLoadingIndicator",
			&creator,
			defs,
			0,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_WidgetLoadingIndicatorDef));
	}
};

static BuildingBlocks_WidgetLoadingIndicator_AutoRegister s__BuildingBlocks_WidgetLoadingIndicator_AutoRegister;

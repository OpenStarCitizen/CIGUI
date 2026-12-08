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

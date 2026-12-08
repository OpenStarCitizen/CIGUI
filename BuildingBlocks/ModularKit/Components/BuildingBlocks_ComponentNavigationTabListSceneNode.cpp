#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentNavigationTabListSceneNode.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>

CBuildingBlocks_TabListBaseSceneNode* SBuildingBlocks_ComponentNavigationTabListDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_NavigationTabListComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentNavigationTabListDef::DebugGUI_GetTypeName() const
{
	return "Component - Navigation Tab List";
}

const char* SBuildingBlocks_ComponentNavigationTabListDef::GetInheritsFromName() const
{
	return SBuildingBlocks_TabListBaseDef::TypeName();
}

const CStringHash SBuildingBlocks_ComponentNavigationTabListDef::GetInheritsFromNameHash() const
{
	return SBuildingBlocks_TabListBaseDef::TypeNameHash();
}

const char* SBuildingBlocks_ComponentNavigationTabListDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentNavigationTabList";
}

const CStringHash SBuildingBlocks_ComponentNavigationTabListDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

class BuildingBlocks_NavigationTabListComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (!pSystem || !pSystem->GetIDataCore())
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_ComponentNavigationTabListDef::Register("BuildingBlocks_ComponentNavigationTabList", pDC, false);
	}
};

static BuildingBlocks_NavigationTabListComponentSceneNode_AutoRegister s__BuildingBlocks_NavigationTabListComponentSceneNode_AutoRegister;

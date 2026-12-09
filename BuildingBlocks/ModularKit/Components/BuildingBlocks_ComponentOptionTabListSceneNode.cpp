#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentOptionTabListSceneNode.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>

CBuildingBlocks_TabListBaseSceneNode* SBuildingBlocks_ComponentOptionTabListDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_OptionTabListComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentOptionTabListDef::DebugGUI_GetTypeName() const
{
	return "Component - Option Tab List";
}

const char* SBuildingBlocks_ComponentOptionTabListDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentOptionTabList";
}

const CStringHash SBuildingBlocks_ComponentOptionTabListDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

class BuildingBlocks_OptionTabListComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_ComponentOptionTabListDef::Register("BuildingBlocks_ComponentOptionTabList", pDC, false);
	}
};

static BuildingBlocks_OptionTabListComponentSceneNode_AutoRegister s__BuildingBlocks_OptionTabListComponentSceneNode_AutoRegister;

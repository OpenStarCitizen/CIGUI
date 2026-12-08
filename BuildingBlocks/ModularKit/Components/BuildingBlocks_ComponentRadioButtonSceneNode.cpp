#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentRadioButtonSceneNode.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>

CBuildingBlocks_TogglerBaseSceneNode* SBuildingBlocks_ComponentRadioButtonDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_RadioButtonComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentRadioButtonDef::DebugGUI_GetTypeName() const
{
	return "Component - Radio Button";
}

const char* SBuildingBlocks_ComponentRadioButtonDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentRadioButton";
}

const CStringHash SBuildingBlocks_ComponentRadioButtonDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

class BuildingBlocks_RadioButtonComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		SBuildingBlocks_ComponentRadioButtonDef::Register("BuildingBlocks_ComponentRadioButton", pDC, false);
	}
};

static BuildingBlocks_RadioButtonComponentSceneNode_AutoRegister s__BuildingBlocks_RadioButtonComponentSceneNode_AutoRegister;

#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentGeneralButtonSecondarySceneNode.h"
#include <CryCore/DataCore/DataCoreHelpers.h>

CBuildingBlocks_CanvasSceneNode* SBuildingBlocks_ComponentGeneralButtonSecondaryDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_GeneralButtonSecondaryComponentSceneNode(this, &rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentGeneralButtonSecondaryDef::DebugGUI_GetTypeName() const
{
	return "Component - General Button Secondary";
}

const char* SBuildingBlocks_ComponentGeneralButtonSecondaryDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentGeneralButtonSecondary";
}

const CStringHash SBuildingBlocks_ComponentGeneralButtonSecondaryDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

class BuildingBlocks_GeneralButtonSecondaryComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		RegisterDataCoreStructure<SBuildingBlocks_ComponentGeneralButtonSecondaryDef>(false);
	}
};

static BuildingBlocks_GeneralButtonSecondaryComponentSceneNode_AutoRegister s__BuildingBlocks_GeneralButtonSecondaryComponentSceneNode_AutoRegister;

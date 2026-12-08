#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentToggleButtonSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

class BuildingBlocks_ToggleButtonComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_ComponentToggleButtonDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentToggleButtonDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentToggleButtonDef, m_captionProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("alignment", offsetof(SBuildingBlocks_ComponentToggleButtonDef, m_alignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentToggleButton",
			&creator,
			defs,
			3u,
			"BuildingBlocks_TogglerBase",
			false,
			sizeof(SBuildingBlocks_ComponentToggleButtonDef));
	}
};

static BuildingBlocks_ToggleButtonComponentSceneNode_AutoRegister s__BuildingBlocks_ToggleButtonComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentToggleButtonDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ToggleButtonComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_ToggleButtonComponentSceneNode::CBuildingBlocks_ToggleButtonComponentSceneNode(
	const SBuildingBlocks_ComponentToggleButtonDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("43c29723-a331-4a16-939d-ebe71c8c7411"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("333f6d2e-cc3d-42fd-87db-5da21558c6f1"),
		static_cast<EFieldModifyReason::Enum>(1));
}

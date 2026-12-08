#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentLabelCaptionPairSceneNode.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>

CBuildingBlocks_CanvasSceneNode* SBuildingBlocks_ComponentLabelCaptionPairDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LabelCaptionPairComponentSceneNode(this, &rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentLabelCaptionPairDef::DebugGUI_GetTypeName() const
{
	return "Component - Label Caption Pair";
}

const char* SBuildingBlocks_ComponentLabelCaptionPairDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentLabelCaptionPair";
}

const CStringHash SBuildingBlocks_ComponentLabelCaptionPairDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

void CBuildingBlocks_LabelCaptionPairComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_captionProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_alignment);
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput1, CLocString(m_rComponentDef->m_captionProperties.m_caption));
}

class BuildingBlocks_LabelCaptionPairComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		SBuildingBlocks_ComponentLabelCaptionPairDef::Register("BuildingBlocks_ComponentLabelCaptionPair", pDC, false);
	}
};

static BuildingBlocks_LabelCaptionPairComponentSceneNode_AutoRegister s__BuildingBlocks_LabelCaptionPairComponentSceneNode_AutoRegister;

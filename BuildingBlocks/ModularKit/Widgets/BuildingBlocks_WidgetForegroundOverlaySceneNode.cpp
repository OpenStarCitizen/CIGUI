#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetForegroundOverlaySceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>

class BuildingBlocks_ForegroundOverlayWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetForegroundOverlayDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetForegroundOverlay",
			&creator,
			defs,
			0u,
			"BuildingBlocks_TextureBase",
			false,
			sizeof(SBuildingBlocks_WidgetForegroundOverlayDef));
	}
};

static BuildingBlocks_ForegroundOverlayWidgetSceneNode_AutoRegister s__BuildingBlocks_ForegroundOverlayWidgetSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetForegroundOverlayDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ForegroundOverlayWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_ForegroundOverlayWidgetSceneNode::CBuildingBlocks_ForegroundOverlayWidgetSceneNode(
	const SBuildingBlocks_WidgetForegroundOverlayDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_TextureBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("ecc8fbc9-7947-4a0d-8cc0-c95e81648ae1"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("f732f80e-a781-4591-a70f-26c641c6e0d6"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_ForegroundOverlayWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_textureProperties.m_orientation);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_textureBehaviorWidth);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_textureBehaviorHeight);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_textureRotation);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_textureWidth);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_textureHeight);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_textureProperties.m_alpha);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_textureProperties.m_flipH);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_textureProperties.m_flipV);
}

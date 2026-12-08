#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetBodyBackgroundSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

class BuildingBlocks_BodyBackgroundWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetBodyBackgroundDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_BackgroundType::Enum>("backgroundType", offsetof(SBuildingBlocks_WidgetBodyBackgroundDef, m_backgroundType)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetBodyBackground",
			&creator,
			defs,
			1u,
			"BuildingBlocks_TextureBase",
			false,
			sizeof(SBuildingBlocks_WidgetBodyBackgroundDef));
	}
};

static BuildingBlocks_BodyBackgroundWidgetSceneNode_AutoRegister s__BuildingBlocks_BodyBackgroundWidgetSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBodyBackgroundDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_BodyBackgroundWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_BodyBackgroundWidgetSceneNode::CBuildingBlocks_BodyBackgroundWidgetSceneNode(
	const SBuildingBlocks_WidgetBodyBackgroundDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_TextureBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("4386fed5-efdf-442f-95e4-123701d7f616"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("0b262f33-a075-42cb-907f-5e2fa3aa9df5"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_BodyBackgroundWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_textureProperties.m_orientation);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, GetField(EBuildingBlocksIntegerField::WidthBehavior));
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_textureBehaviorHeight);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_backgroundType);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_textureRotation);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_textureWidth);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_textureHeight);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_textureProperties.m_alpha);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_textureProperties.m_flipH);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_textureProperties.m_flipV);
}

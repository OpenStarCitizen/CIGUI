#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetLightingSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CrySystem/ISystem.h>
#include <cstddef>
#include <vector>

void SBuildingBlocks_WidgetLightSettingDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetLightSettingDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<bool>("enabled", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_enabled)),
		SDataCoreFieldDesc::Create<float>("pitchAngle", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_pitchAngle)),
		SDataCoreFieldDesc::Create<float>("yawAngle", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_yawAngle)),
		SDataCoreFieldDesc::Create<float>("lightRadius", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_lightRadius)),
		SDataCoreFieldDesc::Create<float>("bulbRadius", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_bulbRadius)),
		SDataCoreFieldDesc::Create<float>("FOV", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_fov)),
		SDataCoreFieldDesc::Create<float>("intensity", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_intensity)),
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_WidgetLightSettingDef, m_color)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		8u,
		nullptr,
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetLightSettingDef));
}

class BuildingBlocks_LightingSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_WidgetLightingDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_WidgetLightSettingDef>("primaryLightSettings", offsetof(SBuildingBlocks_WidgetLightingDef, m_primarySettings)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_WidgetLightSettingDef>("secondaryLightSettings", offsetof(SBuildingBlocks_WidgetLightingDef, m_secondarySettings)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_WidgetLightSettingDef>("tertiaryLightSettings", offsetof(SBuildingBlocks_WidgetLightingDef, m_tertiarySettings)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetLighting",
			&creator,
			defs,
			3u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_WidgetLightingDef));

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		SBuildingBlocks_WidgetLightSettingDef::Register("BuildingBlocks_WidgetLightSetting", pDC, false);
	}
};

static BuildingBlocks_LightingSceneNode_AutoRegister s__BuildingBlocks_LightingSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetLightingDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LightingSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_LightingSceneNode::CBuildingBlocks_LightingSceneNode(
	const SBuildingBlocks_WidgetLightingDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("3b432901-9a97-42b7-b60d-e71418857b8f"));
	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>("40d0169d-48d6-46e6-9480-dafa280fbda2"),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_LightingSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodes;

	const STag primaryLightTag = gEnv->pTagDatabase->GetTagFromGUID("0c69989d-90ea-4e50-9e4d-b3ab09f601de");
	GetTaggedNodes(primaryLightTag, nodes);
	if (!nodes.empty() && nodes.front() != nullptr)
	{
		SetFields(nodes.front(), m_rComponentDef->m_primarySettings, SBuildingBlocks_ColorBaseDef::s_kDefaultColor);
	}
	nodes.clear();

	const STag secondaryLightTag = gEnv->pTagDatabase->GetTagFromGUID("6dfa46ba-7b2d-4ea2-b6bb-ccc2570092a8");
	GetTaggedNodes(secondaryLightTag, nodes);
	if (!nodes.empty() && nodes.front() != nullptr)
	{
		SetFields(nodes.front(), m_rComponentDef->m_secondarySettings, SBuildingBlocks_ColorBaseDef::s_kDefaultColor);
	}
	nodes.clear();

	const STag tertiaryLightTag = gEnv->pTagDatabase->GetTagFromGUID("d170ee34-103c-4e75-80af-5006f8e4f403");
	GetTaggedNodes(tertiaryLightTag, nodes);
	const Color_tpl<uint8> tertiaryDefaultColor(0xFFE5B25Bu);
	if (!nodes.empty() && nodes.front() != nullptr)
	{
		SetFields(nodes.front(), m_rComponentDef->m_tertiarySettings, tertiaryDefaultColor);
	}
	nodes.clear();
}

void CBuildingBlocks_LightingSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_primarySettings.m_enabled);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_secondarySettings.m_enabled);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_tertiarySettings.m_enabled);

	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_primarySettings.m_pitchAngle);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_primarySettings.m_yawAngle);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_secondarySettings.m_pitchAngle);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_secondarySettings.m_yawAngle);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_tertiarySettings.m_pitchAngle);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput5, m_rComponentDef->m_tertiarySettings.m_yawAngle);
}

void CBuildingBlocks_LightingSceneNode::SetFields(
	CBuildingBlocks_SceneNode* pNode,
	const SBuildingBlocks_WidgetLightSettingDef& rSettingsDef,
	const Color_tpl<uint8>& defaultColor)
{
	pNode->SetField(
		EBuildingBlocksNumberField::LightRadius,
		rSettingsDef.m_lightRadius,
		static_cast<EFieldModifyReason::Enum>(1));
	pNode->SetField(
		EBuildingBlocksNumberField::LightBulbRadius,
		rSettingsDef.m_bulbRadius,
		static_cast<EFieldModifyReason::Enum>(1));
	pNode->SetField(
		EBuildingBlocksNumberField::LightFrustumAngle,
		rSettingsDef.m_fov,
		static_cast<EFieldModifyReason::Enum>(1));
	pNode->SetField(
		EBuildingBlocksNumberField::LightIntensity,
		rSettingsDef.m_intensity,
		static_cast<EFieldModifyReason::Enum>(1));

	const Color_tpl<uint8> lightColor = rSettingsDef.m_color.HasValue()
		? rSettingsDef.m_color.Get().AsSolidColor(*GetEnvironment())
		: defaultColor;
	pNode->SetField(
		EBuildingBlocksColorField::LightColor,
		lightColor,
		static_cast<EFieldModifyReason::Enum>(1));
}

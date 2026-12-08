#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TextureBaseSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_TextureBaseSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_TextureBaseSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_TextureBaseSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_TextureBaseSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_TextureBaseSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_TextureBaseSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_TextureBaseSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_TextureBaseSceneNode::s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::ParamInput0] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_TextureBaseSceneNode, m_localTextureOrientation),
				0,
				0,
				0,
				0,
				30,
				0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_TextureBaseDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextureOrientation::Enum>("orientation", offsetof(SBuildingBlocks_TextureBaseDef, m_orientation)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_TextureBase",
			&creator,
			defs,
			1u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_TextureBaseDef));
	}
};

static _CBuildingBlocks_TextureBaseSceneNode_AutoRegister s___CBuildingBlocks_TextureBaseSceneNode_AutoRegister;

CBuildingBlocks_TextureBaseSceneNode::CBuildingBlocks_TextureBaseSceneNode(
	const SBuildingBlocks_TextureBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	SetField(EBuildingBlocksIntegerField::WidthBehavior, 1, static_cast<EFieldModifyReason::Enum>(1));
	SetField(EBuildingBlocksIntegerField::HeightBehavior, 1, static_cast<EFieldModifyReason::Enum>(1));
	SetField(EBuildingBlocksNumberField::SizeX, 1.0f, static_cast<EFieldModifyReason::Enum>(1));
	SetField(EBuildingBlocksNumberField::SizeY, 1.0f, static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_TextureBaseSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 30)
	{
		const int64 orientation = GetField(EBuildingBlocksIntegerField::ParamInput0);
		if (orientation == 0)
		{
			m_textureHeight = 1.0f;
			m_textureRotation = 0.0f;
			m_textureBehaviorWidth = 1;
			m_textureBehaviorHeight = 1;
			m_textureWidth = 1.0f;
		}
		else if (orientation == 1)
		{
			m_textureRotation = -90.0f;
			m_textureBehaviorWidth = 0;
			m_textureBehaviorHeight = 0;
			if (m_parentNode != nullptr)
			{
				const Vec2_tpl<float>& contentSize = m_parentNode->GetContentSize();
				m_textureWidth = contentSize.y;
				m_textureHeight = contentSize.x;
			}
		}

		SetField(EBuildingBlocksIntegerField::ParamInput1, m_textureBehaviorWidth, static_cast<EFieldModifyReason::Enum>(1));
		SetField(EBuildingBlocksIntegerField::ParamInput2, m_textureBehaviorHeight, static_cast<EFieldModifyReason::Enum>(1));
		SetField(EBuildingBlocksNumberField::ParamInput0, m_textureRotation, static_cast<EFieldModifyReason::Enum>(1));
		SetField(EBuildingBlocksNumberField::ParamInput1, m_textureWidth, static_cast<EFieldModifyReason::Enum>(0));
		SetField(EBuildingBlocksNumberField::ParamInput2, m_textureHeight, static_cast<EFieldModifyReason::Enum>(1));
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_TextureBaseSceneNode::OnRevived()
{
	SetField(EBuildingBlocksIntegerField::WidthBehavior, 1, static_cast<EFieldModifyReason::Enum>(1));
	SetField(EBuildingBlocksIntegerField::HeightBehavior, 1, static_cast<EFieldModifyReason::Enum>(1));
	SetField(EBuildingBlocksNumberField::SizeX, 1.0f, static_cast<EFieldModifyReason::Enum>(1));
	SetField(EBuildingBlocksNumberField::SizeY, 1.0f, static_cast<EFieldModifyReason::Enum>(1));

	m_textureHeight = 1.0f;
	m_textureRotation = 0.0f;
	m_localTextureOrientation = 0;
	m_textureBehaviorWidth = 1;
	m_textureBehaviorHeight = 1;
	m_textureWidth = 1.0f;
}

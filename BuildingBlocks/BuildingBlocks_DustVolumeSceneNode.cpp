#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_DustVolumeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_DustVolumeRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_DustVolumeSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_DustVolumeSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_DustVolumeSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_DustVolumeSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_DustVolumeSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_DustVolumeSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_DustVolumeSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_DustVolumeSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_DustVolumeSceneNode.cpp:54;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_DustVolumeSceneNode.cpp:55;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetDustVolumeDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<uint16>("particleCount", offsetof(SBuildingBlocks_WidgetDustVolumeDef, m_particleCount)),
			SDataCoreFieldDesc::Create<float>("particleDiameter", offsetof(SBuildingBlocks_WidgetDustVolumeDef, m_particleDiameter)),
			SDataCoreFieldDesc::Create<float>("alphaFadeOffMultiplier", offsetof(SBuildingBlocks_WidgetDustVolumeDef, m_alphaFadeOffMultiplier)),
			SDataCoreFieldDesc::Create<float>("zoomFactor", offsetof(SBuildingBlocks_WidgetDustVolumeDef, m_zoomFactor)),
			SDataCoreFieldDesc::Create<SVec3Def>("translationOffset", offsetof(SBuildingBlocks_WidgetDustVolumeDef, m_translationOffset)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_DustParticleMovementRestriction::Enum>("movementRestriction", offsetof(SBuildingBlocks_WidgetDustVolumeDef, m_movementRestriction)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetDustVolumeDef::TypeName(),
			&creator,
			defs,
			6u,
			SBuildingBlocks_WidgetBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetDustVolumeDef));
	}
};

static _CBuildingBlocks_DustVolumeSceneNode_AutoRegister s___CBuildingBlocks_DustVolumeSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetDustVolumeDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_DustVolumeSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_DustVolumeSceneNode::StaticInitialize()
{
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::DustParticleCount] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localParticleCount), 0, 524352uLL, 0, 0, 0, 4);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::DustParticleMovementRestriction] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localMovementRestriction), 0, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::DustParticleDiameter] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localParticleDiameter), 0, 64uLL, 0, 0, 0, 4);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::DustZoomFactor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localZoomFactor), 0, 1048640uLL, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::DustParticleOffsetX] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localTranslationOffsetX), 0, 2097216uLL, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::DustParticleOffsetY] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localTranslationOffsetY), 0, 2097216uLL, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::DustParticleOffsetZ] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_DustVolumeSceneNode, m_localTranslationOffsetZ), 0, 2097216uLL, 0, 0, 0, 0);
}

CBuildingBlocks_DustVolumeSceneNode::CBuildingBlocks_DustVolumeSceneNode(
	const SBuildingBlocks_WidgetDustVolumeDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rDustVolumeDef(&rDef)
	, m_localParticleCount(rDef.m_particleCount)
	, m_localMovementRestriction(static_cast<int64>(rDef.m_movementRestriction))
	, m_localParticleDiameter(rDef.m_particleDiameter)
	, m_localZoomFactor(rDef.m_zoomFactor)
	, m_localTranslationOffsetX(rDef.m_translationOffset.x)
	, m_localTranslationOffsetY(rDef.m_translationOffset.y)
	, m_localTranslationOffsetZ(rDef.m_translationOffset.z)
{
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_DustVolumeSceneNode::GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const
{
	if (!s_kColorFieldUpdaterSettings[field].IsValid())
	{
		return CBuildingBlocks_SceneNode::s_kColorFieldUpdaterSettings[field];
	}
	return s_kColorFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_DustVolumeSceneNode::GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const
{
	if (!s_kLocalizationFieldUpdaterSettings[field].IsValid())
	{
		return CBuildingBlocks_SceneNode::s_kLocalizationFieldUpdaterSettings[field];
	}
	return s_kLocalizationFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_DustVolumeSceneNode::GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const
{
	if (!s_kStringFieldUpdaterSettings[field].IsValid())
	{
		return CBuildingBlocks_SceneNode::s_kStringFieldUpdaterSettings[field];
	}
	return s_kStringFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_DustVolumeSceneNode::GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const
{
	if (!s_kNumberFieldUpdaterSettings[field].IsValid())
	{
		return CBuildingBlocks_SceneNode::s_kNumberFieldUpdaterSettings[field];
	}
	return s_kNumberFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_DustVolumeSceneNode::GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const
{
	if (!s_kIntegerFieldUpdaterSettings[field].IsValid())
	{
		return CBuildingBlocks_SceneNode::s_kIntegerFieldUpdaterSettings[field];
	}
	return s_kIntegerFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_DustVolumeSceneNode::GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const
{
	if (!s_kBooleanFieldUpdaterSettings[field].IsValid())
	{
		return CBuildingBlocks_SceneNode::s_kBooleanFieldUpdaterSettings[field];
	}
	return s_kBooleanFieldUpdaterSettings[field];
}

IBuildingBlocksRenderer* CBuildingBlocks_DustVolumeSceneNode::CreateRenderer()
{
	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
	IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = pEnvironment->GetPrimitiveService();
	if (pPrimitiveService != nullptr)
	{
		return new CBuildingBlocks_DustVolumeRenderer(*this, *pPrimitiveService);
	}
	return nullptr;
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ParticleEffectSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_ParticleEffectRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_ParticleEffectSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_ParticleEffectSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_ParticleEffectSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_ParticleEffectSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_ParticleEffectSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_ParticleEffectSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_ParticleEffectSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_ParticleEffectSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ParticleEffectSceneNode.cpp:17;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ParticleEffectSceneNode.cpp:18;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetParticleEffectDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<CGlobalResourceReferenceParticle>("effect", offsetof(SBuildingBlocks_WidgetParticleEffectDef, m_effect)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetParticleEffectDef::TypeName(),
			&creator,
			defs,
			1u,
			SBuildingBlocks_WidgetBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetParticleEffectDef));
	}
};

static _CBuildingBlocks_ParticleEffectSceneNode_AutoRegister s___CBuildingBlocks_ParticleEffectSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetParticleEffectDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ParticleEffectSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_ParticleEffectSceneNode::StaticInitialize()
{
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(29)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ParticleEffectSceneNode, m_localParticleName), 0x80000uLL, 0u, 0u, 0u, 0u, 0u);
}

CBuildingBlocks_ParticleEffectSceneNode::CBuildingBlocks_ParticleEffectSceneNode(
	const SBuildingBlocks_WidgetParticleEffectDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localParticleName(rDef.m_effect.GetName())
{
}

IBuildingBlocksRenderer* CBuildingBlocks_ParticleEffectSceneNode::CreateRenderer()
{
	return new CBuildingBlocks_ParticleEffectRenderer(*this);
}

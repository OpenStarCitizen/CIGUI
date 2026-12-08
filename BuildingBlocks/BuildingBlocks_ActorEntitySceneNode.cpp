#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ActorEntitySceneNode.h"

#include "BuildingBlocks/BuildingBlocks_ActorEntityRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_ActorEntitySceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_ActorEntitySceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_ActorEntitySceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_ActorEntitySceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_ActorEntitySceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_ActorEntitySceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_ActorEntitySceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_ActorEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ActorEntityIdleName] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ActorEntitySceneNode, m_localIdleAnimName), 0uLL, 0x81000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_ActorEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ActorEntityFacialName] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ActorEntitySceneNode, m_localFacialAnimName), 0uLL, 0x82000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_ActorEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ActorEntityDNAString] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ActorEntitySceneNode, m_localDNAString), 0uLL, 0x84000uLL, 0u, 0u, 0u, 0u);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ActorEntityDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("idleAnimName", offsetof(SBuildingBlocks_ActorEntityDef, m_idleAnimName)),
			SDataCoreFieldDesc::Create<DCString>("facialAnimName", offsetof(SBuildingBlocks_ActorEntityDef, m_facialAnimName)),
			SDataCoreFieldDesc::Create<DCString>("DNAString", offsetof(SBuildingBlocks_ActorEntityDef, m_dnaString)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_ActorEntityDef::TypeName(),
			&creator,
			defs,
			3u,
			SBuildingBlocks_WidgetBaseEntityDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_ActorEntityDef));
	}
};

static _CBuildingBlocks_ActorEntitySceneNode_AutoRegister s___CBuildingBlocks_ActorEntitySceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ActorEntityDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	CBuildingBlocks_ActorEntitySceneNode* const pNode = new CBuildingBlocks_ActorEntitySceneNode(*this, rEnvironment, rNamespaceURL);
	if (pNode != nullptr)
	{
		pNode->m_localIdleAnimName = m_idleAnimName.c_str();
		pNode->m_localFacialAnimName = m_facialAnimName.c_str();
		pNode->m_localDNAString = m_dnaString.c_str();
	}
	return pNode;
}

const char* SBuildingBlocks_ActorEntityDef::DebugGUI_GetTypeName() const
{
	return "Element - Actor Entity";
}

const char* SBuildingBlocks_ActorEntityDef::GetTypeName() const
{
	return "BuildingBlocks_ActorEntityWidget";
}

const CStringHash SBuildingBlocks_ActorEntityDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

IBuildingBlocksRenderer* CBuildingBlocks_ActorEntitySceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rService)
{
	return new CBuildingBlocks_ActorEntityRenderer(*this, rService);
}

Vec3_tpl<float> CBuildingBlocks_ActorEntitySceneNode::GetInitialAutosizeCalculation()
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_ActorEntityRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_ActorEntityRenderer* const pActorRenderer = static_cast<const CBuildingBlocks_ActorEntityRenderer*>(m_pRenderer))
		{
			const AABB_tpl<float>& rBounds = pActorRenderer->GetBounds();
			if (!rBounds.IsReset())
			{
				return Vec3_tpl<float>(ZERO);
			}
		}
	}

	return Vec3_tpl<float>(ZERO);
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_EnvironmentProbeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_EnvironmentProbeRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>

class BuildingBlocks_EnvironmentProbeSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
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
		static SRecordCreator<SBuildingBlocks_EnvironmentProbeDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<float>("probeRadius", offsetof(SBuildingBlocks_EnvironmentProbeDef, m_probeRadius)),
			SDataCoreFieldDesc::Create<float>("probeIntensity", offsetof(SBuildingBlocks_EnvironmentProbeDef, m_probeIntensity)),
			SDataCoreFieldDesc::Create<DCString>("specularImage", offsetof(SBuildingBlocks_EnvironmentProbeDef, m_specularImagePath)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("probeColor", offsetof(SBuildingBlocks_EnvironmentProbeDef, m_probeColor)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_WidgetEnvironmentProbe",
			&creator,
			defs,
			4u,
			"BuildingBlocks_WidgetBase",
			false,
			sizeof(SBuildingBlocks_EnvironmentProbeDef));
	}
};

static BuildingBlocks_EnvironmentProbeSceneNode_AutoRegister s__BuildingBlocks_EnvironmentProbeSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_EnvironmentProbeDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_EnvironmentProbeSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_EnvironmentProbeSceneNode::CBuildingBlocks_EnvironmentProbeSceneNode(
	const SBuildingBlocks_EnvironmentProbeDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rDef(&rDef)
	, m_diffuseImagePath()
{
	if (!m_rDef->m_specularImagePath.empty())
	{
		m_diffuseImagePath = m_rDef->m_specularImagePath.c_str();
		m_diffuseImagePath.replace("_cm.", "_cm_diff.");
	}

	m_processPrepareFlags |= 2u;
	if ((m_updatePhaseEnabledFlags & 1u) == 0)
	{
		m_updatePhaseEnabledFlags |= 1u;
		m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
	}
}

void CBuildingBlocks_EnvironmentProbeSceneNode::OnRevived()
{
	m_processPrepareFlags |= 2u;
	if ((m_updatePhaseEnabledFlags & 1u) == 0)
	{
		m_updatePhaseEnabledFlags |= 1u;
		m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_EnvironmentProbeSceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService)
{
	return new CBuildingBlocks_EnvironmentProbeRenderer(*this, rEntityService);
}

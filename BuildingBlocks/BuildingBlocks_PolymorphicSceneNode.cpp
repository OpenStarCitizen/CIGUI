#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_PolymorphicSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

class BuildingBlocks_PolymorphicSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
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
		static SRecordCreator<SBuildingBlocks_IntegerWidgetPairDef> pairCreator;
		static SDataCoreFieldDesc pairDefs[] =
		{
			SDataCoreFieldDesc::Create<int64>("first", offsetof(SBuildingBlocks_IntegerWidgetPairDef, m_first)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("second", offsetof(SBuildingBlocks_IntegerWidgetPairDef, m_second)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_IntegerWidgetPairDef::TypeName(),
			&pairCreator,
			pairDefs,
			2u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_IntegerWidgetPairDef));

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		static SRecordCreator<SBuildingBlocks_WidgetPolymorphicDef> widgetCreator;
		static SDataCoreFieldDesc widgetDefs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_WidgetPolymorphicDef, m_variableName)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_IntegerWidgetPairDef>>("targetList", offsetof(SBuildingBlocks_WidgetPolymorphicDef, m_targetList)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetPolymorphicDef::TypeName(),
			&widgetCreator,
			widgetDefs,
			2u,
			"BuildingBlocks_DisplayWidget",
			false,
			sizeof(SBuildingBlocks_WidgetPolymorphicDef));
	}
};

static BuildingBlocks_PolymorphicSceneNode_AutoRegister s__BuildingBlocks_PolymorphicSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetPolymorphicDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_PolymorphicSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetPolymorphicDef::Development_GetURLDescriptor(size_t index) const
{
	if (index == 0)
	{
		return m_variableName.c_str();
	}
	return nullptr;
}

void CBuildingBlocks_PolymorphicSceneNode::OnPostInitialize()
{
	OnSetNamespace(m_namespaceURL);
}

void CBuildingBlocks_PolymorphicSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	const CryStringT<char> varName(m_rPolymorphicDef->m_variableName.c_str());
	IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService();
	AddAsListener(varName, m_variableURL, pVarService);
}

void CBuildingBlocks_PolymorphicSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.GetID() != m_variableURL.GetID())
	{
		return;
	}

	CBuildingBlocks_SceneNode::DeleteNode(m_pClonedTargetNode);

	const int64 targetValue = rVariable.AsInteger();
	for (const SBuildingBlocks_IntegerWidgetPairDef& rPairDef : m_rPolymorphicDef->m_targetList)
	{
		if (rPairDef.m_first == targetValue)
		{
			if (rPairDef.m_second.Get() != nullptr && !m_bInstantiatingTarget)
			{
				if (m_pClonedTargetNode != nullptr)
				{
					cigHandleCodeAssertStaticMessage(
						"m_pClonedTargetNode == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_PolymorphicSceneNode.cpp:88;");
				}
				m_bInstantiatingTarget = true;
				m_pClonedTargetNode = m_pEnvironment->CreateNode(rPairDef.m_second.Get(), this, m_namespaceURL, true);
				m_bInstantiatingTarget = false;
			}
			break;
		}
	}
}

void CBuildingBlocks_PolymorphicSceneNode::OnClearNamespace()
{
	if (m_variableURL.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RemoveVariableListener(m_variableURL, this, true);
			m_variableURL.Reset();
		}
	}
}

void CBuildingBlocks_PolymorphicSceneNode::OnPreCullChildrenNodes()
{
	m_pClonedTargetNode = nullptr;
	if (m_variableURL.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RemoveVariableListener(m_variableURL, this, true);
			m_variableURL.Reset();
		}
	}
}

void CBuildingBlocks_PolymorphicSceneNode::OnUncullChildrenNodes()
{
	if (m_pClonedTargetNode == nullptr)
	{
		const CryStringT<char> varName(m_rPolymorphicDef->m_variableName.c_str());
		IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService();
		AddAsListener(varName, m_variableURL, pVarService);
	}
}

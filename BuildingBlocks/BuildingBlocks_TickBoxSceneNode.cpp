#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_TickBoxSceneNode.h"

#include "CIGUICVars.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>
#include <map>

SStaticFieldUpdaterSettings CBuildingBlocks_TickBoxSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_TickBoxSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_TickBoxSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_TickBoxSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_TickBoxSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_TickBoxSceneNode::s_kStringFieldUpdaterSettings[57];

void SBuildingBlocks_WidgetTickBoxDef::ClearCloneTarget()
{
	m_tick = DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetTickBoxDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_TickBoxSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetTickBoxDef::DebugGUI_GetTypeName() const
{
	return "Element - TickBox";
}

void SBuildingBlocks_WidgetTickBoxDef::GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const
{
	rTargets.push_back(m_tick.GetPtr());
}

const char* SBuildingBlocks_WidgetTickBoxDef::GetTypeName() const
{
	return TypeName();
}

const CStringHash SBuildingBlocks_WidgetTickBoxDef::TypeNameHash()
{
	static uint32 hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash(TypeName());
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

const CStringHash SBuildingBlocks_WidgetTickBoxDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_WidgetTickBoxDef::Development_GetURLDescriptor(size_t index) const
{
	return index == 0 ? m_variableName.c_str() : nullptr;
}

void SBuildingBlocks_WidgetTickBoxDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetTickBoxDef> creator;
	static SDataCoreFieldDesc defs[4] =
	{
		SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_WidgetTickBoxDef, m_variableName)),
		SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("tick", offsetof(SBuildingBlocks_WidgetTickBoxDef, m_tick)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_BooleanWriteMode::Enum>("mode", offsetof(SBuildingBlocks_WidgetTickBoxDef, m_mode)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		3u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetTickBoxDef));
}

class _CBuildingBlocks_TickBoxSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_TickBoxSceneNode::s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::TickBoxMode] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TickBoxSceneNode, m_localTickBoxMode), 0, 0, 0, 0, 0, 0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"982;Datacore Enums must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:983"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		static std::map<CryStringT<char>, int> booleanWriteModeValues =
		{
			{ "Invert", 0 },
			{ "Set", 1 },
			{ "Clear", 2 },
			{ "UNDEFINED", 3 }
		};

		IDataCore* const pDC = pSystem->GetIDataCore();
		pDC->RegisterEnumerable("BB_BooleanWriteMode", 4u, &booleanWriteModeValues, "EBuildingBlocks_BooleanWriteMode");
		SBuildingBlocks_WidgetTickBoxDef::Register(SBuildingBlocks_WidgetTickBoxDef::TypeName(), pDC, false);
	}
};

static _CBuildingBlocks_TickBoxSceneNode_AutoRegister s___CBuildingBlocks_TickBoxSceneNode_AutoRegister;

CBuildingBlocks_TickBoxSceneNode::CBuildingBlocks_TickBoxSceneNode(
	const SBuildingBlocks_WidgetTickBoxDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localTickBoxMode(static_cast<int64>(rDef.m_mode))
	, m_rTickBoxDef(&rDef)
	, m_pTickSceneNode(nullptr)
	, m_variableName(rDef.m_variableName.c_str())
{
}

void CBuildingBlocks_TickBoxSceneNode::OnPostInitialize()
{
	if (const SBuildingBlocks_WidgetBaseDef* const pTickDef = m_rTickBoxDef->m_tick.GetPtr())
	{
		if (m_pTickSceneNode != nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pTickSceneNode == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TickBoxSceneNode.cpp:79;");
		}
		m_pTickSceneNode = m_pEnvironment->CreateNode(
			*pTickDef,
			this,
			m_namespaceURL,
			static_cast<IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures>(1));
		OnSetNamespace(m_namespaceURL);
	}
}

void CBuildingBlocks_TickBoxSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.m_variableID == m_variableURL.m_variableID)
	{
		m_pTickSceneNode->SetField(
			EBuildingBlocksBooleanField::IsActive,
			rVariable.AsBoolean(),
			static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_TickBoxSceneNode::OnClearNamespace()
{
	if (m_variableURL.m_variableID != -1)
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->RemoveVariableListener(m_variableURL, *this, true);
			m_variableURL.Reset();
		}
	}
}

void CBuildingBlocks_TickBoxSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	if (m_pTickSceneNode != nullptr)
	{
		m_pTickSceneNode->m_namespaceURL = rNamespaceURL;
		m_pTickSceneNode->OnSetNamespace(rNamespaceURL);
		for (CBuildingBlocks_SceneNode* pChild = m_pTickSceneNode->m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->SetNamespace(rNamespaceURL, true);
		}

		IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
		AddAsListener(m_variableName, m_variableURL, pVariableService);
	}
}

void CBuildingBlocks_TickBoxSceneNode::OnPreCullChildrenNodes()
{
	m_pTickSceneNode = nullptr;
	RemoveWatchedVariables();
	m_watchedURLs.clear();
	DestroyOperations();
	CBuildingBlocks_SceneNode::OnClearNamespace();
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->ClearNamespace(true);
	}
}

void CBuildingBlocks_TickBoxSceneNode::OnUncullChildrenNodes()
{
	const SBuildingBlocks_WidgetBaseDef* const pTickDef = m_rTickBoxDef->m_tick.GetPtr();
	if (pTickDef != nullptr && m_pTickSceneNode == nullptr)
	{
		m_pTickSceneNode = m_pEnvironment->CreateNode(
			*pTickDef,
			this,
			m_namespaceURL,
			static_cast<IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures>(1));
		OnSetNamespace(m_namespaceURL);
	}
}

void CBuildingBlocks_TickBoxSceneNode::OnButtonUp(
	int buttonId,
	const Vec3& rCursorPos,
	IEntityPtr userPtr)
{
	if ((m_buttonDown & (1 << buttonId)) == 0)
	{
		return;
	}

	if (!HasBoolFlag(eCursorOver) || buttonId != 0)
	{
		return;
	}

	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	if (pVariableService == nullptr)
	{
		return;
	}

	if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] Toggle '%s' requested flip '%s'",
			m_rDef->m_name.c_str(),
			m_variableURL.m_debugName.c_str());
	}

	if (static_cast<uint64>(m_localTickBoxMode) > 2uLL)
	{
		cigHandleCodeAssertStaticMessage(
			"m_localTickBoxMode >= 0 && m_localTickBoxMode < EBuildingBlocks_BooleanWriteMode::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TickBoxSceneNode.cpp:168;EBuildingBlocks_BooleanWriteMode : Type out of bounds");
	}

	switch (static_cast<EBuildingBlocks_BooleanWriteMode::Enum>(m_localTickBoxMode))
	{
	case EBuildingBlocks_BooleanWriteMode::Invert:
	{
		if (const IBindingsVariable* const pVariable = pVariableService->FindVariable(m_variableURL))
		{
			pVariableService->RequestModifyVariable(m_variableURL, userPtr, !pVariable->AsBoolean());
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] Toggle '%s' failed to find variable '%s'",
				m_rDef->m_name.c_str(),
				m_variableURL.m_debugName.c_str());
		}
		break;
	}
	case EBuildingBlocks_BooleanWriteMode::Set:
		pVariableService->RequestModifyVariable(m_variableURL, userPtr, true);
		break;
	case EBuildingBlocks_BooleanWriteMode::Clear:
		pVariableService->RequestModifyVariable(m_variableURL, userPtr, false);
		break;
	default:
		break;
	}
}

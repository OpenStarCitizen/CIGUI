#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CloneSceneNode.h"

#include "BindingsDynamicURL.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_CloneSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CloneSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CloneSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CloneSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_CloneSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CloneSceneNode::s_kColorFieldUpdaterSettings[27];

class _CBuildingBlocks_CloneSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CloneSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();

		static SRecordCreator<SBuildingBlocks_FieldModifierPairDef> pairCreator;
		static SDataCoreFieldDesc pairDefs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("target", offsetof(SBuildingBlocks_FieldModifierPairDef, m_target)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>("modifier", offsetof(SBuildingBlocks_FieldModifierPairDef, m_modifier)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_FieldModifierPairDef::TypeName(),
			&pairCreator,
			pairDefs,
			2u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_FieldModifierPairDef));

		static SRecordCreator<SBuildingBlocks_WidgetCloneDef> cloneCreator;
		static SDataCoreFieldDesc cloneDefs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("urlPostfix", offsetof(SBuildingBlocks_WidgetCloneDef, m_urlPostfix)),
			SDataCoreFieldDesc::Create<bool>("instantiated", offsetof(SBuildingBlocks_WidgetCloneDef, m_instantiated)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("target", offsetof(SBuildingBlocks_WidgetCloneDef, m_target)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_FieldModifierPairDef>>("modifiers", offsetof(SBuildingBlocks_WidgetCloneDef, m_modifiers)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetCloneDef::TypeName(),
			&cloneCreator,
			cloneDefs,
			4u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetCloneDef));
	}
};

static _CBuildingBlocks_CloneSceneNode_AutoRegister s___CBuildingBlocks_CloneSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetCloneDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CloneSceneNode(*this, rEnvironment, rNamespaceURL);
}

void SBuildingBlocks_WidgetCloneDef::ClearCloneTarget()
{
	SBuildingBlocks_WidgetDisplayBaseDef::ClearCloneTarget();
	m_target.reset();
	for (SBuildingBlocks_FieldModifierPairDef& rPair : m_modifiers)
	{
		if (rPair.m_target)
		{
			rPair.m_target->ClearCloneTarget();
		}
	}
}

void SBuildingBlocks_WidgetCloneDef::GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const
{
	SBuildingBlocks_WidgetDisplayBaseDef::GetClonedTargets(rTargets);
	if (m_target)
	{
		rTargets.push_back(m_target.get());
	}
}

const char* SBuildingBlocks_WidgetCloneDef::Development_GetURLDescriptor(size_t index) const
{
	if (index == 0)
	{
		return m_urlPostfix.c_str();
	}
	return nullptr;
}

void CBuildingBlocks_CloneSceneNode::StaticInitialize()
{
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::URLPostfix] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CloneSceneNode, m_localURLPrefix), 0, 0, 0, 0x100u, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::Instantiated] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CloneSceneNode, m_localInstantiated), 0, 0, 0, 0x100u, 0, 0);
}

CBuildingBlocks_CloneSceneNode::CBuildingBlocks_CloneSceneNode(
	const SBuildingBlocks_WidgetCloneDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rCloneDef(&rDef)
	, m_pClonedNode(nullptr)
	, m_localInstantiated(rDef.m_instantiated)
	, m_localURLPrefix(rDef.m_urlPostfix.c_str())
{
	RequestProcessPreparePhase(0x100u);
}

void CBuildingBlocks_CloneSceneNode::OnPrepareUpdatePreStyle()
{
	if (HasProcessPreparePhase(0x100u))
	{
		m_pEnvironment->DestroyNode(m_pClonedNode);
		if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
		{
			pFlashService->FlushDestroyList();
		}
		InstantiateClone();
	}
}

void CBuildingBlocks_CloneSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	const CryStringT<char>& rUrlPostfix = GetField(EBuildingBlocksStringField::URLPostfix);
	const CBindingsURL clonedUrl(rNamespaceURL, rUrlPostfix.c_str());
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->ChangeNamespace(pChild == m_pClonedNode ? clonedUrl : rNamespaceURL);
	}
}

void CBuildingBlocks_CloneSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.m_variableID == m_urlPrefixStatic.m_variableID)
	{
		RequestProcessPreparePhase(0x100u);
	}
}

void CBuildingBlocks_CloneSceneNode::OnPreCullChildrenNodes()
{
	m_pClonedNode = nullptr;
	if (m_urlPrefixStatic.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RemoveVariableListener(m_urlPrefixStatic, this, true);
		}
		m_urlPrefixStatic.Reset();
	}
}

void CBuildingBlocks_CloneSceneNode::OnUncullChildrenNodes()
{
	if (m_pClonedNode == nullptr)
	{
		RequestProcessPreparePhase(0x100u);
	}
}

void CBuildingBlocks_CloneSceneNode::InstantiateClone()
{
	if (m_pClonedNode != nullptr)
	{
		m_pEnvironment->DestroyNode(m_pClonedNode);
		m_pClonedNode = nullptr;
	}

	if (m_rCloneDef == nullptr || !GetField(EBuildingBlocksBooleanField::Instantiated))
	{
		return;
	}

	if (m_rCloneDef->m_target.get() == nullptr)
	{
		return;
	}

	if (m_urlPrefixStatic.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RemoveVariableListener(m_urlPrefixStatic, this, true);
		}
		m_urlPrefixStatic.Reset();
	}

	const CryStringT<char>& urlPostfix = GetField(EBuildingBlocksStringField::URLPostfix);
	const CBindingsDynamicURL dynamicURL(m_namespaceURL, urlPostfix.c_str());

	CBindingsURL resolvedNamespace = m_namespaceURL;
	if (dynamicURL.IsDynamic())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			resolvedNamespace = dynamicURL.ResolvePath(*pVarService);
			m_urlPrefixStatic = dynamicURL.GetStaticURL();
			pVarService->AddVariableListener(m_urlPrefixStatic, this);
		}
	}
	else if (dynamicURL.IsValid())
	{
		resolvedNamespace = dynamicURL.GetStaticURL();
	}

	m_pClonedNode = m_pEnvironment->CreateNode(m_rCloneDef->m_target.get(), this, resolvedNamespace, true);
	if (m_pClonedNode == nullptr)
	{
		return;
	}

	for (const SBuildingBlocks_FieldModifierPairDef& rModifierPair : m_rCloneDef->m_modifiers)
	{
		const SBuildingBlocks_WidgetBaseDef* const pTargetDef = rModifierPair.m_target.get();
		const SBuildingBlocks_FieldModifierBaseDef* const pModifier = rModifierPair.m_modifier.get();
		if (pTargetDef == nullptr)
		{
			continue;
		}
		if (pModifier == nullptr)
		{
			CryWarning(
				VALIDATOR_MODULE_GAME,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Clone '%s' modifier type is null",
				"CBuildingBlocks_CloneSceneNode::InstantiateClone",
				m_rDef->m_name.c_str());
			continue;
		}

		CBuildingBlocks_SceneNode* pFoundNode = nullptr;
		if (m_pClonedNode->m_rDef == pTargetDef)
		{
			pFoundNode = m_pClonedNode;
		}
		else
		{
			m_pClonedNode->ForEachChild(
				[pTargetDef, &pFoundNode](CBuildingBlocks_SceneNode* pChild) -> bool
				{
					if (pChild != nullptr && pChild->m_rDef == pTargetDef)
					{
						pFoundNode = pChild;
						return false;
					}
					return true;
				},
				true);
		}

		if (pFoundNode != nullptr)
		{
			pModifier->ApplyModifier(*pFoundNode, static_cast<EFieldModifyReason::Enum>(1));
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_GAME,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : Clone '%s' modifier target '%s' not found",
				"CBuildingBlocks_CloneSceneNode::InstantiateClone",
				m_rDef->m_name.c_str(),
				pTargetDef->m_name.c_str());
		}
	}
}

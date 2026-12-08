#include "StdAfx.h"
#include "EntityComponentUIBindingsConsumer.h"

#include "CIGUICVars.h"
#include "EntityComponentUIBindingsSubsumption.h"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/BindingsNodeBase.h>
#include <Bindings/BindingsVariableBase.h>
#include <Bindings/BindingsVariant.h>
#include <Bindings/IBindingsListener.h>
#include <Bindings/IBindingsVariable.h>
#include <CryCore/Events/UI/BindingsEvents.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryDataCore/IDataCore.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryMath/Cry_Camera.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <ICIGUI/IAttachableComponent.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <ICIGUI/IEntityComponentUIBuildingBlocks.h>
#include <algorithm>

struct SEntityComponentUIBindingsConsumerParams : public SDataCoreComponentParams
{
	SEntityComponentUIBindingsConsumerParams()
		: m_linkToPort(false)
	{
	}

	const char* GetTypeName() const override
	{
		return "UIBindingsConsumerEntityComponentParams";
	}

	const char* GetInheritsFromName() const override
	{
		return "DataForgeComponentParams";
	}

	static const CStringHash& TypeNameHash()
	{
		static uint32 hashId = 0;
		static CStringHash result;
		if (hashId == 0)
		{
			hashId = CStringHash("UIBindingsConsumerEntityComponentParams").m_hash;
			result.m_hash = hashId;
		}
		return result;
	}

	const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	const CStringHash GetInheritsFromNameHash() const override
	{
		return SDataCoreComponentParams::TypeNameHash();
	}

	CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override
	{
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsConsumer");
	}

	bool m_linkToPort;
};

struct EntityComponentUIBindingsConsumerAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIBindingsConsumer> _creator(
			18,
			gEnv->pCigProfile->FetchScopeHandle("CreateComponent (%s)", "EntityComponentUIBindingsConsumer"),
			gEnv->pCigProfile->FetchScopeHandle("ConstructComponent (%s)", "EntityComponentUIBindingsConsumer"),
			gEnv->pCigProfile->FetchScopeHandle("DestructComponent (%s)", "EntityComponentUIBindingsConsumer"));
		IComponent::RegisterComponentFactory(&_creator);
	}

	void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		static SRecordCreator<SEntityComponentUIBindingsConsumerParams> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<bool>("linkToPort", offsetof(SEntityComponentUIBindingsConsumerParams, m_linkToPort))
		};
		gEnv->pSystem->GetIDataCore()->RegisterStruct(
			"UIBindingsConsumerEntityComponentParams",
			&creator,
			defs,
			1,
			"DataForgeComponentParams",
			false,
			sizeof(SEntityComponentUIBindingsConsumerParams));
	}
};

static EntityComponentUIBindingsConsumerAutoRegComponent g__EntityComponentUIBindingsConsumerAutoRegComponent;

class CBindingsDynamicNode : public CBindingsNodeBase
{
public:
	CBindingsDynamicNode(
		const CBindingsURL& staticURL,
		bool isTimestamp,
		const CBindingsDynamicURL& dynamicPath,
		CEntityComponentUIBindingsConsumer* rConsumer)
		: m_rConsumer(rConsumer)
		, m_staticURL(staticURL)
		, m_dynamicPath(dynamicPath)
		, m_isTimestamp(isTimestamp)
	{
		for (std::vector<std::pair<CryStringT<char>, EBindingsPathMethod>>::const_iterator it = m_dynamicPath.m_pathStorage.begin(); it != m_dynamicPath.m_pathStorage.end(); ++it)
		{
			if (it->second != ePM_StaticValue)
			{
				const char* szPath = it->first.c_str();
				CBindingsURL url = (*szPath == CBindingsURL::GetPathDelineatorChar())
					? CBindingsURL(szPath + 1)
					: CBindingsURL(m_dynamicPath.m_namespaceURL, szPath);
				if (IBindingsNode* pNode = m_rConsumer->GetOrCreateListenerNode(url, false))
				{
					pNode->AddListener(this);
					AddVariableNotifier(m_rConsumer, url);
				}
			}
		}
		CreateResolvedURLNode();
	}

	void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override
	{
		if (rStaticURL.GetID() == m_resolvedURL.GetID())
		{
			PublishVariable(rVariable);
		}
		else
		{
			if (m_resolvedURL.IsValid())
			{
				RemoveVariableNotifier(m_resolvedURL);
				m_rConsumer->RemoveVariableListener(m_resolvedURL, this, false);
				m_rConsumer->RemoveDynamicToResolved(m_staticURL);
				m_resolvedURL = CBindingsURL();
			}
			CreateResolvedURLNode();
		}
	}

	void PublishVariable(const IBindingsVariable& rVariable) override
	{
		FlushListeners();
		const size_t listenerCount = m_listeners.size();
		for (size_t u = 0; u < listenerCount; ++u)
		{
			CRY_ASSERT(m_listeners[u]);
			m_listeners[u]->OnVariableUpdated(rVariable, m_staticURL);
		}
	}

	void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override
	{
		const IBindingsVariable* pVar = m_rConsumer->FindVariable(m_resolvedURL.GetID());
		if (pVar != nullptr)
		{
			rResult.m_col = Bindings_DebugGetTypeColor(pVar->GetTransformFlags());
			const CryStackStringT<char, 512> valStr = Bindings_DebugGetValueString(*pVar);
			rResult.m_valueName.Format("%s", valStr.c_str());
		}
		else
		{
			rResult.m_col = ColorF(1.0f, 0.0f, 0.0f, 1.0f);
			rResult.m_valueName.Format("?");
		}
		rResult.m_title = "DynamicNode";
		rResult.m_tooltip.Format("Source URL: %s", m_staticURL.GetName());
	}

private:
	void CreateResolvedURLNode()
	{
		const CBindingsURL urlResolvedURL = m_dynamicPath.ResolvePath(*m_rConsumer);
		if (urlResolvedURL.IsValid())
		{
			if (IBindingsNode* pNode = m_rConsumer->GetOrCreateListenerNode(urlResolvedURL, m_isTimestamp))
			{
				m_resolvedURL = urlResolvedURL;
				CEntityComponentUIBindingsConsumer::SURLResolver& rResolver = m_rConsumer->m_dynamicToResolved[m_staticURL];
				if (rResolver.m_count == 0)
				{
					rResolver.m_resolvedURL = m_resolvedURL;
				}
				++rResolver.m_count;
				AddVariableNotifier(m_rConsumer, m_resolvedURL);
				pNode->AddListener(this);
				if (const IBindingsVariable* pVar = m_rConsumer->FindVariable(urlResolvedURL.GetID()))
				{
					PublishVariable(*pVar);
				}
			}
		}
	}

	CEntityComponentUIBindingsConsumer* m_rConsumer;
	const CBindingsURL m_staticURL;
	const CBindingsDynamicURL m_dynamicPath;
	const bool m_isTimestamp;
	CBindingsURL m_resolvedURL;
};

class CBindingsTimeChangedVariable : public CBindingsVariableBase
{
public:
	explicit CBindingsTimeChangedVariable(const IBindingsVariable& rVariable)
		: m_rVariable(&rVariable)
	{
	}

	const CBindingsURL& GetURL() const override
	{
		return m_rVariable->GetURL();
	}

	uint32 GetID() const override
	{
		return m_rVariable->GetID();
	}

	int64 AsInteger() const override
	{
		return m_rVariable->GetServerTimeChanged().GetValue();
	}

	CTimeValue GetServerTimeChanged() const override
	{
		return gEnv->pTimer->GetFrameStartTime(m_rVariable->GetTimestampType());
	}

private:
	const IBindingsVariable* m_rVariable;
};

class CBindingsZeroVariable : public IBindingsVariable
{
public:
	explicit CBindingsZeroVariable(const CBindingsURL& rURL)
		: m_rURL(&rURL)
	{
	}

	uint16 GetTransformFlags() const override
	{
		return 1535;
	}

	ColorB AsColor() const override
	{
		return Bindings_GetInvalidColor();
	}

	const char* GetTypeName() const override
	{
		return "<zero>";
	}

	CTimeValue GetServerTimeChanged() const override
	{
		return gEnv->pTimer->GetFrameStartTime();
	}

	uint32 GetID() const override
	{
		return m_rURL->GetID();
	}

private:
	const CBindingsURL* m_rURL;
};

CEntityComponentUIBindingsConsumer::CEntityComponentUIBindingsConsumer()
	: m_stateAccess("m_stateAccess")
	, m_lock("m_lock")
	, m_exclusiveUserId(0)
	, m_perfTimePull(0)
	, m_perfTimePush(0)
	, m_perfUpdateStampPull(0)
	, m_perfUpdateStampPush(0)
	, m_contentWasLinked(false)
	, m_contentWasUnlinked(false)
	, m_updateEnabled(false)
	, m_bAggregateCompleteBoundsInRange(false)
	, m_primaryLinkageCounter(0)
{
}

CEntityComponentUIBindingsConsumer::~CEntityComponentUIBindingsConsumer() = default;

void CEntityComponentUIBindingsConsumer::PostInitialize()
{
	if ((GetEntity()->GetFlags() & 0x8000) == 0)
	{
		LinkVendor(GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>());

		const SEntityComponentUIBindingsConsumerParams* pParams = static_cast<const SEntityComponentUIBindingsConsumerParams*>(GetDataCoreParams());
		if (pParams != nullptr && pParams->m_linkToPort)
		{
			if (TComponentPtr<IAttachableComponent> pAttachable = QueryComponent<IAttachableComponent>())
			{
				if (IItemPort* pPort = pAttachable->GetAttachedPort())
				{
					if (IItemPortContainer* pContainer = pPort->GetContainer())
					{
						LinkVendor(pContainer->GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>());
					}
				}
				pAttachable->AddListener(this, "UIBindingsConsumer", 't');
			}
			else
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[Bindings] %s : Consumer %s unable 'Link To Port' because there is no Attachable Component",
					"CEntityComponentUIBindingsConsumer::PostInitialize",
					GetEntity()->GetName());
			}
		}

		for (SEntityLink* pLink = GetEntity()->GetEntityLinks(); pLink != nullptr; pLink = pLink->next)
		{
			OnEntityLink(pLink);
		}

		const char* szComponentName = gEnv->pEntityComponentSystem->GetComponentName(GetUniqueComponentId());
		m_legacyEventSystem.RegisterCB<CEntityComponentUIBindingsConsumer, SCEvtNotify_BindingsContentUnlinked>(
			this,
			&CEntityComponentUIBindingsConsumer::OnBindingsConsumerUnlinked,
			szComponentName);
		m_legacyEventSystem.RegisterCB<CEntityComponentUIBindingsConsumer, SCEvtNotify_BindingsContentLinked>(
			this,
			&CEntityComponentUIBindingsConsumer::OnBindingsConsumerLinked,
			szComponentName);
	}

	const std::array<CBindingsURL, 7> bindingURLs =
	{
		CBindingsURL("timerseconds"),
		CBindingsURL("servertime"),
		CBindingsURL("cameradistance"),
		CBindingsURL("mouseIsValid"),
		CBindingsURL("mouseX"),
		CBindingsURL("mouseY"),
		CBindingsURL("aspectratio")
	};

	for (size_t i = 0; i < 7; ++i)
	{
		m_builtInVariables[i] = std::make_unique<SBindingsVariantVariable>();
		m_builtInVariables[i]->SetURL(bindingURLs[i]);
	}
}

uint64 CEntityComponentUIBindingsConsumer::GetEventSubscriptions() const
{
	if ((GetEntity()->GetFlags() & 0x8000) != 0)
	{
		return 0;
	}
	return 268438528ULL;
}

void CEntityComponentUIBindingsConsumer::ProcessEvent(SEntityEvent& entEvent)
{
	switch (entEvent.event)
	{
	case ENTITY_EVENT_LINK:
	{
		SEntityLink* pLink = reinterpret_cast<SEntityLink*>(entEvent.nParam[0]);
		if (pLink != nullptr)
		{
			OnEntityLink(pLink);
		}
		break;
	}
	case ENTITY_EVENT_DELINK:
	{
		SEntityLink* pLink = reinterpret_cast<SEntityLink*>(entEvent.nParam[0]);
		if (pLink != nullptr && pLink->pLinkEntity)
		{
			if (pLink->pLinkEntity->GetComponent<IEntityComponentUIBindingsVendor>())
			{
				UnlinkVendor(pLink->pLinkEntity.GetId());
			}
			if (pLink->name.compareNoCase("ratio_controller") == 0)
			{
				SetPrimaryLinkage(false);
			}
		}
		break;
	}
	case ENTITY_EVENT_EDITOR_EXPORT_VALIDATION:
	{
		IEntityExportValidator* pValidator = reinterpret_cast<IEntityExportValidator*>(entEvent.nParam[0]);
		if (pValidator != nullptr)
		{
			SEntityLink* pLink = GetEntity()->GetEntityLinks();
			if (pLink != nullptr)
			{
				while (pLink->pLinkEntity)
				{
					if (!pLink->pLinkEntity->GetComponent<IEntityComponentUIBindingsVendor>())
					{
						break;
					}
					pLink = pLink->next;
					if (pLink == nullptr)
					{
						return;
					}
				}
				CryStringT<char> msg;
				msg.Format(
					"[UI] %s : %s has linked entities which don't contain Bindings Vendor components.",
					"CEntityComponentUIBindingsConsumer::ProcessEvent",
					GetEntity()->GetName());
				pValidator->AddWarning(msg.c_str());
			}
		}
		break;
	}
	default:
		break;
	}
}

void CEntityComponentUIBindingsConsumer::Done()
{
	if ((GetEntity()->GetFlags() & 0x8000) == 0)
	{
		const SEntityComponentUIBindingsConsumerParams* pParams = static_cast<const SEntityComponentUIBindingsConsumerParams*>(GetDataCoreParams());
		if (pParams != nullptr && pParams->m_linkToPort)
		{
			if (TComponentPtr<IAttachableComponent> pAttachable = QueryComponent<IAttachableComponent>())
			{
				if (IItemPort* pPort = pAttachable->GetAttachedPort())
				{
					if (IItemPortContainer* pContainer = pPort->GetContainer())
					{
						if (pContainer->GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>())
						{
							UnlinkVendor(pContainer->GetEntity().GetId());
						}
					}
				}
				pAttachable->RemoveListener(this);
			}
		}
	}

	for (std::unordered_map<CBindingsURL, SObserver>::iterator it = m_variableObservers.begin(); it != m_variableObservers.end(); ++it)
	{
		if (it->second.m_pVariableNode != nullptr)
		{
			it->second.m_pVariableNode->ClearVariableNotifiers();
			delete it->second.m_pVariableNode;
		}
		if (it->second.m_pTimestampNode != nullptr)
		{
			it->second.m_pTimestampNode->ClearVariableNotifiers();
			delete it->second.m_pTimestampNode;
		}
	}
	m_variableObservers.clear();
}

void CEntityComponentUIBindingsConsumer::RegisterWithExternalSystems()
{
	if (IDevelopmentTools* pDevTools = gEnv->pDevTools)
	{
		if (DebugGuiUser::IBindingsMonitor* pMonitor = static_cast<DebugGuiUser::IBindingsMonitor*>(pDevTools->GetDebugGuiUser(CIGUI_Bindings)))
		{
			pMonitor->RegisterConsumer(GetComponentPtr());
		}
	}
}

void CEntityComponentUIBindingsConsumer::UnregisterFromExternalSystems()
{
	if (IDevelopmentTools* pDevTools = gEnv->pDevTools)
	{
		if (DebugGuiUser::IBindingsMonitor* pMonitor = static_cast<DebugGuiUser::IBindingsMonitor*>(pDevTools->GetDebugGuiUser(CIGUI_Bindings)))
		{
			pMonitor->UnregisterConsumer(GetComponentPtr());
		}
	}
}

void CEntityComponentUIBindingsConsumer::OnEntityLink(SEntityLink* rLink)
{
	if (rLink->pLinkEntity)
	{
		LinkVendor(rLink->pLinkEntity->GetComponent<IEntityComponentUIBindingsVendor>());
		if (rLink->name.compareNoCase("ratio_controller") == 0)
		{
			SetPrimaryLinkage(true);
		}
	}
}

void CEntityComponentUIBindingsConsumer::SetPrimaryLinkage(bool setPrimary)
{
	const int delta = setPrimary ? 1 : -1;
	m_primaryLinkageCounter += delta;
	if (m_primaryLinkageCounter < 0)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] %s : removed too may primary linkages on Consumer %s",
			"CEntityComponentUIBindingsConsumer::SetPrimaryLinkage",
			GetEntity()->GetName());
	}
}

bool CEntityComponentUIBindingsConsumer::HasPrimaryLinkage() const
{
	return m_primaryLinkageCounter > 0;
}

void CEntityComponentUIBindingsConsumer::OnBindingsConsumerLinked(const SCEvtNotify_BindingsContentLinked& evt)
{
	if (!m_contentWasLinked && !m_contentWasUnlinked)
	{
		RequestSingleComponentUpdate(EComponentUpdate_1);
	}
	m_contentWasLinked = true;
}

void CEntityComponentUIBindingsConsumer::OnBindingsConsumerUnlinked(const SCEvtNotify_BindingsContentUnlinked& evt)
{
	if (!m_contentWasLinked && !m_contentWasUnlinked)
	{
		RequestSingleComponentUpdate(EComponentUpdate_1);
	}
	m_contentWasUnlinked = true;
}

void CEntityComponentUIBindingsConsumer::OnBindingsUpdateVariables(const SCEvtNotify_BindingsUpdateVariables& evt)
{
	const uint64 startTicks = __rdtsc();
	const TComponentPtr<const IEntityComponentUIBindingsVendor> pVendor = evt.m_vendorPtr->GetComponent<IEntityComponentUIBindingsVendor>();
	if (pVendor)
	{
		CIG_PROFILE_SCOPE_ENTITY(
			"CEntityComponentUIBindingsConsumer::OnBindingsUpdateVariables",
			evt.m_vendorPtr->GetProfilingHandle());

		bool anyPublished = false;
		for (std::vector<uint32>::const_iterator varIt = evt.m_variables.begin(); varIt != evt.m_variables.end(); ++varIt)
		{
			const uint32 varId = *varIt;
			const std::unordered_map<CBindingsURL, SObserver>::const_iterator obsIt = m_variableObservers.find(CBindingsURL(varId));
			if (obsIt != m_variableObservers.end())
			{
				if (const IBindingsVariable* pVar = pVendor->FindVariable(varId))
				{
					IBindingsNode* pVarNode = obsIt->second.m_pVariableNode;
					IBindingsNode* pTimeNode = obsIt->second.m_pTimestampNode;
					const uint64 varStartTicks = __rdtsc();
					if (pVarNode != nullptr)
					{
						pVarNode->PublishVariable(*pVar);
						anyPublished = true;
					}
					if (pTimeNode != nullptr)
					{
						const CBindingsTimeChangedVariable timeVar(*pVar);
						pTimeNode->PublishVariable(timeVar);
					}
					const float varMs = static_cast<float>(gEnv->pCigProfile->TicksToMS(__rdtsc() - varStartTicks));
					if (varMs >= 10.0f)
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_WARNING,
							"[Bindings] %s : Excessive time of %5.2fms spent processing %s in Consumer '%s'",
							"CEntityComponentUIBindingsConsumer::OnBindingsUpdateVariables",
							static_cast<double>(varMs),
							obsIt->first.GetName(),
							GetEntity()->GetName());
					}
				}
			}
		}

		if (anyPublished && !m_bAggregateCompleteBoundsInRange)
		{
			if (TComponentPtr<IEntityComponentUIBuildingBlocks> pBuildingBlocks = GetEntity()->GetComponent<IEntityComponentUIBuildingBlocks>())
			{
				pBuildingBlocks->RequestUpdate();
			}
		}
	}

	uint64 elapsedTicks = __rdtsc() - startTicks;
	const uint32 mainFrameId = gEnv->nMainFrameID;
	if (m_perfUpdateStampPush == mainFrameId)
	{
		elapsedTicks += m_perfTimePush;
	}
	else
	{
		m_perfUpdateStampPush = mainFrameId;
	}
	m_perfTimePush = elapsedTicks;

	static const float warnMs = 1.0f;
	const float totalMs = static_cast<float>(gEnv->pCigProfile->TicksToMS(elapsedTicks));
	if (totalMs >= warnMs)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] %s : Excessive time spent processing of %5.2fms in Consumer '%s'",
			"CEntityComponentUIBindingsConsumer::OnBindingsUpdateVariables",
			static_cast<double>(totalMs),
			GetEntity()->GetName());
	}
}

void CEntityComponentUIBindingsConsumer::OnBindingsZeroVariables(const SCEvtNotify_BindingsZeroVariables& evt)
{
	CIG_PROFILE_SCOPE("CEntityComponentUIBindingsConsumer::OnBindingsZeroVariables");

	for (std::vector<uint32>::const_iterator varIt = evt.m_variables.begin(); varIt != evt.m_variables.end(); ++varIt)
	{
		const uint32 varId = *varIt;
		const std::unordered_map<CBindingsURL, SObserver>::const_iterator obsIt = m_variableObservers.find(CBindingsURL(varId));
		if (obsIt != m_variableObservers.end())
		{
			const CBindingsURL url(varId);
			const CBindingsZeroVariable zero(url);
			if (IBindingsNode* pVarNode = obsIt->second.m_pVariableNode)
			{
				pVarNode->PublishVariable(zero);
			}
			if (IBindingsNode* pTimeNode = obsIt->second.m_pTimestampNode)
			{
				pTimeNode->PublishVariable(zero);
			}
		}
	}
}

bool CEntityComponentUIBindingsConsumer::RemoveVisualizedVariableImpl(const CBindingsURL& rVariableURL)
{
	const std::unordered_map<CBindingsURL, uint64>::iterator it = m_visualizedVariables.find(rVariableURL);
	CRY_ASSERT_MESSAGE(
		it != m_visualizedVariables.end(),
		"[Bindings] %s : Consumer %s called for '%s' which was as not found",
		"CEntityComponentUIBindingsConsumer::RemoveVisualizedVariableImpl",
		GetEntity()->GetName(),
		rVariableURL.GetName());
	CRY_ASSERT_MESSAGE(
		it->second != 0,
		"[Bindings] %s : Consumer %s called for '%s' which has a reference count of zero",
		"CEntityComponentUIBindingsConsumer::RemoveVisualizedVariableImpl",
		GetEntity()->GetName(),
		rVariableURL.GetName());

	if (--it->second == 0)
	{
		m_visualizedVariables.erase(it);
		return true;
	}
	return false;
}

bool CEntityComponentUIBindingsConsumer::AddVisualizedIndexImpl(const CBindingsURL& rVariableURL, uint16 index)
{
	std::list<SVisualizedIndex>& rList = m_visualizedIndices[rVariableURL];
	if (rList.empty())
	{
		rList.push_back(SVisualizedIndex{ 1, index });
		return true;
	}
	if (index < rList.front().m_index)
	{
		rList.push_front(SVisualizedIndex{ 1, index });
		return true;
	}
	if (index > rList.back().m_index)
	{
		rList.push_back(SVisualizedIndex{ 1, index });
		return true;
	}

	for (std::list<SVisualizedIndex>::iterator it = rList.begin(); it != rList.end(); ++it)
	{
		if (it->m_index == index)
		{
			++it->m_count;
			return false;
		}
		if (index > it->m_index)
		{
			rList.insert(it, SVisualizedIndex{ 1, index });
			return true;
		}
	}

	CRY_ASSERT_MESSAGE(
		false,
		"[Bindings] %s : Failed to insert index %u to '%s' on Consumer %s",
		"CEntityComponentUIBindingsConsumer::AddVisualizedIndexImpl",
		index,
		rVariableURL.GetName(),
		GetEntity()->GetName());
	return false;
}

bool CEntityComponentUIBindingsConsumer::RemoveVisualizedIndexImpl(const CBindingsURL& rVariableURL, uint16 index)
{
	const std::unordered_map<CBindingsURL, std::list<SVisualizedIndex>>::iterator it = m_visualizedIndices.find(rVariableURL);
	CRY_ASSERT_MESSAGE(
		it != m_visualizedIndices.end(),
		"[Bindings] %s : Consumer %s tried to remove from '%s' which was as not found",
		"CEntityComponentUIBindingsConsumer::RemoveVisualizedIndexImpl",
		GetEntity()->GetName(),
		rVariableURL.GetName());

	std::list<SVisualizedIndex>& rList = it->second;
	CRY_ASSERT_MESSAGE(
		!rList.empty(),
		"[Bindings] %s : Consumer %s tried to remove index %u from '%s' which was as not found",
		"CEntityComponentUIBindingsConsumer::RemoveVisualizedIndexImpl",
		GetEntity()->GetName(),
		index,
		rVariableURL.GetName());

	if (rList.back().m_index == index)
	{
		if (rList.back().m_count-- != 1)
		{
			return true;
		}
		rList.pop_back();
		return true;
	}

	for (std::list<SVisualizedIndex>::iterator itemIt = rList.begin(); itemIt != rList.end(); ++itemIt)
	{
		if (itemIt->m_index == index)
		{
			if (itemIt->m_count-- == 1)
			{
				rList.erase(itemIt);
				return true;
			}
			return false;
		}
	}

	CRY_ASSERT_MESSAGE(
		false,
		"[Bindings] %s : Could not find index %u in array '%s' on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RemoveVisualizedIndexImpl",
		index,
		rVariableURL.GetName(),
		GetEntity()->GetName());
	return false;
}

IBindingsNode* CEntityComponentUIBindingsConsumer::FindListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) const
{
	const std::unordered_map<CBindingsURL, SObserver>::const_iterator it = m_variableObservers.find(rVariableURL);
	if (it == m_variableObservers.end())
	{
		return nullptr;
	}
	return isTimestamp ? it->second.m_pTimestampNode : it->second.m_pVariableNode;
}

IBindingsNode* CEntityComponentUIBindingsConsumer::GetOrCreateListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp)
{
	for (int i = 0; i < 9; ++i)
	{
		const EBuildingBlocksComponentParameter::Enum param = static_cast<EBuildingBlocksComponentParameter::Enum>(i);
		CRY_ASSERT(rVariableURL != Bindings_GetParameterURL<TBoolean>(param));
		CRY_ASSERT(rVariableURL != Bindings_GetParameterURL<TInteger>(param));
		CRY_ASSERT(rVariableURL != Bindings_GetParameterURL<TNumber>(param));
		CRY_ASSERT(rVariableURL != Bindings_GetParameterURL<TString>(param));
		CRY_ASSERT(rVariableURL != Bindings_GetParameterURL<TLocalization>(param));
		CRY_ASSERT(rVariableURL != Bindings_GetParameterURL<TColor>(param));
	}

	if ((GetEntity()->GetFlags() & 0x8000) != 0)
	{
		return nullptr;
	}

	if (m_variableObservers.empty())
	{
		m_legacyEventSystem.RegisterEventCB<CEntityComponentUIBindingsConsumer, SCEvtNotify_BindingsUpdateVariables>(
			this,
			&CEntityComponentUIBindingsConsumer::OnBindingsUpdateVariables);
		m_legacyEventSystem.RegisterEventCB<CEntityComponentUIBindingsConsumer, SCEvtNotify_BindingsZeroVariables>(
			this,
			&CEntityComponentUIBindingsConsumer::OnBindingsZeroVariables);
	}

	CRY_ASSERT_MESSAGE(
		rVariableURL.IsValid(),
		"[Bindings] %s : Attempting to create an invalid Node on Consumer %s",
		"CEntityComponentUIBindingsConsumer::GetOrCreateListenerNode",
		GetEntity()->GetName());

	SObserver& rObserver = m_variableObservers[rVariableURL];
	if (isTimestamp)
	{
		if (rObserver.m_pTimestampNode == nullptr)
		{
			rObserver.m_pTimestampNode = new CBindingsNodeBase();
		}
		return rObserver.m_pTimestampNode;
	}

	if (rObserver.m_pVariableNode == nullptr)
	{
		rObserver.m_pVariableNode = new CBindingsNodeBase();
	}

	for (uint8 i = 0; i < EBuiltInVariables::Count; ++i)
	{
		const EBuiltInVariables::Enum eIndex = static_cast<EBuiltInVariables::Enum>(i);
		if (rVariableURL == m_builtInVariables[i]->GetURL())
		{
			if (m_builtInNodes.find(eIndex) == m_builtInNodes.end())
			{
				m_builtInNodes[eIndex] = rObserver.m_pVariableNode;
				const bool shouldEnable = !m_builtInNodes.empty() || !m_pulledVariables.empty();
				if (m_updateEnabled != shouldEnable)
				{
					m_updateEnabled = shouldEnable;
					if (shouldEnable)
					{
						EnableComponentUpdate(EComponentUpdate_1);
					}
					else
					{
						DisableComponentUpdate(EComponentUpdate_1);
					}
				}
			}
			break;
		}
	}

	return rObserver.m_pVariableNode;
}

IBindingsNode* CEntityComponentUIBindingsConsumer::GetOrCreateListenerNode(const CBindingsDynamicURL& rDynamicURL, bool isTimestamp)
{
	if ((GetEntity()->GetFlags() & 0x8000) != 0)
	{
		return nullptr;
	}

	if (m_variableObservers.empty())
	{
		m_legacyEventSystem.RegisterEventCB<CEntityComponentUIBindingsConsumer, SCEvtNotify_BindingsUpdateVariables>(
			this,
			&CEntityComponentUIBindingsConsumer::OnBindingsUpdateVariables);
		m_legacyEventSystem.RegisterEventCB<CEntityComponentUIBindingsConsumer, SCEvtNotify_BindingsZeroVariables>(
			this,
			&CEntityComponentUIBindingsConsumer::OnBindingsZeroVariables);
	}

	CRY_ASSERT_MESSAGE(
		rDynamicURL.GetStaticURL().IsValid(),
		"[Bindings] %s : Attempting to create an invalid dynamic Node on Consumer %s",
		"CEntityComponentUIBindingsConsumer::GetOrCreateListenerNode",
		GetEntity()->GetName());

	SObserver& rObserver = m_variableObservers[rDynamicURL.GetStaticURL()];
	if (isTimestamp)
	{
		if (rObserver.m_pTimestampNode == nullptr)
		{
			rObserver.m_pTimestampNode = new CBindingsDynamicNode(rDynamicURL.GetStaticURL(), isTimestamp, rDynamicURL, this);
		}
		return rObserver.m_pTimestampNode;
	}

	if (rObserver.m_pVariableNode == nullptr)
	{
		rObserver.m_pVariableNode = new CBindingsDynamicNode(rDynamicURL.GetStaticURL(), false, rDynamicURL, this);
	}
	return rObserver.m_pVariableNode;
}

void CEntityComponentUIBindingsConsumer::AddVariableListener(const CBindingsDynamicURL& dynamicURL, IBindingsListener* pListener)
{
	CRY_ASSERT_MESSAGE(
		pListener,
		"[Bindings] %s : Attempting to add a null listener for namespace: '%s' on Cosnumer %s",
		"CEntityComponentUIBindingsConsumer::AddVariableListener",
		dynamicURL.GetStaticURL().GetName(),
		GetEntity()->GetName());

	IBindingsNode* pNode = nullptr;
	if (dynamicURL.IsDynamic())
	{
		pNode = GetOrCreateListenerNode(dynamicURL, false);
	}
	else
	{
		CRY_ASSERT_MESSAGE(
			pListener,
			"[Bindings] %s : Attempting to add a null listener for URL: '%s' on Consumer %s",
			"CEntityComponentUIBindingsConsumer::AddVariableListener",
			dynamicURL.GetStaticURL().GetName(),
			GetEntity()->GetName());
		CRY_ASSERT_MESSAGE(
			dynamicURL.GetStaticURL().IsValid(),
			"[Bindings] %s : Attempting add listener on a invalid variable for Consumer %s",
			"CEntityComponentUIBindingsConsumer::AddVariableListener",
			GetEntity()->GetName());
		pNode = GetOrCreateListenerNode(dynamicURL.GetStaticURL(), false);
	}

	if (pNode != nullptr)
	{
		pListener->AddVariableNotifier(this, dynamicURL.GetStaticURL());
		pNode->AddListener(pListener);
		if (const IBindingsVariable* pVar = FindVariable(dynamicURL.GetStaticURL().GetID()))
		{
			pListener->OnVariableUpdated(*pVar, dynamicURL.GetStaticURL());
		}
		else
		{
			const CBindingsZeroVariable zero(dynamicURL.GetStaticURL());
			pListener->OnVariableUpdated(zero, dynamicURL.GetStaticURL());
		}
	}
}

void CEntityComponentUIBindingsConsumer::AddVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener)
{
	CRY_ASSERT_MESSAGE(
		pListener,
		"[Bindings] %s : Attempting to add a null listener for URL: '%s' on Consumer %s",
		"CEntityComponentUIBindingsConsumer::AddVariableListener",
		rVariableURL.GetName(),
		GetEntity()->GetName());
	CRY_ASSERT_MESSAGE(
		rVariableURL.IsValid(),
		"[Bindings] %s : Attempting add listener on a invalid variable for Consumer %s",
		"CEntityComponentUIBindingsConsumer::AddVariableListener",
		GetEntity()->GetName());

	if (IBindingsNode* pNode = GetOrCreateListenerNode(rVariableURL, false))
	{
		pListener->AddVariableNotifier(this, rVariableURL);
		pNode->AddListener(pListener);
		if (const IBindingsVariable* pVar = FindVariable(rVariableURL.GetID()))
		{
			pListener->OnVariableUpdated(*pVar, rVariableURL);
		}
		else
		{
			const CBindingsZeroVariable zero(rVariableURL);
			pListener->OnVariableUpdated(zero, rVariableURL);
		}
	}
}

void CEntityComponentUIBindingsConsumer::RemoveVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener, bool shouldClear)
{
	CRY_ASSERT_MESSAGE(
		pListener,
		"[Bindings] %s : Attempting to remove a null listener for URL: '%s' on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RemoveVariableListener",
		rVariableURL.GetName(),
		GetEntity()->GetName());
	CRY_ASSERT_MESSAGE(
		rVariableURL.IsValid(),
		"[Bindings] %s : Attempting to remove lister on a invalid variable for Consumer %s",
		"CEntityComponentUIBindingsConsumer::RemoveVariableListener",
		GetEntity()->GetName());

	const std::unordered_map<CBindingsURL, SObserver>::iterator it = m_variableObservers.find(rVariableURL);
	if (it != m_variableObservers.end())
	{
		if (it->second.m_pVariableNode != nullptr && it->second.m_pVariableNode->RemoveListener(pListener))
		{
			if (!it->second.m_pVariableNode->HasListeners())
			{
				for (std::unordered_map<EBuiltInVariables::Enum, IBindingsNode*>::const_iterator builtInIt = m_builtInNodes.begin(); builtInIt != m_builtInNodes.end(); ++builtInIt)
				{
					if (it->second.m_pVariableNode == builtInIt->second)
					{
						m_builtInNodes.erase(builtInIt->first);
						const bool shouldEnable = !m_builtInNodes.empty() || !m_pulledVariables.empty();
						if (m_updateEnabled != shouldEnable)
						{
							m_updateEnabled = shouldEnable;
							if (shouldEnable)
							{
								EnableComponentUpdate(EComponentUpdate_1);
							}
							else
							{
								DisableComponentUpdate(EComponentUpdate_1);
							}
						}
						break;
					}
				}
				delete it->second.m_pVariableNode;
				it->second.m_pVariableNode = nullptr;
			}
		}
		else if (it->second.m_pTimestampNode != nullptr && it->second.m_pTimestampNode->RemoveListener(pListener))
		{
			if (!it->second.m_pTimestampNode->HasListeners())
			{
				delete it->second.m_pTimestampNode;
				it->second.m_pTimestampNode = nullptr;
			}
		}
		else
		{
			CRY_ASSERT_MESSAGE(
				GetEntity()->IsRemoving(),
				"[Bindings] %s : Failed to remove listener from either variable or timestamp for variable URL: '%s' Consumer %s",
				"CEntityComponentUIBindingsConsumer::RemoveVariableListener",
				rVariableURL.GetName(),
				GetEntity()->GetName());
		}

		if (it->second.m_pVariableNode == nullptr && it->second.m_pTimestampNode == nullptr)
		{
			m_variableObservers.erase(it);
			if (m_variableObservers.empty())
			{
				m_legacyEventSystem.UnregisterEventCB<SCEvtNotify_BindingsUpdateVariables>(this);
				m_legacyEventSystem.UnregisterEventCB<SCEvtNotify_BindingsZeroVariables>(this);
			}
		}
	}
	else
	{
		CRY_ASSERT_MESSAGE(
			GetEntity()->IsRemoving(),
			"[Bindings] %s : Failed to find observer for variable URL: '%s' Consumer %s",
			"CEntityComponentUIBindingsConsumer::RemoveVariableListener",
			rVariableURL.GetName(),
			GetEntity()->GetName());
	}

	if (shouldClear)
	{
		pListener->RemoveVariableNotifier(rVariableURL);
	}
}

void CEntityComponentUIBindingsConsumer::RegisterVariableListener(IBindingsNode& rVariableNode, const CBindingsURL& rVariableURL, IBindingsListener* pListener)
{
	pListener->AddVariableNotifier(this, rVariableURL);
	rVariableNode.AddListener(pListener);
}

const IBindingsVariable* CEntityComponentUIBindingsConsumer::FindVariable(uint32 variableID) const
{
	for (size_t i = 0; i < m_builtInVariables.size(); ++i)
	{
		if (m_builtInVariables[i]->GetURL().GetID() == variableID)
		{
			return m_builtInVariables[i].get();
		}
	}

	const uint32 resolvedID = Resolve(CBindingsURL(variableID)).GetID();
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second)
		{
			if (const IBindingsVariable* pVar = it->second->FindVariable(resolvedID))
			{
				return pVar;
			}
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr)
		{
			if (const IBindingsVariable* pVar = it->m_componentPtr->FindVariable(resolvedID))
			{
				return pVar;
			}
		}
	}

	return nullptr;
}

const IBindingsVariable* CEntityComponentUIBindingsConsumer::FindVariable(const CBindingsURL& rVariableURL) const
{
	return FindVariable(rVariableURL.GetID());
}

bool CEntityComponentUIBindingsConsumer::CallTrigger(const CBindingsURL& rTriggerURL, IEntityPtr userPtr, const char* pParam, int level) const
{
	if (!IsUserAllowedInteractions(userPtr))
	{
		return false;
	}

	CryAutoReadLock<CIGRWLock> lock(m_lock);

	if (rTriggerURL == CBindingsURL("SubsumptionCallback"))
	{
		if (const IEntityPtr entityPtr = GetEntityPtr())
		{
			if (TComponentPtr<CEntityComponentUIBindingsSubsumption> pSubsumption = entityPtr->GetComponent<CEntityComponentUIBindingsSubsumption>())
			{
				SCEvtControl_BuildingBlocksTriggerSubsumptionCallback evt;
				evt.m_param = pParam;
				gEnv->pEntitySystem->QueueEventToComponent(pSubsumption.get(), evt);
			}
		}
	}

	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second && it->second->CallTrigger(rTriggerURL, userPtr, pParam))
		{
			return true;
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr->CallTrigger(rTriggerURL, userPtr, pParam, level + 1))
		{
			return true;
		}
	}

	if (level == 0)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] %s : No trigger named '%s' found on Consumer %s",
			"CEntityComponentUIBindingsConsumer::CallTrigger",
			rTriggerURL.GetName(),
			GetEntity()->GetName());
	}
	return false;
}

bool CEntityComponentUIBindingsConsumer::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, bool newVariable) const
{
	if (!IsUserAllowedInteractions(userPtr))
	{
		return false;
	}

	const CBindingsURL& resolvedURL = Resolve(rVariableURL);
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second && it->second->RequestModifyVariable(resolvedURL, userPtr, newVariable))
		{
			return true;
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr->RequestModifyVariable(resolvedURL, userPtr, newVariable))
		{
			return true;
		}
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[Bindings] %s - '%s' variable modifier target not found on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RequestModifyVariable",
		rVariableURL.GetName(),
		GetEntity()->GetName());
	return false;
}

bool CEntityComponentUIBindingsConsumer::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, int64 newVariable, bool isAbsolute) const
{
	if (!IsUserAllowedInteractions(userPtr))
	{
		return false;
	}

	const CBindingsURL& resolvedURL = Resolve(rVariableURL);
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second && it->second->RequestModifyVariable(resolvedURL, userPtr, newVariable, isAbsolute))
		{
			return true;
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr->RequestModifyVariable(resolvedURL, userPtr, newVariable, isAbsolute))
		{
			return true;
		}
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[Bindings] %s : Variable modifier target '%s' not found on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RequestModifyVariable",
		rVariableURL.GetName(),
		GetEntity()->GetName());
	return false;
}

bool CEntityComponentUIBindingsConsumer::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, float newVariable) const
{
	if (!IsUserAllowedInteractions(userPtr))
	{
		return false;
	}

	const CBindingsURL& resolvedURL = Resolve(rVariableURL);
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second && it->second->RequestModifyVariable(resolvedURL, userPtr, newVariable))
		{
			return true;
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr->RequestModifyVariable(resolvedURL, userPtr, newVariable))
		{
			return true;
		}
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[Bindings] %s : Variable modifier target '%s' not found on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RequestModifyVariable",
		rVariableURL.GetName(),
		GetEntity()->GetName());
	return false;
}

bool CEntityComponentUIBindingsConsumer::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CryStringT<char>& newVariable) const
{
	if (!IsUserAllowedInteractions(userPtr))
	{
		return false;
	}

	const CBindingsURL& resolvedURL = Resolve(rVariableURL);
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second && it->second->RequestModifyVariable(resolvedURL, userPtr, newVariable))
		{
			return true;
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr->RequestModifyVariable(resolvedURL, userPtr, newVariable))
		{
			return true;
		}
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[Bindings] %s : Variable modifier target '%s' not found on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RequestModifyVariable",
		rVariableURL.GetName(),
		GetEntity()->GetName());
	return false;
}

void CEntityComponentUIBindingsConsumer::PublishVariable(const CBindingsURL& rVariableURL)
{
	const CBindingsURL& resolvedURL = Resolve(rVariableURL);
	const std::unordered_map<CBindingsURL, SObserver>::const_iterator it = m_variableObservers.find(resolvedURL);
	if (it == m_variableObservers.end())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] %s : '%s' variable is not observed on Consumer %s",
			"CEntityComponentUIBindingsConsumer::PublishVariable",
			resolvedURL.GetName(),
			GetEntity()->GetName());
		return;
	}

	IBindingsNode* pVarNode = it->second.m_pVariableNode;
	IBindingsNode* pTimeNode = it->second.m_pTimestampNode;
	if (pVarNode == nullptr && pTimeNode == nullptr)
	{
		CRY_ASSERT_MESSAGE(
			false,
			"[Bindings] %s : '%s' node is null on Consumer %s",
			"CEntityComponentUIBindingsConsumer::PublishVariable",
			resolvedURL.GetName(),
			GetEntity()->GetName());
		return;
	}

	const IBindingsVariable* pVar = FindVariable(resolvedURL.GetID());
	if (pVar != nullptr && pVar->IsDefined())
	{
		if (pVarNode != nullptr)
		{
			pVarNode->PublishVariable(*pVar);
		}
		if (pTimeNode != nullptr)
		{
			const CBindingsTimeChangedVariable timeVar(*pVar);
			pTimeNode->PublishVariable(timeVar);
		}
	}
	else
	{
		const CBindingsZeroVariable zero(resolvedURL);
		if (pVarNode != nullptr)
		{
			pVarNode->PublishVariable(zero);
		}
		if (pTimeNode != nullptr)
		{
			pTimeNode->PublishVariable(zero);
		}
	}
}

void CEntityComponentUIBindingsConsumer::AddPulledVariable(const CBindingsURL& rVariableURL)
{
	for (std::list<TPulledVariable>::iterator it = m_pulledVariables.begin(); it != m_pulledVariables.end(); ++it)
	{
		if (it->m_url.GetID() == rVariableURL.GetID())
		{
			++it->m_count;
			return;
		}
	}

	TPulledVariable pulled;
	pulled.m_url = rVariableURL;
	pulled.m_count = 0;
	pulled.m_vendorPtr = FindVariableVendor(rVariableURL.GetID());
	m_pulledVariables.push_back(pulled);

	const bool shouldEnable = !m_builtInNodes.empty() || !m_pulledVariables.empty();
	if (m_updateEnabled != shouldEnable)
	{
		m_updateEnabled = shouldEnable;
		if (shouldEnable)
		{
			EnableComponentUpdate(EComponentUpdate_1);
		}
		else
		{
			DisableComponentUpdate(EComponentUpdate_1);
		}
	}
}

void CEntityComponentUIBindingsConsumer::RemovePulledVariable(const CBindingsURL& rVariableURL)
{
	for (std::list<TPulledVariable>::iterator it = m_pulledVariables.begin(); it != m_pulledVariables.end(); ++it)
	{
		if (it->m_url.GetID() == rVariableURL.GetID())
		{
			if (it->m_count != 0)
			{
				--it->m_count;
			}
			else
			{
				m_pulledVariables.erase(it);
				const bool shouldEnable = !m_builtInNodes.empty() || !m_pulledVariables.empty();
				if (m_updateEnabled != shouldEnable)
				{
					m_updateEnabled = shouldEnable;
					if (shouldEnable)
					{
						EnableComponentUpdate(EComponentUpdate_1);
					}
					else
					{
						DisableComponentUpdate(EComponentUpdate_1);
					}
				}
			}
			return;
		}
	}

	CryWarning(
		VALIDATOR_MODULE_UI,
		VALIDATOR_WARNING,
		"[Bindings] %s : Variable not found '%s' on Consumer %s",
		"CEntityComponentUIBindingsConsumer::RemovePulledVariable",
		rVariableURL.GetName(),
		GetEntity()->GetName());
}

void CEntityComponentUIBindingsConsumer::AddVisualizedVariable(const CBindingsURL& rVariableURL)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	const std::unordered_map<CBindingsURL, uint64>::iterator it = m_visualizedVariables.find(rVariableURL);
	if (it == m_visualizedVariables.end())
	{
		m_visualizedVariables[rVariableURL] = 1;
		if (m_changedVisualizedVariables.empty() && m_changedVisualizedIndices.empty())
		{
			m_changedVisualizedVariables.emplace(rVariableURL);
			RequestSingleComponentUpdate(EComponentUpdate_0);
		}
		else
		{
			m_changedVisualizedVariables.emplace(rVariableURL);
		}
	}
	else
	{
		++it->second;
	}
}

void CEntityComponentUIBindingsConsumer::RemoveVisualizedVariable(const CBindingsURL& rVariableURL)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	if (RemoveVisualizedVariableImpl(rVariableURL))
	{
		if (m_changedVisualizedVariables.empty() && m_changedVisualizedIndices.empty())
		{
			m_changedVisualizedVariables.emplace(rVariableURL);
			RequestSingleComponentUpdate(EComponentUpdate_0);
		}
		else
		{
			m_changedVisualizedVariables.emplace(rVariableURL);
		}
	}
}

void CEntityComponentUIBindingsConsumer::AddVisualizedIndex(const CBindingsURL& rVariableURL, uint16 index)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	if (AddVisualizedIndexImpl(rVariableURL, index))
	{
		if (m_changedVisualizedVariables.empty() && m_changedVisualizedIndices.empty())
		{
			m_changedVisualizedIndices.emplace(rVariableURL);
			RequestSingleComponentUpdate(EComponentUpdate_0);
		}
		else
		{
			m_changedVisualizedIndices.emplace(rVariableURL);
		}
	}
}

void CEntityComponentUIBindingsConsumer::RemoveVisualizedIndex(const CBindingsURL& rVariableURL, uint16 index)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	if (RemoveVisualizedIndexImpl(rVariableURL, index))
	{
		if (m_changedVisualizedVariables.empty() && m_changedVisualizedIndices.empty())
		{
			m_changedVisualizedIndices.emplace(rVariableURL);
			RequestSingleComponentUpdate(EComponentUpdate_0);
		}
		else
		{
			m_changedVisualizedIndices.emplace(rVariableURL);
		}
	}
}

bool CEntityComponentUIBindingsConsumer::GetIsVariableVisible(const CBindingsURL& rVariableURL) const
{
	const int watches = g_pCIGUICVars->ui_bindings.watches;
	if (watches == 0)
	{
		return false;
	}
	if (watches == 2)
	{
		return true;
	}
	CAutoExclusiveAccessCheck stateLock(const_cast<CIGExclusiveAccessCheck&>(m_stateAccess));
	return m_visualizedVariables.find(rVariableURL) != m_visualizedVariables.end();
}

bool CEntityComponentUIBindingsConsumer::GetContainerIsIndexVisible(const CBindingsURL& rContainerURL, uint16 index) const
{
	const int watches = g_pCIGUICVars->ui_bindings.watches;
	if (watches == 0)
	{
		return false;
	}
	if (watches == 2)
	{
		return true;
	}
	CAutoExclusiveAccessCheck stateLock(const_cast<CIGExclusiveAccessCheck&>(m_stateAccess));
	const std::unordered_map<CBindingsURL, std::list<SVisualizedIndex>>::const_iterator it = m_visualizedIndices.find(rContainerURL);
	if (it == m_visualizedIndices.end())
	{
		return false;
	}
	for (std::list<SVisualizedIndex>::const_iterator itemIt = it->second.begin(); itemIt != it->second.end(); ++itemIt)
	{
		if (itemIt->m_index == index)
		{
			return true;
		}
	}
	return false;
}

bool CEntityComponentUIBindingsConsumer::GetContainerVisibleRange(const CBindingsURL& rContainerURL, uint16& rOUT_startIndex, uint16& rOUT_endIndex) const
{
	const int watches = g_pCIGUICVars->ui_bindings.watches;
	if (watches == 0)
	{
		return false;
	}
	if (watches == 2)
	{
		return true;
	}
	CAutoExclusiveAccessCheck stateLock(const_cast<CIGExclusiveAccessCheck&>(m_stateAccess));
	rOUT_startIndex = 0xFFFF;
	rOUT_endIndex = 0xFFFF;
	const std::unordered_map<CBindingsURL, std::list<SVisualizedIndex>>::const_iterator it = m_visualizedIndices.find(rContainerURL);
	if (it == m_visualizedIndices.end())
	{
		return false;
	}
	if (!it->second.empty())
	{
		rOUT_startIndex = it->second.front().m_index;
		rOUT_endIndex = it->second.back().m_index;
	}
	return true;
}

void CEntityComponentUIBindingsConsumer::OnSetItemPort(IItemPort* pPort)
{
	if (IItemPortContainer* pContainer = pPort->GetContainer())
	{
		if (TComponentPtr<IEntityComponentUIBindingsVendor> vendorPtr = pContainer->GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>())
		{
			LinkVendor(vendorPtr);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[Bindings] %s : Consumer %s unable 'Link To Port' because parent Port does not have a Vendor",
				"CEntityComponentUIBindingsConsumer::OnSetItemPort",
				GetEntity()->GetName());
		}
	}
}

void CEntityComponentUIBindingsConsumer::OnClearItemPort(IItemPort* pPort, EItemPortModificationType eItemPortModificationType)
{
	if (IItemPortContainer* pContainer = pPort->GetContainer())
	{
		if (pContainer->GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>())
		{
			UnlinkVendor(pContainer->GetEntity().GetId());
		}
	}
}

void CEntityComponentUIBindingsConsumer::RemoveDynamicToResolved(const CBindingsURL& rDynamicURL)
{
	const std::unordered_map<CBindingsURL, SURLResolver>::iterator it = m_dynamicToResolved.find(rDynamicURL);
	if (it == m_dynamicToResolved.end())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] %s : DynamicToResolved use count imbalance for '%s' on Consumer %s",
			"CEntityComponentUIBindingsConsumer::RemoveDynamicToResolved",
			rDynamicURL.GetName(),
			GetEntity()->GetName());
	}
	else if (--it->second.m_count == 0)
	{
		m_dynamicToResolved.erase(it);
	}
}

const CBindingsURL& CEntityComponentUIBindingsConsumer::Resolve(const CBindingsURL& rDynamicURL) const
{
	if (!m_dynamicToResolved.empty())
	{
		const std::unordered_map<CBindingsURL, SURLResolver>::const_iterator it = m_dynamicToResolved.find(rDynamicURL);
		if (it != m_dynamicToResolved.end())
		{
			return it->second.m_resolvedURL;
		}
	}
	return rDynamicURL;
}

void CEntityComponentUIBindingsConsumer::PreUpdate(const SEntityUpdateContext& ctx)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	if (g_pCIGUICVars->ui_bindings.watches == 1)
	{
		if (!m_changedVisualizedVariables.empty())
		{
			SCEvtNotify_BindingsWatchedVariableUpdate evt;
			evt.m_variables.reserve(m_changedVisualizedVariables.size());
			for (std::unordered_set<CBindingsURL>::const_iterator it = m_changedVisualizedVariables.begin(); it != m_changedVisualizedVariables.end(); ++it)
			{
				evt.m_variables.emplace_back(*it, GetIsVariableVisible(*it));
			}

			if (const IEntityPtr entityPtr = GetEntityPtr())
			{
				gEnv->pEntitySystem->QueueEventToEntity(entityPtr, evt);
			}

			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 2)
			{
				for (std::vector<std::pair<CBindingsURL, bool>>::const_iterator it = evt.m_variables.begin(); it != evt.m_variables.end(); ++it)
				{
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_LOG,
						"[Bindings] BindingsWatchedVariableUpdate : %s = %s",
						it->first.GetName(),
						it->second ? "visible" : "invisible");
				}
			}
		}

		for (std::unordered_set<CBindingsURL>::const_iterator it = m_changedVisualizedIndices.begin(); it != m_changedVisualizedIndices.end(); ++it)
		{
			SCEvtNotify_BindingsWatchedContainerUpdate evt;
			evt.m_url = *it;
			evt.m_min = 0xFFFF;
			evt.m_max = 0xFFFF;

			const std::unordered_map<CBindingsURL, std::list<SVisualizedIndex>>::const_iterator idxIt = m_visualizedIndices.find(*it);
			if (idxIt != m_visualizedIndices.end() && !idxIt->second.empty())
			{
				evt.m_min = idxIt->second.front().m_index;
				evt.m_max = idxIt->second.back().m_index;
			}

			if (const IEntityPtr entityPtr = GetEntityPtr())
			{
				gEnv->pEntitySystem->QueueEventToEntity(entityPtr, evt);
			}

			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 2)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[Bindings] BindingsWatchedContainerUpdate : %s = Visible(%u - %u)",
					evt.m_url.GetName(),
					evt.m_min,
					evt.m_max);
			}
		}
	}

	m_changedVisualizedIndices.clear();
	m_changedVisualizedVariables.clear();
}

void CEntityComponentUIBindingsConsumer::PreRenderUpdate(const SEntityUpdateContext& ctx)
{
	CIG_PROFILE_SCOPE("CEntityComponentUIBindingsConsumer::PreRenderUpdate");
	m_perfTimePull = __rdtsc();
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	m_perfUpdateStampPull = gEnv->nMainFrameID;

	if (m_contentWasLinked || m_contentWasUnlinked)
	{
		{
			CryAutoWriteLock<CIGRWLock> writeLock(m_lock);
			for (std::list<SLinkedConsumerPair>::iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
			{
				if (!it->m_componentPtr || it->m_componentPtr.get() == nullptr)
				{
					m_linkedConsumers.erase(it);
					break;
				}
			}
		}

		{
			CryAutoReadLock<CIGRWLock> readLock(m_lock);
			for (std::unordered_map<CBindingsURL, SObserver>::const_iterator obsIt = m_variableObservers.begin(); obsIt != m_variableObservers.end(); ++obsIt)
			{
				const CBindingsURL& resolvedURL = Resolve(obsIt->first);
				const uint32 resolvedID = resolvedURL.GetID();
				bool found = false;

				for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator vIt = m_linkedVendors.begin(); vIt != m_linkedVendors.end(); ++vIt)
				{
					if (vIt->second && vIt->second->FindVariable(resolvedID) != nullptr)
					{
						found = true;
						break;
					}
				}

				if (!found)
				{
					for (std::list<SLinkedConsumerPair>::const_iterator cIt = m_linkedConsumers.begin(); cIt != m_linkedConsumers.end(); ++cIt)
					{
						if (cIt->m_componentPtr)
						{
							if (const IBindingsVariable* pVar = cIt->m_componentPtr->FindVariable(resolvedID))
							{
								found = true;
								if (m_contentWasLinked)
								{
									if (obsIt->second.m_pVariableNode != nullptr)
									{
										obsIt->second.m_pVariableNode->PublishVariable(*pVar);
									}
									if (obsIt->second.m_pTimestampNode != nullptr)
									{
										const CBindingsTimeChangedVariable timeVar(*pVar);
										obsIt->second.m_pTimestampNode->PublishVariable(timeVar);
									}
								}
								break;
							}
						}
					}
				}

				if (!found && m_contentWasUnlinked)
				{
					const CBindingsZeroVariable zero(obsIt->first);
					if (obsIt->second.m_pVariableNode != nullptr)
					{
						obsIt->second.m_pVariableNode->PublishVariable(zero);
					}
					if (obsIt->second.m_pTimestampNode != nullptr)
					{
						obsIt->second.m_pTimestampNode->PublishVariable(zero);
					}
				}
			}
			m_contentWasLinked = false;
			m_contentWasUnlinked = false;
		}
	}

	for (std::list<TPulledVariable>::iterator it = m_pulledVariables.begin(); it != m_pulledVariables.end(); ++it)
	{
		const std::unordered_map<CBindingsURL, SObserver>::const_iterator obsIt = m_variableObservers.find(it->m_url);
		if (obsIt != m_variableObservers.end())
		{
			const uint32 varId = it->m_url.GetID();
			if (!it->m_vendorPtr)
			{
				it->m_vendorPtr = FindVariableVendor(varId);
			}
			if (it->m_vendorPtr)
			{
				if (const IBindingsVariable* pVar = it->m_vendorPtr->FindVariable(varId))
				{
					obsIt->second.m_pVariableNode->PublishVariable(*pVar);
				}
			}
		}
	}

	const CTimeValue wrappedTime(gEnv->pTimer->GetFrameStartTime().GetValue() % static_cast<int64>(864000000000.0));
	*m_builtInVariables[EBuiltInVariables::TimerSeconds] = static_cast<float>(wrappedTime.GetSecondsAsDouble());
	*m_builtInVariables[EBuiltInVariables::ServerTime] = Bindings_GetServerTime();

	const Vec3d entityPos = GetEntity()->GetWorldPos();
	const Vec3d cameraPos = gEnv->pSystem->GetViewCamera().GetPosition();
	*m_builtInVariables[EBuiltInVariables::CameraDistance] = static_cast<float>((entityPos - cameraPos).GetLength());

	IRenderer* pRenderer = gEnv->pRenderer;
	const float aspectRatio = static_cast<float>(pRenderer->MT_GetDisplayWidth()) / static_cast<float>(pRenderer->MT_GetDisplayHeight());
	*m_builtInVariables[EBuiltInVariables::AspectRatio] = aspectRatio;

	for (std::unordered_map<EBuiltInVariables::Enum, IBindingsNode*>::const_iterator it = m_builtInNodes.begin(); it != m_builtInNodes.end(); ++it)
	{
		if (it->second->HasListeners())
		{
			it->second->PublishVariable(*m_builtInVariables[it->first]);
		}
	}

	m_perfTimePull = __rdtsc() - m_perfTimePull;
	const float pullMs = static_cast<float>(gEnv->pCigProfile->TicksToMS(m_perfTimePull));
	if (pullMs >= 1.0f)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] %s : Excessive time spent processing of %5.2fms in Consumer '%s'",
			"CEntityComponentUIBindingsConsumer::PreRenderUpdate",
			static_cast<double>(pullMs),
			GetEntity()->GetName());
	}
}

void CEntityComponentUIBindingsConsumer::LinkVendor(TComponentPtr<IEntityComponentUIBindingsVendor> pVendor)
{
	if (!pVendor)
	{
		return;
	}

	CryAutoWriteLock<CIGRWLock> writeLock(m_lock);
	const EntityId vendorId = pVendor->GetEntityId();
	if (std::find_if(m_linkedVendors.begin(), m_linkedVendors.end(), SComponentPtrComparePredicate(vendorId)) != m_linkedVendors.end())
	{
		return;
	}

	m_linkedVendors.emplace_back(vendorId, pVendor);
	pVendor->GetLegacyEventSystem().LinkEventSystemToDispatcher(&m_legacyEventSystem);

	for (std::unordered_map<CBindingsURL, SObserver>::const_iterator it = m_variableObservers.begin(); it != m_variableObservers.end(); ++it)
	{
		if (const IBindingsVariable* pVar = pVendor->FindVariable(it->first))
		{
			if (it->second.m_pVariableNode != nullptr)
			{
				it->second.m_pVariableNode->PublishVariable(*pVar);
			}
			if (it->second.m_pTimestampNode != nullptr)
			{
				const CBindingsTimeChangedVariable timeVar(*pVar);
				it->second.m_pTimestampNode->PublishVariable(timeVar);
			}
		}
	}

	if (const IEntityPtr entityPtr = GetEntityPtr())
	{
		const SCEvtNotify_BindingsVendorLinked evt;
		gEnv->pEntitySystem->QueueEventToEntity(entityPtr, evt);
	}

	const SCEvtNotify_BindingsContentLinked contentEvt;
	m_legacyEventSystem.QueueEvent(contentEvt);

	for (std::list<TPulledVariable>::iterator it = m_pulledVariables.begin(); it != m_pulledVariables.end(); ++it)
	{
		if (it->m_vendorPtr)
		{
			if (it->m_vendorPtr->GetEntityId() != GetEntityId())
			{
				it->m_vendorPtr = FindVariableVendor(it->m_url.GetID());
			}
		}
	}
}

void CEntityComponentUIBindingsConsumer::UnlinkVendor(EntityId vendorId)
{
	if (vendorId == 0)
	{
		return;
	}

	CryAutoWriteLock<CIGRWLock> writeLock(m_lock);
	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->first == vendorId)
		{
			const TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = it->second;
			if (pVendor)
			{
				pVendor->GetLegacyEventSystem().UnlinkEventSystemFromDispatcher(&m_legacyEventSystem);
				for (std::list<TPulledVariable>::iterator pIt = m_pulledVariables.begin(); pIt != m_pulledVariables.end(); ++pIt)
				{
					if (pIt->m_vendorPtr == pVendor)
					{
						pIt->m_vendorPtr = nullptr;
					}
				}
			}

			for (std::list<TPulledVariable>::iterator pIt = m_pulledVariables.begin(); pIt != m_pulledVariables.end(); ++pIt)
			{
				if (pIt->m_vendorPtr == it->second)
				{
					pIt->m_vendorPtr = nullptr;
				}
			}

			m_linkedVendors.erase(it);

			if (const IEntityPtr entityPtr = GetEntityPtr())
			{
				const SCEvtNotify_BindingsVendorUnlinked evt;
				gEnv->pEntitySystem->QueueEventToEntity(entityPtr, evt);
			}

			const SCEvtNotify_BindingsContentUnlinked contentEvt;
			m_legacyEventSystem.QueueEvent(contentEvt);
			return;
		}
	}
}

void CEntityComponentUIBindingsConsumer::LinkConsumer(TComponentPtr<IEntityComponentUIBindingsConsumer> consumerPtr, const CBindingsURL& originURL)
{
	if (!consumerPtr)
	{
		return;
	}

	CryAutoWriteLock<CIGRWLock> writeLock(m_lock);
	const EntityId consumerEntityId = consumerPtr->GetEntityId();
	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr.get() != nullptr && it->m_componentPtr->GetEntityId() == consumerEntityId)
		{
			return;
		}
	}

	m_linkedConsumers.push_back(SLinkedConsumerPair{ consumerPtr, originURL });
	consumerPtr->GetLegacyEventSystem().LinkEventSystemToDispatcher(&m_legacyEventSystem);

	const SCEvtNotify_BindingsContentLinked contentEvt;
	m_legacyEventSystem.QueueEvent(contentEvt);
}

void CEntityComponentUIBindingsConsumer::UnlinkConsumer(TComponentPtr<IEntityComponentUIBindingsConsumer> consumerPtr)
{
	if (!consumerPtr)
	{
		return;
	}

	CryAutoWriteLock<CIGRWLock> writeLock(m_lock);
	const EntityId consumerEntityId = consumerPtr->GetEntityId();
	for (std::list<SLinkedConsumerPair>::iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr.get() != nullptr && it->m_componentPtr->GetEntityId() == consumerEntityId)
		{
			m_linkedConsumers.erase(it);
			const SCEvtNotify_BindingsContentUnlinked contentEvt;
			m_legacyEventSystem.QueueEvent(contentEvt);
			consumerPtr->GetLegacyEventSystem().UnlinkEventSystemFromDispatcher(&m_legacyEventSystem);
			return;
		}
	}
}

uint64 CEntityComponentUIBindingsConsumer::CreateVendorUID() const
{
	CryAutoReadLock<CIGRWLock> readLock(m_lock);
	uint64 uid = 0;
	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second)
		{
			uid ^= it->second->GetEntityId().m_value;
		}
	}
	return uid;
}

IEntityComponentUIBindingsConsumer::SDebugGUI_Stats CEntityComponentUIBindingsConsumer::DebugGUI_GetStats() const
{
	const uint32 prevFrame = gEnv->nMainFrameID - 1;
	const uint64 perfTimePull = (prevFrame == m_perfUpdateStampPull) ? m_perfTimePull : 0;
	const uint64 perfTimePush = (prevFrame == m_perfUpdateStampPush) ? m_perfTimePush : 0;

	CryAutoReadLock<CIGRWLock> readLock(m_lock);
	SDebugGUI_Stats stats;
	stats.m_numPulledVariables = m_pulledVariables.size();
	stats.m_numObservedVariables = m_variableObservers.size() - m_pulledVariables.size();
	stats.m_numLinkedVendors = m_linkedVendors.size();
	stats.m_numLinkedConsumers = m_linkedConsumers.size();
	stats.m_perfTimePull = perfTimePull;
	stats.m_perfTimePush = perfTimePush;
	stats.m_lastUpdateID = std::max(m_perfUpdateStampPull, m_perfUpdateStampPush);
	return stats;
}

void CEntityComponentUIBindingsConsumer::DebugGUI_ForEachLinkedConsumer(const CigFunction<void(const TComponentPtr<const IEntityComponentUIBindingsConsumer>&, const CBindingsURL&)>& cb) const
{
	CryAutoReadLock<CIGRWLock> readLock(m_lock);
	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		const TComponentPtr<const IEntityComponentUIBindingsConsumer> consumerPtr = it->m_componentPtr;
		cb(consumerPtr, it->m_originURL);
	}
}

void CEntityComponentUIBindingsConsumer::DebugGUI_ForEachLinkedVendor(const CigFunction<void(const TComponentPtr<const IEntityComponentUIBindingsVendor>&)>& cb) const
{
	CryAutoReadLock<CIGRWLock> readLock(m_lock);
	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second)
		{
			const TComponentPtr<const IEntityComponentUIBindingsVendor> vendorPtr = it->second;
			cb(vendorPtr);
		}
	}
}

void CEntityComponentUIBindingsConsumer::DebugGUI_ForEachObservedVariable(const CigFunction<void(const CBindingsURL&, uint64, bool)>& cb) const
{
	for (std::unordered_map<CBindingsURL, SObserver>::const_iterator it = m_variableObservers.begin(); it != m_variableObservers.end(); ++it)
	{
		const uint32 varId = it->first.GetID();
		bool isPulled = false;
		for (std::list<TPulledVariable>::const_iterator pIt = m_pulledVariables.begin(); pIt != m_pulledVariables.end(); ++pIt)
		{
			if (pIt->m_url.GetID() == varId)
			{
				isPulled = true;
				break;
			}
		}
		if (!isPulled)
		{
			const std::unordered_map<CBindingsURL, uint64>::const_iterator visIt = m_visualizedVariables.find(it->first);
			const uint64 watchCount = (visIt != m_visualizedVariables.end()) ? visIt->second : 0;
			if (it->second.m_pVariableNode != nullptr && it->second.m_pVariableNode->HasListeners())
			{
				cb(it->first, watchCount, false);
			}
			if (it->second.m_pTimestampNode != nullptr && it->second.m_pTimestampNode->HasListeners())
			{
				cb(it->first, watchCount, true);
			}
		}
	}
}

void CEntityComponentUIBindingsConsumer::DebugGUI_ForEachPulledVariable(const CigFunction<void(const CBindingsURL&, uint64, bool)>& cb) const
{
	for (std::list<TPulledVariable>::const_iterator it = m_pulledVariables.begin(); it != m_pulledVariables.end(); ++it)
	{
		const std::unordered_map<CBindingsURL, SObserver>::const_iterator obsIt = m_variableObservers.find(it->m_url);
		const std::unordered_map<CBindingsURL, uint64>::const_iterator visIt = m_visualizedVariables.find(it->m_url);
		const uint64 watchCount = (visIt != m_visualizedVariables.end()) ? visIt->second : 0;
		if (obsIt != m_variableObservers.end())
		{
			cb(it->m_url, watchCount, false);
		}
	}
}

TComponentPtr<IEntityComponentUIBindingsVendor> CEntityComponentUIBindingsConsumer::FindVariableVendor(uint32 variableID) const
{
	CryAutoReadLock<CIGRWLock> readLock(m_lock);
	for (std::list<std::pair<EntityId, TComponentPtr<IEntityComponentUIBindingsVendor>>>::const_iterator it = m_linkedVendors.begin(); it != m_linkedVendors.end(); ++it)
	{
		if (it->second && it->second->FindVariable(variableID) != nullptr)
		{
			return it->second;
		}
	}

	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr)
		{
			if (TComponentPtr<IEntityComponentUIBindingsVendor> vendorPtr = it->m_componentPtr->FindVariableVendor(variableID))
			{
				return vendorPtr;
			}
		}
	}

	return TComponentPtr<IEntityComponentUIBindingsVendor>();
}

bool CEntityComponentUIBindingsConsumer::IsUserAllowedInteractions(IEntityPtr userPtr) const
{
	if (m_exclusiveUserId == 0 || userPtr.GetId() == m_exclusiveUserId)
	{
		return true;
	}
	return userPtr.GetId() == GetEntity()->GetId();
}

TComponentPtr<IEntityComponentUIBindingsConsumer> CEntityComponentUIBindingsConsumer::GetLinkedConsumer(const CBindingsURL& rOriginURL) const
{
	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_originURL == rOriginURL)
		{
			CRY_ASSERT_MESSAGE(
				it->m_componentPtr,
				"[Bindings] Consumer @ '%s' has expired",
				rOriginURL.GetName());
			return it->m_componentPtr;
		}
	}
	return TComponentPtr<IEntityComponentUIBindingsConsumer>();
}

bool CEntityComponentUIBindingsConsumer::IsConsumerLinked(TComponentPtr<IEntityComponentUIBindingsConsumer> pSourceConsumer) const
{
	for (std::list<SLinkedConsumerPair>::const_iterator it = m_linkedConsumers.begin(); it != m_linkedConsumers.end(); ++it)
	{
		if (it->m_componentPtr && it->m_componentPtr == pSourceConsumer)
		{
			return static_cast<bool>(it->m_componentPtr);
		}
	}
	return false;
}

void CEntityComponentUIBindingsConsumer::UpdateCursorVariables(bool isValid, float cursorX, float cursorY) const
{
	*m_builtInVariables[EBuiltInVariables::MouseValid] = isValid;
	*m_builtInVariables[EBuiltInVariables::MouseX] = cursorX;
	*m_builtInVariables[EBuiltInVariables::MouseY] = cursorY;
}

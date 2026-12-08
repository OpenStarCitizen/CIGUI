#include "StdAfx.h"
#include "EntityComponentUIBindingsInteractions.h"

#include <Bindings/BindingsURL.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryFixedString.h>
#include <CryCore/Logging/CigTrace.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/ISerializedComponent.h>
#include <CryGame/IInteractableComponent.h>
#include <CryGame/InteractionUtils.h>
#include <CryTags/ITagDatabase.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <ICIGUI/IInteractionStateMachine.h>

struct SCEvtControl_BuildingBlocksSetState
{
	static EventID GetEventUniqueID()
	{
		static EventID s_idx = UNINITIALIZED_EVENT_ID;
		if (s_idx == UNINITIALIZED_EVENT_ID)
		{
			s_idx = InitializeUniqueEventID(&s_idx, "C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsInteractions.cpp", 0x1Cu);
		}
		return s_idx;
	}

	SEventCallstack* m_pCallstack;
	IEntityPtr m_userPtr;
	unsigned int m_stateType;
	unsigned int m_state;
};

void CBindingsTriggerSetState::Call(IEntityPtr userPtr, const char* pParam)
{
	if (m_targetPtr)
	{
		ILegacyEventSystem* pLegacyEventSystem = m_targetPtr->GetLegacyEventSystem();
		if (pLegacyEventSystem != nullptr)
		{
			SCEvtControl_BuildingBlocksSetState evt;
			evt.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
			evt.m_userPtr = userPtr;
			evt.m_stateType = m_stateType;
			evt.m_state = m_state;
			pLegacyEventSystem->GetEventSystem().QueueEvent(evt);
		}
	}
}

struct SCEvtControl_BuildingBlocksPerformInteraction
{
	static EventID GetEventUniqueID()
	{
		static EventID s_idx = UNINITIALIZED_EVENT_ID;
		if (s_idx == UNINITIALIZED_EVENT_ID)
		{
			s_idx = InitializeUniqueEventID(&s_idx, "C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsInteractions.cpp", 0x46u);
		}
		return s_idx;
	}

	SEventCallstack* m_pCallstack;
	IEntityPtr m_userPtr;
	unsigned int m_interaction;
};

void CBindingsTriggerPerformInteraction::Call(IEntityPtr userPtr, const char* pParam)
{
	if (m_targetPtr)
	{
		ILegacyEventSystem* pLegacyEventSystem = m_targetPtr->GetLegacyEventSystem();
		if (pLegacyEventSystem != nullptr)
		{
			SCEvtControl_BuildingBlocksPerformInteraction evt;
			evt.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
			evt.m_userPtr = userPtr;
			evt.m_interaction = m_interaction;
			pLegacyEventSystem->GetEventSystem().QueueEvent(evt);
		}
	}
}

CInteractionStateBindingsBase::CInteractionStateBindingsBase(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor)
{
	m_bvTimeChanged = 0;
	m_TimeToNextState = 0;

	CryStackStringT<char, 512> bindingsName("state.");
	bindingsName += stateType.StateTypeName.c_str();
	bindingsName += ".timeChanged";
	rVendor.RegisterObject(m_bvTimeChanged, bindingsName.c_str(), TComponentPtr<const IComponent>(), static_cast<unsigned short>(-1));

	bindingsName = "state.";
	bindingsName += stateType.StateTypeName.c_str();
	bindingsName += ".timeWhenStateChanges";
	rVendor.RegisterObject(m_TimeToNextState, bindingsName.c_str(), TComponentPtr<const IComponent>(), static_cast<unsigned short>(-1));
}

void CInteractionStateBindingsBase::OnSetState(const CStringHash& state)
{
	m_bvTimeChanged = Bindings_GetServerTime();
}

void CInteractionStateBindingsBase::UpdateAutoStateTime(float addedTimeSeconds)
{
	const int64 serverTime = Bindings_GetServerTime();
	const int64 deltaTicks = static_cast<int64>(static_cast<double>(addedTimeSeconds) * -10000000.0);
	m_TimeToNextState = serverTime - deltaTicks;
}

CInteractionStateBindingsName::CInteractionStateBindingsName(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor)
	: CInteractionStateBindingsBase(stateType, rVendor)
{
	CryStackStringT<char, 512> bindingsName("stateType.");
	bindingsName += stateType.StateTypeName.c_str();
	rVendor.RegisterObject(m_bvName, bindingsName.c_str(), TComponentPtr<const IComponent>(), static_cast<unsigned short>(-1));

	for (const SInteractionState* pState : stateType.States)
	{
		if (pState != nullptr)
		{
			m_stateNameStorage.emplace(pState->StateNameHash, CryStringT<char>(pState->StateName.c_str()));
		}
	}
}

void CInteractionStateBindingsName::SetState(const CStringHash& state)
{
	CInteractionStateBindingsBase::OnSetState(state);

	const std::map<CStringHash, CryStringT<char>>::const_iterator it = m_stateNameStorage.find(state);
	if (it != m_stateNameStorage.end())
	{
		m_bvName = it->second;
	}
	else
	{
		m_bvName = CryStringT<char>("<unknown>");
	}
}

CInteractionStateBindingsActive::CInteractionStateBindingsActive(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor)
	: CInteractionStateBindingsBase(stateType, rVendor)
{
	if (!stateType.StateTypeName.empty())
	{
		for (const SInteractionState* pState : stateType.States)
		{
			if (pState != nullptr && !pState->StateName.empty())
			{
				CryStackStringT<char, 512> bindingsName("state.");
				bindingsName += stateType.StateTypeName.c_str();
				bindingsName += ".";
				bindingsName += pState->StateName.c_str();

				CBindingsVariableBool& rVar = m_stateActiveStorage[pState->StateNameHash];
				rVendor.RegisterObject(rVar, bindingsName.c_str(), TComponentPtr<const IComponent>(), static_cast<unsigned short>(-1));
			}
		}
	}
}

void CInteractionStateBindingsActive::SetState(const CStringHash& state)
{
	CInteractionStateBindingsBase::OnSetState(state);

	for (std::pair<const CStringHash, CBindingsVariableBool>& entry : m_stateActiveStorage)
	{
		entry.second = (entry.first.m_hash == state.m_hash);
	}
}

CInteractionStateBindingsUiTag::CInteractionStateBindingsUiTag(const SInteractionStateType& stateType, IEntityComponentUIBindingsVendor& rVendor)
	: CInteractionStateBindingsBase(stateType, rVendor)
{
	CryStackStringT<char, 512> sBindingsName("stateType.");
	sBindingsName += stateType.StateTypeName.c_str();

	CryStackStringT<char, 512> sBindingsName_TagGUID(sBindingsName);
	sBindingsName_TagGUID += ".tagGUID";
	rVendor.RegisterObject(m_bvUiTagGuid, sBindingsName_TagGUID.c_str(), TComponentPtr<const IComponent>(), static_cast<unsigned short>(-1));

	CryStackStringT<char, 512> sBindingsName_TagName(sBindingsName);
	sBindingsName_TagName += ".tagName";
	rVendor.RegisterObject(m_bvUiTagName, sBindingsName_TagName.c_str(), TComponentPtr<const IComponent>(), static_cast<unsigned short>(-1));

	for (const SInteractionState* pState : stateType.States)
	{
		if (pState != nullptr)
		{
			m_stateTagStorage.emplace(pState->StateNameHash, pState->UiBindingsTag);
		}
	}
}

void CInteractionStateBindingsUiTag::SetState(const CStringHash& state)
{
	CInteractionStateBindingsBase::OnSetState(state);

	const eastl::map<CStringHash, DataCoreRecordRef<SDCTag>, cig::less<CStringHash>, eastl::allocator>::const_iterator it = m_stateTagStorage.find(state);
	if (it == m_stateTagStorage.end())
	{
		m_bvUiTagGuid = CryStringT<char>("");
		m_bvUiTagName = CryStringT<char>("");
		return;
	}

	const CryFixedStringT<37> guidString = it->second.GetGUIDString();
	m_bvUiTagGuid = CryStringT<char>(guidString.c_str());

	const char* tagFullName = "";
	CryStringT<char> tagNameStorage;
	if (it->second.GetRootStruct() != nullptr && gEnv != nullptr && gEnv->pTagDatabase != nullptr)
	{
		tagNameStorage = gEnv->pTagDatabase->GetTagFullName(it->second.GetRootStruct()->tag);
		tagFullName = tagNameStorage.c_str();
	}
	m_bvUiTagName = CryStringT<char>(tagFullName);
}

struct SUIBindingsInteractionsComponentParams : public SDataCoreComponentParams
{
	float m_interactionDistance = 0.0f;

	static const char* TypeName()
	{
		return "UIBindingsInteractionsComponentParams";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "DataForgeComponentParams";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SDataCoreComponentParams::TypeNameHash();
	}

	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override
	{
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsInteractions");
	}
};

class EntityComponentUIBindingsInteractionsAutoRegComponent : public SAutoRegisterDataCoreComponent
{
public:
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIBindingsInteractions> _creator(
			32u,
			gEnv->pCigProfile->FetchScopeHandle("CreateComponent (%s)", "EntityComponentUIBindingsInteractions"),
			gEnv->pCigProfile->FetchScopeHandle("ConstructComponent (%s)", "EntityComponentUIBindingsInteractions"),
			gEnv->pCigProfile->FetchScopeHandle("DestructComponent (%s)", "EntityComponentUIBindingsInteractions"));
		IComponent::RegisterComponentFactory(&_creator);
	}

	virtual void RegisterParams() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}
		if (gEnv->pSystem == nullptr || gEnv->pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}
		IDataCore* pDataCore = gEnv->pSystem->GetIDataCore();
		static SRecordCreator<SUIBindingsInteractionsComponentParams> creator;
		static SDataCoreFieldDesc defs[1] = {
			{ "interactionDistance", offsetof(SUIBindingsInteractionsComponentParams, m_interactionDistance), sizeof(float), eDCT_Float, false }
		};
		pDataCore->RegisterStruct(
			"UIBindingsInteractionsComponentParams",
			&creator,
			defs,
			1u,
			"DataForgeComponentParams",
			false,
			sizeof(SUIBindingsInteractionsComponentParams));
	}
};

static EntityComponentUIBindingsInteractionsAutoRegComponent g__EntityComponentUIBindingsInteractionsAutoRegComponent;

CEntityComponentUIBindingsInteractions::CEntityComponentUIBindingsInteractions()
	: m_rmAuthoritySetState(this, &CEntityComponentUIBindingsInteractions::RmAuthoritySetState)
	, m_rmAuthorityPerformInteraction(this, &CEntityComponentUIBindingsInteractions::RmAuthorityPerformInteraction)
{
}

void CEntityComponentUIBindingsInteractions::PostInitialize()
{
	TComponentPtr<ISerializedComponent> pSerialized = QueryComponent<ISerializedComponent>();
	if (pSerialized)
	{
		pSerialized->RegisterRemoteMethod(
			m_rmAuthoritySetState,
			SSerializedRemoteMethodParams(
				CryStringT<char>("CEntityComponentUIBindingsInteractions::RmBuildingBlocksSetState"),
				m_componentID,
				static_cast<ESerializedRemoteMethodDirection>(2),
				ESerializedRemoteMethodLocal::IfSinglePlayer));
		pSerialized->RegisterRemoteMethod(
			m_rmAuthorityPerformInteraction,
			SSerializedRemoteMethodParams(
				CryStringT<char>("CEntityComponentUIBindingsInteractions::RmBuildingBlocksPerformInteraction"),
				m_componentID,
				static_cast<ESerializedRemoteMethodDirection>(2),
				ESerializedRemoteMethodLocal::IfSinglePlayer));
	}

	const char* entityClassName = "Unknown Entity";
	if (m_pEntityPtr && m_pEntityPtr->GetClass() != nullptr)
	{
		entityClassName = m_pEntityPtr->GetClass()->GetName();
	}

	TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = IComponent::GetComponent<IEntityComponentUIBindingsVendor>(m_pEntityPtr);
	if (!pVendor)
	{
		CIG_TRACE_ERROR(
			{ ETraceTag::UI, ETraceTag::Bindings },
			"[UI Interaction Bindings] Missing UI Bindings Vendor",
			"[UI Interaction Bindings] Unable to create interaction bindings because entity '$$' has the '[UI] Interaction Bindings' component but it's missing the '[UI] Bindings Vendor' component! Either add the '[UI] Bindings Vendor' component OR remove the '[UI] Bindings Interactions' component.",
			cigTraceFld_Line(335),
			cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsInteractions.cpp"),
			cigTraceFld_Function("CEntityComponentUIBindingsInteractions::PostInitialize"),
			cigTraceFld_Asset(entityClassName),
			entityClassName);
		return;
	}

	const TComponentPtr<const IComponent> targetPtr = GetComponentPtr();

	TComponentPtr<IInteractionStateMachine> pInteractions = QueryComponent<IInteractionStateMachine>();
	if (pInteractions)
	{
		const SDataCoreComponentParams* pBaseParams = pInteractions->GetDataCoreParams();
		if (pBaseParams != nullptr)
		{
			const bool isSameType = (pBaseParams->GetTypeNameHash() == SInteractionStateMachineParams::TypeNameHash());
			const bool isDerivedType = !isSameType && (gEnv->pSystem != nullptr && gEnv->pSystem->GetIDataCore() != nullptr && gEnv->pSystem->GetIDataCore()->InheritsFrom(pBaseParams->GetTypeName(), "SInteractionStateMachineParams"));
			if (isSameType || isDerivedType)
			{
				const SInteractionStateMachineParams* pParams = static_cast<const SInteractionStateMachineParams*>(pBaseParams);
				const char* componentName = gEnv->pEntityComponentSystem->GetComponentName(GetUniqueComponentId());
				m_legacyEventSystem.GetEventSystem().CheckEventHandler(componentName);
				m_legacyEventSystem.GetEventSystem().RegisterCB<CEntityComponentUIBindingsInteractions, SCEvtControl_BuildingBlocksSetState>(
					this,
					&CEntityComponentUIBindingsInteractions::SetState,
					componentName);

				for (const SInteractionStateType& stateType : pParams->StateTypes)
				{
					CInteractionStateBindingsBase* pBindings = nullptr;
					if (stateType.BindingsMethod == 1)
					{
						pBindings = new CInteractionStateBindingsName(stateType, *pVendor.get());
					}
					else if (stateType.BindingsMethod == 2)
					{
						pBindings = new CInteractionStateBindingsActive(stateType, *pVendor.get());
					}
					else if (stateType.BindingsMethod == 3)
					{
						pBindings = new CInteractionStateBindingsUiTag(stateType, *pVendor.get());
					}

					if (pBindings != nullptr)
					{
						m_interactionStateBindings.insert(std::make_pair(stateType.StateTypeNameHash.m_hash, pBindings));
					}
				}

				pInteractions->AddListener(this, "EntityComponentUIBindingsInteractions", true);

				for (const SInteractionStateType& stateType : pParams->StateTypes)
				{
					for (const SInteractionState* pState : stateType.States)
					{
						if (pState == nullptr)
						{
							continue;
						}

						if (pState->UiBindingsTag.GetRootStruct() != nullptr)
						{
							if (stateType.BindingsMethod != 3)
							{
								CIG_TRACE_ERROR(
									{ ETraceTag::UI, ETraceTag::Bindings },
									"[UI Interaction Bindings] UI Tag Binding Misconfiguration",
									"[UI Interaction Bindings] State '$$' in StateType '$$' has a 'Ui Bindings Tag' set, but the StateType's 'Bindings Method' is not set to 'UiTag'. The tag will be ignored. Either change 'Bindings Method' to 'UiTag' or remove the 'UI Bindings Tag'.",
									cigTraceFld_Line(389),
									cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsInteractions.cpp"),
									cigTraceFld_Function("CEntityComponentUIBindingsInteractions::PostInitialize"),
									cigTraceFld_Asset(entityClassName),
									pState->StateName.c_str(),
									stateType.StateTypeName.c_str());
							}
						}
						else if (stateType.BindingsMethod == 3)
						{
							CIG_TRACE_ERROR(
								{ ETraceTag::UI, ETraceTag::Bindings },
								"[UI Interaction Bindings] UI Tag Bindings Misconfiguration",
								"[UI Interaction Bindings] StateType '$$' has 'Bindings Method' set to 'UiTag' but the State '$$' has no 'UI Bindings Tag' assigned. Either all or none of the States within a given StateType should have a 'UI Bindings Tag' assigned.",
								cigTraceFld_Line(399),
								cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsInteractions.cpp"),
								cigTraceFld_Function("CEntityComponentUIBindingsInteractions::PostInitialize"),
								cigTraceFld_Asset(entityClassName),
								stateType.StateTypeName.c_str(),
								pState->StateName.c_str());
						}

						CBindingsTriggerSetState* pTrigger = new CBindingsTriggerSetState(stateType.StateTypeNameHash.m_hash, pState->StateNameHash.m_hash);
						if (pTrigger != nullptr)
						{
							CryStackStringT<char, 512> combinedName(stateType.StateTypeName.c_str());
							combinedName += ".";
							combinedName += pState->StateName.c_str();
							pVendor->RegisterObject(*pTrigger, combinedName.c_str(), targetPtr, static_cast<unsigned short>(-1));
							m_triggers.push_back(pTrigger);
						}
					}
				}
			}
		}
	}

	TComponentPtr<const IInteractableComponent> pInteractable = IComponent::GetComponent<IInteractableComponent>(m_pEntityPtr);
	if (pInteractable)
	{
		const IInteraction* const* pInteractionsList = nullptr;
		const size_t interactionCount = pInteractable->GetInteractions(pInteractionsList);
		if (interactionCount > 0)
		{
			const char* componentName = gEnv->pEntityComponentSystem->GetComponentName(GetUniqueComponentId());
			m_legacyEventSystem.GetEventSystem().CheckEventHandler(componentName);
			m_legacyEventSystem.GetEventSystem().RegisterCB<CEntityComponentUIBindingsInteractions, SCEvtControl_BuildingBlocksPerformInteraction>(
				this,
				&CEntityComponentUIBindingsInteractions::PerformInteraction,
				componentName);

			m_triggers.reserve(m_triggers.size() + interactionCount);
			for (size_t idx = 0; idx < interactionCount; ++idx)
			{
				const IInteraction* pInteraction = pInteractionsList[idx];
				if (pInteraction == nullptr)
				{
					continue;
				}

				const char* interactionName = pInteraction->GetName();
				if (interactionName == nullptr || *interactionName == '\0')
				{
					continue;
				}

				CBindingsURL triggerURL(pVendor->GetNamespace(), interactionName);
				const unsigned int triggerID = triggerURL.GetID();
				bool alreadyExists = false;
				for (const IBindingsTrigger* pExisting : m_triggers)
				{
					if (pExisting->GetID() == triggerID)
					{
						alreadyExists = true;
						break;
					}
				}

				if (!alreadyExists)
				{
					CBindingsTriggerPerformInteraction* pTrigger = new CBindingsTriggerPerformInteraction(pInteraction->GetNameHash().m_hash);
					if (pTrigger != nullptr)
					{
						pVendor->RegisterObjectRelative(*pTrigger, triggerURL, targetPtr, static_cast<unsigned short>(-1));
						m_triggers.push_back(pTrigger);
					}
				}
			}
		}
	}

	if (m_triggers.empty() && m_interactionStateBindings.empty())
	{
		CIG_TRACE_ERROR(
			{ ETraceTag::UI, ETraceTag::Bindings },
			"[UI Interaction Bindings] No Bindings Created",
			"[UI Interaction Bindings] No interaction bindings were created. Please investigate if the entity record set up is correct. Either the 'Interaction State Machince' states and/or interactions are not correctly configured OR the '[UI] Interaction Bindings' component is not needed and should be removed from this entity. ",
			cigTraceFld_Line(467),
			cigTraceFld_Filename("C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\EntityComponentUIBindingsInteractions.cpp"),
			cigTraceFld_Function("CEntityComponentUIBindingsInteractions::PostInitialize"),
			cigTraceFld_Asset(entityClassName));
	}
}

void CEntityComponentUIBindingsInteractions::Done()
{
	TComponentPtr<IInteractionStateMachine> pInteractions = QueryComponent<IInteractionStateMachine>();
	if (pInteractions)
	{
		pInteractions->RemoveListener(this);
	}

	for (IBindingsTrigger* pTrigger : m_triggers)
	{
		delete pTrigger;
	}
	m_triggers.clear();

	for (std::pair<const unsigned int, CInteractionStateBindingsBase*>& entry : m_interactionStateBindings)
	{
		delete entry.second;
		entry.second = nullptr;
	}
	m_interactionStateBindings.clear();
}

void CEntityComponentUIBindingsInteractions::RmAuthoritySetState(const CSerializedRemoteMethodCallContext& ctx, EntityId userId, unsigned int stateType, unsigned int state)
{
	TComponentPtr<IInteractionStateMachine> pInteractions = QueryComponent<IInteractionStateMachine>();
	if (pInteractions)
	{
		const CStringHash stateTypeHash(stateType);
		const CStringHash stateHash(state);
		pInteractions->SetState(stateTypeHash, stateHash, false);
	}
}

void CEntityComponentUIBindingsInteractions::RmAuthorityPerformInteraction(const CSerializedRemoteMethodCallContext& ctx, EntityId userId, unsigned int interaction)
{
	TComponentPtr<const IInteractableComponent> pInteractable = IComponent::GetComponent<IInteractableComponent>(m_pEntityPtr);
	if (pInteractable)
	{
		const CStringHash interactionHash(interaction);
		const IInteractionPoint* pInteractionPoint = InteractionUtils::FindInteractionPointForInteraction(pInteractable, interactionHash);
		if (pInteractionPoint != nullptr)
		{
			pInteractable->PerformInteraction(pInteractionPoint->GetHashName(), interactionHash, userId, SInteractionParams());
		}
		else
		{
			pInteractable->PerformInteraction(interactionHash, userId, SInteractionParams(), nullptr, false, pInteractable, 0, nullptr, 0);
		}
	}
}

void CEntityComponentUIBindingsInteractions::SetState(const SCEvtControl_BuildingBlocksSetState& evt)
{
	if (evt.m_userPtr)
	{
		m_rmAuthoritySetState(evt.m_userPtr.GetId(), evt.m_stateType, evt.m_state);
	}
}

void CEntityComponentUIBindingsInteractions::PerformInteraction(const SCEvtControl_BuildingBlocksPerformInteraction& evt)
{
	if (evt.m_userPtr)
	{
		m_rmAuthorityPerformInteraction(evt.m_userPtr.GetId(), evt.m_interaction);
	}
}

void CEntityComponentUIBindingsInteractions::OnInteractionStateChange(const CStringHash& stateTypeName, const CStringHash& stateName, const CTagList& stateTags)
{
	const std::map<unsigned int, CInteractionStateBindingsBase*>::const_iterator it = m_interactionStateBindings.find(stateTypeName.m_hash);
	if (it != m_interactionStateBindings.end())
	{
		TComponentPtr<IInteractionStateMachine> pInteractions = QueryComponent<IInteractionStateMachine>();
		if (pInteractions)
		{
			it->second->UpdateAutoStateTime(pInteractions->GetTimeToNextState(stateTypeName, false));
		}
		it->second->SetState(stateName);
	}
}

void CEntityComponentUIBindingsInteractions::OnInteractionStateTimeChange(const CStringHash& stateTypeName, const CStringHash& stateName, const CTagList& stateTags)
{
	const std::map<unsigned int, CInteractionStateBindingsBase*>::const_iterator it = m_interactionStateBindings.find(stateTypeName.m_hash);
	if (it != m_interactionStateBindings.end())
	{
		TComponentPtr<IInteractionStateMachine> pInteractions = QueryComponent<IInteractionStateMachine>();
		if (pInteractions)
		{
			it->second->UpdateAutoStateTime(pInteractions->GetTimeToNextState(stateTypeName, false));
		}
	}
}

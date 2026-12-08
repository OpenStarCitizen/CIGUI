#include "StdAfx.h"
#include "EntityComponentUIBindingsSubsumption.h"

#include <Bindings/BindingsCustomTrigger.h>
#include <CryAI/Subsumption/ISubsumptionManager.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Events/AI/SubsumptionEventDispatcherEvent.h>
#include <CryCore/Events/UI/BuildingBlocksEvents.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/ISerializedComponent.h>
#include <CryGame/IGame.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <cstddef>

struct SBindings_SubsumptionBroadcastEvent : public IDataCoreStructure
{
	DCString m_eventName;
	float m_eventRange = 0.0f;

	static const char* TypeName()
	{
		return "Bindings_SubsumptionBroadcastEvent";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}
};

struct SUIBindingsSubsumptionComponentParams : public SDataCoreComponentParams
{
	DataCoreArray<SBindings_SubsumptionBroadcastEvent> m_broadcastEvents;
	bool m_subsumptionCallbackTrigger = false;

	static const char* TypeName()
	{
		return "UIBindingsSubsumptionComponentParams";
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
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsSubsumption");
	}
};

class EntityComponentUIBindingsSubsumptionAutoRegComponent : public SAutoRegisterDataCoreComponent
{
public:
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIBindingsSubsumption> _creator(
			32u,
			gEnv->pCigProfile->FetchScopeHandle("CreateComponent (%s)", "EntityComponentUIBindingsSubsumption"),
			gEnv->pCigProfile->FetchScopeHandle("ConstructComponent (%s)", "EntityComponentUIBindingsSubsumption"),
			gEnv->pCigProfile->FetchScopeHandle("DestructComponent (%s)", "EntityComponentUIBindingsSubsumption"));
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
		static SRecordCreator<SUIBindingsSubsumptionComponentParams> creator;
		static SDataCoreFieldDesc defs[2] = {
			{ "broadcastEvents", offsetof(SUIBindingsSubsumptionComponentParams, m_broadcastEvents), sizeof(DataCoreArray<SBindings_SubsumptionBroadcastEvent>), eDCT_Class, true },
			{ "subsumptionCallbackTrigger", offsetof(SUIBindingsSubsumptionComponentParams, m_subsumptionCallbackTrigger), sizeof(bool), eDCT_Boolean, false }
		};
		pDataCore->RegisterStruct(
			"UIBindingsSubsumptionComponentParams",
			&creator,
			defs,
			2u,
			"DataForgeComponentParams",
			false,
			sizeof(SUIBindingsSubsumptionComponentParams));
	}
};

static EntityComponentUIBindingsSubsumptionAutoRegComponent g__EntityComponentUIBindingsSubsumptionAutoRegComponent;

class SBindings_SubsumptionBroadcastEvent_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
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
		static SRecordCreator<SBindings_SubsumptionBroadcastEvent> creator;
		static SDataCoreFieldDesc defs[2] = {
			{ "eventName", offsetof(SBindings_SubsumptionBroadcastEvent, m_eventName), sizeof(DCString), eDCT_String, false },
			{ "eventRange", offsetof(SBindings_SubsumptionBroadcastEvent, m_eventRange), sizeof(float), eDCT_Float, false }
		};
		pDataCore->RegisterStruct(
			"Bindings_SubsumptionBroadcastEvent",
			&creator,
			defs,
			2u,
			nullptr,
			false,
			sizeof(SBindings_SubsumptionBroadcastEvent));
	}
};

static SBindings_SubsumptionBroadcastEvent_AutoRegister s__SBindings_SubsumptionBroadcastEvent_AutoRegister;

CEntityComponentUIBindingsSubsumption::CEntityComponentUIBindingsSubsumption()
	: m_rmAuthoritySubsumptionCallbackEvent(this, &CEntityComponentUIBindingsSubsumption::RmAuthoritySubsumptionCallbackEvent)
	, m_rmAuthoritySubsumptionBroadcastEvent(this, &CEntityComponentUIBindingsSubsumption::RmAuthoritySubsumptionBroadcastEvent)
{
}

void CEntityComponentUIBindingsSubsumption::PostInitialize()
{
	TComponentPtr<ISerializedComponent> pSerializedComponent = QueryComponent<ISerializedComponent>();
	if (pSerializedComponent)
	{
		const SSerializedRemoteMethodParams rmAuthoritySubsumptionBroadcastEvent(
			CryStringT<char>("CEntityComponentUIBindingsSubsumption::RmAuthoritySubsumptionBroadcastEvent"),
			m_componentID,
			static_cast<ESerializedRemoteMethodDirection>(2),
			ESerializedRemoteMethodLocal::IfSinglePlayer);
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthoritySubsumptionBroadcastEvent, rmAuthoritySubsumptionBroadcastEvent);

		const SSerializedRemoteMethodParams rmAuthoritySubsumptionCallbackEvent(
			CryStringT<char>("CEntityComponentUIBindingsSubsumption::RmAuthoritySubsumptionCallbackEvent"),
			m_componentID,
			static_cast<ESerializedRemoteMethodDirection>(2),
			ESerializedRemoteMethodLocal::IfSinglePlayer);
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthoritySubsumptionCallbackEvent, rmAuthoritySubsumptionCallbackEvent);
	}

	TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = IComponent::GetComponent<IEntityComponentUIBindingsVendor>(m_pEntityPtr);
	if (pVendor)
	{
		const TComponentPtr<const IComponent> targetPtr = GetComponentPtr();
		const SUIBindingsSubsumptionComponentParams* pParams = static_cast<const SUIBindingsSubsumptionComponentParams*>(GetDataCoreParams());
		for (const SBindings_SubsumptionBroadcastEvent& broadcastEvent : pParams->m_broadcastEvents)
		{
			CryStringT<char> convertedBroadcastEventName(broadcastEvent.m_eventName.c_str());
			const size_t lastSlash = convertedBroadcastEventName.find_last_of('/');
			convertedBroadcastEventName.erase(0, lastSlash + 1);
			convertedBroadcastEventName.TrimRight(".xml");

			CryStringT<char> combinedName("SubsumptionBroadcastEvent");
			combinedName += ".";
			combinedName += broadcastEvent.m_eventName.c_str();

			SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent evt;
			evt.m_pCallstack = nullptr;
			evt.eventName = convertedBroadcastEventName;
			evt.eventRange = broadcastEvent.m_eventRange;

			CBindingsCustomTrigger<SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent>* pTrigger =
				new CBindingsCustomTrigger<SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent>(evt);
			if (pTrigger != nullptr)
			{
				pVendor->RegisterObject(*pTrigger, combinedName.c_str(), targetPtr, static_cast<unsigned short>(-1));
				m_triggers.push_back(pTrigger);
			}
		}

		if (static_cast<const SUIBindingsSubsumptionComponentParams*>(GetDataCoreParams())->m_subsumptionCallbackTrigger)
		{
			m_legacyEventSystem.LinkEventDispatcher(pVendor->GetLegacyEventSystem()->GetEventDispatcher());
		}

		const char* componentName = gEnv->pEntityComponentSystem->GetComponentName(GetUniqueComponentId());
		m_legacyEventSystem.GetEventSystem().CheckEventHandler(componentName);
		m_legacyEventSystem.GetEventSystem().RegisterCB<CEntityComponentUIBindingsSubsumption, SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent>(
			this,
			&CEntityComponentUIBindingsSubsumption::TriggerSubsumptionBroadcastEvent,
			componentName);
	}
}

void CEntityComponentUIBindingsSubsumption::Done()
{
	if (static_cast<const SUIBindingsSubsumptionComponentParams*>(GetDataCoreParams())->m_subsumptionCallbackTrigger)
	{
		TComponentPtr<const IEntityComponentUIBindingsVendor> pVendor = IComponent::GetComponent<const IEntityComponentUIBindingsVendor>(m_pEntityPtr);
		if (pVendor)
		{
			m_legacyEventSystem.UnlinkEventDispatcher(pVendor->GetLegacyEventSystem()->GetEventDispatcher());
		}
	}

	for (IBindingsTrigger* pTrigger : m_triggers)
	{
		delete pTrigger;
	}
	m_triggers.clear();
}

void CEntityComponentUIBindingsSubsumption::TriggerSubsumptionBroadcastEvent(const SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent& params)
{
	const IEntityPtr pClientActor = gEnv->pGame->GetClientActor();
	m_rmAuthoritySubsumptionBroadcastEvent(params.eventName, pClientActor, params.eventRange);
}

void CEntityComponentUIBindingsSubsumption::RmAuthoritySubsumptionBroadcastEvent(const CryStringT<char>& eventName, IEntityPtr pUserPtr, float eventRange)
{
	Subsumption::ISubsumptionManager* pSubsumption = gEnv->pCIGAI->GetISubsumptionManager();
	Subsumption::IEventDispatcher* pDispatcher = pSubsumption->GetIEventDispatcher();
	const std::shared_ptr<const Subsumption::EventHandler> pEventHandler = pDispatcher->CreateEventHandler(CStringHash(eventName.c_str()), pUserPtr.GetId(), false);

	AI_EvtControl_SendSubsumptionEventInRange eventInRange;
	eventInRange.m_pCallstack = nullptr;
	eventInRange.pEventHandler = pEventHandler;
	eventInRange.zoneId = pUserPtr->GetZoneId();
	eventInRange.zonePosition = pUserPtr->GetZonePos(EZS_Zone, 0, false).t;
	eventInRange.range = eventRange;
	eventInRange.eventReceiverFilter = CigFunction<bool(IEntityPtr)>();

	pDispatcher->GetEventSystem().QueueEvent(eventInRange);
}

void CEntityComponentUIBindingsSubsumption::RmAuthoritySubsumptionCallbackEvent(const CryStringT<char>& interactionName)
{
	SCEvtNotify_BuildingBlocksSubsumptionTrigger rEvent;
	rEvent.m_interactionName = interactionName.c_str();
	rEvent.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
	m_legacyEventSystem.GetEventDispatcher().QueueEvent(rEvent);
}

const char* SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent::GetPrefix()
{
	return "SubsumptionBroadcastEvent";
}

const char* SCEvtControl_BuildingBlocksTriggerSubsumptionCallback::GetURLName()
{
	return "SubsumptionCallback";
}

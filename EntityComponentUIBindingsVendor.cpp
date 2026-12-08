#include "StdAfx.h"
#include "EntityComponentUIBindingsVendor.h"

#include "CIGUICVars.h"
#include <Bindings/IBindingsAddressedObject.h>
#include <Bindings/IBindingsTrigger.h>
#include <Bindings/IBindingsVariable.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryFixedString.h>
#include <CryCore/Containers/CryPath.h>
#include <CryCore/Serialization/SerializedJson.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryString/StringUtils.h>
#include <CrySystem/ICryPak.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <jansson.h>
#include <map>

namespace
{
	struct SDebugGUI_WriteVariable
	{
		IBindingsVariable* m_pVariable = nullptr;
		bool m_hasParent = false;
		std::vector<CryStringT<char>> m_memberNames;
	};

	const char* DebugGUI_GetNameFromVariantType(EBindingsVariantType variantType)
	{
		switch (variantType)
		{
		case eBVT_Boolean:
			return "Boolean";
		case eBVT_Integer:
			return "Integer";
		case eBVT_Number:
			return "Number";
		case eBVT_String:
			return "String";
		case eBVT_Localization:
			return "Localization";
		case eBVT_Color:
			return "Color";
		default:
			return "None";
		}
	}

	CryStackStringT<char, 512> DebugGUI_BuildContentFilename(const char* pFilename, const char* pExt)
	{
		CryStackStringT<char, 512> result;
		if (pFilename == nullptr || *pFilename == '\0' || pExt == nullptr || *pExt == '\0')
		{
			return result;
		}

		CryStackStringT<char, 512> filename("Scripts/Entities/Bindings");
		filename += "/";
		CryStackStringT<char, 512> baseFilename(pFilename);
		PathUtil::RemoveExtension(baseFilename);
		if (*pExt != '\0' && *pExt != '.')
		{
			baseFilename += ".";
		}
		baseFilename += pExt;
		filename += baseFilename;

		char fullPathBuf[2048];
		result = gEnv->pCryPak->AdjustFileName(filename.c_str(), fullPathBuf, 0x200000);
		return result;
	}

	void DebugGUI_WriteJson(
		CSerializedJson& rJson,
		const std::map<CryStringT<char>, SDebugGUI_WriteVariable>& allObjects,
		const std::vector<CryStringT<char>>& rMemberNames,
		const char* pParentName)
	{
		for (const CryStringT<char>& memberName : rMemberNames)
		{
			const std::map<CryStringT<char>, SDebugGUI_WriteVariable>::const_iterator it = allObjects.find(memberName);
			if (it == allObjects.end())
			{
				continue;
			}

			const char* pShortName = memberName.c_str();
			if (*pParentName != '\0')
			{
				pShortName += strlen(pParentName) + 1;
			}

			IBindingsVariable* pVar = it->second.m_pVariable;
			const bool isArray = (pVar != nullptr && pVar->GetMemberIndexMethod() == IBindingsVariable::EMemberIndexMethod::eMIM_Index);
			if (isArray)
			{
				rJson.WriteArrayBegin(pShortName);
			}
			else
			{
				rJson.WriteObjectBegin(pShortName);
			}

			if (!it->second.m_memberNames.empty())
			{
				DebugGUI_WriteJson(rJson, allObjects, it->second.m_memberNames, memberName.c_str());
			}

			if (isArray)
			{
				rJson.WriteArrayEnd();
				continue;
			}

			if (pVar != nullptr)
			{
				const unsigned short flags = pVar->GetTransformFlags();
				if (flags != 0)
				{
					if ((flags & 0x20) != 0)
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_WARNING,
							"[Bindings] %s : Writing '%s', type not supported",
							"DebugGUI_WriteJson",
							pVar->GetURL().GetDebugName().c_str());
						rJson.WriteObjectEnd();
						continue;
					}
					if ((flags & 0x10) != 0)
					{
						CryStringT<char> utfName;
						CryStringUtils::WStrToUTF8(pVar->AsLocalization().c_str(), utfName);
						rJson.WriteString("type", DebugGUI_GetNameFromVariantType(eBVT_Localization));
						rJson.WriteString("value", utfName.c_str());
						rJson.WriteObjectEnd();
						continue;
					}
					if ((flags & 8) != 0)
					{
						rJson.WriteString("type", DebugGUI_GetNameFromVariantType(eBVT_String));
						rJson.WriteString("value", pVar->AsString().c_str());
						rJson.WriteObjectEnd();
						continue;
					}
					if ((flags & 4) != 0)
					{
						CryStackStringT<char, 512> str;
						str.Format("%f", static_cast<double>(pVar->AsNumber()));
						rJson.WriteString("type", DebugGUI_GetNameFromVariantType(eBVT_Number));
						rJson.WriteString("value", str);
						rJson.WriteObjectEnd();
						continue;
					}
					if ((flags & 2) != 0)
					{
						CryStackStringT<char, 512> str;
						str.Format("%lld", pVar->AsInteger());
						rJson.WriteString("type", DebugGUI_GetNameFromVariantType(eBVT_Integer));
						rJson.WriteString("value", str);
						rJson.WriteObjectEnd();
						continue;
					}
					if ((flags & 1) != 0)
					{
						CryStackStringT<char, 512> str(pVar->AsBoolean() ? "1" : "0");
						rJson.WriteString("type", DebugGUI_GetNameFromVariantType(eBVT_Boolean));
						rJson.WriteString("value", str);
						rJson.WriteObjectEnd();
						continue;
					}
				}
			}

			rJson.WriteObjectEnd();
		}
	}
}

struct SEntityComponentUIBindingsVendorParams : public SDataCoreComponentParams
{
	DCString m_namespace;

	static const char* TypeName()
	{
		return "UIBindingsVendorEntityComponentParams";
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
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIBindingsVendor");
	}
};

class EntityComponentUIBindingsVendorAutoRegComponent : public SAutoRegisterDataCoreComponent
{
public:
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIBindingsVendor> _creator(
			18u,
			gEnv->pCigProfile->FetchScopeHandle("CreateComponent (%s)", "EntityComponentUIBindingsVendor"),
			gEnv->pCigProfile->FetchScopeHandle("ConstructComponent (%s)", "EntityComponentUIBindingsVendor"),
			gEnv->pCigProfile->FetchScopeHandle("DestructComponent (%s)", "EntityComponentUIBindingsVendor"));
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
		static SRecordCreator<SEntityComponentUIBindingsVendorParams> creator;
		static SDataCoreFieldDesc defs[1] = {
			{ "namespace", offsetof(SEntityComponentUIBindingsVendorParams, m_namespace), sizeof(DCString), eDCT_String, false }
		};
		pDataCore->RegisterStruct(
			"UIBindingsVendorEntityComponentParams",
			&creator,
			defs,
			1u,
			"DataForgeComponentParams",
			false,
			sizeof(SEntityComponentUIBindingsVendorParams));
	}
};

static EntityComponentUIBindingsVendorAutoRegComponent g__EntityComponentUIBindingsVendorAutoRegComponent;

CEntityComponentUIBindingsVendor::CRegistry::CRegistry(CEntityComponentUIBindingsVendor& rVendor)
	: m_accessThreadId(0)
	, m_rVendor(&rVendor)
{
}

CEntityComponentUIBindingsVendor::CEntityComponentUIBindingsVendor()
{
	m_registryPtr = std::make_shared<CRegistry>(*this);
}

void CEntityComponentUIBindingsVendor::Initialize()
{
	if (GetDataCoreParams() != nullptr)
	{
		const SEntityComponentUIBindingsVendorParams* pParams = static_cast<const SEntityComponentUIBindingsVendorParams*>(GetDataCoreParams());
		m_namespaceURL = CBindingsURL(pParams->m_namespace.c_str());
	}
}

void CEntityComponentUIBindingsVendor::PostInitialize()
{
	m_evtUpdatedVars.m_vendorPtr = m_pEntityPtr;
	IEntity* pEntity = m_pEntityPtr ? m_pEntityPtr.get() : nullptr;
	for (SEntityLink* pLink = pEntity->GetEntityLinks(); pLink != nullptr; pLink = pLink->next)
	{
		OnEntityLink(pLink);
	}
}

void CEntityComponentUIBindingsVendor::Done()
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);

	for (std::pair<const unsigned int, IBindingsVariable*>& entry : m_registryPtr->m_variables)
	{
		if (entry.second != nullptr)
		{
			entry.second->ClearRegistration(false);
		}
	}
	m_registryPtr->m_variables.clear();

	for (std::pair<const unsigned int, IBindingsTrigger*>& entry : m_registryPtr->m_triggers)
	{
		if (entry.second != nullptr)
		{
			entry.second->ClearRegistration(false);
		}
	}
	m_registryPtr->m_triggers.clear();
}

uint64 CEntityComponentUIBindingsVendor::GetEventSubscriptions() const
{
	return BIT64(ENTITY_EVENT_LINK) | BIT64(ENTITY_EVENT_DELINK);
}

void CEntityComponentUIBindingsVendor::ProcessEvent(SEntityEvent& entEvent)
{
	if (entEvent.event == ENTITY_EVENT_LINK)
	{
		if (const SEntityLink* pLink = reinterpret_cast<const SEntityLink*>(entEvent.nParam[0]))
		{
			OnEntityLink(pLink);
		}
	}
	else if (entEvent.event == ENTITY_EVENT_DELINK)
	{
		if (const SEntityLink* pLink = reinterpret_cast<const SEntityLink*>(entEvent.nParam[0]))
		{
			OnEntityDelink(pLink);
		}
	}
}

void CEntityComponentUIBindingsVendor::RegisterWithExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		IDebugGuiUser_Bindings* pDebugGui = static_cast<IDebugGuiUser_Bindings*>(gEnv->pDevTools->GetDebugGuiUser(EDebugGuiUser::CIGUI_Bindings));
		if (pDebugGui != nullptr)
		{
			pDebugGui->RegisterVendor(GetComponentPtr());
		}
	}
}

void CEntityComponentUIBindingsVendor::UnregisterFromExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		IDebugGuiUser_Bindings* pDebugGui = static_cast<IDebugGuiUser_Bindings*>(gEnv->pDevTools->GetDebugGuiUser(EDebugGuiUser::CIGUI_Bindings));
		if (pDebugGui != nullptr)
		{
			pDebugGui->UnregisterVendor(GetComponentPtr());
		}
	}
}

IBindingsVariable* CEntityComponentUIBindingsVendor::InternalFind(unsigned int variableID)
{
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	const cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator spoofIt = m_spoofVariables.find(variableID);
	if (spoofIt != m_spoofVariables.end())
	{
		return &spoofIt->second.first;
	}

	const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator varIt = m_registryPtr->m_variables.find(variableID);
	if (varIt != m_registryPtr->m_variables.end())
	{
		return varIt->second;
	}

	return nullptr;
}

const IBindingsVariable* CEntityComponentUIBindingsVendor::Find(unsigned int variableID) const
{
	CryAutoReadLock<CIGRWLock> lock(m_lock);

	const cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator spoofIt = m_spoofVariables.find(variableID);
	if (spoofIt != m_spoofVariables.end())
	{
		return &spoofIt->second.first;
	}

	const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator varIt = m_registryPtr->m_variables.find(variableID);
	if (varIt != m_registryPtr->m_variables.end())
	{
		return varIt->second;
	}

	return nullptr;
}

const IBindingsVariable* CEntityComponentUIBindingsVendor::Find(const CBindingsURL& rVariableURL) const
{
	return Find(rVariableURL.GetID());
}

TComponentPtr<const IComponent> CEntityComponentUIBindingsVendor::GetVariableTarget(unsigned int variableID) const
{
	if (variableID != 0)
	{
		CryAutoReadLock<CIGRWLock> lock(m_lock);
		const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator varIt = m_registryPtr->m_variables.find(variableID);
		if (varIt != m_registryPtr->m_variables.end() && varIt->second != nullptr)
		{
			return varIt->second->GetTargetObject();
		}
	}
	return TComponentPtr<const IComponent>();
}

bool CEntityComponentUIBindingsVendor::RequestTrigger(const CBindingsURL& rTriggerURL, IEntityPtr userPtr, const char* pParam) const
{
	CryAutoReadLock<CIGRWLock> lock(m_lock);
	const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsTrigger*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator triggerIt = m_registryPtr->m_triggers.find(rTriggerURL.GetID());
	if (triggerIt == m_registryPtr->m_triggers.end())
	{
		return false;
	}
	triggerIt->second->Call(userPtr, pParam);
	return true;
}

template <typename TModifyEvent>
bool CEntityComponentUIBindingsVendor::RequestModifyVariableInternal(const CBindingsURL& rVariableURL, TModifyEvent& rEvent) const
{
	CryAutoReadLock<CIGRWLock> lock(m_lock);
	const unsigned int variableID = rVariableURL.GetID();
	const TComponentPtr<const IComponent> pTarget = GetVariableTarget(variableID);
	if (!pTarget)
	{
		return false;
	}

	rEvent.m_id = variableID;

	if (pTarget->NeedLegacyEventHandler())
	{
		if (ILegacyEventSystem* pLegacyEventSystem = pTarget->GetLegacyEventSystem())
		{
			rEvent.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
			pLegacyEventSystem->GetEventSystem().QueueEvent(rEvent);
		}
	}

	rEvent.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
	gEnv->pEntitySystem->QueueEventToComponent(pTarget.get(), rEvent);
	return true;
}

bool CEntityComponentUIBindingsVendor::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, bool newVariable) const
{
	SCEvtControl_BindingsModifyBool evt;
	evt.m_pCallstack = nullptr;
	evt.m_value = newVariable;
	evt.m_userPtr = userPtr;
	evt.m_id = rVariableURL.GetID();
	return RequestModifyVariableInternal(rVariableURL, evt);
}

bool CEntityComponentUIBindingsVendor::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, int64 newVariable, bool isAbsolute) const
{
	SCEvtControl_BindingsModifyInt evt;
	evt.m_pCallstack = nullptr;
	evt.m_value = newVariable;
	evt.m_userPtr = userPtr;
	evt.m_id = rVariableURL.GetID();
	evt.m_isAbsolute = isAbsolute;
	return RequestModifyVariableInternal(rVariableURL, evt);
}

bool CEntityComponentUIBindingsVendor::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, float newVariable) const
{
	SCEvtControl_BindingsModifyFloat evt;
	evt.m_pCallstack = nullptr;
	evt.m_value = newVariable;
	evt.m_userPtr = userPtr;
	evt.m_id = rVariableURL.GetID();
	return RequestModifyVariableInternal(rVariableURL, evt);
}

bool CEntityComponentUIBindingsVendor::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CryStringT<char>& newVariable) const
{
	SCEvtControl_BindingsModifyString evt;
	evt.m_pCallstack = nullptr;
	evt.m_value = newVariable;
	evt.m_userPtr = userPtr;
	evt.m_id = rVariableURL.GetID();
	return RequestModifyVariableInternal(rVariableURL, evt);
}

bool CEntityComponentUIBindingsVendor::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CLocIdentifierHash& newVariable) const
{
	SCEvtControl_BindingsModifyLocString evt;
	evt.m_pCallstack = nullptr;
	evt.m_value = newVariable;
	evt.m_userPtr = userPtr;
	evt.m_id = rVariableURL.GetID();
	return RequestModifyVariableInternal(rVariableURL, evt);
}

bool CEntityComponentUIBindingsVendor::RequestModifyVariable(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const CLocString& newVariable) const
{
	SCEvtControl_BindingsModifyCLocString evt;
	evt.m_pCallstack = nullptr;
	evt.m_value = newVariable;
	evt.m_userPtr = userPtr;
	evt.m_id = rVariableURL.GetID();
	return RequestModifyVariableInternal(rVariableURL, evt);
}

void CEntityComponentUIBindingsVendor::RequestUpdate()
{
	if (m_dirtyVariables.empty() && m_zeroVariables.empty())
	{
		if (m_pEntityPtr && !m_pEntityPtr->IsGarbage())
		{
			IComponent::RequestSingleComponentUpdate(EComponentUpdate::EComponentUpdate_0);
		}
	}
}

void CEntityComponentUIBindingsVendor::SetDirty(unsigned int variableID)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	RequestUpdate();
	m_dirtyVariables.insert(variableID);
}

const CBindingsURL& CEntityComponentUIBindingsVendor::GetNamespace() const
{
	return m_namespaceURL;
}

void CEntityComponentUIBindingsVendor::RegisterObject(IBindingsAddressedObject& rBindingsObject, const char* pVariableName, const TComponentPtr<const IComponent>& targetPtr, unsigned short index)
{
	const CBindingsURL variableURL(m_namespaceURL, pVariableName);
	RegisterObjectRelative(rBindingsObject, variableURL, targetPtr, index);
}

void CEntityComponentUIBindingsVendor::RegisterObjectRelative(IBindingsAddressedObject& rBindingsObject, const CBindingsURL& rVariableURL, const TComponentPtr<const IComponent>& targetPtr, unsigned short index)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	rBindingsObject.Register(m_registryPtr, rVariableURL, targetPtr, index);
	CIG_ASSERT_MSG(
		g_pCIGUICVars->ui_bindings.breakpoint.register_id == 0 || rVariableURL.GetID() != g_pCIGUICVars->ui_bindings.breakpoint.register_id,
		"Debug breakpoint hit for [%d] @ [%s]",
		rVariableURL.GetID(),
		rVariableURL.GetDebugName().c_str());
}

void CEntityComponentUIBindingsVendor::UnregisterObject(IBindingsAddressedObject& rBindingsObject)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	rBindingsObject.Unregister();
}

void CEntityComponentUIBindingsVendor::UnregisterTrigger(IBindingsTrigger& rBindingsTrigger)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	UnregisterObject(rBindingsTrigger);
}

void CEntityComponentUIBindingsVendor::SetModifierTarget(IBindingsVariable& rBindingsVariable, const TComponentPtr<const IComponent>& targetPtr)
{
	rBindingsVariable.SetTargetObject(targetPtr);
}

void CEntityComponentUIBindingsVendor::VariableRegister(const IBindingsVariable& rBindingsVariable, const CBindingsURL& rVariableURL)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	if (!m_zeroVariables.empty())
	{
		m_zeroVariables.erase(rVariableURL.GetID());
	}
	if (rBindingsVariable.IsDefined())
	{
		RequestUpdate();
		m_dirtyVariables.insert(rVariableURL.GetID());
	}
}

void CEntityComponentUIBindingsVendor::VariableUnregister(const IBindingsVariable& rBindingsVariable)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	RequestUpdate();
	m_zeroVariables.insert(rBindingsVariable.GetID());
	if (!m_dirtyVariables.empty())
	{
		m_dirtyVariables.erase(rBindingsVariable.GetID());
	}
}

void CEntityComponentUIBindingsVendor::CRegistry::RegisterObjectRelative(IBindingsAddressedObject& rBindingsObject, const CBindingsURL& rVariableURL, const TComponentPtr<const IComponent>& targetPtr, unsigned short index)
{
	m_rVendor->RegisterObjectRelative(rBindingsObject, rVariableURL, targetPtr, index);
}

void CEntityComponentUIBindingsVendor::CRegistry::UnregisterObject(IBindingsAddressedObject& rBindingsObject)
{
	m_rVendor->UnregisterObject(rBindingsObject);
}

void CEntityComponentUIBindingsVendor::CRegistry::SetDirty(unsigned int variableID)
{
	m_rVendor->SetDirty(variableID);
}

bool CEntityComponentUIBindingsVendor::CRegistry::InsertVariable(IBindingsVariable& rBindingsVariable, const CBindingsURL& rVariableURL)
{
	if (rVariableURL.GetID() == 0)
	{
		CIG_ASSERT_MSG(false, "[Bindings] '%s' - Attempting to register a Variable with an invalid address", "CEntityComponentUIBindingsVendor::CRegistry::InsertVariable");
		return false;
	}

	{
		CryAutoWriteLock<CIGRWLock> lock(m_lock);
		const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator varIt = m_variables.find(rVariableURL.GetID());
		if (varIt != m_variables.end())
		{
			if (varIt->second == &rBindingsVariable)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[Bindings] '%s' - '%s' Variable already registered",
					"CEntityComponentUIBindingsVendor::CRegistry::InsertVariable",
					rVariableURL.GetDebugName().c_str());
			}
			else if (m_rVendor->m_pEntityPtr)
			{
				CIG_DATA_ASSERT_MSG(
					m_rVendor->m_pEntityPtr->GetName(),
					EDevTeam::UI,
					false,
					"[Bindings] '%s' - Attempting to register Variable '%s' and address is already in use. Entity has been setup incorrectly (%s)",
					"CEntityComponentUIBindingsVendor::CRegistry::InsertVariable",
					rVariableURL.GetDebugName().c_str(),
					m_rVendor->m_pEntityPtr->GetEntityTextDescription().c_str());
			}
			else
			{
				CIG_DATA_ASSERT_MSG(
					"<UNKOWN>",
					EDevTeam::UI,
					false,
					"[Bindings] '%s' - Attempting to register Variable '%s' and address is already in use. Entity has been setup incorrectly but is currently invalid",
					"CEntityComponentUIBindingsVendor::CRegistry::InsertVariable",
					rVariableURL.GetDebugName().c_str());
			}
			return false;
		}

		m_variables[rVariableURL.GetID()] = &rBindingsVariable;
	}

	m_rVendor->VariableRegister(rBindingsVariable, rVariableURL);
	return true;
}

void CEntityComponentUIBindingsVendor::CRegistry::RemoveVariable(IBindingsVariable& rBindingsVariable)
{
	if (rBindingsVariable.GetURL().GetID() == CBindingsURL::INVALID_ID)
	{
		CIG_ASSERT_MSG(false, "[Bindings] '%s' - Attempting to unregister a Variable with an invalid address", "CEntityComponentUIBindingsVendor::CRegistry::RemoveVariable");
		return;
	}

	{
		CryAutoWriteLock<CIGRWLock> lock(m_lock);
		const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator varIt = m_variables.find(rBindingsVariable.GetID());
		if (varIt == m_variables.end())
		{
			CIG_ASSERT_MSG(
				false,
				"[Bindings] : '%s' - '%s' Variable is not registered to this Vendor",
				"CEntityComponentUIBindingsVendor::CRegistry::RemoveVariable",
				rBindingsVariable.GetURL().GetDebugName().c_str());
			return;
		}

		m_variables.erase(varIt);
	}

	m_rVendor->VariableUnregister(rBindingsVariable);
}

bool CEntityComponentUIBindingsVendor::CRegistry::InsertTrigger(IBindingsTrigger& rBindingsTrigger, const CBindingsURL& rVariableURL)
{
	if (rVariableURL.GetID() == CBindingsURL::INVALID_ID)
	{
		CIG_ASSERT_MSG(false, "[Bindings] '%s' - Attempting to register a Trigger with an invalid address", "CEntityComponentUIBindingsVendor::CRegistry::InsertTrigger");
		return false;
	}

	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsTrigger*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator triggerIt = m_triggers.find(rVariableURL.GetID());
	if (triggerIt == m_triggers.end())
	{
		m_triggers[rVariableURL.GetID()] = &rBindingsTrigger;
		return true;
	}

	if (triggerIt->second == &rBindingsTrigger)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] '%s' - '%s' Trigger already registered",
			"CEntityComponentUIBindingsVendor::CRegistry::InsertTrigger",
			rVariableURL.GetDebugName().c_str());
	}
	else if (m_rVendor->m_pEntityPtr)
	{
		CIG_DATA_ASSERT_MSG(
			m_rVendor->m_pEntityPtr->GetName(),
			EDevTeam::UI,
			false,
			"[Bindings] '%s' - Attempting to register Trigger '%s' and address is already in use. Entity has been setup incorrectly (%s)",
			"CEntityComponentUIBindingsVendor::CRegistry::InsertTrigger",
			rVariableURL.GetDebugName().c_str(),
			m_rVendor->m_pEntityPtr->GetEntityTextDescription().c_str());
	}
	else
	{
		CIG_DATA_ASSERT_MSG(
			"<UNKOWN>",
			EDevTeam::UI,
			false,
			"[Bindings] '%s' - Attempting to register Trigger '%s' and address is already in use. Entity has been setup incorrectly but is currently invalid",
			"CEntityComponentUIBindingsVendor::CRegistry::InsertTrigger",
			rVariableURL.GetDebugName().c_str());
	}
	return false;
}

void CEntityComponentUIBindingsVendor::CRegistry::RemoveTrigger(IBindingsTrigger& rBindingsTrigger)
{
	if (rBindingsTrigger.GetURL().GetID() == CBindingsURL::INVALID_ID)
	{
		CIG_ASSERT_MSG(false, "[Bindings] '%s' - Attempting to unregister a Trigger with an invalid address", "CEntityComponentUIBindingsVendor::CRegistry::RemoveTrigger");
		return;
	}

	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsTrigger*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator triggerIt = m_triggers.find(rBindingsTrigger.GetID());
	if (triggerIt == m_triggers.end())
	{
		CIG_ASSERT_MSG(
			false,
			"[Bindings] : '%s' - '%s' Trigger is not registered to this Vendor",
			"CEntityComponentUIBindingsVendor::CRegistry::RemoveTrigger",
			rBindingsTrigger.GetURL().GetDebugName().c_str());
		return;
	}

	rBindingsTrigger.ClearRegistration(true);
	m_triggers.erase(triggerIt);
}

void CEntityComponentUIBindingsVendor::CRegistry::CheckAccess(const CBindingsURL& rURL) const
{
	if (m_accessThreadId != 0)
	{
		CIG_ASSERT_MSG(false, "[Bindings] Access is locked when writing to '%s'", rURL.GetDebugName().c_str());
	}
}

void CEntityComponentUIBindingsVendor::PreRenderUpdate(const SEntityUpdateContext& ctx)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	m_registryPtr->m_accessThreadId = CryGetCurrentThreadId();
	m_debugGUI.m_lastUpdateID = gEnv->_real_nMainFrameID;
	m_debugGUI.m_updateTicks = __rdtsc();

	if (!m_dirtyVariables.empty())
	{
		m_evtUpdatedVars.m_variables.clear();
		m_evtUpdatedVars.m_variables.reserve(m_dirtyVariables.size());

		for (const unsigned int variableID : m_dirtyVariables)
		{
			IBindingsVariable* pVar = InternalFind(variableID);
			if (pVar != nullptr)
			{
				if (pVar->HasChanged())
				{
					m_evtUpdatedVars.m_variables.push_back(variableID);
					if (pVar->GetTimestampType() != ITimer::ETIMER_LAST)
					{
						const CTimeValue currentTime = *gEnv->pTimer->GetFrameStartTime(pVar->GetTimestampType());
						pVar->SetServerTimeChanged(currentTime);
					}
				}
				pVar->ClearDirty();
			}
			else
			{
				CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[Bindings] Variable 0x%x marked dirty but not registered", variableID);
			}
		}

		m_dirtyVariables.clear();

		if (!m_evtUpdatedVars.m_variables.empty())
		{
			m_evtUpdatedVars.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
			m_legacyEventSystem.GetEventSystem().QueueEvent(m_evtUpdatedVars);
			m_evtUpdatedVars.m_variables.clear();
		}
	}

	if (!m_zeroVariables.empty())
	{
		m_evtUnregisteredVars.m_variables.reserve(m_zeroVariables.size());
		for (const unsigned int variableID : m_zeroVariables)
		{
			m_evtUnregisteredVars.m_variables.push_back(variableID);
		}
		m_zeroVariables.clear();

		if (!m_evtUnregisteredVars.m_variables.empty())
		{
			m_evtUnregisteredVars.m_pCallstack = gEnv->pEntitySystem->StoreEventCallstack();
			m_legacyEventSystem.GetEventSystem().QueueEvent(m_evtUnregisteredVars);
			m_evtUnregisteredVars.m_variables.clear();
		}
	}

	m_registryPtr->m_accessThreadId = 0;
	m_debugGUI.m_updateTicks = __rdtsc() - m_debugGUI.m_updateTicks;
}

void CEntityComponentUIBindingsVendor::OnEntityLink(const SEntityLink* pLink)
{
	if (pLink->pLinkEntity)
	{
		TComponentPtr<IEntityComponentUIBindingsConsumer> pConsumer = pLink->pLinkEntity->GetComponent<IEntityComponentUIBindingsConsumer>();
		if (pConsumer)
		{
			SCEvtControl_BindingsLinkVendor evt(m_pEntityPtr);
			gEnv->pEntitySystem->QueueEventToComponent(pConsumer.get(), evt);
			if (pLink->name.compareNoCase("ratio_controller") == 0)
			{
				pConsumer->SetRatioController(true);
			}
		}
	}
}

void CEntityComponentUIBindingsVendor::OnEntityDelink(const SEntityLink* pLink)
{
	if (pLink->pLinkEntity)
	{
		TComponentPtr<IEntityComponentUIBindingsConsumer> pConsumer = pLink->pLinkEntity->GetComponent<IEntityComponentUIBindingsConsumer>();
		if (pConsumer)
		{
			SCEvtControl_BindingsUnlinkVendor evt(m_pEntityPtr);
			gEnv->pEntitySystem->QueueEventToComponent(pConsumer.get(), evt);
			if (pLink->name.compareNoCase("ratio_controller") == 0)
			{
				pConsumer->SetRatioController(false);
			}
		}
	}
}

IEntityComponentUIBindingsVendor::SDebugGUI_Stats CEntityComponentUIBindingsVendor::DebugGUI_GetStats() const
{
	const uint64 updateTicks = (m_debugGUI.m_lastUpdateID == (gEnv->_real_nMainFrameID - 1)) ? m_debugGUI.m_updateTicks : 0;
	return IEntityComponentUIBindingsVendor::SDebugGUI_Stats(
		m_registryPtr->m_variables.size(),
		m_registryPtr->m_triggers.size(),
		m_spoofVariables.size(),
		updateTicks,
		m_debugGUI.m_lastUpdateID);
}

void CEntityComponentUIBindingsVendor::ForEachRegisteredVariable(const CigFunction<void(const IBindingsVariable*)>& cb) const
{
	for (const std::pair<const unsigned int, IBindingsVariable*>& entry : m_registryPtr->m_variables)
	{
		cb(entry.second);
	}
}

void CEntityComponentUIBindingsVendor::DebugGUI_ForEachRegisteredTrigger(const CigFunction<void(const IBindingsTrigger*)>& cb) const
{
	for (const std::pair<const unsigned int, IBindingsTrigger*>& entry : m_registryPtr->m_triggers)
	{
		cb(entry.second);
	}
}

void CEntityComponentUIBindingsVendor::DebugGUI_ForEachSpoofedVariable(const CigFunction<void(const IBindingsVariable*, int)>& cb) const
{
	for (const std::pair<const unsigned int, std::pair<SBindingsSpoofedVariable, int>>& entry : m_spoofVariables)
	{
		cb(&entry.second.first, entry.second.second);
	}
}

void CEntityComponentUIBindingsVendor::DebugGUI_SaveContents(const char* pFilename) const
{
	std::map<CryStringT<char>, SDebugGUI_WriteVariable> allObjects;

	for (const std::pair<const unsigned int, IBindingsVariable*>& entry : m_registryPtr->m_variables)
	{
		IBindingsVariable* pVar = entry.second;
		if (pVar == nullptr)
		{
			continue;
		}
		pVar->GetTransformFlags();
		const CryStringT<char>& urlName = pVar->GetURL().GetDebugName();
		if (!urlName.empty())
		{
			allObjects[urlName].m_pVariable = pVar;
		}
	}

	for (std::pair<const CryStringT<char>, SDebugGUI_WriteVariable>& entry : allObjects)
	{
		IBindingsVariable* pVar = entry.second.m_pVariable;
		if (pVar != nullptr && pVar->GetNumberOfMembers() != 0)
		{
			const CryStringT<char>& parentName = entry.first;
			pVar->VisitMembers(
				pVar->GetURL(),
				[&allObjects, &parentName](const IBindingsVariable& rMember, const CBindingsURL& rMemberURL, const char* pAnnotation)
				{
					const CryStringT<char>& memberName = rMemberURL.GetDebugName();
					SDebugGUI_WriteVariable& childEntry = allObjects[memberName];
					childEntry.m_pVariable = const_cast<IBindingsVariable*>(&rMember);
					childEntry.m_hasParent = true;
					allObjects[parentName].m_memberNames.push_back(memberName);
				});
		}
	}

	std::vector<CryStringT<char>> rootContent;
	for (const std::pair<const CryStringT<char>, SDebugGUI_WriteVariable>& entry : allObjects)
	{
		if (entry.second.m_pVariable != nullptr && !entry.second.m_hasParent)
		{
			rootContent.push_back(entry.first);
		}
	}

	std::sort(
		rootContent.begin(),
		rootContent.end(),
		[&allObjects](const CryStringT<char>& lhs, const CryStringT<char>& rhs)
		{
			const unsigned int lhsID = allObjects.at(lhs).m_pVariable->GetID();
			const unsigned int rhsID = allObjects.at(rhs).m_pVariable->GetID();
			if (lhsID != rhsID)
			{
				return lhsID < rhsID;
			}
			return lhs < rhs;
		});

	CSerializedJson jsonSerializer;
	DebugGUI_WriteJson(jsonSerializer, allObjects, rootContent, "");

	const CryStackStringT<char, 512> jsonFilename = DebugGUI_BuildContentFilename(pFilename, "json");
	FILE* pFile = gEnv->pCryPak->FOpen(jsonFilename.c_str(), "wt");
	if (pFile != nullptr)
	{
		const CRefCountedJsonPtr rootPtr = jsonSerializer.GetRoot();
		char* pDumped = json_dumps(rootPtr.GetRoot(), 258);
		if (pDumped != nullptr)
		{
			gEnv->pCryPak->FWrite(pDumped, 1u, strlen(pDumped), pFile);
			gEnv->pCryPak->FClose(pFile);
			gMemoryFunctions.pFreeFunc(pDumped, __G_CURRENT_ENGINE_MODULE__);
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[Bindings] Unable to open file '%s' for writing", jsonFilename.c_str());
	}
}

void CEntityComponentUIBindingsVendor::DebugGUI_ReadJson(json_t* pRoot, const CBindingsURL& rNamespace)
{
	m_debugGUI.m_spoofedContent.reserve(m_debugGUI.m_spoofedContent.size() + json_object_size(pRoot));

	for (void* pIter = json_object_iter(pRoot); pIter != nullptr; pIter = json_object_iter_next(pRoot, pIter))
	{
		const char* pKey = json_object_iter_key(pIter);
		json_t* pVal = json_object_iter_value(pIter);
		if (pKey == nullptr || pVal == nullptr)
		{
			break;
		}

		const CBindingsURL variableURL(rNamespace, pKey);
		const json_t* pType = json_object_get(pVal, "type");
		if (pType != nullptr)
		{
			const json_t* pValue = json_object_get(pVal, "value");
			if (pType->type == JSON_STRING && pValue != nullptr && pValue->type == JSON_STRING)
			{
				const char* pValueStr = json_string_value(pValue);
				const char* pTypeStr = json_string_value(pType);
				RetainSpoofVariable(variableURL);
				m_debugGUI.m_spoofedContent.push_back(variableURL);

				EBindingsVariantType variantType = eBVT_None;
				if (pTypeStr != nullptr && *pTypeStr != '\0')
				{
					for (int typeIdx = eBVT_Boolean; typeIdx <= eBVT_Color; ++typeIdx)
					{
						const EBindingsVariantType candidateType = static_cast<EBindingsVariantType>(typeIdx);
						if (strcmp(DebugGUI_GetNameFromVariantType(candidateType), pTypeStr) == 0)
						{
							variantType = candidateType;
							break;
						}
					}
				}

				switch (variantType)
				{
				case eBVT_Boolean:
					ChangeSpoofVariable(variableURL, atoi(pValueStr) != 0, -1.0f);
					break;
				case eBVT_Integer:
					ChangeSpoofVariable(variableURL, static_cast<int64>(atoll(pValueStr)), -1.0f);
					break;
				case eBVT_Number:
				{
					CBindingsVariableFloat bvFloat;
					bvFloat = static_cast<float>(atof(pValueStr));
					ChangeSpoofValue(variableURL, bvFloat, -1.0f);
					break;
				}
				case eBVT_String:
				{
					const CryStringT<char> valueStr(pValueStr);
					CBindingsVariableString bvString;
					bvString = valueStr;
					ChangeSpoofValue(variableURL, bvString, -1.0f);
					break;
				}
				case eBVT_Localization:
				{
					const CLocTranslated locTranslated(pValueStr);
					const CLocString locString(locTranslated);
					CBindingsVariableLocalization bvLoc;
					bvLoc = locString;
					ChangeSpoofValue(variableURL, bvLoc, -1.0f);
					break;
				}
				default:
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_WARNING,
						"[Bindings] %s : Reading error for '%s', type %s is not supported",
						"CEntityComponentUIBindingsVendor::DebugGUI_ReadJson",
						variableURL.GetDebugName().c_str(),
						pTypeStr);
					break;
				}
			}
		}

		if (pVal->type == JSON_OBJECT)
		{
			DebugGUI_ReadJson(pVal, variableURL);
		}
		else if (pVal->type == JSON_ARRAY)
		{
			const size_t arraySize = json_array_size(pVal);
			m_debugGUI.m_spoofedContent.reserve(m_debugGUI.m_spoofedContent.size() + arraySize + 1);
			RetainSpoofVariable(variableURL);
			m_debugGUI.m_spoofedContent.push_back(variableURL);
			ChangeSpoofVariable(variableURL, static_cast<int64>(arraySize), -1.0f);

			if (arraySize != 0)
			{
				const unsigned int variableID = variableURL.GetID();
				const cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator it = m_spoofVariables.find(variableID);
				if (it != m_spoofVariables.end())
				{
					it->second.first.m_arrayMembers.reserve(arraySize);
					it->second.first.m_vendorPtr = IComponent::GetComponent<IEntityComponentUIBindingsVendor>(m_pEntityPtr);
				}

				CryStackStringT<char, 512> annotationName;
				for (size_t idx = 0; idx < json_array_size(pVal); ++idx)
				{
					json_t* pElement = json_array_get(pVal, idx);
					if (pElement == nullptr)
					{
						break;
					}
					annotationName.Format("[%04llu]", idx);
					const CBindingsURL arrayElement(variableURL, annotationName.c_str());
					if (pElement->type == JSON_OBJECT)
					{
						m_spoofVariables[variableID].first.m_arrayMembers.push_back(arrayElement);
						RetainSpoofVariable(arrayElement);
						ChangeSpoofVariable(arrayElement, true, -1.0f);
						m_debugGUI.m_spoofedContent.push_back(arrayElement);
						DebugGUI_ReadJson(pElement, arrayElement);
					}
				}
			}
		}
	}
}

void CEntityComponentUIBindingsVendor::DebugGUI_LoadContents(const char* pFilename)
{
	DebugGUI_ReleaseContents();
	const CryStackStringT<char, 512> jsonFilename = DebugGUI_BuildContentFilename(pFilename, "json");
	if (!jsonFilename.empty())
	{
		FILE* pFile = gEnv->pCryPak->FOpen(jsonFilename.c_str(), "rt");
		if (pFile != nullptr)
		{
			json_error_t error;
			json_t* pRoot = json_loadf(pFile, 0, &error);
			if (pRoot != nullptr)
			{
				const CBindingsURL urlNamespace;
				DebugGUI_ReadJson(pRoot, urlNamespace);
			}
			else
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_ERROR,
					"[Bindings] JSON Read Error --- Line: %d Column:%d Position:%d Source:%s Text:%s ---",
					error.line,
					error.column,
					error.position,
					error.source,
					error.text);
			}
			gEnv->pCryPak->FClose(pFile);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_ERROR,
				"[Bindings] JSON Read Error --- Unable to open file '%s' for reading",
				jsonFilename.c_str());
		}
	}
}

void CEntityComponentUIBindingsVendor::DebugGUI_ReleaseContents()
{
	for (const CBindingsURL& rUrl : m_debugGUI.m_spoofedContent)
	{
		ReleaseSpoofVariable(rUrl);
	}
	m_debugGUI.m_spoofedContent.clear();
}

void CEntityComponentUIBindingsVendor::RetainSpoofVariable(const CBindingsURL& rVariableURL)
{
	if (rVariableURL.GetID() != CBindingsURL::INVALID_ID)
	{
		CryAutoWriteLock<CIGRWLock> lock(m_lock);
		const unsigned int varId = rVariableURL.GetID();
		const cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator spoofIt = m_spoofVariables.find(varId);
		if (spoofIt == m_spoofVariables.end())
		{
			const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator registeredVarIt = m_registryPtr->m_variables.find(varId);
			std::pair<SBindingsSpoofedVariable, int>& rEntry = m_spoofVariables[varId];
			rEntry.second = 1;
			if (registeredVarIt != m_registryPtr->m_variables.end())
			{
				rEntry.first.Update(*registeredVarIt->second);
			}
			rEntry.first.SetURL(rVariableURL);
		}
		else
		{
			++spoofIt->second.second;
		}
	}
}

bool CEntityComponentUIBindingsVendor::ChangeSpoofVariable(const CBindingsURL& rVariableURL, bool newValue, float trackViewTimestamp)
{
	CBindingsVariableBool newVal;
	newVal = newValue;
	return ChangeSpoofValue(rVariableURL, newVal, trackViewTimestamp);
}

bool CEntityComponentUIBindingsVendor::ChangeSpoofVariable(const CBindingsURL& rVariableURL, int64 newValue, float trackViewTimestamp)
{
	CBindingsVariableInt newVal;
	newVal = newValue;
	return ChangeSpoofValue(rVariableURL, newVal, trackViewTimestamp);
}

bool CEntityComponentUIBindingsVendor::ChangeSpoofVariable(const CBindingsURL& rVariableURL, float newValue, float trackViewTimestamp)
{
	CBindingsVariableFloat newVal;
	newVal = newValue;
	return ChangeSpoofValue(rVariableURL, newVal, trackViewTimestamp);
}

bool CEntityComponentUIBindingsVendor::ChangeSpoofVariable(const CBindingsURL& rVariableURL, const CryStringT<char>& newValue, float trackViewTimestamp)
{
	CBindingsVariableString newVal;
	newVal = newValue;
	return ChangeSpoofValue(rVariableURL, newVal, trackViewTimestamp);
}

bool CEntityComponentUIBindingsVendor::ChangeSpoofVariable(const CBindingsURL& rVariableURL, const CLocString& newValue, float trackViewTimestamp)
{
	CBindingsVariableLocalization newVal;
	newVal = newValue;
	return ChangeSpoofValue(rVariableURL, newVal, trackViewTimestamp);
}

bool CEntityComponentUIBindingsVendor::ChangeSpoofValue(const CBindingsURL& rVariableURL, const IBindingsVariable& newVal, float trackViewTimestamp)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	const unsigned int varId = rVariableURL.GetID();
	const cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator spoofVarIt = m_spoofVariables.find(varId);
	if (spoofVarIt == m_spoofVariables.end())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] Warning: Trying to change a spoof variable (%s) which has not yet been spoofed",
			rVariableURL.GetDebugName().c_str());
		return false;
	}

	SBindingsSpoofedVariable& rSpoofVar = spoofVarIt->second.first;
	if (rSpoofVar != SBindingsVariantBase(newVal))
	{
		rSpoofVar.Update(newVal);
		SetDirty(varId);
	}

	if (std::fabs(rSpoofVar.m_trackViewTimestamp - trackViewTimestamp) > FLT_EPSILON)
	{
		rSpoofVar.m_trackViewTimestamp = trackViewTimestamp;
		SetDirty(varId);
	}

	return true;
}

void CEntityComponentUIBindingsVendor::ReleaseSpoofVariable(const CBindingsURL& rVariableURL)
{
	CryAutoWriteLock<CIGRWLock> lock(m_lock);
	const unsigned int varId = rVariableURL.GetID();
	const cig::phmap_adapter::flat_hash_map<unsigned int, std::pair<SBindingsSpoofedVariable, int>, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::iterator spoofVarIt = m_spoofVariables.find(varId);
	if (spoofVarIt == m_spoofVariables.end())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[Bindings] Warning: Trying to release a spoof variable which has not yet been spoofed");
		return;
	}

	--spoofVarIt->second.second;
	if (spoofVarIt->second.second == 0)
	{
		const cig::phmap_adapter::flat_hash_map<unsigned int, IBindingsVariable*, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator>::const_iterator registeredVarIt = m_registryPtr->m_variables.find(varId);
		if (registeredVarIt != m_registryPtr->m_variables.end())
		{
			IBindingsVariable* pRegisteredVar = registeredVarIt->second;
			if (spoofVarIt->second.first != SBindingsVariantBase(*pRegisteredVar))
			{
				pRegisteredVar->SetDirty(true);
			}
		}
		m_spoofVariables.erase(spoofVarIt);
	}
	else
	{
		CIG_ASSERT_MSG(
			spoofVarIt->second.second > 0,
			"[Bindings] - Error - invalid Spoof Variable Counter (%d)",
			spoofVarIt->second.second);
	}
}

std::shared_ptr<IBindingsRegistry> CEntityComponentUIBindingsVendor::GetRegistryPtr()
{
	return m_registryPtr;
}

CTimeValue SBindingsSpoofedVariable::GetServerTimeChanged() const
{
	if (m_trackViewTimestamp == 0.0f)
	{
		return CTimeValue(Bindings_GetServerTime());
	}
	const int64 deltaTicks = static_cast<int64>(static_cast<double>(m_trackViewTimestamp) * 10000000.0);
	return CTimeValue(Bindings_GetServerTime() - deltaTicks);
}

bool SBindingsSpoofedVariable::Update(const IBindingsVariable& value)
{
	if (!SBindingsVariantBase::Update(value))
	{
		return false;
	}
	m_serverTimeChanged = CTimeValue(Bindings_GetServerTime());
	return true;
}

void SBindingsSpoofedVariable::VisitAddresses(const CigFunction<void(const CBindingsURL&)>& rVisitorCb) const
{
	if (m_vendorPtr)
	{
		for (const CBindingsURL& rMemberURL : m_arrayMembers)
		{
			rVisitorCb(rMemberURL);
		}
	}
}

void SBindingsSpoofedVariable::VisitMembers(const CBindingsURL& rParentURL, const CigFunction<void(const IBindingsVariable&, const CBindingsURL&, const char*)>& rVisitorCb) const
{
	if (m_vendorPtr)
	{
		size_t index = 0;
		CryStackStringT<char, 512> annotationName;
		for (const CBindingsURL& rMemberURL : m_arrayMembers)
		{
			if (const IBindingsVariable* pMemberVar = m_vendorPtr->Find(rMemberURL))
			{
				annotationName.Format("[%04llu]", index);
				rVisitorCb(*pMemberVar, rMemberURL, annotationName.c_str());
				++index;
			}
		}
	}
}

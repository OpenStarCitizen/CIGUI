#include "StdAfx.h"
#include "EntityComponentUserVariables.h"

#include "Defs/UserVariablesComponent_def.inl"
#include <CrySystem/ISystem.h>
#include <IMissionSystem.h>
#include <cstdlib>
#include <cstring>

const CLocString CUserVariable_LocStringData::GetResolvedString() const
{
	switch (m_type)
	{
	case LocString:
	{
		if (m_data.is<CLocString>())
		{
			return m_data.get<CLocString>();
		}
		break;
	}
	case SingleLocId:
	{
		if (m_data.is<CLocIdentifierHash>())
		{
			return CLocString(m_data.get<CLocIdentifierHash>());
		}
		break;
	}
	case LocIdList:
	{
		if (m_data.is<std::vector<CLocIdentifierHash>>())
		{
			const std::vector<CLocIdentifierHash>& locIds = m_data.get<std::vector<CLocIdentifierHash>>();
			CLocString output;
			for (const CLocIdentifierHash& id : locIds)
			{
				output += CLocTranslated("- ");
				output += CLocString(id);
				output += CLocString("\n");
			}
			return output;
		}
		break;
	}
	case LocIdWithMissionProperties:
	{
		if (gEnv != nullptr && gEnv->pMissionSystem != nullptr && m_data.is<SLocIdWithMissionProperties>())
		{
			const SLocIdWithMissionProperties& data = m_data.get<SLocIdWithMissionProperties>();
			const CLocString input(data.m_locId);
			CLocString locOutput;
			gEnv->pMissionSystem->ProcessExtendedText(
				locOutput,
				input,
				data.m_properties,
				data.m_extendedTextItemIndex,
				static_cast<EMissionTextContext::Enum>(8));
			return locOutput;
		}
		break;
	}
	default:
		break;
	}

	return CLocString::GetInvalid();
}

class CEntityComponentUserVariables_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		RegisterDataCoreStructure<SFloatUserVariableTask>(false);
		RegisterDataCoreStructure<SIntUserVariableTask>(false);
		RegisterDataCoreStructure<SBoolUserVariableTask>(false);
		RegisterDataCoreStructure<SStringUserVariableTask>(false);
		RegisterDataCoreStructure<SFloatUserVariableSetValueTask>(false);
		RegisterDataCoreStructure<SIntUserVariableSetValueTask>(false);
		RegisterDataCoreStructure<SBoolUserVariableSetValueTask>(false);
		RegisterDataCoreStructure<SStringUserVariableSetValueTask>(false);
		RegisterDataCoreStructure<SFloatUserVariable>(false);
		RegisterDataCoreStructure<SIntUserVariable>(false);
		RegisterDataCoreStructure<SBoolUserVariable>(false);
		RegisterDataCoreStructure<SRecordRefUserVariableTypeBase>(false);
		RegisterDataCoreStructure<SRecordRefUserVariableTypeCanvasRecord>(false);
		RegisterDataCoreStructure<SRecordRefUserVariableTypeFontStyle>(false);
		RegisterDataCoreStructure<SStringUserVariable>(false);
		RegisterDataCoreStructure<SLocStringUserVariable>(false);
	}
};

static CEntityComponentUserVariables_AutoRegister s__CEntityComponentUserVariables_AutoRegister;

struct EntityComponentUserVariablesAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	virtual void RegisterComponent() override
	{
		SComponentCreator<CEntityComponentUserVariables> creator;
		gEnv->pComponentFactory->RegisterComponentCreator(creator, 32, "EntityComponentUserVariables");
	}

	virtual void RegisterParams() override
	{
		RegisterDataCoreStructure<SUserVariablesComponentParams>(true);
	}
};

EntityComponentUserVariablesAutoRegComponent g__EntityComponentUserVariablesAutoRegComponent;

static CStringHash LowerCaseHash(const char* str)
{
	CryStackStringT<char, 512> lowerStr(str);
	lowerStr.MakeLower();
	return CStringHash(lowerStr.c_str());
}

class UserVariablesAutoComplete : public IConsoleArgumentAutoComplete
{
public:
	virtual int GetCount(int argumentIndex, const CryStringT<char>& previousCommandLine) const override;
	virtual const char* GetValue(int nIndex, int argumentIndex, const CryStringT<char>& previousCommandLine) const override;

	TComponentPtr<CEntityComponentUserVariables> GetComponentFromCommandLine(const CryStringT<char>& cmdLine) const;

	SComponentAutoComplete<CEntityComponentUserVariables> m_entityAutoComplete;
};

static UserVariablesAutoComplete g_userVariablesAutoComplete;

class CUserVariablesConsoleCommandManager
{
public:
	static void RegisterUserVariablesComponent(TComponentPtr<CEntityComponentUserVariables> pComponent);
	static void UnregisterUserVariablesComponent(TComponentPtr<CEntityComponentUserVariables> pComponent);
	static void CmdSetValue(IConsoleCmdArgs* pArgs);

	static std::map<CStringHash, TComponentPtr<CEntityComponentUserVariables>> m_components;
	static CIGCriticalSection m_componentStorageLock;
};

std::map<CStringHash, TComponentPtr<CEntityComponentUserVariables>> CUserVariablesConsoleCommandManager::m_components;
CIGCriticalSection CUserVariablesConsoleCommandManager::m_componentStorageLock;

TComponentPtr<CEntityComponentUserVariables> UserVariablesAutoComplete::GetComponentFromCommandLine(const CryStringT<char>& cmdLine) const
{
	const size_t firstSpace = cmdLine.find(' ');
	if (firstSpace == CryStringT<char>::npos)
	{
		return TComponentPtr<CEntityComponentUserVariables>();
	}

	const size_t tokenStart = firstSpace + 1;
	size_t nextSpace = cmdLine.find(' ', tokenStart);
	if (nextSpace == CryStringT<char>::npos)
	{
		nextSpace = cmdLine.length();
	}

	const CryStringT<char> entityToken = cmdLine.substr(tokenStart, nextSpace - tokenStart);
	const CStringHash hash = LowerCaseHash(entityToken.c_str());

	CIGAutoLock<CIGCriticalSection> lock(CUserVariablesConsoleCommandManager::m_componentStorageLock);
	const std::map<CStringHash, TComponentPtr<CEntityComponentUserVariables>>::const_iterator it =
		CUserVariablesConsoleCommandManager::m_components.find(hash);
	if (it != CUserVariablesConsoleCommandManager::m_components.end())
	{
		return it->second;
	}
	return TComponentPtr<CEntityComponentUserVariables>();
}

int UserVariablesAutoComplete::GetCount(int argumentIndex, const CryStringT<char>& previousCommandLine) const
{
	if (argumentIndex == 1)
	{
		return m_entityAutoComplete.GetCount(argumentIndex, previousCommandLine);
	}

	if (argumentIndex == 2)
	{
		const TComponentPtr<CEntityComponentUserVariables> pComponent = GetComponentFromCommandLine(previousCommandLine);
		if (pComponent)
		{
			const SUserVariablesComponentParams* pParams = pComponent->GetDataCoreParams();
			if (pParams)
			{
				return static_cast<int>(
					pParams->m_bools.m_Count +
					pParams->m_ints.m_Count +
					pParams->m_floats.m_Count +
					pParams->m_strings.m_Count);
			}
		}
	}

	return 0;
}

const char* UserVariablesAutoComplete::GetValue(int nIndex, int argumentIndex, const CryStringT<char>& previousCommandLine) const
{
	if (argumentIndex == 1)
	{
		return m_entityAutoComplete.GetValue(nIndex, argumentIndex, previousCommandLine);
	}

	if (argumentIndex == 2)
	{
		const TComponentPtr<CEntityComponentUserVariables> pComponent = GetComponentFromCommandLine(previousCommandLine);
		if (pComponent)
		{
			const SUserVariablesComponentParams* pParams = pComponent->GetDataCoreParams();
			if (pParams)
			{
				int currentIndex = nIndex;
				if (currentIndex < static_cast<int>(pParams->m_bools.m_Count))
				{
					return pParams->m_bools[static_cast<uint32>(currentIndex)].m_name.c_str();
				}
				currentIndex -= static_cast<int>(pParams->m_bools.m_Count);

				if (currentIndex < static_cast<int>(pParams->m_ints.m_Count))
				{
					return pParams->m_ints[static_cast<uint32>(currentIndex)].m_name.c_str();
				}
				currentIndex -= static_cast<int>(pParams->m_ints.m_Count);

				if (currentIndex < static_cast<int>(pParams->m_floats.m_Count))
				{
					return pParams->m_floats[static_cast<uint32>(currentIndex)].m_name.c_str();
				}
				currentIndex -= static_cast<int>(pParams->m_floats.m_Count);

				if (currentIndex < static_cast<int>(pParams->m_strings.m_Count))
				{
					return pParams->m_strings[static_cast<uint32>(currentIndex)].m_name.c_str();
				}
			}
		}
	}

	return nullptr;
}

void CUserVariablesConsoleCommandManager::RegisterUserVariablesComponent(TComponentPtr<CEntityComponentUserVariables> pComponent)
{
	CIGAutoLock<CIGCriticalSection> lock(m_componentStorageLock);
	if (m_components.empty())
	{
		gEnv->pConsole->AddCommand("g_bindingsSetValue", &CUserVariablesConsoleCommandManager::CmdSetValue, 0, "Set a bindings value.");
		if (gEnv->bClient)
		{
			g_userVariablesAutoComplete.m_entityAutoComplete.Activate();
		}
		gEnv->pConsole->RegisterAutoComplete("g_bindingsSetValue", &g_userVariablesAutoComplete);
	}

	IEntity* pEntity = pComponent->GetEntity();
	if (pEntity)
	{
		const CStringHash hash = LowerCaseHash(pEntity->GetName());
		m_components[hash] = pComponent;
	}
}

void CUserVariablesConsoleCommandManager::UnregisterUserVariablesComponent(TComponentPtr<CEntityComponentUserVariables> pComponent)
{
	CIGAutoLock<CIGCriticalSection> lock(m_componentStorageLock);
	IEntity* pEntity = pComponent->GetEntity();
	if (pEntity)
	{
		const CStringHash hash = LowerCaseHash(pEntity->GetName());
		m_components.erase(hash);
	}

	if (m_components.empty())
	{
		if (gEnv->bClient)
		{
			g_userVariablesAutoComplete.m_entityAutoComplete.Deactivate();
		}
		gEnv->pConsole->RemoveCommand("g_bindingsSetValue");
	}
}

void CUserVariablesConsoleCommandManager::CmdSetValue(IConsoleCmdArgs* pArgs)
{
	if (!pArgs || pArgs->GetArgCount() < 4)
	{
		return;
	}

	CIGAutoLock<CIGCriticalSection> lock(m_componentStorageLock);
	const char* entityName = pArgs->GetArg(1);
	const CStringHash entityHash = LowerCaseHash(entityName);
	const std::map<CStringHash, TComponentPtr<CEntityComponentUserVariables>>::const_iterator it = m_components.find(entityHash);
	if (it == m_components.end() || !it->second)
	{
		CryLogAlways("Cannot set bindings variable on %s - entity component not found.", entityName);
		return;
	}

	const char* varName = pArgs->GetArg(2);
	const char* valStr = pArgs->GetArg(3);
	if (!gEnv->bServer)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_ERROR_DBGBRK,
			"[Bindings] Can only set user variables with this command from the server. Could not set user variable %s to value %s.",
			varName,
			valStr);
		CryLogAlways("Error - could not set %s to %s.", varName, valStr);
		return;
	}

	CryStackStringT<char, 512> lowerVarName(varName);
	lowerVarName.MakeLower();

	CryStackStringT<char, 512> lowerValStr(valStr);
	lowerValStr.MakeLower();

	CEntityComponentUserVariables* pComponent = it->second.get();
	bool setSuccess = false;
	if (pComponent->SetValueTmpl<bool, CBindingsVariableBool>(pComponent->m_boolElements, lowerVarName.c_str(), std::strcmp(lowerValStr.c_str(), "true") == 0))
	{
		setSuccess = true;
	}
	else if (pComponent->SetValueTmpl<int64, CBindingsVariableInt>(pComponent->m_intElements, lowerVarName.c_str(), static_cast<int64>(std::atoi(lowerValStr.c_str()))))
	{
		setSuccess = true;
	}
	else if (pComponent->SetValueTmpl<float, CBindingsVariableFloat>(pComponent->m_floatElements, lowerVarName.c_str(), static_cast<float>(std::atof(lowerValStr.c_str()))))
	{
		setSuccess = true;
	}
	else if (pComponent->SetValueString(lowerVarName.c_str(), lowerValStr.c_str()))
	{
		setSuccess = true;
	}

	if (setSuccess)
	{
		CryLogAlways("Successfully set %s to %s.", varName, valStr);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_ERROR_DBGBRK,
			"[Bindings] Could not find any user variable called %s.",
			varName);
		CryLogAlways("Error - could not set %s to %s.", varName, valStr);
	}
}

class CFloatUserVariableSetValueTaskExecutor : public IEntityTaskExecutor
{
public:
	CFloatUserVariableSetValueTaskExecutor(CEntityComponentUserVariables* pComponent, const char* variableName, float value)
		: m_pUserVariableComponent(pComponent)
		, m_variableName(variableName)
		, m_value(value)
	{
	}

	virtual bool Execute(float dt) override
	{
		if (m_pUserVariableComponent)
		{
			m_pUserVariableComponent->SetValueTmpl<float, CBindingsVariableFloat>(m_pUserVariableComponent->m_floatElements, m_variableName, m_value);
		}
		return true;
	}

private:
	CEntityComponentUserVariables* m_pUserVariableComponent = nullptr;
	const char* m_variableName = nullptr;
	float m_value = 0.0f;
};

class CIntUserVariableSetValueTaskExecutor : public IEntityTaskExecutor
{
public:
	CIntUserVariableSetValueTaskExecutor(CEntityComponentUserVariables* pComponent, const char* variableName, int64 value)
		: m_pUserVariableComponent(pComponent)
		, m_variableName(variableName)
		, m_value(value)
	{
	}

	virtual bool Execute(float dt) override
	{
		if (m_pUserVariableComponent)
		{
			m_pUserVariableComponent->SetValueTmpl<int64, CBindingsVariableInt>(m_pUserVariableComponent->m_intElements, m_variableName, m_value);
		}
		return true;
	}

private:
	CEntityComponentUserVariables* m_pUserVariableComponent = nullptr;
	const char* m_variableName = nullptr;
	int64 m_value = 0;
};

class CBoolUserVariableSetValueTaskExecutor : public IEntityTaskExecutor
{
public:
	CBoolUserVariableSetValueTaskExecutor(CEntityComponentUserVariables* pComponent, const char* variableName, bool value)
		: m_pUserVariableComponent(pComponent)
		, m_variableName(variableName)
		, m_value(value)
	{
	}

	virtual bool Execute(float dt) override
	{
		if (m_pUserVariableComponent)
		{
			m_pUserVariableComponent->SetValueTmpl<bool, CBindingsVariableBool>(m_pUserVariableComponent->m_boolElements, m_variableName, m_value);
		}
		return true;
	}

private:
	CEntityComponentUserVariables* m_pUserVariableComponent = nullptr;
	const char* m_variableName = nullptr;
	bool m_value = false;
};

class CStringUserVariableSetValueTaskExecutor : public IEntityTaskExecutor
{
public:
	CStringUserVariableSetValueTaskExecutor(CEntityComponentUserVariables* pComponent, const char* variableName, const char* value)
		: m_pUserVariableComponent(pComponent)
		, m_variableName(variableName)
		, m_value(value)
	{
	}

	virtual bool Execute(float dt) override
	{
		if (m_pUserVariableComponent)
		{
			m_pUserVariableComponent->SetValueTmpl<CryStringT<char>, CBindingsVariableString>(m_pUserVariableComponent->m_stringElements, m_variableName, CryStringT<char>(m_value));
		}
		return true;
	}

private:
	CEntityComponentUserVariables* m_pUserVariableComponent = nullptr;
	const char* m_variableName = nullptr;
	const char* m_value = nullptr;
};

void SComponentThunk__RegisterUpdate0__<CEntityComponentUserVariables>::Invoke(IComponent* pComponent, const SEntityUpdateContext& ctx)
{
	CEntityComponentUserVariables* pUserVariables = static_cast<CEntityComponentUserVariables*>(pComponent);
	pUserVariables->Update(ctx);
}

SComponentUpdateFunction CEntityComponentUserVariables::__RegisterUpdate0__()
{
	SComponentUpdateFunction updateFunc;
	updateFunc.eActivatePolicy = eCAP_Manual;
	updateFunc.pThunk = &SComponentThunk__RegisterUpdate0__<CEntityComponentUserVariables>::Invoke;
	updateFunc.eAuthority = 0;
	updateFunc.nEnvironment = eCUE_Server | eCUE_Client;
	updateFunc.bIsAsyncLowPriorityLeafUpdate = false;
	updateFunc.nPass = EComponentUpdate_Update;
	return updateFunc;
}

CEntityComponentUserVariables::CEntityComponentUserVariables()
	: m_dirtyTypes(0)
	, m_rmAuthorityChangeBoolVariable(this, &CEntityComponentUserVariables::RmAuthorityChangeBoolVariable)
	, m_rmAuthorityChangeIntVariable(this, &CEntityComponentUserVariables::RmAuthorityChangeIntVariable)
	, m_rmAuthorityChangeFloatVariable(this, &CEntityComponentUserVariables::RmAuthorityChangeFloatVariable)
	, m_rmAuthorityChangeStringVariable(this, &CEntityComponentUserVariables::RmAuthorityChangeStringVariable)
	, m_rmAuthorityChangeLocStringVariable(this, &CEntityComponentUserVariables::RmAuthorityChangeLocStringVariable)
{
}

bool CEntityComponentUserVariables::IsCompatible(const CComponentClassID& classId) const
{
	if (classId == GetComponentClassID<CEntityComponentUserVariables>() ||
		classId == GetComponentClassID<IEntityComponentUserVariables>())
	{
		return true;
	}
	return IEntityComponentUserVariables::IsCompatible(classId);
}

void CEntityComponentUserVariables::ProcessEvent(SEntityEvent& event)
{
	if (event.event == ENTITY_EVENT_RESET)
	{
		const SUserVariablesComponentParams* pParams = GetDataCoreParams();
		if (pParams && pParams->m_bAlwaysUseDefaultValues)
		{
			Reset();
		}
	}
}

uint64 CEntityComponentUserVariables::GetEventSubscriptions() const
{
	return BIT64(ENTITY_EVENT_RESET);
}

ILegacyEventSystem* CEntityComponentUserVariables::GetLegacyEventSystem()
{
	return &m_legacyEventSystem;
}

void CEntityComponentUserVariables::PostInitialize()
{
	IEntity* pEntity = GetEntity();
	ISerializedComponent* pSerializedComponent = pEntity ? pEntity->GetComponent<ISerializedComponent>().get() : nullptr;
	if (pSerializedComponent)
	{
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthorityChangeBoolVariable, eSRMD_ServerToClient, eSRMIF_IfSinglePlayer);
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthorityChangeIntVariable, eSRMD_ServerToClient, eSRMIF_IfSinglePlayer);
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthorityChangeFloatVariable, eSRMD_ServerToClient, eSRMIF_IfSinglePlayer);
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthorityChangeStringVariable, eSRMD_ServerToClient, eSRMIF_IfSinglePlayer);
		pSerializedComponent->RegisterRemoteMethod(m_rmAuthorityChangeLocStringVariable, eSRMD_ServerToClient, eSRMIF_IfSinglePlayer);
	}

	const char* const pComponentName = gEnv->pEntityComponentSystem->GetComponentName(GetUniqueComponentId());
	if (gEnv->bServer)
	{
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvt_UserVariables_SetBool>(this, &CEntityComponentUserVariables::OnEvtSetBool, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvt_UserVariables_SetInt>(this, &CEntityComponentUserVariables::OnEvtSetInt, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvt_UserVariables_SetFloat>(this, &CEntityComponentUserVariables::OnEvtSetFloat, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvt_UserVariables_SetString>(this, &CEntityComponentUserVariables::OnEvtSetString, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvt_UserVariables_SetLocString>(this, &CEntityComponentUserVariables::OnEvtSetLocString, pComponentName);
	}

	if (gEnv->bClient)
	{
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvtControl_BindingsModifyBool>(this, &CEntityComponentUserVariables::OnBindingsModifyBool, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvtControl_BindingsModifyFloat>(this, &CEntityComponentUserVariables::OnBindingsModifyFloat, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvtControl_BindingsModifyInt>(this, &CEntityComponentUserVariables::OnBindingsModifyInt, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvtControl_BindingsModifyString>(this, &CEntityComponentUserVariables::OnBindingsModifyString, pComponentName);
		m_legacyEventSystem.m_eventSystem.RegisterCB<CEntityComponentUserVariables, SCEvtControl_BindingsModifyLocString>(this, &CEntityComponentUserVariables::OnBindingsModifyLocString, pComponentName);
	}

	Reset();
}

void CEntityComponentUserVariables::RegisterWithExternalSystems()
{
	CUserVariablesConsoleCommandManager::RegisterUserVariablesComponent(GetComponentPtr<CEntityComponentUserVariables>());
}

void CEntityComponentUserVariables::UnregisterFromExternalSystems()
{
	CUserVariablesConsoleCommandManager::UnregisterUserVariablesComponent(GetComponentPtr<CEntityComponentUserVariables>());
}

void CEntityComponentUserVariables::SetOnPropertyChangedCallbacks()
{
	SetOnPropertyChangedCallback(this, &CEntityComponentUserVariables::OnPropertiesChanged);
}

void CEntityComponentUserVariables::Reset()
{
	IEntity* pEntity = GetEntity();
	if (!pEntity)
	{
		return;
	}

	ISerializedComponent* pSerializedComponent = pEntity->GetComponent<ISerializedComponent>().get();
	IEntityComponentUIBindingsVendor* pBindingsComponent = gEnv->bClient ? pEntity->GetComponent<IEntityComponentUIBindingsVendor>().get() : nullptr;
	IEntityComponentSequencer* pSequencerComponent = pEntity->GetComponent<IEntityComponentSequencer>().get();

	CBindingsURL namespaceURL;
	if (pBindingsComponent)
	{
		namespaceURL = pBindingsComponent->GetNamespaceURL();
	}

	InitializeBools(namespaceURL, pSerializedComponent, pBindingsComponent, pSequencerComponent);
	InitializeInts(namespaceURL, pSerializedComponent, pBindingsComponent, pSequencerComponent);
	InitializeFloats(namespaceURL, pSerializedComponent, pBindingsComponent, pSequencerComponent);
	InitializeStrings(namespaceURL, pSerializedComponent, pBindingsComponent, pSequencerComponent);
	InitializeLocStrings(namespaceURL, pSerializedComponent, pBindingsComponent, pSequencerComponent);
}

bool CEntityComponentUserVariables::SetValueBool(const char* name, bool value)
{
	return SetValueTmpl<bool, CBindingsVariableBool>(m_boolElements, name, value);
}

bool CEntityComponentUserVariables::SetValueInt(const char* name, int64 value)
{
	return SetValueTmpl<int64, CBindingsVariableInt>(m_intElements, name, value);
}

bool CEntityComponentUserVariables::SetValueFloat(const char* name, float value)
{
	return SetValueTmpl<float, CBindingsVariableFloat>(m_floatElements, name, value);
}

bool CEntityComponentUserVariables::SetValueString(const char* name, const char* value)
{
	return SetValueTmpl<CryStringT<char>, CBindingsVariableString>(m_stringElements, name, CryStringT<char>(value));
}

bool CEntityComponentUserVariables::SetValueLocString(const char* name, const CUserVariable_LocStringData& value)
{
	return SetValueTmpl<CUserVariable_LocStringData, CBindingsVariableLocalization>(m_locStringElements, name, value);
}

bool CEntityComponentUserVariables::GetValueBool(const char* name, bool& returnValue) const
{
	return GetValueTmpl<bool, CBindingsVariableBool>(m_boolElements, name, returnValue);
}

bool CEntityComponentUserVariables::GetValueInt(const char* name, int64& returnValue) const
{
	return GetValueTmpl<int64, CBindingsVariableInt>(m_intElements, name, returnValue);
}

bool CEntityComponentUserVariables::GetValueFloat(const char* name, float& returnValue) const
{
	return GetValueTmpl<float, CBindingsVariableFloat>(m_floatElements, name, returnValue);
}

bool CEntityComponentUserVariables::GetValueString(const char* name, CryStringT<char>& returnValue) const
{
	return GetValueTmpl<CryStringT<char>, CBindingsVariableString>(m_stringElements, name, returnValue);
}

bool CEntityComponentUserVariables::GetValueLocString(const char* name, CUserVariable_LocStringData& returnValue) const
{
	return GetValueTmpl<CUserVariable_LocStringData, CBindingsVariableLocalization>(m_locStringElements, name, returnValue);
}

void CEntityComponentUserVariables::GetBoolVariableNames(std::vector<const char*>& outNames) const
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}
	outNames.reserve(outNames.size() + pParams->m_bools.m_Count);
	for (const SBoolUserVariable& entry : pParams->m_bools)
	{
		outNames.push_back(entry.m_name.c_str());
	}
}

void CEntityComponentUserVariables::GetIntVariableNames(std::vector<const char*>& outNames) const
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}
	outNames.reserve(outNames.size() + pParams->m_ints.m_Count);
	for (const SIntUserVariable& entry : pParams->m_ints)
	{
		outNames.push_back(entry.m_name.c_str());
	}
}

void CEntityComponentUserVariables::GetFloatVariableNames(std::vector<const char*>& outNames) const
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}
	outNames.reserve(outNames.size() + pParams->m_floats.m_Count);
	for (const SFloatUserVariable& entry : pParams->m_floats)
	{
		outNames.push_back(entry.m_name.c_str());
	}
}

void CEntityComponentUserVariables::GetStringVariableNames(std::vector<const char*>& outNames) const
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}
	outNames.reserve(outNames.size() + pParams->m_strings.m_Count);
	for (const SStringUserVariable& entry : pParams->m_strings)
	{
		outNames.push_back(entry.m_name.c_str());
	}
}

void CEntityComponentUserVariables::GetLocStringVariableNames(std::vector<const char*>& outNames) const
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}
	outNames.reserve(outNames.size() + pParams->m_locStrings.m_Count);
	for (const SLocStringUserVariable& entry : pParams->m_locStrings)
	{
		outNames.push_back(entry.m_name.c_str());
	}
}

void CEntityComponentUserVariables::Update(const SEntityUpdateContext& ctx)
{
	if ((m_dirtyTypes & eBool) != 0)
	{
		for (SUserElementBase<bool, CBindingsVariableBool>& element : m_boolElements)
		{
			if (element.m_isDirty)
			{
				m_rmAuthorityChangeBoolVariable.Invoke(element.m_bvValue.GetVariableID(), element.m_localVariable);
				element.m_isDirty = false;
			}
		}
	}

	if ((m_dirtyTypes & eInt) != 0)
	{
		for (SUserElementBase<int64, CBindingsVariableInt>& element : m_intElements)
		{
			if (element.m_isDirty)
			{
				m_rmAuthorityChangeIntVariable.Invoke(element.m_bvValue.GetVariableID(), element.m_localVariable);
				element.m_isDirty = false;
			}
		}
	}

	if ((m_dirtyTypes & eFloat) != 0)
	{
		for (SUserElementBase<float, CBindingsVariableFloat>& element : m_floatElements)
		{
			if (element.m_isDirty)
			{
				m_rmAuthorityChangeFloatVariable.Invoke(element.m_bvValue.GetVariableID(), element.m_localVariable);
				element.m_isDirty = false;
			}
		}
	}

	if ((m_dirtyTypes & eString) != 0)
	{
		for (SUserElementBase<CryStringT<char>, CBindingsVariableString>& element : m_stringElements)
		{
			if (element.m_isDirty)
			{
				m_rmAuthorityChangeStringVariable.Invoke(element.m_bvValue.GetVariableID(), element.m_localVariable);
				element.m_isDirty = false;
			}
		}
	}

	if ((m_dirtyTypes & eLocString) != 0)
	{
		for (SUserElementBase<CUserVariable_LocStringData, CBindingsVariableLocalization>& element : m_locStringElements)
		{
			if (element.m_isDirty)
			{
				m_rmAuthorityChangeLocStringVariable.Invoke(element.m_bvValue.GetVariableID(), element.m_localVariable);
				element.m_isDirty = false;
			}
		}
	}

	m_dirtyTypes = 0;
}

bool CEntityComponentUserVariables::AddBindingsURL(const CBindingsURL& rNamespace, const DCString& name, size_t index)
{
	if (name.empty())
	{
		CryFatalError("[Bindings] %s : name is empty for index %Iu", "CEntityComponentUserVariables::AddBindingsURL", index);
		return false;
	}

	const CBindingsURL urlVariable(rNamespace, name.c_str());
	if (m_bindingsIDToIndex.find(urlVariable.m_variableID) != m_bindingsIDToIndex.end())
	{
		CryFatalError("[Bindings] %s : variable with name '%s' which is already registered, they must be unique", "CEntityComponentUserVariables::AddBindingsURL", name.c_str());
		return false;
	}

	m_bindingsIDToIndex.insert(std::pair<unsigned int, size_t>(urlVariable.m_variableID, index));
	return true;
}

void CEntityComponentUserVariables::InitializeBools(
	const CBindingsURL& rNamespace,
	ISerializedComponent* pSerializedComponent,
	IEntityComponentUIBindingsVendor* pBindingsComponent,
	IEntityComponentSequencer* pSequencerComponent)
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}

	m_boolElements.resize(pParams->m_bools.m_Count);
	const TComponentPtr<const IComponent> targetPtr = GetComponentPtr<const IComponent>();

	size_t index = 0;
	for (const SBoolUserVariable& entry : pParams->m_bools)
	{
		if (AddBindingsURL(rNamespace, entry.m_name, index))
		{
			RegisterVariableTmpl<bool, CBindingsVariableBool>(
				m_boolElements[index],
				pSerializedComponent,
				pBindingsComponent,
				entry.m_name,
				entry.m_defaultValue,
				targetPtr);

			if (pSequencerComponent)
			{
				for (const DataCoreOptional<SBoolUserVariableTask>& task : entry.m_tasks)
				{
					const SBoolUserVariableSetValueTask* pSetValueTask = dynamic_cast<const SBoolUserVariableSetValueTask*>(task.GetPtr());
					if (pSetValueTask)
					{
						pSequencerComponent->RegisterTaskExecutor(
							pSetValueTask,
							new CBoolUserVariableSetValueTaskExecutor(this, entry.m_name.c_str(), pSetValueTask->m_value));
					}
				}
			}
		}
		else
		{
			const CBindingsURL urlVariable(rNamespace, entry.m_name.c_str());
			ModifyVariableTmpl<bool, CBindingsVariableBool>(m_boolElements, urlVariable.m_variableID, entry.m_defaultValue, eBool);
		}
		++index;
	}
}

void CEntityComponentUserVariables::InitializeInts(
	const CBindingsURL& rNamespace,
	ISerializedComponent* pSerializedComponent,
	IEntityComponentUIBindingsVendor* pBindingsComponent,
	IEntityComponentSequencer* pSequencerComponent)
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}

	m_intElements.resize(pParams->m_ints.m_Count);
	const TComponentPtr<const IComponent> targetPtr = GetComponentPtr<const IComponent>();

	size_t index = 0;
	for (const SIntUserVariable& entry : pParams->m_ints)
	{
		if (AddBindingsURL(rNamespace, entry.m_name, index))
		{
			RegisterVariableTmpl<int64, CBindingsVariableInt>(
				m_intElements[index],
				pSerializedComponent,
				pBindingsComponent,
				entry.m_name,
				entry.m_defaultValue,
				targetPtr);

			if (pSequencerComponent)
			{
				for (const DataCoreOptional<SIntUserVariableTask>& task : entry.m_tasks)
				{
					const SIntUserVariableSetValueTask* pSetValueTask = dynamic_cast<const SIntUserVariableSetValueTask*>(task.GetPtr());
					if (pSetValueTask)
					{
						pSequencerComponent->RegisterTaskExecutor(
							pSetValueTask,
							new CIntUserVariableSetValueTaskExecutor(this, entry.m_name.c_str(), pSetValueTask->m_value));
					}
				}
			}
		}
		else
		{
			const CBindingsURL urlVariable(rNamespace, entry.m_name.c_str());
			ModifyVariableTmpl<int64, CBindingsVariableInt>(m_intElements, urlVariable.m_variableID, entry.m_defaultValue, eInt);
		}
		++index;
	}
}

void CEntityComponentUserVariables::InitializeFloats(
	const CBindingsURL& rNamespace,
	ISerializedComponent* pSerializedComponent,
	IEntityComponentUIBindingsVendor* pBindingsComponent,
	IEntityComponentSequencer* pSequencerComponent)
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}

	m_floatElements.resize(pParams->m_floats.m_Count);
	const TComponentPtr<const IComponent> targetPtr = GetComponentPtr<const IComponent>();

	size_t index = 0;
	for (const SFloatUserVariable& entry : pParams->m_floats)
	{
		if (AddBindingsURL(rNamespace, entry.m_name, index))
		{
			RegisterVariableTmpl<float, CBindingsVariableFloat>(
				m_floatElements[index],
				pSerializedComponent,
				pBindingsComponent,
				entry.m_name,
				entry.m_defaultValue,
				targetPtr);

			if (pSequencerComponent)
			{
				for (const DataCoreOptional<SFloatUserVariableTask>& task : entry.m_tasks)
				{
					const SFloatUserVariableSetValueTask* pSetValueTask = dynamic_cast<const SFloatUserVariableSetValueTask*>(task.GetPtr());
					if (pSetValueTask)
					{
						pSequencerComponent->RegisterTaskExecutor(
							pSetValueTask,
							new CFloatUserVariableSetValueTaskExecutor(this, entry.m_name.c_str(), pSetValueTask->m_value));
					}
				}
			}
		}
		else
		{
			const CBindingsURL urlVariable(rNamespace, entry.m_name.c_str());
			ModifyVariableTmpl<float, CBindingsVariableFloat>(m_floatElements, urlVariable.m_variableID, entry.m_defaultValue, eFloat);
		}
		++index;
	}
}

void CEntityComponentUserVariables::InitializeStrings(
	const CBindingsURL& rNamespace,
	ISerializedComponent* pSerializedComponent,
	IEntityComponentUIBindingsVendor* pBindingsComponent,
	IEntityComponentSequencer* pSequencerComponent)
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}

	m_stringElements.resize(pParams->m_strings.m_Count);
	const TComponentPtr<const IComponent> targetPtr = GetComponentPtr<const IComponent>();

	size_t index = 0;
	for (const SStringUserVariable& entry : pParams->m_strings)
	{
		const SRecordRefUserVariableTypeBase* const pRecordRef = entry.m_recordRefValue.GetPtr();
		const CryStringT<char> defaultVal = (pRecordRef != nullptr && pRecordRef->IsValidRecord())
			? pRecordRef->GetGUID()
			: CryStringT<char>(entry.m_defaultValue.c_str());

		if (AddBindingsURL(rNamespace, entry.m_name, index))
		{
			RegisterVariableTmpl<CryStringT<char>, CBindingsVariableString>(
				m_stringElements[index],
				pSerializedComponent,
				pBindingsComponent,
				entry.m_name,
				defaultVal,
				targetPtr);

			if (pSequencerComponent)
			{
				for (const DataCoreOptional<SStringUserVariableTask>& task : entry.m_tasks)
				{
					const SStringUserVariableSetValueTask* pSetValueTask = dynamic_cast<const SStringUserVariableSetValueTask*>(task.GetPtr());
					if (pSetValueTask)
					{
						pSequencerComponent->RegisterTaskExecutor(
							pSetValueTask,
							new CStringUserVariableSetValueTaskExecutor(this, entry.m_name.c_str(), pSetValueTask->m_value.c_str()));
					}
				}
			}
		}
		else
		{
			const CBindingsURL urlVariable(rNamespace, entry.m_name.c_str());
			ModifyVariableTmpl<CryStringT<char>, CBindingsVariableString>(
				m_stringElements,
				urlVariable.m_variableID,
				defaultVal,
				eString);
		}
		++index;
	}
}

void CEntityComponentUserVariables::InitializeLocStrings(
	const CBindingsURL& rNamespace,
	ISerializedComponent* pSerializedComponent,
	IEntityComponentUIBindingsVendor* pBindingsComponent,
	IEntityComponentSequencer* pSequencerComponent)
{
	const SUserVariablesComponentParams* pParams = GetDataCoreParams();
	if (!pParams)
	{
		return;
	}

	m_locStringElements.resize(pParams->m_locStrings.m_Count);
	const TComponentPtr<const IComponent> targetPtr = GetComponentPtr<const IComponent>();

	size_t index = 0;
	for (const SLocStringUserVariable& entry : pParams->m_locStrings)
	{
		const CLocIdentifierHash locIdHash(entry.m_defaultValue.c_str());
		const CUserVariable_LocStringData defaultData(locIdHash);

		if (AddBindingsURL(rNamespace, entry.m_name, index))
		{
			RegisterVariableTmpl<CUserVariable_LocStringData, CBindingsVariableLocalization>(
				m_locStringElements[index],
				pSerializedComponent,
				pBindingsComponent,
				entry.m_name,
				defaultData,
				targetPtr);
		}
		else
		{
			const CBindingsURL urlVariable(rNamespace, entry.m_name.c_str());
			ModifyVariableTmpl<CUserVariable_LocStringData, CBindingsVariableLocalization>(
				m_locStringElements,
				urlVariable.m_variableID,
				defaultData,
				eLocString);
		}
		++index;
	}
}

template<typename T, typename BindingsVarT>
void CEntityComponentUserVariables::RegisterVariableTmpl(
	SUserElementBase<T, BindingsVarT>& element,
	ISerializedComponent* pSerializedComponent,
	IEntityComponentUIBindingsVendor* pBindingsComponent,
	const DCString& name,
	const T& defaultValue,
	const TComponentPtr<const IComponent>& targetPtr)
{
	element.m_localVariable.m_value = defaultValue;
	element.m_svAuthoritativeVariable.m_value = defaultValue;

	WriteBindingsValue(element.m_bvValue, defaultValue);

	if (pBindingsComponent)
	{
		pBindingsComponent->RegisterVariable(&element.m_bvValue, name.c_str(), targetPtr);
	}

	if (pSerializedComponent)
	{
		SUserElementBase<T, BindingsVarT>* pElement = &element;
		pSerializedComponent->RegisterVariable(
			element.m_svAuthoritativeVariable,
			name.c_str(),
			eSVF_Type_Persistence | eSVF_Type_Network,
			[pElement](const SUserVariableBase<T>& updatedValue)
			{
				if (pElement->m_localVariable.m_logicalTimestamp <= updatedValue.m_logicalTimestamp)
				{
					pElement->m_localVariable.m_logicalTimestamp = updatedValue.m_logicalTimestamp;
					pElement->m_localVariable.m_value = updatedValue.m_value;
					WriteBindingsValue(pElement->m_bvValue, updatedValue.m_value);
				}
			});
	}
}

template<typename T, typename BindingsVarT>
void CEntityComponentUserVariables::ModifyVariableTmpl(
	std::vector<SUserElementBase<T, BindingsVarT>>& elements,
	uint32 varId,
	const T& value,
	EDirtyType dirtyType)
{
	const std::map<unsigned int, size_t>::const_iterator it = m_bindingsIDToIndex.find(varId);
	if (it == m_bindingsIDToIndex.end())
	{
		return;
	}

	const size_t index = it->second;
	if (index >= elements.size())
	{
		CryFatalError("[Bindings] %s : Index for %u is %Iuis out of range %Iu", "CEntityComponentUserVariables::ModifyVariableTmpl", varId, index, elements.size());
		return;
	}

	SUserElementBase<T, BindingsVarT>& element = elements[index];
	++element.m_localVariable.m_logicalTimestamp;
	element.m_localVariable.m_value = value;

	if (element.m_localVariable.m_logicalTimestamp > element.m_svAuthoritativeVariable.m_logicalTimestamp)
	{
		element.m_isDirty = true;
		if (m_dirtyTypes == 0)
		{
			RequestSingleComponentUpdate(EComponentUpdate_0);
		}
		m_dirtyTypes |= dirtyType;
	}

	if (gEnv->bClient)
	{
		WriteBindingsValue(element.m_bvValue, value);
	}
}

template<typename T, typename BindingsVarT>
void CEntityComponentUserVariables::AuthorityChangeVariableTmpl(
	std::vector<SUserElementBase<T, BindingsVarT>>& elements,
	uint32 varId,
	const SUserVariableBase<T>& userVariable)
{
	const std::map<unsigned int, size_t>::const_iterator it = m_bindingsIDToIndex.find(varId);
	if (it == m_bindingsIDToIndex.end())
	{
		return;
	}

	const size_t index = it->second;
	if (index >= elements.size())
	{
		CryFatalError("[Bindings] %s : Index for %u is %Iuis out of range %Iu", "CEntityComponentUserVariables::AuthorityChangeVariableTmpl", varId, index, elements.size());
		return;
	}

	SUserElementBase<T, BindingsVarT>& element = elements[index];
	if (element.m_svAuthoritativeVariable.m_logicalTimestamp < userVariable.m_logicalTimestamp)
	{
		element.m_svAuthoritativeVariable.m_logicalTimestamp = userVariable.m_logicalTimestamp + 1;
		element.m_svAuthoritativeVariable.m_value = userVariable.m_value;
		element.m_svAuthoritativeVariable.MarkDirty();
	}
}

template<typename T, typename BindingsVarT>
bool CEntityComponentUserVariables::SetValueTmpl(
	std::vector<SUserElementBase<T, BindingsVarT>>& elements,
	const char* name,
	const T& value)
{
	IEntity* pEntity = GetEntity();
	if (!pEntity || !pEntity->HasAuthority())
	{
		return false;
	}

	const CBindingsURL urlVariable(name);
	const std::map<unsigned int, size_t>::const_iterator it = m_bindingsIDToIndex.find(urlVariable.m_variableID);
	if (it == m_bindingsIDToIndex.end())
	{
		return false;
	}

	const size_t index = it->second;
	if (index >= elements.size())
	{
		CryFatalError("[Bindings] %s : Index for '%s' is %Iuis out of range %Iu", "CEntityComponentUserVariables::SetValueTmpl", name, index, elements.size());
		return false;
	}

	SUserElementBase<T, BindingsVarT>& element = elements[index];
	++element.m_svAuthoritativeVariable.m_logicalTimestamp;
	element.m_svAuthoritativeVariable.m_value = value;

	if (gEnv->bClient)
	{
		WriteBindingsValue(element.m_bvValue, value);
	}

	return true;
}

template<typename T, typename BindingsVarT>
bool CEntityComponentUserVariables::GetValueTmpl(
	const std::vector<SUserElementBase<T, BindingsVarT>>& elements,
	const char* name,
	T& returnValue) const
{
	const CBindingsURL urlVariable(name);
	const std::map<unsigned int, size_t>::const_iterator it = m_bindingsIDToIndex.find(urlVariable.m_variableID);
	if (it == m_bindingsIDToIndex.end())
	{
		return false;
	}

	const size_t index = it->second;
	if (index >= elements.size())
	{
		CryFatalError("[Bindings] %s : Index for '%s' is %Iuis out of range %Iu", "CEntityComponentUserVariables::GetValueTmpl", name, index, elements.size());
		return false;
	}

	returnValue = elements[index].m_svAuthoritativeVariable.m_value;
	return true;
}

void CEntityComponentUserVariables::OnBindingsModifyBool(const SCEvtControl_BindingsModifyBool& evt)
{
	ModifyVariableTmpl<bool, CBindingsVariableBool>(m_boolElements, evt.m_id, evt.m_value, eBool);
}

void CEntityComponentUserVariables::OnBindingsModifyInt(const SCEvtControl_BindingsModifyInt& evt)
{
	ModifyVariableTmpl<int64, CBindingsVariableInt>(m_intElements, evt.m_id, evt.m_value, eInt);
}

void CEntityComponentUserVariables::OnBindingsModifyFloat(const SCEvtControl_BindingsModifyFloat& evt)
{
	ModifyVariableTmpl<float, CBindingsVariableFloat>(m_floatElements, evt.m_id, evt.m_value, eFloat);
}

void CEntityComponentUserVariables::OnBindingsModifyString(const SCEvtControl_BindingsModifyString& evt)
{
	ModifyVariableTmpl<CryStringT<char>, CBindingsVariableString>(m_stringElements, evt.m_id, evt.m_value, eString);
}

void CEntityComponentUserVariables::OnBindingsModifyLocString(const SCEvtControl_BindingsModifyLocString& evt)
{
	const CUserVariable_LocStringData locStringData(evt.m_value);
	ModifyVariableTmpl<CUserVariable_LocStringData, CBindingsVariableLocalization>(m_locStringElements, evt.m_id, locStringData, eLocString);
}

void CEntityComponentUserVariables::OnEvtSetBool(const SCEvt_UserVariables_SetBool& evt)
{
	SetValueBool(evt.m_name.c_str(), evt.m_value);
}

void CEntityComponentUserVariables::OnEvtSetInt(const SCEvt_UserVariables_SetInt& evt)
{
	SetValueInt(evt.m_name.c_str(), evt.m_value);
}

void CEntityComponentUserVariables::OnEvtSetFloat(const SCEvt_UserVariables_SetFloat& evt)
{
	SetValueFloat(evt.m_name.c_str(), evt.m_value);
}

void CEntityComponentUserVariables::OnEvtSetString(const SCEvt_UserVariables_SetString& evt)
{
	SetValueString(evt.m_name.c_str(), evt.m_value.c_str());
}

void CEntityComponentUserVariables::OnEvtSetLocString(const SCEvt_UserVariables_SetLocString& evt)
{
	SetValueLocString(evt.m_name.c_str(), evt.m_value);
}

void CEntityComponentUserVariables::RmAuthorityChangeBoolVariable(
	const CSerializedRemoteMethodCallContext& context,
	uint32 varId,
	const SUserVariableBase<bool>& userVariable)
{
	AuthorityChangeVariableTmpl<bool, CBindingsVariableBool>(m_boolElements, varId, userVariable);
}

void CEntityComponentUserVariables::RmAuthorityChangeIntVariable(
	const CSerializedRemoteMethodCallContext& context,
	uint32 varId,
	const SUserVariableBase<int64>& userVariable)
{
	AuthorityChangeVariableTmpl<int64, CBindingsVariableInt>(m_intElements, varId, userVariable);
}

void CEntityComponentUserVariables::RmAuthorityChangeFloatVariable(
	const CSerializedRemoteMethodCallContext& context,
	uint32 varId,
	const SUserVariableBase<float>& userVariable)
{
	AuthorityChangeVariableTmpl<float, CBindingsVariableFloat>(m_floatElements, varId, userVariable);
}

void CEntityComponentUserVariables::RmAuthorityChangeStringVariable(
	const CSerializedRemoteMethodCallContext& context,
	uint32 varId,
	const SUserVariableBase<CryStringT<char>>& userVariable)
{
	AuthorityChangeVariableTmpl<CryStringT<char>, CBindingsVariableString>(m_stringElements, varId, userVariable);
}

void CEntityComponentUserVariables::RmAuthorityChangeLocStringVariable(
	const CSerializedRemoteMethodCallContext& context,
	uint32 varId,
	const SUserVariableBase<CUserVariable_LocStringData>& userVariable)
{
	AuthorityChangeVariableTmpl<CUserVariable_LocStringData, CBindingsVariableLocalization>(m_locStringElements, varId, userVariable);
}

void CEntityComponentUserVariables::OnPropertiesChanged(const STreeNodeDataUpdateEvent& rEvent)
{
	Reset();
}

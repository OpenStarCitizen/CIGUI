#pragma once

#include <map>
#include <vector>

#include <ICIGUI/IEntityComponentUserVariables.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include "SerializedComponent/SerializedRemoteMethod.h"
#include "SerializedComponent/SerializedMetaData.h"
#include "Components/ComponentHelpers.h"

class ISerializedComponent;
class IEntityComponentSequencer;
class CBindingsURL;
class CBindingsVariableBool;
class CBindingsVariableInt;
class CBindingsVariableFloat;
class CBindingsVariableString;
class CBindingsVariableLocalization;
class CEntityComponentUserVariables;
struct STreeNodeDataUpdateEvent;
struct SUserVariablesComponentParams;

template<typename T>
struct SUserVariableBase
{
	CSequenceNumber<uint32> m_logicalTimestamp;
	T m_value;
};

enum EUserVariableLocStringType : int
{
	LocString = 0,
	SingleLocId = 1,
	LocIdList = 2,
	LocIdWithMissionProperties = 3
};

struct CUserVariable_LocStringData
{
	struct SLocIdWithMissionProperties
	{
		CLocIdentifierHash m_locId;
		std::vector<SMissionProperty> m_properties;
		int m_extendedTextItemIndex = 0;
	};

	CUserVariable_LocStringData()
		: m_type(static_cast<EUserVariableLocStringType>(4))
		, m_data(CLocIdentifierHash())
	{
	}

	explicit CUserVariable_LocStringData(const CLocIdentifierHash locIdHash)
		: m_type(SingleLocId)
		, m_data(locIdHash)
	{
	}

	const CLocString GetResolvedString() const;

	EUserVariableLocStringType m_type;
	CigVariant<CLocIdentifierHash, std::vector<CLocIdentifierHash>, SLocIdWithMissionProperties, CLocString> m_data;
};

template<typename T, typename BindingsVarT>
struct SUserElementBase
{
	SUserVariableBase<T> m_localVariable;
	SUserVariableBase<T> m_svAuthoritativeVariable;
	BindingsVarT m_bvValue;
	bool m_isDirty = false;
};

template<typename BindingsVarT, typename ValueT>
inline void WriteBindingsValue(BindingsVarT& bindingsVar, const ValueT& value)
{
	if (!bindingsVar.m_hasDirtyValue || bindingsVar.m_dirtyValue != value)
	{
		bindingsVar.m_dirtyValue = value;
		bindingsVar.m_hasDirtyValue = true;
		bindingsVar.SetDirty(false);
	}
}

template<>
inline void WriteBindingsValue<CBindingsVariableLocalization, CUserVariable_LocStringData>(
	CBindingsVariableLocalization& bindingsVar,
	const CUserVariable_LocStringData& value)
{
	const CLocString resolved = value.GetResolvedString();
	if (!bindingsVar.m_hasDirtyValue || bindingsVar.m_dirtyValue != resolved)
	{
		bindingsVar.m_dirtyValue = resolved;
		bindingsVar.m_hasDirtyValue = true;
		bindingsVar.SetDirty(false);
	}
}

template<typename T>
struct SSerializedMetaData<SUserVariableBase<T>>
{
	template<typename VisitorT>
	static void VisitStruct(VisitorT& visitor, SUserVariableBase<T>& value)
	{
		visitor.Visit("m_logicalTimestamp", value.m_logicalTimestamp);
		visitor.Visit("m_value", value.m_value);
	}
};

template<typename ComponentT>
struct SComponentThunk__RegisterUpdate0__;

template<>
struct SComponentThunk__RegisterUpdate0__<CEntityComponentUserVariables>
{
	static void Invoke(IComponent* pComponent, const SEntityUpdateContext& ctx);
};

class CEntityComponentUserVariables : public IEntityComponentUserVariables
{
public:
	enum EDirtyType : uint8
	{
		eBool = 1,
		eInt = 2,
		eFloat = 4,
		eString = 8,
		eLocString = 16
	};

	CEntityComponentUserVariables();
	virtual ~CEntityComponentUserVariables() override = default;

	virtual bool IsCompatible(const CComponentClassID& classId) const override;
	virtual void ProcessEvent(SEntityEvent& event) override;
	virtual uint64 GetEventSubscriptions() const override;
	virtual ILegacyEventSystem* GetLegacyEventSystem() override;
	virtual void Update(const SEntityUpdateContext& ctx) override;
	virtual void UnregisterFromExternalSystems() override;
	virtual void SetOnPropertyChangedCallbacks() override;
	virtual void PostInitialize() override;
	virtual void RegisterWithExternalSystems() override;

	virtual bool SetValueBool(const char* name, bool value) override;
	virtual bool SetValueInt(const char* name, int64 value) override;
	virtual bool SetValueFloat(const char* name, float value) override;
	virtual bool SetValueString(const char* name, const char* value) override;
	virtual bool SetValueLocString(const char* name, const CUserVariable_LocStringData& value) override;

	virtual bool GetValueBool(const char* name, bool& returnValue) const override;
	virtual bool GetValueInt(const char* name, int64& returnValue) const override;
	virtual bool GetValueFloat(const char* name, float& returnValue) const override;
	virtual bool GetValueString(const char* name, CryStringT<char>& returnValue) const override;
	virtual bool GetValueLocString(const char* name, CUserVariable_LocStringData& returnValue) const override;

	virtual void GetBoolVariableNames(std::vector<const char*>& outNames) const override;
	virtual void GetIntVariableNames(std::vector<const char*>& outNames) const override;
	virtual void GetFloatVariableNames(std::vector<const char*>& outNames) const override;
	virtual void GetStringVariableNames(std::vector<const char*>& outNames) const override;
	virtual void GetLocStringVariableNames(std::vector<const char*>& outNames) const override;

	virtual void Reset();

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUserVariables");
		return s_profileMarker;
	}

	static SComponentUpdateFunction __RegisterUpdate0__();

private:
	friend class CUserVariablesConsoleCommandManager;
	friend class CFloatUserVariableSetValueTaskExecutor;
	friend class CIntUserVariableSetValueTaskExecutor;
	friend class CBoolUserVariableSetValueTaskExecutor;
	friend class CStringUserVariableSetValueTaskExecutor;

	void InitializeBools(const CBindingsURL& rNamespace, ISerializedComponent* pSerializedComponent, IEntityComponentUIBindingsVendor* pBindingsComponent, IEntityComponentSequencer* pSequencerComponent);
	void InitializeInts(const CBindingsURL& rNamespace, ISerializedComponent* pSerializedComponent, IEntityComponentUIBindingsVendor* pBindingsComponent, IEntityComponentSequencer* pSequencerComponent);
	void InitializeFloats(const CBindingsURL& rNamespace, ISerializedComponent* pSerializedComponent, IEntityComponentUIBindingsVendor* pBindingsComponent, IEntityComponentSequencer* pSequencerComponent);
	void InitializeStrings(const CBindingsURL& rNamespace, ISerializedComponent* pSerializedComponent, IEntityComponentUIBindingsVendor* pBindingsComponent, IEntityComponentSequencer* pSequencerComponent);
	void InitializeLocStrings(const CBindingsURL& rNamespace, ISerializedComponent* pSerializedComponent, IEntityComponentUIBindingsVendor* pBindingsComponent, IEntityComponentSequencer* pSequencerComponent);

	bool AddBindingsURL(const CBindingsURL& rNamespace, const DCString& name, size_t index);

	template<typename T, typename BindingsVarT>
	void RegisterVariableTmpl(
		SUserElementBase<T, BindingsVarT>& element,
		ISerializedComponent* pSerializedComponent,
		IEntityComponentUIBindingsVendor* pBindingsComponent,
		const DCString& name,
		const T& defaultValue,
		const TComponentPtr<const IComponent>& targetPtr);

	template<typename T, typename BindingsVarT>
	void ModifyVariableTmpl(
		std::vector<SUserElementBase<T, BindingsVarT>>& elements,
		uint32 varId,
		const T& value,
		EDirtyType dirtyType);

	template<typename T, typename BindingsVarT>
	void AuthorityChangeVariableTmpl(
		std::vector<SUserElementBase<T, BindingsVarT>>& elements,
		uint32 varId,
		const SUserVariableBase<T>& userVariable);

	template<typename T, typename BindingsVarT>
	bool SetValueTmpl(
		std::vector<SUserElementBase<T, BindingsVarT>>& elements,
		const char* name,
		const T& value);

	template<typename T, typename BindingsVarT>
	bool GetValueTmpl(
		const std::vector<SUserElementBase<T, BindingsVarT>>& elements,
		const char* name,
		T& returnValue) const;

	void OnBindingsModifyBool(const SCEvtControl_BindingsModifyBool& evt);
	void OnBindingsModifyInt(const SCEvtControl_BindingsModifyInt& evt);
	void OnBindingsModifyFloat(const SCEvtControl_BindingsModifyFloat& evt);
	void OnBindingsModifyString(const SCEvtControl_BindingsModifyString& evt);
	void OnBindingsModifyLocString(const SCEvtControl_BindingsModifyLocString& evt);

	void OnEvtSetBool(const SCEvt_UserVariables_SetBool& evt);
	void OnEvtSetInt(const SCEvt_UserVariables_SetInt& evt);
	void OnEvtSetFloat(const SCEvt_UserVariables_SetFloat& evt);
	void OnEvtSetString(const SCEvt_UserVariables_SetString& evt);
	void OnEvtSetLocString(const SCEvt_UserVariables_SetLocString& evt);

	void RmAuthorityChangeBoolVariable(const CSerializedRemoteMethodCallContext& context, uint32 varId, const SUserVariableBase<bool>& userVariable);
	void RmAuthorityChangeIntVariable(const CSerializedRemoteMethodCallContext& context, uint32 varId, const SUserVariableBase<int64>& userVariable);
	void RmAuthorityChangeFloatVariable(const CSerializedRemoteMethodCallContext& context, uint32 varId, const SUserVariableBase<float>& userVariable);
	void RmAuthorityChangeStringVariable(const CSerializedRemoteMethodCallContext& context, uint32 varId, const SUserVariableBase<CryStringT<char>>& userVariable);
	void RmAuthorityChangeLocStringVariable(const CSerializedRemoteMethodCallContext& context, uint32 varId, const SUserVariableBase<CUserVariable_LocStringData>& userVariable);

	void OnPropertiesChanged(const STreeNodeDataUpdateEvent& rEvent);

	std::map<unsigned int, size_t> m_bindingsIDToIndex;
	std::vector<SUserElementBase<bool, CBindingsVariableBool>> m_boolElements;
	std::vector<SUserElementBase<int64, CBindingsVariableInt>> m_intElements;
	std::vector<SUserElementBase<float, CBindingsVariableFloat>> m_floatElements;
	std::vector<SUserElementBase<CryStringT<char>, CBindingsVariableString>> m_stringElements;
	std::vector<SUserElementBase<CUserVariable_LocStringData, CBindingsVariableLocalization>> m_locStringElements;
	uint8 m_dirtyTypes = 0;

	CSerializedRemoteMethod<void(unsigned int, const SUserVariableBase<bool>&)> m_rmAuthorityChangeBoolVariable;
	CSerializedRemoteMethod<void(unsigned int, const SUserVariableBase<int64>&)> m_rmAuthorityChangeIntVariable;
	CSerializedRemoteMethod<void(unsigned int, const SUserVariableBase<float>&)> m_rmAuthorityChangeFloatVariable;
	CSerializedRemoteMethod<void(unsigned int, const SUserVariableBase<CryStringT<char>>&)> m_rmAuthorityChangeStringVariable;
	CSerializedRemoteMethod<void(unsigned int, const SUserVariableBase<CUserVariable_LocStringData>&)> m_rmAuthorityChangeLocStringVariable;
};

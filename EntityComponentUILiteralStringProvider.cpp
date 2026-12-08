#include "StdAfx.h"
#include "EntityComponentUILiteralStringProvider.h"

#include <CryCore/CryString.h>
#include <CryLocalization/ILocalizationManager.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <cstddef>

const char* SLiteralStringUserVariable::GetTypeName() const
{
	return "LiteralStringUserVariable";
}

const CStringHash SLiteralStringUserVariable::GetTypeNameHash() const
{
	static unsigned int hashId = CStringHash("LiteralStringUserVariable").GetHash();
	return CStringHash(hashId);
}

CIGInplaceTrie<EComponentTypeIndex>::SEntry SLiteralStringProviderComponentParams::GetComponentIdFromRecord() const
{
	return gEnv->pEntityComponentSystem->GetComponentId("LiteralStringProviderComponent");
}

const char* SLiteralStringProviderComponentParams::GetTypeName() const
{
	return "LiteralStringProviderComponentParams";
}

const CStringHash SLiteralStringProviderComponentParams::GetTypeNameHash() const
{
	static unsigned int hashId = CStringHash("LiteralStringProviderComponentParams").GetHash();
	return CStringHash(hashId);
}

struct LiteralStringProviderComponentAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CLiteralStringProviderComponent> _creator(2);
		IComponent::RegisterComponentFactory(&_creator);
	}

	virtual void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();
		static CRecordCreator<SLiteralStringProviderComponentParams> creator;
		static SDataCoreFieldDesc defs[] =
		{
			{ "strings", offsetof(SLiteralStringProviderComponentParams, m_strings), sizeof(DataCoreArray<SLiteralStringUserVariable>), eDataCoreFieldType_Array, true, nullptr }
		};
		pDC->RegisterStruct("LiteralStringProviderComponentParams", &creator, defs, 1u, "DataForgeComponentParams", false, sizeof(SLiteralStringProviderComponentParams));
	}
};

static LiteralStringProviderComponentAutoRegComponent g__LiteralStringProviderComponentAutoRegComponent;

struct CLiteralStringProviderComponent_AutoRegister : public IDataCoreStructureAutoRegister
{
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = gEnv->pSystem->GetIDataCore();
		static CRecordCreator<SLiteralStringUserVariable> creator;
		static SDataCoreFieldDesc defs[] =
		{
			{ "name", offsetof(SLiteralStringUserVariable, m_name), sizeof(DCString), eDataCoreFieldType_String, false, nullptr },
			{ "defaultValue", offsetof(SLiteralStringUserVariable, m_defaultValue), sizeof(DCString), eDataCoreFieldType_String, false, nullptr }
		};
		pDC->RegisterStruct("LiteralStringUserVariable", &creator, defs, 2u, nullptr, false, sizeof(SLiteralStringUserVariable));
	}
};

static CLiteralStringProviderComponent_AutoRegister s__CLiteralStringProviderComponent_AutoRegister;

void CLiteralStringProviderComponent::PostInitialize()
{
	const TComponentPtr<const IEntityComponentUIBindingsVendor> pBindingsComponent = GetEntity()->GetComponent<IEntityComponentUIBindingsVendor>();
	if (pBindingsComponent)
	{
		CryStackStringT<char, 512> nameLowerCase;
		const TComponentPtr<const IComponent> targetPtr = GetComponentPtr();
		const SLiteralStringProviderComponentParams& params = static_cast<const SLiteralStringProviderComponentParams&>(GetDataCoreParams());
		const size_t count = params.m_strings.size();
		if (m_bvOutputLocStrings.Size() != count)
		{
			m_bvOutputLocStrings.Resize(count);
		}
		for (size_t i = 0; i < count; ++i)
		{
			const SLiteralStringUserVariable& entry = params.m_strings[i];
			if (entry.m_name.empty())
			{
				CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[Bindings] LiteralString entry %d is empty", static_cast<int>(i));
			}
			else
			{
				CBindingsVariableLocalization& locVar = m_bvOutputLocStrings[i];
				locVar = CLocString::CreateFormatted(L"%", entry.m_defaultValue.c_str());
				pBindingsComponent->RegisterVariable(locVar, entry.m_name.c_str(), targetPtr, -1);
			}
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[Bindings] LiteralStringProviderComponent - no Vendor found for '%s'", GetEntity()->GetName());
	}
}

uint64 CLiteralStringProviderComponent::GetEventSubscriptions() const
{
	return ENTITY_EVENT_BIT(ENTITY_EVENT_EDITOR_PROPERTY_CHANGED);
}

void CLiteralStringProviderComponent::ProcessEvent(SEntityEvent& event)
{
	if (event.event == ENTITY_EVENT_EDITOR_PROPERTY_CHANGED)
	{
		const SLiteralStringProviderComponentParams& params = static_cast<const SLiteralStringProviderComponentParams&>(GetDataCoreParams());
		const size_t count = params.m_strings.size();
		for (size_t i = 0; i < count; ++i)
		{
			const char* defaultValue = params.m_strings[i].m_defaultValue.c_str();
			if (static_cast<int>(i) < static_cast<int>(m_bvOutputLocStrings.Size()) && static_cast<int>(i) >= 0)
			{
				m_bvOutputLocStrings[static_cast<int>(i)] = CLocString::CreateFormatted(L"%", defaultValue);
			}
		}
	}
}

void CLiteralStringProviderComponent::SetLiteralString(const int index, const char* newString)
{
	if (index >= 0 && static_cast<size_t>(index) < m_bvOutputLocStrings.Size())
	{
		m_bvOutputLocStrings[static_cast<size_t>(index)] = CLocString::CreateFormatted(L"%", newString);
	}
}

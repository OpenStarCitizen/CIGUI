#include "StdAfx.h"
#include "EntityComponentUICanvasDecalDescriptor.h"

#include <CryCore/Assert/CigAssert.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <ICIGUI/ICanvasDecalManager.h>
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <cstddef>

struct SUICanvasDecalDescriptorEntityComponentParams : public SDataCoreComponentParams
{
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_pCanvas;

	static const char* TypeName()
	{
		return "UICanvasDecalDescriptorEntityComponentParams";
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
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUICanvasDecalDescriptor");
	}
};

class EntityComponentUICanvasDecalDescriptorAutoRegComponent : public SAutoRegisterDataCoreComponent
{
public:
	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUICanvasDecalDescriptor> _creator(
			2u,
			gEnv->pCigProfile->FetchScopeHandle("CreateComponent (%s)", "EntityComponentUICanvasDecalDescriptor"),
			gEnv->pCigProfile->FetchScopeHandle("ConstructComponent (%s)", "EntityComponentUICanvasDecalDescriptor"),
			gEnv->pCigProfile->FetchScopeHandle("DestructComponent (%s)", "EntityComponentUICanvasDecalDescriptor"));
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
		static SRecordCreator<SUICanvasDecalDescriptorEntityComponentParams> creator;
		static SDataCoreFieldDesc defs[1] = {
			{ "pCanvas", offsetof(SUICanvasDecalDescriptorEntityComponentParams, m_pCanvas), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false }
		};
		pDataCore->RegisterStruct(
			"UICanvasDecalDescriptorEntityComponentParams",
			&creator,
			defs,
			1u,
			"DataForgeComponentParams",
			false,
			sizeof(SUICanvasDecalDescriptorEntityComponentParams));
	}
};

static EntityComponentUICanvasDecalDescriptorAutoRegComponent g__EntityComponentUICanvasDecalDescriptorAutoRegComponent;

void CEntityComponentUICanvasDecalDescriptor::RegisterWithExternalSystems()
{
	const SUICanvasDecalDescriptorEntityComponentParams* pParams = static_cast<const SUICanvasDecalDescriptorEntityComponentParams*>(GetDataCoreParams());
	if (pParams->m_pCanvas.GetRootStruct() != nullptr)
	{
		m_UID.m_canvasId = pParams->m_pCanvas.GetGUID();
		if (IEntityComponentUIBindingsConsumer* pConsumer = GetBindingsConsumer())
		{
			m_UID.m_vendorsId = pConsumer->CreateVendorUID();
		}
	}
	else
	{
		m_UID.m_canvasId = CryGUID::Null();
		m_UID.m_vendorsId = 0;
	}

	if (!m_UID.m_canvasId.IsNull())
	{
		g_pCIGUI->GetCanvasDecalManager()->Register(GetComponentPtr());
	}
}

void CEntityComponentUICanvasDecalDescriptor::RefreshVendorUID()
{
	if (!m_UID.m_canvasId.IsNull())
	{
		if (IEntityComponentUIBindingsConsumer* pConsumer = GetBindingsConsumer())
		{
			const uint64 newVendorsId = pConsumer->CreateVendorUID();
			if (m_UID.m_vendorsId != newVendorsId)
			{
				g_pCIGUI->GetCanvasDecalManager()->Unregister(GetComponentPtr());
				m_UID.m_vendorsId = newVendorsId;
				g_pCIGUI->GetCanvasDecalManager()->Register(GetComponentPtr());
			}
		}
	}
}

void CEntityComponentUICanvasDecalDescriptor::UnregisterFromExternalSystems()
{
	g_pCIGUI->GetCanvasDecalManager()->Unregister(GetComponentPtr());
}

TDecalCanvasDescID CEntityComponentUICanvasDecalDescriptor::GetUID() const
{
	return m_UID;
}

bool CEntityComponentUICanvasDecalDescriptor::IsValid() const
{
	return static_cast<bool>(m_pEntityPtr);
}

const SBuildingBlocks_CanvasDef& CEntityComponentUICanvasDecalDescriptor::GetCanvas() const
{
	static const SBuildingBlocks_CanvasDef s_nullCanvas;
	const SUICanvasDecalDescriptorEntityComponentParams* pParams = static_cast<const SUICanvasDecalDescriptorEntityComponentParams*>(GetDataCoreParams());
	if (const SBuildingBlocks_CanvasDef* pCanvas = pParams->m_pCanvas.GetRootStruct())
	{
		return *pCanvas;
	}
	return s_nullCanvas;
}

IEntityComponentUIBindingsConsumer* CEntityComponentUICanvasDecalDescriptor::GetBindingsConsumer() const
{
	TComponentPtr<const IEntityComponentUIBindingsConsumer> pConsumer = IComponent::GetComponent<IEntityComponentUIBindingsConsumer>(m_pEntityPtr);
	return pConsumer ? const_cast<IEntityComponentUIBindingsConsumer*>(pConsumer.get()) : nullptr;
}

const char* CEntityComponentUICanvasDecalDescriptor::GetDevelopmentName() const
{
	return m_pEntityPtr->GetName();
}

void CEntityComponentUICanvasDecalDescriptor::ProcessEvent(SEntityEvent& entEvent)
{
	if (!m_UID.m_canvasId.IsNull()
		&& m_pEntityPtr
		&& !m_pEntityPtr->IsGarbage()
		&& (entEvent.event == ENTITY_EVENT_LINK || entEvent.event == ENTITY_EVENT_DELINK)
		&& GetBindingsConsumer() != nullptr)
	{
		g_pCIGUI->GetCanvasDecalManager()->Unregister(GetComponentPtr());
		if (const SEntityLink* pLink = reinterpret_cast<const SEntityLink*>(entEvent.nParam[0]))
		{
			if (pLink->pLinkEntity)
			{
				TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = pLink->pLinkEntity->GetComponent<IEntityComponentUIBindingsVendor>();
				if (pVendor)
				{
					m_UID.m_vendorsId ^= pLink->pLinkEntity.GetId().m_value;
				}
			}
		}
		g_pCIGUI->GetCanvasDecalManager()->Register(GetComponentPtr());
	}
}
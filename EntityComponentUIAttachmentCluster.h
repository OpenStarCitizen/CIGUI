#pragma once

#include <CryCore/CryString.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryCore/smartptr.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryMath/Cry_Math.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IEntityComponentUIAttachmentCluster.h>
#include <map>
#include <memory>

struct IAttachment;
struct ICharacterInstance;
struct IMaterial;
struct IMatrixStackAttachment;
struct IStatObj;

class CEntityComponentUIAttachmentCluster : public IEntityComponentUIAttachmentCluster
{
public:
	struct SStatObject
	{
		CryStringT<char> m_sJointName;
		_smart_ptr<IStatObj> m_pStatObj;
		Vec3_tpl<float> m_vOffset;
	};

	CEntityComponentUIAttachmentCluster()
		: m_uNextHandle(0)
	{
	}

	~CEntityComponentUIAttachmentCluster() override = default;

	static CIGInplaceTrie<EComponentTypeIndex>::SEntry GetUniqueComponentId()
	{
		static int16 s_componentTypeIndex = -1;
		if (s_componentTypeIndex == -1)
		{
			s_componentTypeIndex = static_cast<int16>(gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIAttachmentCluster").m_value);
		}
		CIGInplaceTrie<EComponentTypeIndex>::SEntry entry;
		entry.m_value = static_cast<EComponentTypeIndex>(s_componentTypeIndex);
		return entry;
	}

	bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == IEntityComponentUIAttachmentCluster::GetUniqueComponentId())
		{
			return true;
		}
		return IEntityComponentUIAttachmentCluster::IsCompatible(componentId);
	}

	EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (s_profileMarker.m_nValue == 0)
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIAttachmentCluster");
		}
		return s_profileMarker;
	}

	void UnregisterFromExternalSystems() override {}
	void PostInitialize() override;
	void RegisterWithExternalSystems() override;

	int CreateAttachment(const char* pszJointName, const char* pszName, const _smart_ptr<IMaterial>& pReplacementMaterial) override;
	void RemoveAttachment(int uHandle) override;
	IAttachment* GetAttachment(int uHandle) override;
	IMatrixStackAttachment* GetAttachmentObject(int uHandle) override;
	_smart_ptr<IStatObj> GetStatObjByName(const char* pszName) override;

private:
	ICharacterInstance* GetCharacter();
	void Load(const char* szGeomFile);

	int m_uNextHandle;
	std::map<CryStringT<char>, std::unique_ptr<SStatObject>> m_mapStatObjects;
	std::map<int, _smart_ptr<IAttachment>> m_mapAttachments;
};

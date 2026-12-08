#include "StdAfx.h"
#include "EntityComponentUIAttachmentCluster.h"

#include <CryAnimation/IAttachment.h>
#include <CryAnimation/ICryAnimation.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryEntitySystem/IEntitySnapshot.h>
#include <CryGame/IGame.h>
#include <CryGame/IInnerThoughtSystem.h>
#include <CryMath/Cry_Geo.h>
#include <cmath>
#include <utility>

struct SEntityComponentAttachmentClusterParams : public SDataCoreComponentParams
{
	const char* GetTypeName() const override
	{
		return "SEntityComponentAttachmentClusterParams";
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
			hashId = CStringHash("SEntityComponentAttachmentClusterParams").m_hash;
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
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIAttachmentCluster");
	}
};

struct EntityComponentUIAttachmentClusterAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIAttachmentCluster> _creator(
			2,
			gEnv->pCigProfile->FetchScopeHandle("CreateComponent (%s)", "EntityComponentUIAttachmentCluster"),
			gEnv->pCigProfile->FetchScopeHandle("ConstructComponent (%s)", "EntityComponentUIAttachmentCluster"),
			gEnv->pCigProfile->FetchScopeHandle("DestructComponent (%s)", "EntityComponentUIAttachmentCluster"));
		IComponent::RegisterComponentFactory(&_creator);
	}

	void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		static SRecordCreator<SEntityComponentAttachmentClusterParams> creator;
		static SDataCoreFieldDesc defs;
		gEnv->pSystem->GetIDataCore()->RegisterStruct(
			"SEntityComponentAttachmentClusterParams",
			&creator,
			&defs,
			0,
			"DataForgeComponentParams",
			false,
			sizeof(SEntityComponentAttachmentClusterParams));
	}
};

static EntityComponentUIAttachmentClusterAutoRegComponent g__EntityComponentUIAttachmentClusterAutoRegComponent;

void CEntityComponentUIAttachmentCluster::PostInitialize()
{
	std::shared_ptr<const IEntitySnapshot> pSnapshot = GetEntity()->GetSnapshot();
	if (pSnapshot != nullptr)
	{
		if (TComponentPtr<IEntityRenderProxy> pRenderProxy = QueryComponent<IEntityRenderProxy>())
		{
			AABB_tpl<float> bounding;
			bounding.min.x = NAN;
			bounding.min.y = NAN;
			bounding.min.z = NAN;
			bounding.max.x = NAN;
			bounding.max.y = NAN;
			bounding.max.z = NAN;
			if (pSnapshot->Get("AttCluster.AABB", bounding))
			{
				pRenderProxy->SetLocalBounds(bounding, true);
			}
		}

		CryStringT<char> path;
		if (pSnapshot->Get("AttCluster.geomFile", path))
		{
			Load(path.c_str());
		}
	}
}

void CEntityComponentUIAttachmentCluster::RegisterWithExternalSystems()
{
	std::shared_ptr<const IEntitySnapshot> pSnapshot = GetEntity()->GetSnapshot();
	if (pSnapshot != nullptr)
	{
		bool depth = false;
		if (pSnapshot->Get("AttCluster.depth", depth))
		{
			if (IInnerThoughtSystem* pInnerThoughtSystem = gEnv->pGame->GetInnerThoughtSystem())
			{
				pInnerThoughtSystem->RegisterEntity(GetEntityPtr(), depth);
			}
		}
	}
}

ICharacterInstance* CEntityComponentUIAttachmentCluster::GetCharacter()
{
	return GetEntity()->GetCharacter(0);
}

IMatrixStackAttachment* CEntityComponentUIAttachmentCluster::GetAttachmentObject(int uHandle)
{
	std::map<int, _smart_ptr<IAttachment>>::const_iterator it = m_mapAttachments.find(uHandle);
	if (it == m_mapAttachments.end() || it->second == nullptr)
	{
		return nullptr;
	}

	std::shared_ptr<IAttachmentObject> pAttachmentObject = it->second->GetIAttachmentObject().lock();
	if (pAttachmentObject != nullptr && pAttachmentObject->GetAttachmentType() == 9)
	{
		return static_cast<IMatrixStackAttachment*>(pAttachmentObject.get());
	}
	return nullptr;
}

_smart_ptr<IStatObj> CEntityComponentUIAttachmentCluster::GetStatObjByName(const char* pszName)
{
	if (pszName == nullptr || *pszName == '\0')
	{
		return nullptr;
	}

	std::map<CryStringT<char>, std::unique_ptr<SStatObject>>::const_iterator it = m_mapStatObjects.find(CryStringT<char>(pszName));
	if (it == m_mapStatObjects.end())
	{
		return nullptr;
	}
	return it->second->m_pStatObj;
}

int CEntityComponentUIAttachmentCluster::CreateAttachment(const char* pszJointName, const char* pszName, const _smart_ptr<IMaterial>& pReplacementMaterial)
{
	if (pszName == nullptr || *pszName == '\0')
	{
		return -1;
	}

	std::map<CryStringT<char>, std::unique_ptr<SStatObject>>::const_iterator it = m_mapStatObjects.find(CryStringT<char>(pszName));
	if (it == m_mapStatObjects.end())
	{
		return -1;
	}

	_smart_ptr<IStatObj> pStatObj = it->second->m_pStatObj;
	if (pStatObj == nullptr)
	{
		return -1;
	}

	ICharacterInstance* pCharacter = GetEntity()->GetCharacter(0);
	if (pCharacter == nullptr)
	{
		return -1;
	}

	CryStringT<char> attachmentName;
	attachmentName.Format("%d", m_uNextHandle);

	IMatrixStackAttachment::SCreateParams createParams;
	createParams.m_pStatObj = pStatObj;
	createParams.m_pReplacementMaterial = pReplacementMaterial;
	createParams.m_vOffset = Vec3Constants<float>::fVec3_Zero;

	std::shared_ptr<IAttachmentObject> pStackAtt = gEnv->pCharacterManager->CreateAttachmentObject(createParams);
	IAttachment* pAttachment = pCharacter->GetIAttachmentManager()->CreateAttachment(
		pszJointName,
		pStackAtt,
		attachmentName.c_str(),
		QuatT(IDENTITY),
		0,
		15);
	if (pAttachment == nullptr)
	{
		return -1;
	}

	const int handle = m_uNextHandle;
	pAttachment->SetAttRelativeDefault(QuatT(IDENTITY));
	m_mapAttachments.emplace(handle, pAttachment);
	++m_uNextHandle;
	return handle;
}

void CEntityComponentUIAttachmentCluster::RemoveAttachment(int uHandle)
{
	std::map<int, _smart_ptr<IAttachment>>::iterator it = m_mapAttachments.find(uHandle);
	if (it != m_mapAttachments.end())
	{
		_smart_ptr<IAttachment> pAttachment = it->second;
		m_mapAttachments.erase(it);
		pAttachment->ClearBinding(0, std::shared_ptr<IAttachmentObject>());
	}
}

IAttachment* CEntityComponentUIAttachmentCluster::GetAttachment(int uHandle)
{
	std::map<int, _smart_ptr<IAttachment>>::const_iterator it = m_mapAttachments.find(uHandle);
	if (it == m_mapAttachments.end())
	{
		return nullptr;
	}
	return it->second.get();
}

void CEntityComponentUIAttachmentCluster::Load(const char* szGeomFile)
{
	if (szGeomFile == nullptr || *szGeomFile == '\0')
	{
		return;
	}

	if (GetEntity()->LoadCharacter(0, szGeomFile, 0, 0) == -1)
	{
		return;
	}

	ICharacterInstance* pCharacter = GetCharacter();
	if (pCharacter == nullptr)
	{
		return;
	}

	IDefaultSkeleton& rDefaultSkeleton = pCharacter->GetIDefaultSkeleton();
	pCharacter->SetFlags(pCharacter->GetFlags() | 0x10);

	ISkeletonPose* pSkeletonPose = pCharacter->GetISkeletonPose();
	if (pSkeletonPose == nullptr)
	{
		return;
	}

	const uint32 jointCount = pCharacter->GetIDefaultSkeleton().GetJointCount();
	for (uint32 i = 0; i < jointCount; ++i)
	{
		const char* szJointName = rDefaultSkeleton.GetJointNameByID(i);
		if (szJointName != nullptr)
		{
			_smart_ptr<IStatObj> statObj = pSkeletonPose->GetStatObjOnJoint(i);
			if (statObj != nullptr)
			{
				std::unique_ptr<SStatObject> pStatObject = std::make_unique<SStatObject>();
				const QuatT& relJoint = pSkeletonPose->GetRelJointByID(i);
				pStatObject->m_sJointName = szJointName;
				pStatObject->m_pStatObj = statObj;
				pStatObject->m_vOffset = relJoint.t;
				m_mapStatObjects[CryStringT<char>(szJointName)] = std::move(pStatObject);
			}
		}
		pSkeletonPose->SetStatObjOnJoint(i, nullptr, nullptr, -1, 0.0f, -1.0f);
	}
}

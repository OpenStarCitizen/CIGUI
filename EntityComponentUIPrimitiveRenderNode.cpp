#include "StdAfx.h"
#include "EntityComponentUIPrimitiveRenderNode.h"

#include <ICIGUI/ICIGUI.h>
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectPrimitiveRenderNode.h"
#include "PrimitiveRenderNode.h"
#include "RenderToTextureLinks.h"
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IRenderToTextureObject.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryCore/Tracing/CigTrace.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryEntitySystem/IZoneSystem.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryGame/ISolarSystem.h>
#include <CryRenderer/IMaterial.h>
#include <CryScriptSystem/IScriptSystem.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>
#include <ICIGUI/IDebugGUI_Primitives.h>
#include <algorithm>
#include <cstddef>

CIGInplaceTrie<EComponentTypeIndex>::SEntry SUIPrimitiveRenderNodeEntityComponentParams::GetComponentIdFromRecord() const
{
	return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUISimpleRenderNode");
}

const char* SUIPrimitiveRenderNodeEntityComponentParams::GetTypeName() const
{
	return "UISimpleRenderNodeEntityComponentParams";
}

const char* SUIPrimitiveRenderNodeEntityComponentParams::GetInheritsFromName() const
{
	return SDataCoreComponentParams::GetTypeName();
}

const CStringHash SUIPrimitiveRenderNodeEntityComponentParams::GetTypeNameHash() const
{
	return TypeNameHash();
}

const CStringHash SUIPrimitiveRenderNodeEntityComponentParams::GetInheritsFromNameHash() const
{
	return SDataCoreComponentParams::GetTypeNameHash();
}

const CStringHash SUIPrimitiveRenderNodeEntityComponentParams::TypeNameHash()
{
	static unsigned int hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash("UISimpleRenderNodeEntityComponentParams");
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

void SUIPrimitiveRenderNodeEntityComponentParams::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SDataCoreRecordCreator<SUIPrimitiveRenderNodeEntityComponentParams> creator;
	static SDataCoreFieldDesc defs[9] =
	{
		{ "materialName", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_defaultMaterialName), sizeof(DCString), eDCFT_String, false, nullptr },
		{ "minimumBounds", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_minimumBounds), sizeof(float), eDCFT_Float, false, nullptr },
		{ "sortDistance", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_sortDistance), sizeof(float), eDCFT_Float, false, nullptr },
		{ "fixedScaleMin", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_fixedScaleMin), sizeof(float), eDCFT_Float, false, nullptr },
		{ "fixedScaleMax", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_fixedScaleMax), sizeof(float), eDCFT_Float, false, nullptr },
		{ "cardStageRadius", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_cardStageRadius), sizeof(float), eDCFT_Float, false, nullptr },
		{ "flattenBehavior", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_flattenBehavior), sizeof(EBuildingBlocksFlattenBehavior::Enum), eDCFT_Enum, false, nullptr },
		{ "interference", offsetof(SUIPrimitiveRenderNodeEntityComponentParams, m_interference), sizeof(float), eDCFT_Float, false, nullptr },
		{ nullptr, 0, 0, eDCFT_Invalid, false, nullptr }
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		8u,
		"DataForgeComponentParams",
		bDoPostLoad,
		sizeof(SUIPrimitiveRenderNodeEntityComponentParams));
}

struct EntityComponentUIPrimitiveRenderNodeAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	virtual void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		SUIPrimitiveRenderNodeEntityComponentParams::Register("UISimpleRenderNodeEntityComponentParams", GetISystem()->GetIDataCore(), false);
	}

	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIPrimitiveRenderNode> _creator("EntityComponentUISimpleRenderNode", 2);
		IComponent::RegisterComponentFactory(&_creator);
	}

	virtual void RegisterFlownode() override {}
};

static EntityComponentUIPrimitiveRenderNodeAutoRegComponent g__EntityComponentUIPrimitiveRenderNodeAutoRegComponent;

struct EBuildingBlocksFlattenBehavior_AutoRegister : public IDataCoreStructureAutoRegister
{
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Enums must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = GetISystem()->GetIDataCore();
		static std::map<CryStringT<char>, int> values =
		{
			{ "None", 0 },
			{ "FlattenAs3D", 1 },
			{ "FlattenAs2D", 2 }
		};
		pDC->RegisterEnumerable("EBuildingBlocksFlattenBehavior", sizeof(EBuildingBlocksFlattenBehavior::Enum), &values, "EBuildingBlocksFlattenBehavior::Enum");
	}
};

static EBuildingBlocksFlattenBehavior_AutoRegister s__EBuildingBlocksFlattenBehavior_AutoRegister;

CEntityComponentUIPrimitiveRenderNode::CEntityComponentUIPrimitiveRenderNode()
	: m_lock("m_lock")
	, m_idCount(0)
	, m_minimumBounds(AABB_tpl<float>::RESET)
	, m_updateEnabled(false)
	, m_updateBoundsRequest(false)
	, m_isHolographic(false)
	, m_interference(0.0f)
{
}

void CEntityComponentUIPrimitiveRenderNode::Initialize()
{
	const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
	SetInterference(pParams->m_interference);

	const float halfBounds = pParams->m_minimumBounds * 0.5f;
	m_minimumBounds = AABB_tpl<float>(
		Vec3_tpl<float>(-halfBounds, -halfBounds, -halfBounds),
		Vec3_tpl<float>(halfBounds, halfBounds, halfBounds));

	if (IEntity* pEntity = GetEntity())
	{
		if (IEntityScriptProxy* pScriptProxy = pEntity->GetScriptProxy())
		{
			if (IScriptTable* pProperties = pScriptProxy->GetProperties())
			{
				pProperties->BeginSetGetChain();
				bool bHolographic = false;
				if (pProperties->GetValue("Holographic", bHolographic))
				{
					SetAsHolographicObject(bHolographic);
				}
				pProperties->EndSetGetChain();
			}
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::RegisterWithExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IPrimitivesMonitor* pPrimitivesMonitor = static_cast<DebugGuiUser::IPrimitivesMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_Primitivess));
		if (pPrimitivesMonitor != nullptr)
		{
			pPrimitivesMonitor->AddComponent(GetComponentPtr());
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::UnregisterFromExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IPrimitivesMonitor* pPrimitivesMonitor = static_cast<DebugGuiUser::IPrimitivesMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_Primitivess));
		if (pPrimitivesMonitor != nullptr)
		{
			pPrimitivesMonitor->RemoveComponent(GetComponentPtr());
		}
	}

	for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		SAFE_DELETE(slotPair.second);
	}
	m_slots.clear();
}

uint64 CEntityComponentUIPrimitiveRenderNode::GetEventSubscriptions() const
{
	return 0x100003C01ULL;
}

void CEntityComponentUIPrimitiveRenderNode::ProcessEvent(SEntityEvent& entEvent)
{
	if (const IEntity* pEntity = GetEntity())
	{
		switch (entEvent.event)
		{
		case ENTITY_EVENT_XFORM:
		{
			for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
			{
				slotPair.second->OnEventXForm(pEntity);
			}
			break;
		}
		case ENTITY_EVENT_LINK:
		case ENTITY_EVENT_DELINK:
		{
			const IEntityLink* pLink = reinterpret_cast<const IEntityLink*>(entEvent.nParam[0]);
			if (pLink != nullptr && pLink->entityPtr && strnicmp(pLink->name.c_str(), "forward", 7) == 0)
			{
				m_forwardProxyPtr = (entEvent.event == ENTITY_EVENT_LINK) ? pLink->entityPtr : IEntityPtr();
			}
			break;
		}
		case ENTITY_EVENT_HIDE:
		case ENTITY_EVENT_UNHIDE:
		{
			for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
			{
				if (CPrimitiveRenderNode* pRenderNode = slotPair.second->m_pRenderNode)
				{
					unsigned int flags = pRenderNode->m_dwRndFlags;
					if (entEvent.event == ENTITY_EVENT_HIDE)
					{
						flags |= ERF_HIDDEN;
					}
					else
					{
						flags &= ~ERF_HIDDEN;
					}
					pRenderNode->IRenderNode::SetRndFlags(flags);
				}
			}
			break;
		}
		case ENTITY_EVENT_MOVE_TO_ZONE:
		{
			for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
			{
				slotPair.second->OnEventMoveToZone(pEntity);
			}
			break;
		}
		default:
			break;
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::SetOnPropertyChangedCallbacks(const CigFunction<void(const char*, CigFunction<void(const STreeNodeDataUpdateEvent&)>)>& fnSetOnPropertyChangedCallback)
{
	SetOnPropertyChangedCallback("", fnSetOnPropertyChangedCallback, functor(*this, &CEntityComponentUIPrimitiveRenderNode::OnPropertiesChanged));
}

float CEntityComponentUIPrimitiveRenderNode::GetStreamingAndUpdateRadius() const
{
	AABB_tpl<float> totalBounds = m_minimumBounds;
	for (const std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		const SSlot* pSlot = slotPair.second;
		if (pSlot->m_pRenderNode != nullptr && pSlot->m_pRTTOwner == nullptr)
		{
			const AABB_tpl<float> renderNodeBounds = pSlot->m_pRenderNode->GetLocalBounds();
			const float nodeRadiusSq = (renderNodeBounds.min.x <= renderNodeBounds.max.x)
				? ((renderNodeBounds.max - renderNodeBounds.min) * 0.5f).GetLengthSquared()
				: 0.0f;
			const float totalRadiusSq = (totalBounds.min.x <= totalBounds.max.x)
				? ((totalBounds.max - totalBounds.min) * 0.5f).GetLengthSquared()
				: 0.0f;
			if (totalRadiusSq <= nodeRadiusSq)
			{
				totalBounds = renderNodeBounds;
			}
			else
			{
				totalBounds.Add(renderNodeBounds);
			}
		}
	}
	if (totalBounds.min.x <= totalBounds.max.x)
	{
		return std::max(totalBounds.min.GetLength(), totalBounds.max.GetLength());
	}
	return 0.0f;
}

void CEntityComponentUIPrimitiveRenderNode::HandleComponentEvent(const SCEvt_RegisterRuntimeImageSource& rEvent)
{
	const IEntity* pEntity = GetEntity();
	if (rEvent.m_imageSource <= 0 || rEvent.m_imageSource > 14 || (pEntity != nullptr && pEntity->IsGarbage()))
	{
		if (rEvent.m_imageSource == RuntimeImageSource::None)
		{
			CRY_ASSERT_MESSAGE(rEvent.m_imageSource != RuntimeImageSource::None, "Invalid imageSource %d", static_cast<int>(rEvent.m_imageSource));
		}
		return;
	}

	m_runtimeImageSources[rEvent.m_imageSource] = rEvent.m_rttWrapperPtr;
	for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		SSlot* pSlot = slotPair.second;
		if (pSlot->m_imageSource == rEvent.m_imageSource)
		{
			pSlot->UpdateImageSourcePtr(rEvent.m_rttWrapperPtr);
		}
	}

	if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = rEvent.m_rttWrapperPtr.lock())
	{
		AddAllRenderLayerNodesToRTTO(pWrapper->m_pRTTO.get(), 8u);
	}
}

void CEntityComponentUIPrimitiveRenderNode::HandleComponentEvent(const SCEvt_UnregisterRuntimeImageSource& rEvent)
{
	if (rEvent.m_imageSource == RuntimeImageSource::None)
	{
		return;
	}

	if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = m_runtimeImageSources[rEvent.m_imageSource].lock())
	{
		RemoveAllRenderLayerNodesFromRTTO(pWrapper->m_pRTTO.get(), 8u);
	}
	m_runtimeImageSources[rEvent.m_imageSource].reset();

	for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		SSlot* pSlot = slotPair.second;
		if (pSlot->m_imageSource == rEvent.m_imageSource)
		{
			pSlot->UpdateImageSourcePtr(std::weak_ptr<SRenderToTextureObjectWrapper>());
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::HandleComponentEvent(const SCEvt_UnregisterRuntimeVolume& rEvent)
{
	VectorMap<int, std::weak_ptr<SRenderToTextureObjectWrapper>>::iterator it = m_runtimeVolumes.find(rEvent.m_rttoId);
	if (it != m_runtimeVolumes.end())
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = it->second.lock())
		{
			RemoveAllRenderLayerNodesFromRTTO(pWrapper->m_pRTTO.get(), 8u);
		}
		m_runtimeVolumes.erase(it);
	}
}

const char* CEntityComponentUIPrimitiveRenderNode::GetDefaultMaterialName() const
{
	const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
	return pParams->m_defaultMaterialName.c_str();
}

float CEntityComponentUIPrimitiveRenderNode::GetCardStageRadius() const
{
	const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
	return pParams->m_cardStageRadius;
}

EBuildingBlocksFlattenBehavior::Enum CEntityComponentUIPrimitiveRenderNode::GetFlattenBehavior() const
{
	const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
	return pParams->m_flattenBehavior;
}

size_t CEntityComponentUIPrimitiveRenderNode::GetTotalPrimitiveCount() const
{
	size_t totalCount = 0;
	for (const std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		if (const CPrimitiveRenderNode* pRenderNode = slotPair.second->m_pRenderNode)
		{
			totalCount += pRenderNode->GetPrimCount();
		}
	}
	return totalCount;
}

unsigned int CEntityComponentUIPrimitiveRenderNode::AddSlot(
	const char* materialName,
	uint8 layer,
	IBuildingBlocksPreviewScene& rPreviewScene,
	bool makeUnique,
	RuntimeImageSource::Enum imageSource,
	unsigned int groupId,
	bool sortViaPivot,
	bool enablePrimitiveDepthSort)
{
	const char* resolvedMaterialName = materialName;
	if (resolvedMaterialName == nullptr || resolvedMaterialName[0] == '\0')
	{
		resolvedMaterialName = GetDefaultMaterialName();
	}

	const uint8 renderLayer = static_cast<uint8>(rPreviewScene.GetRenderLayer());
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");

	CryStackStringT<char, 512> tmpName;
	if (makeUnique)
	{
		++m_idCount;
		tmpName.Format(
			"%s_%u_%u_%u_%u_%u_%u_%u (%u)",
			resolvedMaterialName,
			layer,
			renderLayer,
			rPreviewScene.GetSlotId(),
			static_cast<uint8>(imageSource),
			groupId,
			sortViaPivot,
			enablePrimitiveDepthSort,
			m_idCount);
	}
	else
	{
		tmpName.Format(
			"%s_%u_%u_%u_%u_%u_%u_%u",
			resolvedMaterialName,
			layer,
			renderLayer,
			rPreviewScene.GetSlotId(),
			static_cast<uint8>(imageSource),
			groupId,
			sortViaPivot,
			enablePrimitiveDepthSort);
	}

	const CStringHash stringHash(tmpName.c_str());
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(stringHash);
	if (it == m_slots.end())
	{
		SSlot* pNewSlot = new SSlot(
			resolvedMaterialName,
			rPreviewScene.GetRenderToTextureOwner(),
			layer,
			renderLayer,
			imageSource,
			m_runtimeImageSources[imageSource],
			rPreviewScene.GetPickableObject(),
			sortViaPivot,
			enablePrimitiveDepthSort,
			this);
		m_slots.emplace(stringHash, pNewSlot);
	}
	else
	{
		++it->second->m_refCount;
	}

	return stringHash.m_hash;
}

unsigned int CEntityComponentUIPrimitiveRenderNode::AddSlot(const char* materialName, bool enablePrimitiveDepthSort)
{
	const char* resolvedMaterialName = materialName;
	if (resolvedMaterialName == nullptr || resolvedMaterialName[0] == '\0')
	{
		resolvedMaterialName = GetDefaultMaterialName();
	}

	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	CryStackStringT<char, 512> tmpName;
	tmpName.Format("%s_%u", resolvedMaterialName, static_cast<unsigned int>(enablePrimitiveDepthSort));

	const CStringHash stringHash(tmpName.c_str());
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(stringHash);
	if (it == m_slots.end())
	{
		SSlot* pNewSlot = new SSlot(
			resolvedMaterialName,
			nullptr,
			5u,
			0,
			RuntimeImageSource::None,
			m_runtimeImageSources[0],
			nullptr,
			false,
			enablePrimitiveDepthSort,
			this);
		m_slots.emplace(stringHash, pNewSlot);
	}
	else
	{
		++it->second->m_refCount;
	}

	return stringHash.m_hash;
}

void CEntityComponentUIPrimitiveRenderNode::RemoveSlot(unsigned int slotId)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it != m_slots.end() && it->second->m_refCount-- == 1)
	{
		SAFE_DELETE(it->second);
		m_slots.erase(it);
	}
}

void CEntityComponentUIPrimitiveRenderNode::AddPickable(unsigned int slotId, IPickableObject& rPickable)
{
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it == m_slots.end())
	{
		return;
	}

	SSlot* pSlot = it->second;
	if (IEntity* pEntity = GetEntity())
	{
		const bool hadRenderNode = (pSlot->m_pRenderNode != nullptr);
		const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
		pSlot->CreateNode(
			pParams->m_minimumBounds,
			pParams->m_sortDistance,
			pParams->m_fixedScaleMin,
			pParams->m_fixedScaleMax,
			m_isHolographic,
			pEntity->GetZone(),
			pEntity->GetWorldTM(),
			pEntity->IsHidden());

		if (pSlot->m_pPickableObject == nullptr && pSlot->m_pRenderNode != nullptr && pSlot->m_pParentPickable != nullptr)
		{
			pSlot->m_pPickableObject = new CPickableObjectPrimitiveRenderNode(pSlot->m_pRenderNode, m_pEntityPtr);
		}

		if (pSlot->m_pPickableObject != nullptr)
		{
			pSlot->m_pPickableObject->SetParent(pSlot->m_pParentPickable);
			rPickable.SetParent(pSlot->m_pPickableObject);
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_ERROR_DBGBRK,
				"[BuildingBlocks] %s : Entity '%s' : Failed to add",
				"CEntityComponentUIPrimitiveRenderNode::AddPickable",
				pEntity->GetName());
		}

		if (pSlot->m_pRenderNode != nullptr && !hadRenderNode && pSlot->m_renderLayer == 8)
		{
			AddRenderLayerNodeToRuntimeImages(pSlot->m_pRenderNode, 8u);
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::RemovePickable(unsigned int slotId, IPickableObject& rPickable)
{
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it == m_slots.end())
	{
		return;
	}

	SSlot* pSlot = it->second;
	rPickable.SetParent(nullptr);
	if (pSlot->m_pPickableObject != nullptr && !pSlot->m_pPickableObject->HasChildren())
	{
		SAFE_DELETE(pSlot->m_pPickableObject);
		if (pSlot->m_pRenderNode != nullptr && pSlot->m_pRenderNode->m_primitives.empty())
		{
			if (pSlot->m_renderLayer == 8)
			{
				RemoveRenderLayerNodeFromRuntimeImages(pSlot->m_pRenderNode, 8u);
			}
			pSlot->DeleteNode();
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::AddPrimitive(unsigned int slotId, const IRenderPrimitive& rPrim)
{
	IEntity* pEntity = GetEntity();
	if (pEntity == nullptr)
	{
		return;
	}

	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it == m_slots.end())
	{
		return;
	}

	SSlot* pSlot = it->second;
	const bool hadRenderNode = (pSlot->m_pRenderNode != nullptr);
	const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
	pSlot->CreateNode(
		pParams->m_minimumBounds,
		pParams->m_sortDistance,
		pParams->m_fixedScaleMin,
		pParams->m_fixedScaleMax,
		m_isHolographic,
		pEntity->GetZone(),
		pEntity->GetWorldTM(),
		pEntity->IsHidden());

	if (pSlot->m_pRenderNode != nullptr)
	{
		pSlot->OnEventMoveToZone(pEntity);
		pSlot->OnEventXForm(pEntity);

		if (std::find(pSlot->m_pRenderNode->m_primitives.begin(), pSlot->m_pRenderNode->m_primitives.end(), &rPrim) == pSlot->m_pRenderNode->m_primitives.end())
		{
			pSlot->m_pRenderNode->m_primitives.push_back(&rPrim);
		}

		m_updateBoundsRequest = true;
		if (!m_updateEnabled)
		{
			IComponent::EnableComponentUpdate(EComponentUpdate_0);
			m_updateEnabled = true;
		}

		if (!hadRenderNode && pSlot->m_renderLayer == 8)
		{
			AddRenderLayerNodeToRuntimeImages(pSlot->m_pRenderNode, 8u);
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::RemovePrimitive(unsigned int slotId, const IRenderPrimitive& rPrim)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it == m_slots.end())
	{
		return;
	}

	SSlot* pSlot = it->second;
	CPrimitiveRenderNode* pRenderNode = pSlot->m_pRenderNode;
	if (pRenderNode != nullptr)
	{
		std::vector<const IRenderPrimitive*>::iterator primIt = std::find(pRenderNode->m_primitives.begin(), pRenderNode->m_primitives.end(), &rPrim);
		if (primIt != pRenderNode->m_primitives.end())
		{
			pRenderNode->m_primitives.erase(primIt);
		}

		m_updateBoundsRequest = true;
		if (pRenderNode->m_primitives.empty())
		{
			if (pSlot->m_pPickableObject == nullptr || !pSlot->m_pPickableObject->HasChildren())
			{
				if (pSlot->m_renderLayer == 8)
				{
					RemoveRenderLayerNodeFromRuntimeImages(pRenderNode, 8u);
				}
				pSlot->DeleteNode();
				bool anyActive = false;
				for (const std::pair<const CStringHash, SSlot*>& pair : m_slots)
				{
					if (pair.second->m_pRenderNode != nullptr)
					{
						anyActive = true;
						break;
					}
				}
				if (!anyActive)
				{
					IComponent::DisableComponentUpdate(EComponentUpdate_0);
					m_updateEnabled = false;
				}
			}
		}
	}
}

IPrimitiveRenderNode* CEntityComponentUIPrimitiveRenderNode::GetRenderNode(unsigned int slotId) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	IPrimitiveRenderNode* pRenderNode = nullptr;
	std::unordered_map<CStringHash, SSlot*>::const_iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it != m_slots.end())
	{
		pRenderNode = it->second->m_pRenderNode;
	}
	return pRenderNode;
}

IPickableObject* CEntityComponentUIPrimitiveRenderNode::GetPickableObject(unsigned int slotId)
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	IPickableObject* pPickable = nullptr;
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it != m_slots.end())
	{
		pPickable = it->second->m_pPickableObject;
	}
	return pPickable;
}

void CEntityComponentUIPrimitiveRenderNode::Update(const SEntityUpdateContext&)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		SSlot* pSlot = slotPair.second;
		if (pSlot->m_pRenderNode != nullptr)
		{
			if (const IEntity* pForwardProxy = m_forwardProxyPtr.GetEntity())
			{
				const QuatTS_tpl<double> proxyZoneTM = pForwardProxy->GetZoneTransform();
				if (pSlot->m_pRenderNode->m_pForwardOrientation == nullptr)
				{
					pSlot->m_pRenderNode->m_pForwardOrientation = std::make_unique<QuatTS_tpl<float>>();
				}
				if (pSlot->m_pRenderNode->m_pForwardOrientation != nullptr)
				{
					pSlot->m_pRenderNode->m_pForwardOrientation->q = Quat_tpl<float>(proxyZoneTM.q);
					pSlot->m_pRenderNode->m_pForwardOrientation->t = Vec3_tpl<float>(0.0f, 0.0f, 0.0f);
					pSlot->m_pRenderNode->m_pForwardOrientation->s = static_cast<float>(proxyZoneTM.s);
				}
			}
			else
			{
				pSlot->m_pRenderNode->m_pForwardOrientation.reset();
			}

			const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
			pSlot->m_pRenderNode->m_fSortDistanceOverride = pParams->m_sortDistance;
			pSlot->m_pRenderNode->m_fFixedScaleMin = pParams->m_fixedScaleMin;
			pSlot->m_pRenderNode->m_fFixedScaleMax = pParams->m_fixedScaleMax;

			if (const IEntity* pEntity = GetEntity())
			{
				if (pSlot->m_pRTTOwner == nullptr || pSlot->m_pRTTOwner->InheritHostTransform())
				{
					const ZoneID entityZoneId = gEnv->pZoneSystem->GetZoneID(pEntity->GetZoneHandle());
					if (gEnv->pZoneSystem->GetZoneID(pSlot->m_pRenderNode->m_zHandle) != entityZoneId)
					{
						const IZone* pNodeZone = gEnv->pZoneSystem->GetZone(pSlot->m_pRenderNode->m_zHandle);
						const IZone* pEntityZone = gEnv->pZoneSystem->GetZone(pEntity->GetZoneHandle());
						CRY_ASSERT_MESSAGE(
							false,
							"Zone mismatch with host with %s@%s and %s%s . Correcting",
							slotPair.first.c_str() != nullptr ? slotPair.first.c_str() : "",
							pNodeZone != nullptr ? pNodeZone->GetName() : "<unknown>",
							pEntity->GetName(),
							pEntityZone != nullptr ? pEntityZone->GetName() : "<Unknown>");
						if (const IEntity* pHostEnt = GetEntity())
						{
							pSlot->OnEventMoveToZone(pHostEnt);
						}
					}
				}
			}

			const IEntity* pHostEntity = GetEntity();
			const QuatTS_tpl<double> primOffset = ((pSlot->m_pRTTOwner == nullptr || pSlot->m_pRTTOwner->InheritHostTransform()) && pHostEntity != nullptr)
				? pHostEntity->GetZoneTransform()
				: QuatTS_tpl<double>(IDENTITY);
			pSlot->m_pRenderNode->UpdatePrimOffset(primOffset);

			const CCamera* pCamera = (pSlot->m_pRTTOwner != nullptr && pSlot->m_pRTTOwner->GetRenderCamera() != nullptr)
				? pSlot->m_pRTTOwner->GetRenderCamera()
				: &gEnv->pSystem->GetViewCamera();
			const QuatTS_tpl<double> worldTransform = pSlot->GetWorldTransform();

			if (pSlot->m_enablePrimitiveDepthSort)
			{
				pSlot->m_pRenderNode->DepthSortPrimitives(pCamera, &worldTransform);
			}
			if (pSlot->m_pRenderNode->UpdateBounds(pCamera, &worldTransform) || m_updateBoundsRequest)
			{
				if (pSlot->m_pRTTOwner == nullptr)
				{
					if (IEntity* pEntity = GetEntity())
					{
						pEntity->UpdateComponentBounds(this, nullptr, true);
					}
				}
				m_updateBoundsRequest = false;
			}
		}

		if (_InterlockedCompareExchange8(reinterpret_cast<volatile char*>(&pSlot->m_materialUpdateStatus), 0, 2) == 2)
		{
			CryAutoLock<CIGCriticalSection> slotLock(pSlot->m_lock);
			if (pSlot->m_pRenderNode != nullptr)
			{
				pSlot->m_pRenderNode->SetMaterial(pSlot->m_material);
				unsigned int flags = pSlot->m_pRenderNode->m_dwRndFlags;
				if (pSlot->m_pRTTOwner != nullptr)
				{
					flags |= ERF_HIDDEN;
				}
				else
				{
					flags &= ~ERF_HIDDEN;
				}
				pSlot->m_pRenderNode->IRenderNode::SetRndFlags(flags);
			}
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::SetAsHolographicObject(bool isHolographic)
{
	if (m_isHolographic != isHolographic)
	{
		m_isHolographic = isHolographic;
		for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
		{
			if (CPrimitiveRenderNode* pRenderNode = slotPair.second->m_pRenderNode)
			{
				unsigned int flags = pRenderNode->m_dwRndFlags;
				if (isHolographic)
				{
					flags |= ERF_HOLOGRAPHIC;
				}
				else
				{
					flags &= ~ERF_HOLOGRAPHIC;
				}
				pRenderNode->IRenderNode::SetRndFlags(flags);
			}
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::ForEachSlot(const CigFunction<void(unsigned int, uint8, const _smart_ptr<IMaterial>&, const CCamera&, const QuatTS_tpl<double>&, const char*, IPrimitiveRenderNode*, IBuildingBlocksRenderToTextureOwner*)>& cb) const
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	for (const std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		SSlot* pSlot = slotPair.second;
		CryAutoLock<CIGCriticalSection> slotLock(pSlot->m_lock);
		const char* imageSourceName = "UNDEFINED";
		switch (pSlot->m_imageSource)
		{
		case RuntimeImageSource::None:
			imageSourceName = "None";
			break;
		case RuntimeImageSource::CommsCall:
			imageSourceName = "CommsCall";
			break;
		case RuntimeImageSource::FuelCamera:
			imageSourceName = "FuelCamera";
			break;
		case RuntimeImageSource::UserInterface:
			imageSourceName = "UserInterface";
			break;
		case RuntimeImageSource::InteriorMap:
			imageSourceName = "InteriorMap";
			break;
		case RuntimeImageSource::Slot_1:
			imageSourceName = "Slot_1";
			break;
		case RuntimeImageSource::Slot_2:
			imageSourceName = "Slot_2";
			break;
		case RuntimeImageSource::Slot_3:
			imageSourceName = "Slot_3";
			break;
		case RuntimeImageSource::Slot_4:
			imageSourceName = "Slot_4";
			break;
		case RuntimeImageSource::Slot_5:
			imageSourceName = "Slot_5";
			break;
		case RuntimeImageSource::Slot_6:
			imageSourceName = "Slot_6";
			break;
		case RuntimeImageSource::Slot_7:
			imageSourceName = "Slot_7";
			break;
		case RuntimeImageSource::Slot_8:
			imageSourceName = "Slot_8";
			break;
		case RuntimeImageSource::Slot_9:
			imageSourceName = "Slot_9";
			break;
		case RuntimeImageSource::Slot_10:
			imageSourceName = "Slot_10";
			break;
		default:
			imageSourceName = "UNDEFINED";
			break;
		}

		const QuatTS_tpl<double> worldTM = pSlot->GetWorldTransform();
		const CCamera* pCamera = (pSlot->m_pRTTOwner != nullptr && pSlot->m_pRTTOwner->GetRenderCamera() != nullptr)
			? pSlot->m_pRTTOwner->GetRenderCamera()
			: &gEnv->pSystem->GetViewCamera();
		const _smart_ptr<IMaterial> pMaterial = pSlot->m_material;
		cb(
			slotPair.first.m_hash,
			pSlot->m_layer,
			pMaterial,
			*pCamera,
			worldTM,
			imageSourceName,
			pSlot->m_pRenderNode,
			pSlot->m_pRTTOwner);
	}
}

void CEntityComponentUIPrimitiveRenderNode::SetSlotInterference(unsigned int slotId, float interference)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot*>::iterator it = m_slots.find(CStringHash::FromHash(slotId));
	if (it != m_slots.end())
	{
		SSlot* pSlot = it->second;
		pSlot->m_interference = interference;
		pSlot->UpdateInterferenceAmount(interference, m_interference);
	}
}

void CEntityComponentUIPrimitiveRenderNode::SetInterference(float interference)
{
	m_interference = interference;
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		SSlot* pSlot = slotPair.second;
		if (pSlot->m_pRenderNode != nullptr)
		{
			const float clamped = std::clamp(pSlot->m_interference + m_interference, 0.0f, 1.0f);
			pSlot->m_pRenderNode->m_visualState.SetValue<uint8>(
				pSlot->m_pRenderNode->m_visualState.nInterferenceAmount,
				static_cast<uint8>(clamped * 255.0f));
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::OnPropertiesChanged(const STreeNodeDataUpdateEvent&)
{
	const SUIPrimitiveRenderNodeEntityComponentParams* pParams = static_cast<const SUIPrimitiveRenderNodeEntityComponentParams*>(GetDataCoreParams());
	for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
	{
		if (CPrimitiveRenderNode* pRenderNode = slotPair.second->m_pRenderNode)
		{
			pRenderNode->m_fSortDistanceOverride = pParams->m_sortDistance;
			pRenderNode->m_fFixedScaleMin = pParams->m_fixedScaleMin;
			pRenderNode->m_fFixedScaleMax = pParams->m_fixedScaleMax;
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::AddRenderLayerNodeToRuntimeImages(IPrimitiveRenderNode* pRenderNode, uint8 renderLayer)
{
	if (pRenderNode != nullptr)
	{
		ForEachRuntimeRTTO([pRenderNode, renderLayer](IRenderToTextureObject* pRTTO)
		{
			if (pRTTO != nullptr && renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
			{
				IRenderToTextureObject::SOverrideParams overrideParams;
				pRTTO->MT_AddToIncludeList(pRenderNode, &overrideParams);
			}
		});
	}
}

void CEntityComponentUIPrimitiveRenderNode::RemoveRenderLayerNodeFromRuntimeImages(IPrimitiveRenderNode* pRenderNode, uint8 renderLayer)
{
	if (pRenderNode != nullptr)
	{
		ForEachRuntimeRTTO([pRenderNode, renderLayer](IRenderToTextureObject* pRTTO)
		{
			if (pRTTO != nullptr && renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
			{
				pRTTO->MT_RemoveFromIncludeList(pRenderNode, nullptr);
			}
		});
	}
}

void CEntityComponentUIPrimitiveRenderNode::AddAllRenderLayerNodesToRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer)
{
	if (pRTTO != nullptr && renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
	{
		for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
		{
			SSlot* pSlot = slotPair.second;
			if (pSlot->m_renderLayer == renderLayer && pSlot->m_pRenderNode != nullptr)
			{
				IRenderToTextureObject::SOverrideParams overrideParams;
				pRTTO->MT_AddToIncludeList(pSlot->m_pRenderNode, &overrideParams);
			}
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::RemoveAllRenderLayerNodesFromRTTO(IRenderToTextureObject* pRTTO, uint8 renderLayer)
{
	if (pRTTO != nullptr && renderLayer < pRTTO->MT_GetRenderLayersSize() && pRTTO->MT_GetRenderLayers()[renderLayer].bVisible)
	{
		for (std::pair<const CStringHash, SSlot*>& slotPair : m_slots)
		{
			SSlot* pSlot = slotPair.second;
			if (pSlot->m_renderLayer == renderLayer && pSlot->m_pRenderNode != nullptr)
			{
				pRTTO->MT_RemoveFromIncludeList(pSlot->m_pRenderNode, nullptr);
			}
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::ForEachRuntimeRTTO(const CigFunction<void(IRenderToTextureObject*)>& cb)
{
	for (const std::weak_ptr<SRenderToTextureObjectWrapper>& imageSourcePtr : m_runtimeImageSources)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = imageSourcePtr.lock())
		{
			if (const _smart_ptr<IRenderToTextureObject> pRTTO = pWrapper->m_pRTTO)
			{
				cb(pRTTO.get());
			}
		}
	}

	for (const std::pair<int, std::weak_ptr<SRenderToTextureObjectWrapper>>& volumePair : m_runtimeVolumes)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = volumePair.second.lock())
		{
			if (const _smart_ptr<IRenderToTextureObject> pRTTO = pWrapper->m_pRTTO)
			{
				cb(pRTTO.get());
			}
		}
	}
}

CEntityComponentUIPrimitiveRenderNode::SSlot::SSlot(
	const char* filename,
	IBuildingBlocksRenderToTextureOwner* pRTTOwner,
	uint8 layer,
	uint8 renderLayer,
	RuntimeImageSource::Enum imageSource,
	const std::weak_ptr<SRenderToTextureObjectWrapper>& sourceImagePtr,
	IPickableObject* pParentPickable,
	bool sortViaPivot,
	bool enablePrimitiveDepthSort,
	CEntityComponentUIPrimitiveRenderNode* pHostComponent)
	: m_imageSourcePtr(sourceImagePtr)
	, m_pRTTOwner(pRTTOwner)
	, m_pParentPickable(pParentPickable)
	, m_pPickableObject(nullptr)
	, m_pRenderNode(nullptr)
	, m_pHostComponent(pHostComponent)
	, m_refCount(1)
	, m_imageSource(imageSource)
	, m_renderLayer(renderLayer)
	, m_sortViaPivot(sortViaPivot)
	, m_enablePrimitiveDepthSort(enablePrimitiveDepthSort)
	, m_layer(layer)
	, m_materialName(filename)
	, m_materialUpdateStatus(static_cast<eMaterialUpdateStatus>(0))
	, m_interference(0.0f)
{
	gEnv->pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialName.c_str(), this);
	m_materialUpdateStatus = static_cast<eMaterialUpdateStatus>(1);
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::UpdateImageSourcePtr(const std::weak_ptr<SRenderToTextureObjectWrapper>& sourceImagePtr)
{
	if (m_pRenderNode != nullptr)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> pOldWrapper = m_imageSourcePtr.lock())
		{
			if (pOldWrapper->m_pRTTO != nullptr)
			{
				pOldWrapper->m_pRTTO->MT_UnlinkTargetRenderNode(m_pRenderNode);
			}
		}
	}

	m_imageSourcePtr = sourceImagePtr;

	if (m_pRenderNode != nullptr)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> pNewWrapper = m_imageSourcePtr.lock())
		{
			if (pNewWrapper->m_pRTTO != nullptr)
			{
				pNewWrapper->m_pRTTO->MT_LinkTargetRenderNode(m_pRenderNode);
			}
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::CreateNode(
	float minimumSize,
	float sortDistance,
	float fixedScaleMin,
	float fixedScaleMax,
	bool isHolographic,
	IZone* pZone,
	const Matrix34_tpl<double>& rMatrix,
	bool isHidden)
{
	if (m_pRenderNode != nullptr)
	{
		return;
	}

	bool useHolographic = isHolographic;
	if (!useHolographic && m_pRTTOwner != nullptr)
	{
		useHolographic = m_pRTTOwner->IsHolographic();
	}

	const AABB_tpl<float> minimumBounds(
		Vec3_tpl<float>(-minimumSize, -minimumSize, -minimumSize),
		Vec3_tpl<float>(minimumSize, minimumSize, minimumSize));

	ZoneID zoneId = (pZone != nullptr) ? pZone->GetZoneID() : INVALID_ZONE_ID;
	if (m_pRTTOwner != nullptr && m_pHostComponent->m_pEntityPtr)
	{
		const IEntityPtr solarSystemPtr = gEnv->pGame->GetIGameFramework()->GetISolarSystem()->GetSolarSystemEntity(m_pHostComponent->m_pEntityPtr);
		if (solarSystemPtr)
		{
			zoneId = solarSystemPtr.GetEntity()->GetZone()->GetZoneID();
		}
	}

	if (zoneId == INVALID_ZONE_ID)
	{
		const char* hostName = (m_pHostComponent != nullptr && m_pHostComponent->GetEntity() != nullptr)
			? m_pHostComponent->GetEntity()->GetName()
			: "INVALID";
		CIG_TRACE(
			eSeverity_Warning,
			CIG_TRACE_TAGS(eTT_UI),
			"[CEntityComponentUIPrimitiveRenderNode] Invalid Zone.",
			"RenderNode Hosted by [$$] trying to create a RenderNode in a slot with no Zone",
			hostName);
	}

	m_pRenderNode = new CPrimitiveRenderNode(nullptr, minimumBounds, minimumSize, zoneId, m_renderLayer);
	if (m_pRenderNode != nullptr)
	{
		{
			CryAutoLock<CIGCriticalSection> slotLock(m_lock);
			unsigned int flags = m_pRenderNode->m_dwRndFlags;
			if (m_pRTTOwner != nullptr || m_materialUpdateStatus != static_cast<eMaterialUpdateStatus>(2))
			{
				flags |= ERF_HIDDEN;
			}
			else
			{
				flags &= ~ERF_HIDDEN;
			}
			m_pRenderNode->IRenderNode::SetRndFlags(flags);
			m_pRenderNode->SetMaterial(m_material);
		}

		m_pRenderNode->IRenderNode::SetRndFlags(ERF_HOLOGRAPHIC, useHolographic);
		m_pRenderNode->IRenderNode::SetRndFlags(ERF_HIDDEN, isHidden);
		m_pRenderNode->SetSortDistance(sortDistance);
		m_pRenderNode->SetSortViaPivot(m_sortViaPivot);
		m_pRenderNode->SetFixedScaleLimits(fixedScaleMin, fixedScaleMax);

		const Matrix34_tpl<double> entityMatrix = (m_pRTTOwner != nullptr) ? Matrix34_tpl<double>(IDENTITY) : rMatrix;
		gEnv->p3DEngine->RegisterEntity(m_pRenderNode, entityMatrix, minimumBounds);

		if (m_pRTTOwner != nullptr)
		{
			m_pRTTOwner->AddRenderNode(m_pRenderNode, _smart_ptr<IMaterial>(), false);
		}
		UpdateImageSourcePtr(m_imageSourcePtr);
	}
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::DeleteNode()
{
	if (m_pRenderNode != nullptr)
	{
		if (std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = m_imageSourcePtr.lock())
		{
			if (pWrapper->m_pRTTO != nullptr)
			{
				pWrapper->m_pRTTO->MT_UnlinkTargetRenderNode(m_pRenderNode);
			}
		}
		if (m_pRTTOwner != nullptr)
		{
			m_pRTTOwner->RemoveRenderNode(m_pRenderNode, false);
		}
		if (!m_pRenderNode->m_asyncSpawnDespawnState.IsInAsyncSpawnOrDespawn())
		{
			gEnv->pZoneSystem->ToggleAsyncSpawnDespawnState(RENDERNODE, m_pRenderNode->m_asyncSpawnDespawnState, true, false);
		}
		IRenderNode::DeallocateWeakPtr(m_pRenderNode);
		if (m_pRenderNode->m_pRTTLinks)
		{
			m_pRenderNode->m_pRTTLinks->UnregisterRTTsFromExternalSystems(m_pRenderNode);
		}
		gEnv->p3DEngine->UnRegisterEntity(m_pRenderNode);
		SAFE_DELETE(m_pPickableObject);
		SAFE_DELETE(m_pRenderNode);
	}
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::OnEventXForm(const IEntity* rHostEnt)
{
	if (m_pRenderNode != nullptr)
	{
		if (m_pRTTOwner == nullptr || m_pRTTOwner->InheritHostTransform())
		{
			m_pRenderNode->SetZoneTM(rHostEnt->GetZoneTransform());
		}
	}
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::OnEventMoveToZone(const IEntity* rHostEnt)
{
	if (m_pRenderNode != nullptr)
	{
		if (m_pRTTOwner == nullptr || m_pRTTOwner->InheritHostTransform())
		{
			gEnv->pZoneSystem->MoveToZone(m_pRenderNode->m_zHandle, rHostEnt->GetZone(), nullptr);
		}
	}
}

QuatTS_tpl<double> CEntityComponentUIPrimitiveRenderNode::SSlot::GetWorldTransform() const
{
	if (m_pRenderNode != nullptr)
	{
		QuatTS_tpl<double> worldTM;
		gEnv->pZoneSystem->GetTransform(worldTM, m_pRenderNode->m_zHandle, ZoneSystem::WORLD_SPACE);
		return worldTM;
	}
	return QuatTS_tpl<double>(IDENTITY);
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::UpdateInterferenceAmount(float slotInterference, float entityInterference)
{
	if (m_pRenderNode != nullptr)
	{
		const float clamped = std::clamp(slotInterference + entityInterference, 0.0f, 1.0f);
		m_pRenderNode->m_visualState.SetValue<uint8>(
			m_pRenderNode->m_visualState.nInterferenceAmount,
			static_cast<uint8>(clamped * 255.0f));
	}
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_material = rMtrPtr;
	m_materialUpdateStatus = static_cast<eMaterialUpdateStatus>(2);
}

void CEntityComponentUIPrimitiveRenderNode::SSlot::OnLoadedMaterialFail()
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_material = nullptr;
	m_materialUpdateStatus = static_cast<eMaterialUpdateStatus>(2);
}

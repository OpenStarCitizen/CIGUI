#include "StdAfx.h"
#include "Defs/BuildingBlocksCanvas_def.inl"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "Defs/BuildingBlocksNode_def.inl"
#include "BuildingBlocks/BuildingBlocks_PreviewSceneService.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "CIGUICVars.h"
#include <Bindings/BindingsURL.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryString.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <algorithm>
#include <cstring>

static bool FamilyContainsCloneTargetRecursive(
	const SBuildingBlocks_WidgetBaseDef* pNode,
	std::vector<const SBuildingBlocks_WidgetBaseDef*, TempAllocator<const SBuildingBlocks_WidgetBaseDef*>>& visited)
{
	visited.push_back(pNode);

	std::vector<const SBuildingBlocks_WidgetBaseDef*> items;
	pNode->GetClonedTargets(items);
	for (const SBuildingBlocks_WidgetBaseDef* pItem : items)
	{
		if (pItem != nullptr)
		{
			if (std::find(visited.begin(), visited.end(), pItem) != visited.end() ||
				FamilyContainsCloneTargetRecursive(pItem, visited))
			{
				return true;
			}
		}
	}

	for (const SBuildingBlocks_WidgetBaseDef* pChild = pNode->m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (FamilyContainsCloneTargetRecursive(pChild, visited))
		{
			return true;
		}
	}

	visited.pop_back();
	return false;
}

static void WidgetArrayPostLoad(
	const SBuildingBlocks_CanvasDef* pCanvasDef,
	DataCoreArray<DataCoreOptional<SBuildingBlocks_WidgetBaseDef>>& nodes,
	uint16 startIndex)
{
	std::vector<const SBuildingBlocks_WidgetBaseDef*, TempAllocator<const SBuildingBlocks_WidgetBaseDef*>> cloneStorage;
	uint16 currentIndex = startIndex;

	for (uint32 i = 0; i < nodes.m_Count; ++i)
	{
		SBuildingBlocks_WidgetBaseDef* pNode = const_cast<SBuildingBlocks_WidgetBaseDef*>(nodes[i].GetPtr());
		if (pNode == nullptr)
		{
			CRY_DATA_ASSERT_MESSAGE(
				gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasDef),
				EDevTeam::UI,
				false,
				"[BuildingBlocks] %s : Node '%d' is null",
				"WidgetArrayPostLoad",
				static_cast<int>(currentIndex - startIndex));
			++currentIndex;
			continue;
		}

		size_t urlIndex = 0;
		while (const char* pURL = pNode->Development_GetURLDescriptor(urlIndex))
		{
			if (*pURL != '\0')
			{
				if (pURL[std::strlen(pURL) - 1] == CBindingsURL::GetPathDelineatorChar())
				{
					CRY_DATA_ASSERT_MESSAGE(
						gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasDef),
						EDevTeam::UI,
						pURL[std::strlen(pURL) - 1] != CBindingsURL::GetPathDelineatorChar(),
						"[BuildingBlocks] %s : Node '%s' has an invalid URL: '%s'",
						"WidgetArrayPostLoad",
						pNode->m_name.c_str(),
						pURL);
				}
			}
			++urlIndex;
		}

		if (pNode->IsCloner())
		{
			cloneStorage.push_back(pNode);
		}

		const SBuildingBlocks_WidgetBaseDef* pSlow = pNode->m_parent.get();
		if (pSlow != nullptr)
		{
			const SBuildingBlocks_WidgetBaseDef* pFast = pSlow->m_parent.get();
			while (pFast != nullptr)
			{
				if (pSlow == pFast)
				{
					pNode->m_parent = DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>();
					CRY_DATA_ASSERT_MESSAGE(
						gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasDef),
						EDevTeam::UI,
						false,
						"[BuildingBlocks] Widget '%s' has cyclic parent in canvas",
						pNode->m_name.c_str());
					break;
				}
				pFast = pFast->m_parent ? pFast->m_parent->m_parent.get() : nullptr;
				if (pFast == nullptr)
				{
					break;
				}
				pSlow = pSlow->m_parent.get();
			}
		}

		if (SBuildingBlocks_WidgetBaseDef* pParent = pNode->m_parent.get())
		{
			pParent->m_lastChildNode = pNode;
			if (SBuildingBlocks_WidgetBaseDef* pChild = const_cast<SBuildingBlocks_WidgetBaseDef*>(pParent->m_childNode))
			{
				while (pChild->m_siblingNode != nullptr)
				{
					pChild = const_cast<SBuildingBlocks_WidgetBaseDef*>(pChild->m_siblingNode);
				}
				pChild->m_siblingNode = pNode;
				pNode->m_prevSiblingNode = pChild;
			}
			else
			{
				pParent->m_childNode = pNode;
			}
		}

		pNode->m_index = currentIndex;
		++currentIndex;
	}

	std::vector<const SBuildingBlocks_WidgetBaseDef*, TempAllocator<const SBuildingBlocks_WidgetBaseDef*>> familyPath;
	familyPath.reserve(64);

	for (const SBuildingBlocks_WidgetBaseDef* pClonerConst : cloneStorage)
	{
		SBuildingBlocks_WidgetBaseDef* pCloner = const_cast<SBuildingBlocks_WidgetBaseDef*>(pClonerConst);
		for (const SBuildingBlocks_WidgetBaseDef* pAncestor = pCloner; pAncestor != nullptr; pAncestor = pAncestor->m_parent.get())
		{
			familyPath.push_back(pAncestor);
		}

		if (const SBuildingBlocks_WidgetBaseDef* pProxyRoot = pCanvasDef->m_proxyRootNode.get())
		{
			familyPath.push_back(pProxyRoot);
		}

		if (pCloner->m_exportNode)
		{
			std::vector<const SBuildingBlocks_WidgetBaseDef*> items;
			pCloner->GetClonedTargets(items);
			for (const SBuildingBlocks_WidgetBaseDef* pItem : items)
			{
				if (pItem != nullptr && !pItem->m_exportNode)
				{
					CRY_DATA_ASSERT_MESSAGE(
						gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasDef),
						EDevTeam::UI,
						pItem->m_exportNode,
						"[BuildingBlocks] Cloning Widget '%s'(%d) is targeting node '%s'(%d) which is not exported",
						pCloner->m_name.c_str(),
						static_cast<int>(pCloner->m_index - 4),
						pItem->m_name.c_str(),
						static_cast<int>(pItem->m_index - 4));
				}
			}
		}

		if (FamilyContainsCloneTargetRecursive(pCloner, familyPath))
		{
			pCloner->ClearCloneTarget();
			CRY_DATA_ASSERT_MESSAGE(
				gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasDef),
				EDevTeam::UI,
				false,
				"[BuildingBlocks] Cloning Widget '%s' is targeting itself, clearing for safety for canvas.",
				pCloner->m_name.c_str());
		}

		familyPath.clear();
	}
}

static void NodeArrayPostLoad(
	const SBuildingBlocks_CanvasDef* pCanvasDef,
	DataCoreArray<DataCoreOptional<SBuildingBlocks_NodeDef>>& nodes)
{
	CryStackStringT<char, 512> temp;
	uint64 index = 0;

	for (uint32 i = 0; i < nodes.m_Count; ++i)
	{
		SBuildingBlocks_NodeDef* pNode = const_cast<SBuildingBlocks_NodeDef*>(nodes[i].GetPtr());
		if (pNode != nullptr)
		{
			const char* pName = pNode->BindingGetName();
			if (pName != nullptr && *pName != '\0')
			{
				pNode->m_nodeURL = CBindingsURL(pName);
			}
			else
			{
				temp.Format("%s_%llu", pNode->GetTypeName(), index);
				pNode->m_nodeURL = CBindingsURL(temp.c_str());
			}

			std::vector<const SBuildingBlocks_NodeDef*, TempAllocator<const SBuildingBlocks_NodeDef*>> comparisonVector;
			comparisonVector.push_back(pNode);
			if (pNode->HasCyclicTarget(comparisonVector))
			{
				CRY_DATA_ASSERT_MESSAGE(
					gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasDef),
					EDevTeam::UI,
					false,
					"[BuildingBlocks] Node '%s' has a cyclic dependency",
					pNode->m_nodeURL.c_str());
				pNode->ClearTargets();
			}
		}
		++index;
	}
}

SBuildingBlocks_CanvasDef::~SBuildingBlocks_CanvasDef()
{
	if (m_pRootWidgetDef != nullptr && m_pRootWidgetDef->m_index == 0)
	{
		delete m_pRootWidgetDef;
		m_pRootWidgetDef = nullptr;
	}
}

static void GetTargetBitSet_Rec(
	const SBuildingBlocks_NodeDef* pNode,
	CCigBitSet<256>& operationBits,
	CCigBitSet<256>& variableBits)
{
	const size_t targetCount = pNode->GetOperationTargetCount();
	for (size_t i = 0; i < targetCount; ++i)
	{
		const SBuildingBlocks_NodeDef* pTarget = pNode->GetOperationTarget(i);
		if (pTarget != nullptr)
		{
			const char* pTargetName = pTarget->BindingGetName();
			if (pTargetName != nullptr && *pTargetName != '\0')
			{
				variableBits.Set(pTarget->m_index);
			}
			else
			{
				operationBits.Set(pTarget->m_index);
			}
			GetTargetBitSet_Rec(pTarget, operationBits, variableBits);
		}
	}
}

void SBuildingBlocks_CanvasDef::PostLoad()
{
	WidgetArrayPostLoad(this, m_canvasNodes, 4u);
	WidgetArrayPostLoad(this, m_libraryNodes, static_cast<uint16>(m_canvasNodes.m_Count) + 4u);
	NodeArrayPostLoad(this, m_operationNodes);

	bool usesProxyRoot = false;
	SBuildingBlocks_WidgetBaseDef* pProxyRoot = m_proxyRootNode.get();
	if (pProxyRoot == nullptr || pProxyRoot->m_parent.get() != nullptr)
	{
		if (m_pRootWidgetDef != nullptr)
		{
			delete m_pRootWidgetDef;
			m_pRootWidgetDef = nullptr;
		}
		m_pRootWidgetDef = new SBuildingBlocks_WidgetBaseDef();
		m_pRootWidgetDef->ResetToDefault();
		m_pRootWidgetDef->m_name = "__root__";
		m_pRootWidgetDef->m_alpha = 1.0f;
		m_pRootWidgetDef->m_index = 0;
		m_pRootWidgetDef->m_sizing.m_width.m_value = m_size.x;
		m_pRootWidgetDef->m_sizing.m_height.m_value = m_size.y;
		m_pRootWidgetDef->m_sizing.m_depth.m_value = m_size.z;
		m_pRootWidgetDef->m_focusIndex = static_cast<uint16>(-1);
	}
	else
	{
		m_pRootWidgetDef = pProxyRoot;
		usesProxyRoot = (pProxyRoot != nullptr);
	}

	for (uint32 i = 0; i < m_operationNodes.m_Count; ++i)
	{
		const SBuildingBlocks_NodeDef* pDef = m_operationNodes[i].GetPtr();
		if (pDef == nullptr)
		{
			CRY_DATA_ASSERT_MESSAGE(
				gEnv->pDataCore->GetNameFromRecordStruct_Development(this),
				EDevTeam::UI,
				pDef != nullptr,
				"[BuildingBlocks] Bindings operation index %d is null, please remove",
				static_cast<int>(i));
		}
	}

	for (uint32 i = 0; i < m_canvasNodes.m_Count; ++i)
	{
		if (SBuildingBlocks_WidgetBaseDef* pNode = const_cast<SBuildingBlocks_WidgetBaseDef*>(m_canvasNodes[i].GetPtr()))
		{
			pNode->PostLoad(this);
		}
	}

	for (uint32 i = 0; i < m_canvasNodes.m_Count; ++i)
	{
		SBuildingBlocks_WidgetBaseDef* pNode = const_cast<SBuildingBlocks_WidgetBaseDef*>(m_canvasNodes[i].GetPtr());
		if (pNode != nullptr &&
			pNode->m_parent.get() == nullptr &&
			(!usesProxyRoot || pNode->m_index != m_pRootWidgetDef->m_index))
		{
			m_pRootWidgetDef->m_lastChildNode = pNode;
			if (SBuildingBlocks_WidgetBaseDef* pChild = const_cast<SBuildingBlocks_WidgetBaseDef*>(m_pRootWidgetDef->m_childNode))
			{
				while (pChild->m_siblingNode != nullptr)
				{
					pChild = const_cast<SBuildingBlocks_WidgetBaseDef*>(pChild->m_siblingNode);
				}
				pChild->m_siblingNode = pNode;
				pNode->m_prevSiblingNode = pChild;
			}
			else
			{
				m_pRootWidgetDef->m_childNode = pNode;
			}
		}
	}

	m_fieldTargets.resize(static_cast<size_t>(m_libraryNodes.m_Count) + 4 + static_cast<size_t>(m_canvasNodes.m_Count));
	m_paramNodes.reserve(m_operationNodes.m_Count);

	if (m_operationNodes.m_Count >= 0x100)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_ERROR,
			"[BuildingBlocks] Canvas (%s) has more %u operations nodes which exceeds %u limit, Operations will be disabled\n",
			gEnv->pDataCore->GetNameFromRecordStruct_Development(this),
			256u,
			m_operationNodes.m_Count);
	}
	else
	{
		uint8 opIndex = 0;
		for (uint32 i = 0; i < m_operationNodes.m_Count; ++i)
		{
			SBuildingBlocks_NodeDef* pOpNode = const_cast<SBuildingBlocks_NodeDef*>(m_operationNodes[i].GetPtr());
			pOpNode->m_index = opIndex;

			if (const SBuildingBlocks_WidgetBaseDef* pFieldTarget = pOpNode->GetFieldTarget())
			{
				SFieldTarget& targetEntry = m_fieldTargets[pFieldTarget->m_index];
				const uint16 modifierIndex = pOpNode->GetFieldTargetModifierIndex();
				if (g_pCIGUICVars != nullptr)
				{
					const int enableOperationChecking = g_pCIGUICVars->ui_buildingBlocks.enableOperationChecking;
					if (enableOperationChecking != 0)
					{
						if (pOpNode->HasOperationTargets() &&
							modifierIndex != static_cast<uint16>(-1) &&
							!targetEntry.m_pDefs.empty())
						{
							const std::vector<const SBuildingBlocks_NodeDef*>::const_iterator it = std::find_if(
								targetEntry.m_pDefs.begin(),
								targetEntry.m_pDefs.end(),
								[modifierIndex](const SBuildingBlocks_NodeDef* pExisting) -> bool
								{
									return pExisting->GetFieldTargetModifierIndex() == modifierIndex;
								});
							if (it != targetEntry.m_pDefs.end())
							{
								CRY_DATA_ASSERT_MESSAGE(
									gEnv->pDataCore->GetNameFromRecordStruct_Development(this),
									EDevTeam::UI,
									false,
									"[BuildingBlocks] Node '%s' targets field '%s' in '%s' which is already affected by Node '%s'\n",
									pOpNode->m_nodeURL.c_str(),
									BuildingBlocks_GetNameFromSequentialField(modifierIndex),
									pFieldTarget->m_name.c_str(),
									(*it)->m_nodeURL.c_str());
							}
						}
						else if (enableOperationChecking > 1 && !pOpNode->HasOperationTargets())
						{
							CryWarning(
								VALIDATOR_MODULE_UI,
								VALIDATOR_WARNING,
								"[BuildingBlocks] Node '%s' has no operation targets (%s)\n",
								pOpNode->m_nodeURL.c_str(),
								gEnv->pDataCore->GetNameFromRecordStruct_Development(this));
						}
					}
				}
				targetEntry.m_pDefs.push_back(pOpNode);
			}

			if (pOpNode->IsParameterNode())
			{
				m_paramNodes.push_back(pOpNode);
			}

			const size_t targetCount = pOpNode->GetOperationTargetCount();
			for (size_t t = 0; t < targetCount; ++t)
			{
				if (SBuildingBlocks_NodeDef* pTargetNode = const_cast<SBuildingBlocks_NodeDef*>(pOpNode->GetOperationTarget(t)))
				{
					pTargetNode->m_dependentOperations.Set(opIndex);
				}
			}

			++opIndex;
		}

		m_paramNodes.shrink_to_fit();

		for (SFieldTarget& targetEntry : m_fieldTargets)
		{
			targetEntry.m_operationBits.Reset();
			targetEntry.m_variableBits.Reset();
			for (const SBuildingBlocks_NodeDef* pDef : targetEntry.m_pDefs)
			{
				if (pDef != nullptr)
				{
					GetTargetBitSet_Rec(pDef, targetEntry.m_operationBits, targetEntry.m_variableBits);
				}
			}
		}
	}

	m_staticVariableCount = 0;
	m_staticArrayCount = 0;
	if (m_staticVariables.m_Count != 0)
	{
		std::vector<uint32, TempAllocator<uint32>> uniqueMap;
		for (uint32 i = 0; i < m_staticVariables.m_Count; ++i)
		{
			if (const SBuildingBlocks_StaticVariableBaseDef* pStaticVar = m_staticVariables[i].GetPtr())
			{
				const CBindingsURL dataDefURL(pStaticVar->m_name.c_str());
				if (std::find(uniqueMap.begin(), uniqueMap.end(), dataDefURL.GetID()) != uniqueMap.end() ||
					(uniqueMap.push_back(dataDefURL.GetID()), pStaticVar->HasDuplicateVariable()))
				{
					CRY_DATA_ASSERT_MESSAGE(
						gEnv->pDataCore->GetNameFromRecordStruct_Development(this),
						EDevTeam::UI,
						false,
						"[BuildingBlocks] Static variables contain a duplicate variable name [%s] on the same array depth level.",
						pStaticVar->m_name.c_str());
					m_staticVariableCount = 0;
					m_staticArrayCount = 0;
					break;
				}
				m_staticVariableCount += pStaticVar->GetVariableCount();
				m_staticArrayCount += pStaticVar->GetArrayCount();
			}
		}
	}
}

uint16 SBuildingBlocks_CanvasDef::GetStaticVariableCount() const
{
	return m_staticVariableCount;
}

uint16 SBuildingBlocks_CanvasDef::GetStaticArrayCount() const
{
	return m_staticArrayCount;
}

bool SBuildingBlocks_CanvasDef::GetUsesProxyRootNode() const
{
	const SBuildingBlocks_WidgetBaseDef* pProxyRoot = m_proxyRootNode.get();
	return pProxyRoot != nullptr && pProxyRoot->m_parent.get() == nullptr;
}

SBuildingBlocks_WidgetBaseDef* SBuildingBlocks_CanvasDef::GetRootWidget() const
{
	return m_pRootWidgetDef;
}

const std::vector<SBuildingBlocks_CanvasDef::SFieldTarget>& SBuildingBlocks_CanvasDef::GetFieldTargets() const
{
	return m_fieldTargets;
}

void SBuildingBlocks_CanvasDef::CreatePreviewScenes(
	IBuildingBlocksPreviewSceneService& rPreviewSceneService,
	const IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	if (const IBuildingBlocks_PreviewSceneBaseDef* pEntityScene = m_entitySpacePreviewScene.GetPtr())
	{
		rPreviewSceneService.CreatePreviewScene(SBuildingBlocksPreviewSceneID(pEntityScene, nullptr));
	}

	IBuildingBlocksRenderToTextureOwner* pArRttOwner = rEnvironment.GetRootRenderToTextureOwner(eRootRTTOID_AugmentedReality);
	if (pArRttOwner != nullptr)
	{
		if (const IBuildingBlocks_PreviewSceneBaseDef* pArScene = m_augmentedRealityRootRenderToTextureOwnerPreviewScene.GetPtr())
		{
			rPreviewSceneService.CreatePreviewScene(SBuildingBlocksPreviewSceneID(pArScene, pArRttOwner));
		}
	}

	IBuildingBlocksRenderToTextureOwner* pEcRttOwner = rEnvironment.GetRootRenderToTextureOwner(eRootRTTOID_EntityComponent);
	if (pEcRttOwner != nullptr)
	{
		if (const IBuildingBlocks_PreviewSceneBaseDef* pEcScene = m_entityComponentRootRenderToTextureOwnerPreviewScene.GetPtr())
		{
			rPreviewSceneService.CreatePreviewScene(SBuildingBlocksPreviewSceneID(pEcScene, pEcRttOwner));
		}
	}

	IBuildingBlocksRenderToTextureOwner* pUiRttOwner = rEnvironment.GetRootRenderToTextureOwner(eRootRTTOID_UI);
	for (uint32 i = 0; i < m_previewScenes.m_Count; ++i)
	{
		if (const IBuildingBlocks_PreviewSceneBaseDef* pSceneDef = m_previewScenes[i].GetPtr())
		{
			IBuildingBlocksRenderToTextureOwner* pOwner = nullptr;
			switch (pSceneDef->GetRootRenderToTextureOwnerID())
			{
			case eRootRTTOID_AugmentedReality:
				pOwner = pArRttOwner;
				break;
			case eRootRTTOID_UI:
				pOwner = pUiRttOwner;
				break;
			case eRootRTTOID_EntityComponent:
				pOwner = pEcRttOwner;
				break;
			default:
				pOwner = nullptr;
				break;
			}
			rPreviewSceneService.CreatePreviewScene(SBuildingBlocksPreviewSceneID(pSceneDef, pOwner));
		}
	}
}

void SBuildingBlocks_CanvasDef::DestroyPreviewScenes(
	IBuildingBlocksPreviewSceneService& rPreviewSceneService,
	const IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	if (const IBuildingBlocks_PreviewSceneBaseDef* pEntityScene = m_entitySpacePreviewScene.GetPtr())
	{
		rPreviewSceneService.DestroyPreviewScene(SBuildingBlocksPreviewSceneID(pEntityScene, nullptr));
	}

	if (IBuildingBlocksRenderToTextureOwner* pArRttOwner = rEnvironment.GetRootRenderToTextureOwner(eRootRTTOID_AugmentedReality))
	{
		if (const IBuildingBlocks_PreviewSceneBaseDef* pArScene = m_augmentedRealityRootRenderToTextureOwnerPreviewScene.GetPtr())
		{
			rPreviewSceneService.DestroyPreviewScene(SBuildingBlocksPreviewSceneID(pArScene, pArRttOwner));
		}
	}

	if (IBuildingBlocksRenderToTextureOwner* pEcRttOwner = rEnvironment.GetRootRenderToTextureOwner(eRootRTTOID_EntityComponent))
	{
		if (const IBuildingBlocks_PreviewSceneBaseDef* pEcScene = m_entityComponentRootRenderToTextureOwnerPreviewScene.GetPtr())
		{
			rPreviewSceneService.DestroyPreviewScene(SBuildingBlocksPreviewSceneID(pEcScene, pEcRttOwner));
		}
	}
}

void SBuildingBlocks_CanvasDef::InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rSceneNode) const
{
	for (const SBuildingBlocks_NodeDef* pParamNode : m_paramNodes)
	{
		pParamNode->InitializeParamField(rSceneNode);
	}
}

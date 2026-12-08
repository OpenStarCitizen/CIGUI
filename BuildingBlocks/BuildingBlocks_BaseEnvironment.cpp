#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BaseEnvironment.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryString/CryFixedString.h>

IEntityComponentUIBindingsConsumer* SBuildingBlocks_BaseEnvironment::GetBindingsConsumer() const
{
	return m_rRootEnvironment->GetBindingsConsumer();
}

const SBuildingBlocks_CanvasDef& SBuildingBlocks_BaseEnvironment::GetCanvasDef() const
{
	return m_rParentEnvironment->GetCanvasDef();
}

const SBuildingBlocks_StyleDef* SBuildingBlocks_BaseEnvironment::GetStyleDef() const
{
	return m_rParentEnvironment->GetStyleDef();
}

const CryGUID SBuildingBlocks_BaseEnvironment::GetStyleDefGUID() const
{
	return m_rParentEnvironment->GetStyleDefGUID();
}

const SBuildingBlocks_DefaultStylesDef& SBuildingBlocks_BaseEnvironment::GetDefaultStyles() const
{
	return m_emptyDefaultStyles;
}

const DataCoreArray<SBuildingBlocks_BrandStylesDef>& SBuildingBlocks_BaseEnvironment::GetBrandStyles() const
{
	return m_emptyBrandStyles;
}

CBuildingBlocks_SceneNode* SBuildingBlocks_BaseEnvironment::GetRootNode() const
{
	return m_rRootEnvironment->GetRootNode();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_BaseEnvironment::GetOverlayNode() const
{
	return m_rRootEnvironment->GetOverlayNode();
}

IBindingsVariableService* SBuildingBlocks_BaseEnvironment::ObtainVariableService()
{
	return m_rRootEnvironment->ObtainVariableService();
}

IBuildingBlocksTooltipEnvironment* SBuildingBlocks_BaseEnvironment::GetTooltipEnvironment()
{
	return m_rRootEnvironment->GetTooltipEnvironment();
}

IUIAudioComponent* SBuildingBlocks_BaseEnvironment::GetAudioService() const
{
	return m_rRootEnvironment->GetAudioService();
}

IBuildingBlocksFlashService* SBuildingBlocks_BaseEnvironment::GetFlashService() const
{
	return m_rRootEnvironment->GetFlashService();
}

IEntityComponentUIEntityService* SBuildingBlocks_BaseEnvironment::GetEntityService() const
{
	return m_rRootEnvironment->GetEntityService();
}

IBuildingBlocksPreviewSceneService& SBuildingBlocks_BaseEnvironment::GetPreviewSceneService() const
{
	return m_rParentEnvironment->GetPreviewSceneService();
}

IEntityComponentUIPrimitiveRenderNode* SBuildingBlocks_BaseEnvironment::GetPrimitiveService() const
{
	return m_rRootEnvironment->GetPrimitiveService();
}

IEntityComponentUIPaintRenderNode* SBuildingBlocks_BaseEnvironment::GetPaintService() const
{
	return m_rRootEnvironment->GetPaintService();
}

IEntityComponentUIRenderToTexture* SBuildingBlocks_BaseEnvironment::GetRenderToTextureService() const
{
	return m_rRootEnvironment->GetRenderToTextureService();
}

IBuildingBlocksRenderToTextureOwner* SBuildingBlocks_BaseEnvironment::GetRootRenderToTextureOwner(ERootRenderToTextureOwnerID id) const
{
	return m_rRootEnvironment->GetRootRenderToTextureOwner(id);
}

IBindingsVariableService* SBuildingBlocks_BaseEnvironment::GetVariableService() const
{
	return m_rRootEnvironment->GetVariableService();
}

IBuildingBlocksJobManager& SBuildingBlocks_BaseEnvironment::GetJobManager() const
{
	return m_rRootEnvironment->GetJobManager();
}

IBuildingBlocksCardManager* SBuildingBlocks_BaseEnvironment::GetCardManager() const
{
	return m_rRootEnvironment->GetCardManager();
}

IPickableStorageNotifier* SBuildingBlocks_BaseEnvironment::GetPickableStorageNotifier() const
{
	return m_rRootEnvironment->GetPickableStorageNotifier();
}

const std::vector<SBuildingBlocks_StyleEntryElement>& SBuildingBlocks_BaseEnvironment::GetStyleEntryElements() const
{
	return m_rParentEnvironment->GetStyleEntryElements();
}

bool SBuildingBlocks_BaseEnvironment::IsNodeCachingEnabled()
{
	return m_rRootEnvironment->IsNodeCachingEnabled();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_BaseEnvironment::CreateNode(
	const SBuildingBlocks_WidgetBaseDef& rDef,
	CBuildingBlocks_SceneNode* pParent,
	const CBindingsURL& rNamespaceURL,
	IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures instantiationFeatures)
{
	CBuildingBlocks_SceneNode* pSceneNode = nullptr;
	if (RemoveNodeFromCache(rDef, *this, pParent, rNamespaceURL, pSceneNode))
	{
		return pSceneNode;
	}

	if (instantiationFeatures == IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures::Enabled
		&& m_rRootEnvironment->GetCanvasInstantiationMode() == static_cast<ECanvasInstantiationMode>(1))
	{
		return rDef.BeginInstantiate(*this, pParent, rNamespaceURL);
	}

	return rDef.Instantiate(*this, pParent, rNamespaceURL);
}

void SBuildingBlocks_BaseEnvironment::DestroyNode(CBuildingBlocks_SceneNode*& rpSceneNode)
{
	if (!AddNodeToCache(rpSceneNode))
	{
		CBuildingBlocks_SceneNode::DeleteNode(rpSceneNode);
	}
}

void SBuildingBlocks_BaseEnvironment::AddRecordObserver(const CryStringT<char>& recordName)
{
	m_rRootEnvironment->AddRecordObserver(recordName);
}

void SBuildingBlocks_BaseEnvironment::RemoveRecordObserver(const CryStringT<char>& recordName)
{
	m_rRootEnvironment->RemoveRecordObserver(recordName);
}

void SBuildingBlocks_BaseEnvironment::AddNodeToFocusChain(CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->AddNodeToFocusChain(rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::RemoveNodeFromFocusChain(CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->RemoveNodeFromFocusChain(rSceneNode);
}

bool SBuildingBlocks_BaseEnvironment::AddNodeToCache(CBuildingBlocks_SceneNode*& rpSceneNode)
{
	return m_rRootEnvironment->AddNodeToCache(rpSceneNode);
}

bool SBuildingBlocks_BaseEnvironment::RemoveNodeFromCache(
	const SBuildingBlocks_WidgetBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	CBuildingBlocks_SceneNode* pParent,
	const CBindingsURL& rNamespaceURL,
	CBuildingBlocks_SceneNode*& rpSceneNode)
{
	return m_rRootEnvironment->RemoveNodeFromCache(rDef, rEnvironment, pParent, rNamespaceURL, rpSceneNode);
}

bool SBuildingBlocks_BaseEnvironment::IsSceneNodeRegistered(CBuildingBlocks_SceneNode& rSceneNode)
{
	return m_rRootEnvironment->IsSceneNodeRegistered(rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::RegisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->RegisterSceneNode(rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::UnregisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->UnregisterSceneNode(rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::RegisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->RegisterForProcess(phaseId, rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::UnregisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->UnregisterForProcess(phaseId, rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::RegisterStyleTagUpdate(CBuildingBlocks_SceneNode& rSceneNode)
{
	m_rRootEnvironment->RegisterStyleTagUpdate(rSceneNode);
}

void SBuildingBlocks_BaseEnvironment::IncrementFocus(bool bSkipLoseFocusStep)
{
	m_rRootEnvironment->IncrementFocus(bSkipLoseFocusStep);
}

void SBuildingBlocks_BaseEnvironment::SetFocus(CBuildingBlocks_SceneNode* newFocus)
{
	m_rRootEnvironment->SetFocus(newFocus);
}

const Vec2_tpl<float> SBuildingBlocks_BaseEnvironment::GetCachedCursorPos() const
{
	return m_rRootEnvironment->GetCachedCursorPos();
}

void SBuildingBlocks_BaseEnvironment::RequestCursorUpdate()
{
	m_rRootEnvironment->RequestCursorUpdate();
}

float SBuildingBlocks_BaseEnvironment::GetHostAspectRatio() const
{
	return m_rRootEnvironment->GetHostAspectRatio();
}

int SBuildingBlocks_BaseEnvironment::GetDefaultRTTOID() const
{
	return m_rRootEnvironment->GetDefaultRTTOID();
}

IEntityPtr SBuildingBlocks_BaseEnvironment::GetHostPtr() const
{
	return m_rRootEnvironment->GetHostPtr();
}

IEntityPtr SBuildingBlocks_BaseEnvironment::GetUserPtr() const
{
	return m_rRootEnvironment->GetUserPtr();
}

EEntityProfilingHandle SBuildingBlocks_BaseEnvironment::GetHostProfileHandle() const
{
	return m_rRootEnvironment->GetHostProfileHandle();
}

const CBindingsURL& SBuildingBlocks_BaseEnvironment::GetExclusiveSelectionURL() const
{
	return m_rRootEnvironment->GetExclusiveSelectionURL();
}

IBuildingBlocksCanvasEnvironment::EStatus SBuildingBlocks_BaseEnvironment::GetCanvasStatus() const
{
	return m_rRootEnvironment->GetCanvasStatus();
}

void SBuildingBlocks_BaseEnvironment::DebugGUI_RendererActivated()
{
	m_rRootEnvironment->DebugGUI_RendererActivated();
}

void SBuildingBlocks_BaseEnvironment::DebugGUI_RendererDeactivated()
{
	m_rRootEnvironment->DebugGUI_RendererDeactivated();
}

IBuildingBlocksContextMenuEnvironment* SBuildingBlocks_BaseEnvironment::GetContextMenuEnvironment()
{
	return m_rRootEnvironment->GetContextMenuEnvironment();
}

IBuildingBlocksHighlightEnvironment* SBuildingBlocks_BaseEnvironment::GetHighlightEnvironment()
{
	return m_rRootEnvironment->GetHighlightEnvironment();
}

IBuildingBlocksVirtualKeyboardEnvironment* SBuildingBlocks_BaseEnvironment::GetVirtualKeyboardEnvironment()
{
	return m_rRootEnvironment->GetVirtualKeyboardEnvironment();
}

void SBuildingBlocks_BaseEnvironment::ProcessVariableTokens(CryStackStringT<char, 512>& bindingVariableName) const
{
	m_rRootEnvironment->ProcessVariableTokens(bindingVariableName);

	for (const std::pair<CryStringT<char>, CryStringT<char>>& tokenPair : m_variableTokenValues)
	{
		if (!tokenPair.first.empty())
		{
			bindingVariableName.replace(tokenPair.first.c_str(), tokenPair.second.c_str());
		}
	}
}

ECanvasInstantiationMode SBuildingBlocks_BaseEnvironment::GetCanvasInstantiationMode() const
{
	return m_rRootEnvironment->GetCanvasInstantiationMode();
}

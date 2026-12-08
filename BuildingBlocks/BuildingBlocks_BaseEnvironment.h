#pragma once

#include "Defs/BuildingBlocksStyles_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryMath/Cry_Geo.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <utility>
#include <vector>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct SBuildingBlocks_BrandStylesDef;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_StyleDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_StyleEntryElement;
struct SBuildingBlocks_WidgetBaseDef;

struct SBuildingBlocks_BaseEnvironment : public IBuildingBlocksCanvasEnvironment
{
	explicit SBuildingBlocks_BaseEnvironment(IBuildingBlocksCanvasEnvironment& rParentEnvironment, int layer = -1)
		: m_rParentEnvironment(&rParentEnvironment)
		, m_rRootEnvironment(rParentEnvironment.GetRootEnvironment())
		, m_layer(layer)
	{
	}

	virtual ~SBuildingBlocks_BaseEnvironment() override = default;

	virtual IEntityComponentUIBindingsConsumer* GetBindingsConsumer() const override;
	virtual IUIAudioComponent* GetAudioService() const override;
	virtual IEntityComponentUIEntityService* GetEntityService() const override;
	virtual IBuildingBlocksFlashService* GetFlashService() const override;
	virtual IBuildingBlocksPreviewSceneService& GetPreviewSceneService() const override;
	virtual IEntityComponentUIPrimitiveRenderNode* GetPrimitiveService() const override;
	virtual IEntityComponentUIPaintRenderNode* GetPaintService() const override;
	virtual IEntityComponentUIRenderToTexture* GetRenderToTextureService() const override;
	virtual IBuildingBlocksRenderToTextureOwner* GetRootRenderToTextureOwner(ERootRenderToTextureOwnerID id) const override;
	virtual IBindingsVariableService* GetVariableService() const override;
	virtual IBuildingBlocksJobManager& GetJobManager() const override;
	virtual IBuildingBlocksCardManager* GetCardManager() const override;
	virtual const SBuildingBlocks_CanvasDef& GetCanvasDef() const override;
	virtual const SBuildingBlocks_StyleDef* GetStyleDef() const override;
	virtual const CryGUID GetStyleDefGUID() const override;
	virtual IBuildingBlocksCanvasEnvironment::EStatus GetCanvasStatus() const override;

	virtual IBuildingBlocksCanvasEnvironment* GetRootEnvironment() const override
	{
		return m_rRootEnvironment;
	}

	virtual IBuildingBlocksCanvasEnvironment* GetParentEnvironment() const override
	{
		return m_rParentEnvironment;
	}

	virtual IBuildingBlocksTooltipEnvironment* GetTooltipEnvironment() override;
	virtual IBuildingBlocksContextMenuEnvironment* GetContextMenuEnvironment() override;
	virtual IBuildingBlocksHighlightEnvironment* GetHighlightEnvironment() override;
	virtual IBuildingBlocksVirtualKeyboardEnvironment* GetVirtualKeyboardEnvironment() override;
	virtual IPickableStorageNotifier* GetPickableStorageNotifier() const override;
	virtual const std::vector<SBuildingBlocks_StyleEntryElement>& GetStyleEntryElements() const override;

	virtual const DataCoreArray<SBuildingBlocks_StyleEntryDef>& GetEmbeddedStyles() const override
	{
		return m_emptyStyles;
	}

	virtual const SBuildingBlocks_DefaultStylesDef& GetDefaultStyles() const override;
	virtual const DataCoreArray<SBuildingBlocks_BrandStylesDef>& GetBrandStyles() const override;
	virtual CBuildingBlocks_SceneNode* GetRootNode() const override;
	virtual CBuildingBlocks_SceneNode* GetOverlayNode() const override;
	virtual IBindingsVariableService* ObtainVariableService() override;
	virtual CBuildingBlocks_SceneNode* CreateNode(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		CBuildingBlocks_SceneNode* pParent,
		const CBindingsURL& rNamespaceURL,
		IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures instantiationFeatures) override;
	virtual void DestroyNode(CBuildingBlocks_SceneNode*& rpSceneNode) override;
	virtual void AddRecordObserver(const CryStringT<char>& recordName) override;
	virtual void RemoveRecordObserver(const CryStringT<char>& recordName) override;
	virtual void AddNodeToFocusChain(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RemoveNodeFromFocusChain(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual bool IsNodeCachingEnabled() override;
	virtual bool AddNodeToCache(CBuildingBlocks_SceneNode*& rpSceneNode) override;
	virtual bool RemoveNodeFromCache(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		CBuildingBlocks_SceneNode* pParent,
		const CBindingsURL& rNamespaceURL,
		CBuildingBlocks_SceneNode*& rpSceneNode) override;
	virtual bool IsSceneNodeRegistered(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RegisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void UnregisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RegisterStyleTagUpdate(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RegisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void UnregisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void IncrementFocus(bool bSkipLoseFocusStep) override;
	virtual void SetFocus(CBuildingBlocks_SceneNode* newFocus) override;
	virtual void ProcessVariableTokens(CryStackStringT<char, 512>& bindingVariableName) const override;
	virtual void RequestCursorUpdate() override;
	virtual const Vec2_tpl<float> GetCachedCursorPos() const override;
	virtual float GetHostAspectRatio() const override;

	virtual int GetOverrideParentLayer() const override
	{
		return m_layer;
	}

	virtual int GetDefaultRTTOID() const override;
	virtual IEntityPtr GetHostPtr() const override;
	virtual IEntityPtr GetUserPtr() const override;
	virtual EEntityProfilingHandle GetHostProfileHandle() const override;
	virtual const CBindingsURL& GetExclusiveSelectionURL() const override;
	virtual ECanvasInstantiationMode GetCanvasInstantiationMode() const override;
	virtual void DebugGUI_RendererActivated() override;
	virtual void DebugGUI_RendererDeactivated() override;

	IBuildingBlocksCanvasEnvironment* m_rParentEnvironment;
	IBuildingBlocksCanvasEnvironment* m_rRootEnvironment;
	DataCoreArray<SBuildingBlocks_StyleEntryDef> m_emptyStyles;
	SBuildingBlocks_DefaultStylesDef m_emptyDefaultStyles;
	DataCoreArray<SBuildingBlocks_BrandStylesDef> m_emptyBrandStyles;
	std::vector<std::pair<CryStringT<char>, CryStringT<char>>> m_variableTokenValues;
	const int m_layer;
};

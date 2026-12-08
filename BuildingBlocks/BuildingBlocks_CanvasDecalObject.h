#pragma once

#include <CryCore/BaseTypes.h>
#include <CryCore/CryGUID.h>
#include <CryCore/SmartPtr.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Math.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/ICanvasDecalManager.h>
#include <memory>
#include <vector>

class CBindingsURL;
class CBuildingBlocks_JobManager;
class CBuildingBlocks_SceneNode;
struct IBindingsVariableService;
struct IBuildingBlocksCardManager;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksPreviewSceneService;
struct IBuildingBlocksRenderToTextureOwner;
struct IEntityComponentUIBindingsConsumer;
struct IEntityComponentUICanvasDecal;
struct IEntityRenderProxy;
struct IFlashPlayer;
struct IFlashVariableObject;
struct IRenderToTextureObject;
struct SBuildingBlocks_BrandStylesDef;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_DefaultStylesDef;
struct SBuildingBlocks_StyleDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_StyleEntryElement;
struct SBuildingBlocks_WidgetBaseDef;

class CBuildingBlocks_CanvasDecalObject
	: public ICanvasDecalObject
	, public IBuildingBlocksCanvasEnvironment
{
	friend class CBuildingBlocks_CanvasDecalManager;

public:
	enum ERenderingState : int
	{
		eRS_Idle = 0,
		eRS_Rendering = 1,
		eRS_WaitingToCleanup = 2,
		eRS_HasRendered = 3
	};

	CBuildingBlocks_CanvasDecalObject(
		TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr,
		TComponentPtr<IEntityRenderProxy> renderProxyPtr);
	virtual ~CBuildingBlocks_CanvasDecalObject() override;

	void CalculateAspectRatio();

	virtual TComponentPtr<IEntityComponentUICanvasDecal> GetDesc() const override;
	virtual Vec2_tpl<int> GetTargetResolution() const override;
	virtual Vec2_tpl<int> GetCurrentResolution() const override;
	virtual void Attach(IFlashPlayer* pFlashPlayer, std::shared_ptr<IFlashVariableObject> pViewController) override;
	virtual bool IsRedrawing() override;
	virtual void ProcessRendering() override;
	virtual void Detach() override;
	virtual bool NeedsRedrawing() override;
	virtual bool HasRendered() override;

	virtual IEntityComponentUIBindingsConsumer* GetBindingsConsumer() const override;

	virtual IUIAudioComponent* GetAudioService() const override
	{
		return nullptr;
	}

	virtual IEntityComponentUIEntityService* GetEntityService() const override
	{
		return nullptr;
	}

	virtual IBuildingBlocksFlashService* GetFlashService() const override;

	virtual IBuildingBlocksPreviewSceneService& GetPreviewSceneService() const override
	{
		return *m_pPreviewSceneService;
	}

	virtual IEntityComponentUIPrimitiveRenderNode* GetPrimitiveService() const override
	{
		return nullptr;
	}

	virtual IEntityComponentUIPaintRenderNode* GetPaintService() const override
	{
		return nullptr;
	}

	virtual IEntityComponentUIRenderToTexture* GetRenderToTextureService() const override
	{
		return nullptr;
	}

	virtual IBuildingBlocksRenderToTextureOwner* GetRootRenderToTextureOwner(ERootRenderToTextureOwnerID id) const override
	{
		return nullptr;
	}

	virtual IBindingsVariableService* GetVariableService() const override;

	virtual IBuildingBlocksJobManager& GetJobManager() const override
	{
		return *m_jobManager;
	}

	virtual IBuildingBlocksCardManager* GetCardManager() const override
	{
		return nullptr;
	}

	virtual const SBuildingBlocks_CanvasDef& GetCanvasDef() const override;

	virtual const SBuildingBlocks_StyleDef* GetStyleDef() const override
	{
		return nullptr;
	}

	virtual const CryGUID GetStyleDefGUID() const override
	{
		return CryGUID::Null();
	}

	virtual IBuildingBlocksCanvasEnvironment::EStatus GetCanvasStatus() const override;

	virtual IBuildingBlocksCanvasEnvironment* GetRootEnvironment() const override
	{
		return const_cast<CBuildingBlocks_CanvasDecalObject*>(this);
	}

	virtual IBuildingBlocksCanvasEnvironment* GetParentEnvironment() const override
	{
		return nullptr;
	}

	virtual IBuildingBlocksTooltipEnvironment* GetTooltipEnvironment() override
	{
		return nullptr;
	}

	virtual IBuildingBlocksContextMenuEnvironment* GetContextMenuEnvironment() override
	{
		return nullptr;
	}

	virtual IBuildingBlocksHighlightEnvironment* GetHighlightEnvironment() override
	{
		return nullptr;
	}

	virtual IBuildingBlocksVirtualKeyboardEnvironment* GetVirtualKeyboardEnvironment() override
	{
		return nullptr;
	}

	virtual IPickableStorageNotifier* GetPickableStorageNotifier() const override
	{
		return nullptr;
	}

	virtual const std::vector<SBuildingBlocks_StyleEntryElement>& GetStyleEntryElements() const override
	{
		return m_styleEntryElements;
	}

	virtual const DataCoreArray<SBuildingBlocks_StyleEntryDef>& GetEmbeddedStyles() const override;
	virtual const SBuildingBlocks_DefaultStylesDef& GetDefaultStyles() const override;
	virtual const DataCoreArray<SBuildingBlocks_BrandStylesDef>& GetBrandStyles() const override;

	virtual CBuildingBlocks_SceneNode* GetRootNode() const override
	{
		return nullptr;
	}

	virtual CBuildingBlocks_SceneNode* GetOverlayNode() const override
	{
		return nullptr;
	}

	virtual IBindingsVariableService* ObtainVariableService() override
	{
		return nullptr;
	}

	virtual CBuildingBlocks_SceneNode* CreateNode(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		CBuildingBlocks_SceneNode* pParent,
		const CBindingsURL& rNamespaceURL,
		IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures instantiationFeatures) override
	{
		return nullptr;
	}

	virtual void DestroyNode(CBuildingBlocks_SceneNode*& rpSceneNode) override {}
	virtual void AddRecordObserver(const CryStringT<char>& recordName) override {}
	virtual void RemoveRecordObserver(const CryStringT<char>& recordName) override {}
	virtual void AddNodeToFocusChain(CBuildingBlocks_SceneNode& rSceneNode) override {}
	virtual void RemoveNodeFromFocusChain(CBuildingBlocks_SceneNode& rSceneNode) override {}

	virtual bool IsNodeCachingEnabled() override
	{
		return false;
	}

	virtual bool AddNodeToCache(CBuildingBlocks_SceneNode*& rpSceneNode) override
	{
		return false;
	}

	virtual bool RemoveNodeFromCache(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		CBuildingBlocks_SceneNode* pParent,
		const CBindingsURL& rNamespaceURL,
		CBuildingBlocks_SceneNode*& rpSceneNode) override
	{
		return false;
	}

	virtual bool IsSceneNodeRegistered(CBuildingBlocks_SceneNode& rSceneNode) override
	{
		return false;
	}

	virtual void RegisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode) override {}
	virtual void UnregisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode) override {}
	virtual void RegisterStyleTagUpdate(CBuildingBlocks_SceneNode& rSceneNode) override {}
	virtual void RegisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode& rSceneNode) override {}
	virtual void UnregisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode& rSceneNode) override {}
	virtual void IncrementFocus(bool bSkipLoseFocusStep) override {}
	virtual void SetFocus(CBuildingBlocks_SceneNode* newFocus) override {}
	virtual void ProcessVariableTokens(CryStackStringT<char, 512>& bindingVariableName) const override {}
	virtual void RequestCursorUpdate() override {}
	virtual const Vec2_tpl<float> GetCachedCursorPos() const override;
	virtual float GetHostAspectRatio() const override;

	virtual int GetOverrideParentLayer() const override
	{
		return -1;
	}

	virtual int GetDefaultRTTOID() const override;

	virtual IEntityPtr GetHostPtr() const override
	{
		return IEntityPtr();
	}

	virtual IEntityPtr GetUserPtr() const override
	{
		return IEntityPtr();
	}

	virtual EEntityProfilingHandle GetHostProfileHandle() const override
	{
		return static_cast<EEntityProfilingHandle>(0);
	}

	virtual const CBindingsURL& GetExclusiveSelectionURL() const override;

	virtual ECanvasInstantiationMode GetCanvasInstantiationMode() const override
	{
		return static_cast<ECanvasInstantiationMode>(0);
	}

	virtual void DebugGUI_RendererActivated() override {}
	virtual void DebugGUI_RendererDeactivated() override {}

protected:
	bool CreateRenderToTextureObject(
		TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr,
		TComponentPtr<IEntityRenderProxy> renderProxyPtr);
	void CalcForcedResolution();

private:
	static const Vec2_tpl<float> s_dummyCursorPos;

	std::vector<TComponentPtr<IEntityComponentUICanvasDecal>> m_vpCanvasDecalDesc;
	std::unique_ptr<CBuildingBlocks_JobManager> m_jobManager;
	std::vector<SBuildingBlocks_StyleEntryElement> m_styleEntryElements;
	Vec2_tpl<int> m_vForcedResolution;
	Vec2_tpl<int> m_vForcedResolutionLastFrameRendered;
	IEntityPtr m_pInitialRenderProxyEntity;
	_smart_ptr<IRenderToTextureObject> m_pRTTObject;
	CBuildingBlocks_SceneNode* m_pRootNode;
	IBuildingBlocksFlashService* m_pFlashService;
	IBuildingBlocksPreviewSceneService* m_pPreviewSceneService;
	float m_hostAspectRatio;
	int m_flashPlayerRenderDelay;
	int m_flashPlayerResetDelay;
	ERenderingState m_renderingState;
	IBuildingBlocksCanvasEnvironment::EStatus m_canvasStatus;
	bool m_flaggedForDeletion;
};

#pragma once

#include "Instances/ContextComponentInstanceBase.h"
#include "InputEventObjects/InputEventObjectBuildingBlocks.h"
#include <Bindings/BindingsListenerBase.h>
#include <CryCore/Containers/CigEventSystem.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponent.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/IPlatformOS.h>
#include <CryThreading/CryAtomics.h>
#include <CryThreading/CigConcurrentAccessCheck.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksContextMenuEnvironment.h>
#include <ICIGUI/IBuildingBlocksHighlightEnvironment.h>
#include <ICIGUI/IBuildingBlocksTooltipEnvironment.h>
#include <ICIGUI/IBuildingBlocksVirtualKeyboardEnvironment.h>
#include <ICIGUI/IDebugGUI_BuildingBlocksInstance.h>
#include <eastl/vector_set.h>
#include <list>
#include <map>
#include <memory>
#include <tuple>
#include <unordered_map>
#include <vector>

class CBuildingBlocks_CardManager;
class CBuildingBlocks_EditBoxSceneNode;
class CBuildingBlocks_EnhancedRealityRenderToTextureOwner;
class CBuildingBlocks_EntityComponentRenderToTextureOwner;
class CBuildingBlocks_JobManager;
class CBuildingBlocks_PreviewSceneService;
class CBuildingBlocks_SceneNode;
class CBuildingBlocks_VariableService;
class CPickableObjectBuildingBlocksCanvas2D;
struct IEntityComponentUIBindingsConsumer;
struct IEntityComponentUIEntityService;
struct IEntityComponentUIOwner;
struct IEntityComponentUIPaintRenderNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct IEntityComponentUIRenderToTexture;
struct IUIAudioComponent;
struct SBuildingBlocks_AspectRatioLibraryDef;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_ContextMenuPolicyDef;
struct SBuildingBlocks_FlashService;
struct SBuildingBlocks_StyleDef;
struct SBuildingBlocks_StyleEntryElement;
struct SBuildingBlocks_WidgetBaseDef;
struct SBuildingBlocks_WidgetCanvasDef;
struct SCEvtNotify_AspectRatioChange;
struct SCEvtNotify_GeomBoundsChange;
struct SQueuedExternalContextMenu;
struct SQueuedExternalTooltip;

class CBuildingBlocksInstance
	: public CContextComponentInstanceBase
	, public IDebugGUI_BuildingBlocksInstance
	, public ILocalizationListener
	, public CBindingsListenerBase
	, public IBuildingBlocksCanvasEnvironment
	, public IBuildingBlocksTooltipEnvironment
	, public IBuildingBlocksContextMenuEnvironment
	, public IBuildingBlocksHighlightEnvironment
	, public IBuildingBlocksVirtualKeyboardEnvironment
	, public IVirtualKeyboardEvents
{
public:
	enum class EUpdateListState
	{
		Unmodified = 0,
		Modified = 1,
		Locked = 2,
		Cleared = 3
	};

	CBuildingBlocksInstance(const IBaseContextComponent* rBaseContextComponent, const SCtxGraph_ComponentDef* rParams);
	virtual ~CBuildingBlocksInstance() override;

	virtual void OnFocus() override;
	virtual void OnUnfocus() override;
	virtual void OnRun(float aDeltaTime) override;
	virtual void OnRunImpl(float aDeltaTime) override;

	void SendUIAction(EGameActions::Enum actionId, int activationMode, float value);
	void EnableFocusChain(bool enabled);

	virtual void DebugGUI_ReloadCanvas() override;
	virtual bool DebugGUI_IsReloading() const override;
	virtual void DebugGUI_DumpFlashObjects() override;
	virtual void DebugGUI_CollectStats() override;
	virtual IDebugGUI_BuildingBlocksSceneNode* DebugGUI_GetRootNode() override;
	virtual const IFlashPlayer* DebugGUI_GetFlashPlayer() const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_InstanceInfo& rResult) const override;
	virtual void DebugGUI_ForEachRegisteredNode(const CigFunction<void(IDebugGUI_BuildingBlocksSceneNode&)>& cb) const override;
	virtual void DebugGUI_ForEachProcessPhaseNode(ESceneNodeProcessPhaseId phaseID, const CigFunction<void(IDebugGUI_BuildingBlocksSceneNode&)>& cb) const override;
	virtual void DebugGUI_ForEachVariable(const CigFunction<void(const IBindingsVariable&, const CBindingsURL&, const IBindingsNode&, size_t, bool)>& cb) const override;
	virtual void DebugGUI_SetupHighlightDef(const char* recordName) override;
	virtual void DebugGUI_ResetHighlightAnimation() override;
	virtual void DebugGUI_FetchRootCacheListSizes(std::vector<std::tuple<CryStringT<char>, size_t>>& rOUT_CacheListSizes) const override;

private:
	virtual void OnLocalizationReload() override;

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override;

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
	virtual IBuildingBlocksCanvasEnvironment* GetRootEnvironment() override { return this; }
	virtual IBuildingBlocksCanvasEnvironment* GetParentEnvironment() override { return nullptr; }
	virtual IBuildingBlocksTooltipEnvironment* GetTooltipEnvironment() override { return this; }
	virtual IBuildingBlocksContextMenuEnvironment* GetContextMenuEnvironment() override { return this; }
	virtual IBuildingBlocksHighlightEnvironment* GetHighlightEnvironment() override { return this; }
	virtual IBuildingBlocksVirtualKeyboardEnvironment* GetVirtualKeyboardEnvironment() override { return this; }
	virtual IPickableStorageNotifier* GetPickableStorageNotifier() const override;
	virtual const std::vector<SBuildingBlocks_StyleEntryElement>& GetStyleEntryElements() const override;
	virtual const DataCoreArray<SBuildingBlocks_StyleEntryDef>& GetEmbeddedStyles() const override;
	virtual const SBuildingBlocks_DefaultStylesDef& GetDefaultStyles() const override;
	virtual const DataCoreArray<SBuildingBlocks_BrandStylesDef>& GetBrandStyles() const override;
	virtual CBuildingBlocks_SceneNode* GetRootNode() const override;
	virtual CBuildingBlocks_SceneNode* GetOverlayNode() const override;
	virtual IBindingsVariableService* ObtainVariableService() override;
	virtual CBuildingBlocks_SceneNode* CreateNode(const SBuildingBlocks_WidgetBaseDef& rDef, CBuildingBlocks_SceneNode* pParent, const CBindingsURL& rNamespaceURL, IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures instantiationFeatures) override;
	virtual void DestroyNode(CBuildingBlocks_SceneNode*& rpSceneNode) override;
	virtual void AddRecordObserver(const CryStringT<char>& recordName) override;
	virtual void RemoveRecordObserver(const CryStringT<char>& recordName) override;
	virtual void AddNodeToFocusChain(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RemoveNodeFromFocusChain(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual bool IsNodeCachingEnabled() override;
	virtual bool AddNodeToCache(CBuildingBlocks_SceneNode*& rpSceneNode) override;
	virtual bool RemoveNodeFromCache(const SBuildingBlocks_WidgetBaseDef& rDef, IBuildingBlocksCanvasEnvironment& rEnvironment, CBuildingBlocks_SceneNode* pParent, const CBindingsURL& rNamespaceURL, CBuildingBlocks_SceneNode*& rpSceneNode) override;
	virtual bool IsSceneNodeRegistered(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RegisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void UnregisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RegisterStyleTagUpdate(CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void RegisterForProcess(ESceneNodeProcessPhaseId phaseID, CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void UnregisterForProcess(ESceneNodeProcessPhaseId phaseID, CBuildingBlocks_SceneNode& rSceneNode) override;
	virtual void IncrementFocus(bool bSkipLoseFocusStep) override;
	virtual void SetFocus(CBuildingBlocks_SceneNode* newFocus) override;
	virtual void ProcessVariableTokens(CryStackStringT<char, 512>&) override {}
	virtual void RequestCursorUpdate() override;
	virtual const Vec2_tpl<float> GetCachedCursorPos() const override;
	virtual float GetHostAspectRatio() const override;
	virtual const int GetOverrideParentLayer() const override { return -1; }
	virtual int GetDefaultRTTOID() const override;
	virtual IEntityPtr GetHostPtr() const override;
	virtual IEntityPtr GetUserPtr() const override;
	virtual EEntityProfilingHandle GetHostProfileHandle() const override;
	virtual const CBindingsURL& GetExclusiveSelectionURL() const override;
	virtual ECanvasInstantiationMode GetCanvasInstantiationMode() const override;
	virtual void DebugGUI_RendererActivated() override;
	virtual void DebugGUI_RendererDeactivated() override;

	virtual const DataCoreRecordRef<SBuildingBlocks_CanvasDef> GetTooltipDefaultCanvas() const override;
	virtual void UpdateTooltipLabel(const CLocString& label) override;
	virtual void UpdateTooltipPos(Vec2_tpl<float>& pos) override;
	virtual void InstantiateTooltip(const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& rCanvas, const CLocString& rTooltipString, bool shouldUseParentOffsets, const CBindingsURL& bindingsURL) override;
	virtual void TerminateTooltip() override;
	virtual int GetTooltipCount() override;
	virtual void QueueExternalTooltip(SQueuedExternalTooltip* pNewTooltip) override;
	virtual void RequestCloseExternalTooltip() override;

	virtual void TerminateContextMenu() override;
	virtual bool IsContextMenuOpen() const override;
	virtual void OpenQueuedContextMenu(const Vec2_tpl<float>& cursorPos) override;
	virtual void QueueContextMenu(const SBuildingBlocks_ContextMenuPolicyDef& menuDef, const CBindingsURL& rNamespace, TComponentPtr<IEntityComponentUIBindingsConsumer> pSourceConsumer, IEntityPtr pRemoteHost, Vec3_tpl<double> mouseWorldIntersect) override;
	virtual void QueueCloseContextMenu() override;
	virtual void QueueExternalContextMenu(SQueuedExternalContextMenu* pNewContextMenu) override;
	virtual void SetCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox) override;
	virtual void ClearCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox) override;
	virtual bool ShouldClickCloseContextMenu() const override;
	virtual void UpdateContextMenuPos() override;
	virtual TComponentPtr<IEntityComponentUIBindingsConsumer> GetBindingsConsumerPtr() const override;

	virtual CBuildingBlocks_SceneNode* GetHighlightNode(EBuildingBlocks_RendererType::Enum renderType) const override;
	virtual void SetupHighlightDef(const char* recordName) override;
	virtual void SetInitialCalloutNode(CBuildingBlocks_SceneNode& rNode) override;
	virtual void ResetInitialCalloutNode(CBuildingBlocks_SceneNode& rNode) override;

	virtual bool DisplayVirtualKeyboard(unsigned int flags, const wchar_t* title, const wchar_t* initialInput, int maxInputLength, IVirtualKeyboardEvents* pInCallback) override;
	virtual bool IsVirtualKeyboardRunning() override;
	virtual bool CancelVirtualKeyboard(IVirtualKeyboardEvents* pInCallback) override;

	virtual void KeyboardCancelled() override;
	virtual void KeyboardFinished(const wchar_t* pInString) override;

	void OnCanvasRecordChanged(const char* recordName, RecordUpdateType updateType);
	void OnStyleRecordChanged(const char* recordName, RecordUpdateType updateType);
	void OnColorRecordChanged(const char* recordName, RecordUpdateType updateType);
	void OnTimelineRecordChanged(const char* recordName, RecordUpdateType updateType);
	void OnFontRecordChanged(const char* recordName, RecordUpdateType updateType);
	void SetPerformReload(bool performReload);
	void ClearCanvas();
	void SetHostBounds(const AABB_tpl<float>& bounds, const QuatT_tpl<float>& offset);
	void SetAspectRatio(float aspectRatio);
	void UpdateCanvas();
	void UpdateNodes();
	void OnGeomBoundsChange(const SCEvtNotify_GeomBoundsChange& evt);
	void OnAspectRatioChange(const SCEvtNotify_AspectRatioChange& evt);
	Vec2_tpl<float> TrimPositionToCanvasSize(const Vec2_tpl<float>& pos, const Vec3_tpl<float>& elementSize) const;
	void InstantiateContextMenu();

	CIGExclusiveAccessCheck m_stateAccess;
	SCigEventSystemWithLinks m_eventSystem;
	std::vector<SBuildingBlocks_StyleEntryElement> m_styleEntryElements;
	DataCoreRecordRef<SBuildingBlocks_StyleDef> m_styleOverride;
	DataCoreRecordObserver m_canvasObserver;
	DataCoreRecordObserver m_styleObserver;
	DataCoreRecordObserver m_timelineObserver;
	DataCoreRecordObserver m_colorObserver;
	DataCoreRecordObserver m_fontObserver;
	TComponentPtr<IUIAudioComponent> m_audioComponentPtr;
	TComponentPtr<IEntityComponentUIBindingsConsumer> m_bindingsConsumerPtr;
	TComponentPtr<IEntityComponentUIEntityService> m_entityServiceComponentPtr;
	TComponentPtr<IEntityComponentUIPrimitiveRenderNode> m_primitiveRenderComponentPtr;
	TComponentPtr<IEntityComponentUIPaintRenderNode> m_paintRenderComponentPtr;
	TComponentPtr<IEntityComponentUIRenderToTexture> m_rttComponentPtr;
	TComponentPtr<IEntityComponentUIOwner> m_uiOwnerPtr;
	std::unique_ptr<SBuildingBlocks_FlashService> m_flashService;
	std::unique_ptr<CBuildingBlocks_PreviewSceneService> m_previewSceneService;
	std::unique_ptr<CBuildingBlocks_VariableService> m_variableService;
	std::unique_ptr<CPickableObjectBuildingBlocksCanvas2D> m_pickableCanvas2D;
	std::unique_ptr<CBuildingBlocks_EntityComponentRenderToTextureOwner> m_entityComponentRTTOwner;
	std::unique_ptr<CBuildingBlocks_EnhancedRealityRenderToTextureOwner> m_enhancedRealityRTTOwner;
	std::unique_ptr<CBuildingBlocks_JobManager> m_jobManager;
	std::unique_ptr<CBuildingBlocks_CardManager> m_cardManager;
	std::unique_ptr<CInputEventObjectBuildingBlocksInstance> m_inputEventObject;
	std::map<uint16, eastl::vector_set<CBuildingBlocks_SceneNode*, cig::less<CBuildingBlocks_SceneNode*>>> m_processSceneNodes_UpdatePhase;
	std::vector<CBuildingBlocks_SceneNode*> m_processSceneNodes_PreparePhase;
	std::vector<CBuildingBlocks_SceneNode*> m_processSceneNodes_ConcludePhase;
	std::list<CBuildingBlocks_SceneNode*> m_shouldUpdateStyleTag;
	std::list<CBuildingBlocks_SceneNode*> m_registeredSceneNodes;
	EUpdateListState m_updateListState;
	uint16 m_currentDependencyId;
	uint16 m_maxDependencyId;
	int m_pendingDependencyIdChange;
	int m_totalDirty;
	std::unordered_map<const SBuildingBlocks_WidgetBaseDef*, std::list<CBuildingBlocks_SceneNode*>> m_rootNodeCache;
	CBuildingBlocks_SceneNode* m_pRootNode;
	CBuildingBlocks_SceneNode* m_pOverlayNode;
	SBuildingBlocks_WidgetBaseDef* m_pOverlayWidgetDef;
	float m_hostAspectRatio;
	std::list<CBuildingBlocks_SceneNode*> m_focusChain;
	std::list<CBuildingBlocks_SceneNode*>::iterator m_iCurrentFocusIterator;
	bool m_focusChainEnabled;
	CBindingsURL m_overrideStyleURL;
	CBindingsURL m_selectionReferenceURL;
	CBindingsURL m_exclusiveSelectionURL;
	std::unique_ptr<SBuildingBlocks_WidgetCanvasDef> m_pTooltipCanvasDef;
	CBuildingBlocks_SceneNode* m_pActiveTooltipNode;
	Vec2_tpl<float> m_cachedTooltipPos;
	int m_tooltipCounter;
	int m_cachedTooltipCounter;
	SQueuedExternalTooltip* m_pQueuedExternalTooltip;
	CIGCriticalSection m_externalTooltipCS;
	bool m_shouldCloseExternalTooltip;
	CBindingsURL m_queuedContextMenuNamespace;
	CBuildingBlocks_SceneNode* m_pActiveContextMenuNode;
	CIGCriticalSection m_externalContextMenuCS;
	const SBuildingBlocks_ContextMenuPolicyDef* m_pQueuedContextMenuDef;
	bool m_shouldContextMenuClose;
	Vec3_tpl<double> m_remoteContextMenuPos;
	Vec2_tpl<float> m_cachedContextMenuPos;
	float m_remoteContextMenuCloseDistance;
	TComponentPtr<IEntityComponentUIBindingsConsumer> m_pTemporaryLinkedConsumer;
	IEntityPtr m_pRemoteContextMenuHost;
	IBuildingBlocksCanvasEnvironment::EStatus m_canvasStatus;
	DataCoreRecordRef<SBuildingBlocks_AspectRatioLibraryDef> m_aspectRatioLibraryDef;
	const char* m_pContextName;
	IVirtualKeyboardEvents* m_pVirtualKeyboardCallback;
	struct
	{
		CBuildingBlocks_SceneNode* m_pHighlightNode;
		SBuildingBlocks_WidgetCanvasDef* m_pHighlightDef;
		CryStringT<char> m_highlightRecordName;
	} m_calloutHighlight;
	CBuildingBlocks_SceneNode* m_pInitialCalloutNode;
	struct
	{
		std::unordered_map<uint32, uint32> m_observedRecords;
		CryStringT<char> m_widgetFilter;
		bool m_performReload;
		int m_enableHelpers;
		int m_paintFlashOverride;
	} m_development;
	struct
	{
		CryStringT<char> m_canvasName;
		std::vector<CBuildingBlocks_SceneNode*> m_dirtyNodes;
		uint64 m_perfPreparePhaseTicks;
		uint64 m_perfUpdatePhaseTicks;
		uint64 m_perfConcludePhaseTicks;
		int m_sceneNodeDirtyCount;
		int m_sceneNodeCreatedTotal;
		int m_renderersActiveCount;
		int m_renderersActivatedTotal;
		int m_sceneNodePreparePhaseCount_ReasonCustom;
		int m_sceneNodePreparePhaseCount_ReasonComponent;
		int m_sceneNodePreparePhaseCount_ReasonRenderer;
		bool m_collectStats;
	} m_debugGUI;
	CryGUID m_currentCanvas;
};

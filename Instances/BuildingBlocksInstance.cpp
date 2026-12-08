#include "StdAfx.h"
#include "Instances/BuildingBlocksInstance.h"

#include "BuildingBlocks/BuildingBlocks_CardManager.h"
#include "BuildingBlocks/BuildingBlocks_JobManager.h"
#include "BuildingBlocks/BuildingBlocks_PreviewSceneService.h"
#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "BuildingBlocks/BuildingBlocks_VariableService.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksCanvas_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "CIGUICVars.h"
#include "PickableObjects/PickableObjectBuildingBlocks.h"
#include <Cry3DEngine/I3DEngine.h>
#include <CryCore/Events/UI/BindingsEvents.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CrySystem/ITimer.h>
#include <ICIGUI/IBaseContextComponent.h>
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <ICIGUI/IEntityComponentUIBuildingBlocks.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <ICIGUI/IEntityComponentUIOwner.h>
#include <ICIGUI/IEntityComponentUIPaintRenderNode.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/IEntityComponentUIRenderToTexture.h>
#include <ICIGUI/IInputFocusManager.h>
#include <ICIGUI/IUIAudioComponent.h>
#include <algorithm>

DC_DECLARE_AUTO_REGISTER(CBuildingBlocksInstance)
{
	DC_REGISTER_ENUM("PickableCollision", EPickableCollision, sizeof(EPickableCollision), "EPickableCollision",
		{
			{ "None", 0 },
			{ "Transparent", 1 },
			{ "Cutout", 2 },
			{ "Opaque", 3 }
		});
	RegisterDataCoreEnum<ECursor>();
	DC_REGISTER_STRUCT_EX("BuildingBlocks_Canvas", SBuildingBlocks_CanvasDef, true);
	DC_REGISTER_ENUM("BB_CanvasCoordinateMethod", ECanvasCoordinateMethod, sizeof(ECanvasCoordinateMethod), "ECanvasCoordinateMethod",
		{
			{ "useRaw", 0 },
			{ "aspectOverridesWidth", 1 },
			{ "aspectOverridesHeight", 2 },
			{ "auto", 3 },
			{ "longestSide", 4 }
		});
	DC_REGISTER_ENUM("CanvasInstantiationMode", ECanvasInstantiationMode, sizeof(ECanvasInstantiationMode), "ECanvasInstantiationMode",
		{
			{ "RootDeferred", 0 },
			{ "CanvasDeferred", 1 },
			{ "Block", 2 }
		});
	DC_REGISTER_ENUM("BB_ComponentParameter", EBuildingBlocksComponentParameter::Enum, sizeof(EBuildingBlocksComponentParameter::Enum), "EBuildingBlocksComponentParameter",
		{
			{ "ParamInput0", 0 },
			{ "ParamInput1", 1 },
			{ "ParamInput2", 2 },
			{ "ParamInput3", 3 },
			{ "ParamInput4", 4 },
			{ "ParamInput5", 5 },
			{ "ParamInput6", 6 },
			{ "ParamInput7", 7 },
			{ "ParamInput8", 8 },
			{ "UNDEFINED", 9 }
		});
	DC_REGISTER_ENUM("BB_BooleanField", EBuildingBlocksBooleanField::Enum, sizeof(EBuildingBlocksBooleanField::Enum), "EBuildingBlocksBooleanField", EBuildingBlocksBooleanField::DataCoreGetEnums());
	DC_REGISTER_ENUM("BB_IntegerField", EBuildingBlocksIntegerField::Enum, sizeof(EBuildingBlocksIntegerField::Enum), "EBuildingBlocksIntegerField", EBuildingBlocksIntegerField::DataCoreGetEnums());
	DC_REGISTER_ENUM("BB_NumberField", EBuildingBlocksNumberField::Enum, sizeof(EBuildingBlocksNumberField::Enum), "EBuildingBlocksNumberField", EBuildingBlocksNumberField::DataCoreGetEnums());
	DC_REGISTER_ENUM("BB_StringField", EBuildingBlocksStringField::Enum, sizeof(EBuildingBlocksStringField::Enum), "EBuildingBlocksStringField", EBuildingBlocksStringField::DataCoreGetEnums());
	RegisterDataCoreEnum<EBuildingBlocksLocalizationField::Enum>();
	DC_REGISTER_ENUM("BB_ColorField", EBuildingBlocksColorField::Enum, sizeof(EBuildingBlocksColorField::Enum), "EBuildingBlocksColorField", EBuildingBlocksColorField::DataCoreGetEnums());
	DC_REGISTER_ENUM("BB_VectorField", EBuildingBlocksVectorField::Enum, sizeof(EBuildingBlocksVectorField::Enum), "EBuildingBlocksVectorField",
		{
			{ "Position", 0 },
			{ "PositionOffset", 1 },
			{ "Orientation", 2 },
			{ "OrientationOffset", 3 },
			{ "Scale", 4 },
			{ "Size", 5 },
			{ "Pivot", 6 },
			{ "Anchor", 7 },
			{ "UNDEFINED", 8 }
		});
	DC_REGISTER_ENUM("BB_RotationField", EBuildingBlocksRotationField::Enum, sizeof(EBuildingBlocksRotationField::Enum), "EBuildingBlocksRotationField",
		{
			{ "Orientation", 0 },
			{ "OrientationOffset", 1 },
			{ "UNDEFINED", 2 }
		});
	DC_REGISTER_ENUM("BB_TransformField", EBuildingBlocksTransformField::Enum, sizeof(EBuildingBlocksTransformField::Enum), "EBuildingBlocksTransformField",
		{
			{ "PositionOrientation", 0 },
			{ "PositionOrientationOffset", 1 },
			{ "UNDEFINED", 2 }
		});
	DC_REGISTER_ENUM("BB_AudioEvent", EBuildingBlocksAudioEvent::Enum, sizeof(EBuildingBlocksAudioEvent::Enum), "EBuildingBlocksAudioEvent",
		{
			{ "Change", 0 },
			{ "ChangeToTrue", 1 },
			{ "ChangeToFalse", 2 },
			{ "UNDEFINED", 3 }
		});
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewScreenBase", SBuildingBlocks_PreviewSceneBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewScreenWorldRoot", SBuildingBlocks_PreviewSceneWorldRootDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewScreenWorldOrigin", SBuildingBlocks_PreviewSceneWorldOriginDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewSceneAugmentedRealityRtt", SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewSceneRttRoot", SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewSceneEntityRoot", SBuildingBlocks_PreviewSceneEntitySpaceDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewSceneRttWindow", SBuildingBlocks_PreviewSceneRttWindowDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewSceneHoloVolume", SBuildingBlocks_PreviewSceneHoloVolumeDef);
	DC_REGISTER_STRUCT("BuildingBlocks_PreviewSceneEnhancedRealityRtt", SBuildingBlocks_PreviewSceneEnhancedRealityRootRenderToTextureOwnerDef);
	SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance();
	SBuildingBlocks_PreviewSceneWorldOriginDef::GetInstance();
}

static void RecurseAssignDependency(
	CBuildingBlocks_SceneNode* pNode,
	uint16 dependencyID,
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& visitedNodes)
{
	if (pNode->m_parentNode != nullptr)
	{
		if (pNode->m_parentNode->GetDependencyID() == 0)
		{
			RecurseAssignDependency(pNode->m_parentNode, dependencyID, visitedNodes);
		}
		if (dependencyID < pNode->m_parentNode->GetDependencyID())
		{
			dependencyID = pNode->m_parentNode->GetDependencyID();
		}
	}

	const size_t dependencyCount = pNode->GetDependencyCount();
	for (size_t i = 0; i < dependencyCount; ++i)
	{
		CBuildingBlocks_SceneNode* pDependency = pNode->GetDependency(i);
		if (pDependency != nullptr)
		{
			if (pDependency->GetDependencyID() == 0)
			{
				RecurseAssignDependency(pDependency, dependencyID, visitedNodes);
			}
			if (dependencyID < pDependency->GetDependencyID())
			{
				dependencyID = pDependency->GetDependencyID();
			}
		}
	}

	pNode->SetDependencyID(dependencyID + 1);
	visitedNodes.push_back(pNode);
}

CBuildingBlocksInstance::CBuildingBlocksInstance(
	const IBaseContextComponent* rBaseContextComponent,
	const SCtxGraph_ComponentDef* rParams)
	: CContextComponentInstanceBase(rBaseContextComponent, rParams)
	, m_stateAccess("m_stateAccess")
	, m_updateListState(EUpdateListState::Unmodified)
	, m_currentDependencyId(0)
	, m_maxDependencyId(0)
	, m_pendingDependencyIdChange(-1)
	, m_totalDirty(0)
	, m_pRootNode(nullptr)
	, m_pOverlayNode(nullptr)
	, m_pOverlayWidgetDef(nullptr)
	, m_hostAspectRatio(0.0f)
	, m_focusChainEnabled(true)
	, m_pActiveTooltipNode(nullptr)
	, m_cachedTooltipPos(ZERO)
	, m_tooltipCounter(0)
	, m_cachedTooltipCounter(0)
	, m_pQueuedExternalTooltip(nullptr)
	, m_shouldCloseExternalTooltip(false)
	, m_pActiveContextMenuNode(nullptr)
	, m_pQueuedContextMenuDef(nullptr)
	, m_shouldContextMenuClose(false)
	, m_remoteContextMenuPos(ZERO)
	, m_cachedContextMenuPos(ZERO)
	, m_remoteContextMenuCloseDistance(0.0f)
	, m_canvasStatus(IBuildingBlocksCanvasEnvironment::EStatus::Constructing)
	, m_pContextName("")
	, m_pVirtualKeyboardCallback(nullptr)
	, m_pInitialCalloutNode(nullptr)
{
	m_calloutHighlight.m_pHighlightNode = nullptr;
	m_calloutHighlight.m_pHighlightDef = nullptr;
	m_development.m_performReload = false;
	m_development.m_enableHelpers = 0;
	m_development.m_paintFlashOverride = 0;
	m_debugGUI.m_perfPreparePhaseTicks = 0;
	m_debugGUI.m_perfUpdatePhaseTicks = 0;
	m_debugGUI.m_perfConcludePhaseTicks = 0;
	m_debugGUI.m_sceneNodeDirtyCount = 0;
	m_debugGUI.m_sceneNodeCreatedTotal = 0;
	m_debugGUI.m_renderersActiveCount = 0;
	m_debugGUI.m_renderersActivatedTotal = 0;
	m_debugGUI.m_sceneNodePreparePhaseCount_ReasonCustom = 0;
	m_debugGUI.m_sceneNodePreparePhaseCount_ReasonComponent = 0;
	m_debugGUI.m_sceneNodePreparePhaseCount_ReasonRenderer = 0;
	m_debugGUI.m_collectStats = false;

	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	CIG_PROFILE_SCOPE_ENTITY("BuildingBlocks::ctor", BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(), "%s", BaseContextComponent().GetContextName());

	m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Constructing;
	m_pContextName = BaseContextComponent().GetContextName();

	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	m_debugGUI.m_canvasName = gEnv->pDataCore->GetRecordNameFromGUID(bbParams.m_pCanvas.GetGUID());
	m_development.m_enableHelpers = g_pCIGUICVars->ui_buildingBlocks.enableHelpers;
	m_development.m_paintFlashOverride = g_pCIGUICVars->ui_paint.overrideFlash;
	m_jobManager = std::make_unique<CBuildingBlocks_JobManager>();

	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IBuildingBlocksInstanceMonitor* pMonitor = static_cast<DebugGuiUser::IBuildingBlocksInstanceMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_BuildingBlocksInstance));
		if (pMonitor != nullptr)
		{
			pMonitor->AddInstance(BaseContextComponent().GetComponentHostPtr(), this);
		}
	}

	const char* pContextName = BaseContextComponent().GetContextName();
	m_eventSystem.RegisterCB<CBuildingBlocksInstance, SCEvtNotify_GeomBoundsChange>(this, &CBuildingBlocksInstance::OnGeomBoundsChange, pContextName);
	m_eventSystem.RegisterCB<CBuildingBlocksInstance, SCEvtNotify_AspectRatioChange>(this, &CBuildingBlocksInstance::OnAspectRatioChange, pContextName);

	m_iCurrentFocusIterator = m_focusChain.end();
	m_aspectRatioLibraryDef = gEnv->pSystem->GetIDataCore()->GetRecord<SBuildingBlocks_AspectRatioLibraryDef>("BuildingBlocks_AspectRatioLibrary.AspectRatioToTag");

	if (IFlashPlayer* pFlashPlayer = BaseContextComponent().GetFlashPlayer())
	{
		if (IFlashVariableObject* pViewController = BaseContextComponent().GetViewController())
		{
			m_flashService = std::make_unique<SBuildingBlocks_FlashService>(pFlashPlayer, pViewController);
		}
	}

	IEntityPtr hostPtr = BaseContextComponent().GetComponentHostPtr();
	if (hostPtr)
	{
		m_bindingsConsumerPtr = hostPtr->QueryComponent<IEntityComponentUIBindingsConsumer>();
		m_audioComponentPtr = hostPtr->GetComponent<IUIAudioComponent>();
		m_primitiveRenderComponentPtr = hostPtr->GetComponent<IEntityComponentUIPrimitiveRenderNode>();
		m_entityServiceComponentPtr = hostPtr->GetComponent<IEntityComponentUIEntityService>();
		m_paintRenderComponentPtr = hostPtr->GetComponent<IEntityComponentUIPaintRenderNode>();
		m_rttComponentPtr = hostPtr->GetComponent<IEntityComponentUIRenderToTexture>();
		m_uiOwnerPtr = hostPtr->QueryComponent<IEntityComponentUIOwner>();

		if (m_rttComponentPtr)
		{
			m_rttComponentPtr->GetLegacyEventSystem().LinkEventSystemToDispatcher(&m_eventSystem, "CBuildingBlocksInstance::CBuildingBlocksInstance");
			const UIRenderToTextureTarget::Enum renderDestination = BaseContextComponent().GetRenderDestination();
			m_entityComponentRTTOwner = std::make_unique<CBuildingBlocks_EntityComponentRenderToTextureOwner>(m_rttComponentPtr, renderDestination);
			m_enhancedRealityRTTOwner = std::make_unique<CBuildingBlocks_EnhancedRealityRenderToTextureOwner>(m_rttComponentPtr);
		}

		if (IBindingsVariableService* pVariableService = GetVariableService())
		{
			CryStackStringT<char, 512> entitySpecificURL;
			entitySpecificURL.Format("%llu_overrideStyle", hostPtr.GetId().m_value);
			if (IEntityComponentUIBindingsVendor* pVendor = hostPtr->GetComponent<IEntityComponentUIBindingsVendor>().get())
			{
				m_overrideStyleURL = CBindingsURL(pVendor->GetNamespace(), entitySpecificURL.c_str());
			}
			else
			{
				m_overrideStyleURL = CBindingsURL(entitySpecificURL.c_str());
			}
			pVariableService->AddListener(m_overrideStyleURL, this);

			CryStackStringT<char, 512> exclusiveSelectionFormat;
			exclusiveSelectionFormat.Format("%s.ExclusiveSelection", BaseContextComponent().GetContextName());
			m_selectionReferenceURL = CBindingsURL(exclusiveSelectionFormat.c_str());
			pVariableService->AddListener(m_selectionReferenceURL, this);
		}
	}

	IEntityComponentUIPrimitiveRenderNode* pPrimitiveService = m_primitiveRenderComponentPtr ? m_primitiveRenderComponentPtr.get() : nullptr;
	IEntityComponentUIRenderToTexture* pRttService = m_rttComponentPtr ? m_rttComponentPtr.get() : nullptr;
	IBuildingBlocksFlashService* pFlashService = BaseContextComponent().IsLinked() ? m_flashService.get() : nullptr;
	if (pPrimitiveService != nullptr && pRttService != nullptr && pFlashService != nullptr)
	{
		m_cardManager = std::make_unique<CBuildingBlocks_CardManager>(pPrimitiveService, pRttService, pFlashService);
	}

	m_pOverlayWidgetDef = new SBuildingBlocks_WidgetBaseDef();
	m_pOverlayWidgetDef->ResetToDefault();
	m_pOverlayWidgetDef->m_name = "__overlay__";
	m_pOverlayWidgetDef->m_index = 1;
	m_pOverlayWidgetDef->m_sizing.m_width.m_value = 1.0f;
	m_pOverlayWidgetDef->m_sizing.m_height.m_value = 1.0f;
	m_pOverlayWidgetDef->m_sizing.m_width.m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(1);
	m_pOverlayWidgetDef->m_sizing.m_height.m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(1);

	if (bbParams.m_pCanvas.GetRootStruct() != nullptr)
	{
		m_development.m_enableHelpers = g_pCIGUICVars->ui_buildingBlocks.enableHelpers;
		m_development.m_widgetFilter = g_pCIGUICVars->ui_buildingBlocks.widgetFilter;
		AddRecordObserver(bbParams.m_pCanvas.GetName());

		if (IDataCore* pDataCore = gEnv->pSystem->GetIDataCore())
		{
			pDataCore->RegisterObserver(&m_canvasObserver);
			m_canvasObserver.m_ObservedType = "BuildingBlocks_Canvas";
			m_canvasObserver.m_Funk = functor(*this, &CBuildingBlocksInstance::OnCanvasRecordChanged);

			pDataCore->RegisterObserver(&m_styleObserver);
			m_styleObserver.m_ObservedType = "BuildingBlocks_Style";
			m_styleObserver.m_Funk = functor(*this, &CBuildingBlocksInstance::OnStyleRecordChanged);

			pDataCore->RegisterObserver(&m_timelineObserver);
			m_timelineObserver.m_ObservedType = "BuildingBlocks_Timeline";
			m_timelineObserver.m_Funk = functor(*this, &CBuildingBlocksInstance::OnTimelineRecordChanged);

			pDataCore->RegisterObserver(&m_colorObserver);
			m_colorObserver.m_ObservedType = "BuildingBlocks_ExternalColorReference";
			m_colorObserver.m_Funk = functor(*this, &CBuildingBlocksInstance::OnColorRecordChanged);

			pDataCore->RegisterObserver(&m_fontObserver);
			m_fontObserver.m_ObservedType = "BuildingBlocks_Font";
			m_fontObserver.m_Funk = functor(*this, &CBuildingBlocksInstance::OnFontRecordChanged);
		}

		if (ILocalizationManager* pLocalizationManager = gEnv->pSystem->GetLocalizationManager())
		{
			pLocalizationManager->AddListener(this, bbParams.m_pCanvas.GetName().c_str());
		}

		m_currentCanvas = bbParams.m_pCanvas.GetGUID();
		UpdateCanvas();
	}

	m_pTooltipCanvasDef = std::make_unique<SBuildingBlocks_WidgetCanvasDef>();
	m_pTooltipCanvasDef->ResetToDefault();
	m_pTooltipCanvasDef->m_instantiated = true;
	m_pTooltipCanvasDef->m_name = "__tooltip__";
	m_pTooltipCanvasDef->m_index = 1;
	m_pTooltipCanvasDef->m_rendererType = static_cast<EBuildingBlocks_RendererType::Enum>(2);
	m_pTooltipCanvasDef->m_layer = 10;
	m_pTooltipCanvasDef->m_sizing.m_width.m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(5);
	m_pTooltipCanvasDef->m_sizing.m_height.m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(5);
	m_pTooltipCanvasDef->m_affectsLayout = false;
	m_pTooltipCanvasDef->m_affectsAutosize = false;
	m_pTooltipCanvasDef->m_inheritsAlpha = false;
	m_pTooltipCanvasDef->PostLoad();

	if (bbParams.m_isSystemViewInstance)
	{
		g_pCIGUI->SetSystemViewInstance(this);
	}

	m_canvasStatus = static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1);
}

CBuildingBlocksInstance::~CBuildingBlocksInstance()
{
	m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Destructing;
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);

	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	if (bbParams.m_isSystemViewInstance)
	{
		g_pCIGUI->ClearSystemViewInstance();
	}

	CIG_PROFILE_SCOPE_ENTITY("BuildingBlocks::dtor", BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(), "%s", BaseContextComponent().GetContextName());

	if (m_pActiveTooltipNode != nullptr)
	{
		m_tooltipCounter = 0;
		CBuildingBlocks_SceneNode::DeleteNode(m_pActiveTooltipNode);
		if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
		{
			m_flashService->FlushDestroyList();
		}
	}

	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IBuildingBlocksInstanceMonitor* pMonitor = static_cast<DebugGuiUser::IBuildingBlocksInstanceMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_BuildingBlocksInstance));
		if (pMonitor != nullptr)
		{
			pMonitor->RemoveInstance(BaseContextComponent().GetComponentHostPtr(), this);
		}
	}

	ClearCanvas();

	if (m_rttComponentPtr)
	{
		m_rttComponentPtr->GetLegacyEventSystem().UnlinkEventSystemFromDispatcher(&m_eventSystem);
	}

	if (ILocalizationManager* pLocalizationManager = gEnv->pSystem->GetLocalizationManager())
	{
		pLocalizationManager->RemoveListener(this);
	}

	m_development.m_observedRecords.clear();
	m_canvasObserver.Unbind();
	m_styleObserver.Unbind();
	m_timelineObserver.Unbind();
	m_colorObserver.Unbind();

	SAFE_DELETE(m_calloutHighlight.m_pHighlightNode);
	SAFE_DELETE(m_calloutHighlight.m_pHighlightDef);
	SAFE_DELETE(m_pRootNode);
	SAFE_DELETE(m_pOverlayNode);
	SAFE_DELETE(m_pOverlayWidgetDef);
	SAFE_DELETE(m_pQueuedExternalTooltip);

	m_audioComponentPtr.reset();
	m_bindingsConsumerPtr.reset();
	m_entityServiceComponentPtr.reset();
	m_primitiveRenderComponentPtr.reset();
	m_paintRenderComponentPtr.reset();

	m_jobManager.reset();
	m_cardManager.reset();
	m_flashService.reset();
	m_previewSceneService.reset();
	m_variableService.reset();
	m_entityComponentRTTOwner.reset();

	if (!m_focusChain.empty() && m_iCurrentFocusIterator != m_focusChain.end())
	{
		m_iCurrentFocusIterator = m_focusChain.end();
	}
}

void CBuildingBlocksInstance::OnFocus()
{
	if (m_pickableCanvas2D != nullptr)
	{
		m_pickableCanvas2D->SetHasFocus(true);
	}
}

void CBuildingBlocksInstance::OnUnfocus()
{
	if (m_pickableCanvas2D != nullptr)
	{
		m_pickableCanvas2D->SetHasFocus(false);
	}
}

void CBuildingBlocksInstance::RequestCursorUpdate()
{
	if (m_pickableCanvas2D != nullptr)
	{
		m_pickableCanvas2D->RequestCursorUpdate();
	}
}

const Vec2_tpl<float> CBuildingBlocksInstance::GetCachedCursorPos() const
{
	if (m_pickableCanvas2D != nullptr)
	{
		return m_pickableCanvas2D->GetCursorPos();
	}
	return CBuildingBlocks_SceneNode::s_kInvalidNodePos;
}

float CBuildingBlocksInstance::GetHostAspectRatio() const
{
	return m_hostAspectRatio;
}

int CBuildingBlocksInstance::GetDefaultRTTOID() const
{
	if (m_rttComponentPtr)
	{
		if (IRenderToTextureObject* pRttObject = m_rttComponentPtr->GetRenderToTextureObject(BaseContextComponent().GetRenderDestination()))
		{
			return pRttObject->GetId();
		}
		return -1;
	}
	return BaseContextComponent().GetDefaultRTTOID();
}

IEntityPtr CBuildingBlocksInstance::GetHostPtr() const
{
	return BaseContextComponent().GetComponentHostPtr();
}

IEntityPtr CBuildingBlocksInstance::GetUserPtr() const
{
	return gEnv->pGame->GetClientActor();
}

EEntityProfilingHandle CBuildingBlocksInstance::GetHostProfileHandle() const
{
	IEntityPtr hostPtr = BaseContextComponent().GetComponentHostPtr();
	if (hostPtr)
	{
		return hostPtr->GetProfilingHandle();
	}
	return 0;
}

const CBindingsURL& CBuildingBlocksInstance::GetExclusiveSelectionURL() const
{
	return m_exclusiveSelectionURL;
}

IBuildingBlocksCanvasEnvironment::EStatus CBuildingBlocksInstance::GetCanvasStatus() const
{
	return m_canvasStatus;
}

CBuildingBlocks_SceneNode* CBuildingBlocksInstance::GetHighlightNode(EBuildingBlocks_RendererType::Enum renderType) const
{
	if (renderType == static_cast<EBuildingBlocks_RendererType::Enum>(2))
	{
		return m_calloutHighlight.m_pHighlightNode;
	}
	return nullptr;
}

void CBuildingBlocksInstance::DebugGUI_RendererActivated()
{
	++m_debugGUI.m_renderersActiveCount;
	++m_debugGUI.m_renderersActivatedTotal;
}

void CBuildingBlocksInstance::DebugGUI_RendererDeactivated()
{
	--m_debugGUI.m_renderersActiveCount;
}

void CBuildingBlocksInstance::OnRun(float aDeltaTime)
{
	if (g_pCIGUICVars->ui_buildingBlocks.batchWorkInstances != 0 && m_uiOwnerPtr)
	{
		const bool isActive = m_pRootNode != nullptr && BaseContextComponent().IsLinked() && m_flashService != nullptr;
		m_uiOwnerPtr->QueueInstanceRun(this, isActive);
	}
	else
	{
		OnRunImpl(aDeltaTime);
	}
}

void CBuildingBlocksInstance::OnRunImpl(float aDeltaTime)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	CIG_PROFILE_SCOPE_ENTITY("CBuildingBlocksInstance::OnRunImpl", BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(), "%s", BaseContextComponent().GetContextName());

	m_eventSystem.PullEvents();

	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	const bool cvarChanged = m_development.m_paintFlashOverride != g_pCIGUICVars->ui_paint.overrideFlash
		|| m_development.m_enableHelpers != g_pCIGUICVars->ui_buildingBlocks.enableHelpers
		|| m_canvasStatus == IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
	const bool widgetFilterChanged = m_development.m_widgetFilter != g_pCIGUICVars->ui_buildingBlocks.widgetFilter;

	if (bbParams.m_pCanvas.GetGUID() != m_currentCanvas || cvarChanged || widgetFilterChanged)
	{
		m_development.m_enableHelpers = g_pCIGUICVars->ui_buildingBlocks.enableHelpers;
		m_development.m_widgetFilter = g_pCIGUICVars->ui_buildingBlocks.widgetFilter;
		m_development.m_paintFlashOverride = g_pCIGUICVars->ui_paint.overrideFlash;
		m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
		ClearCanvas();
		CRY_ASSERT(!m_jobManager->HasConstructionJobs());
		m_canvasStatus = static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1);
		m_currentCanvas = bbParams.m_pCanvas.GetGUID();
		UpdateCanvas();
	}

	const CTimeValue startTime = gEnv->pTimer->GetAsyncTime();
	while (m_jobManager->HasConstructionJobs())
	{
		m_jobManager->PerformNextConstructionJob();
		const float elapsedMs = static_cast<float>((gEnv->pTimer->GetAsyncTime() - startTime).GetSecondsAsDouble() * 1000.0);
		if (elapsedMs > 1.0f && m_jobManager->HasConstructionJobs())
		{
			break;
		}
	}

	if (m_pRootNode != nullptr)
	{
		if (m_pActiveContextMenuNode != nullptr && m_pTemporaryLinkedConsumer)
		{
			const CCamera& renderingCamera = gEnv->p3DEngine->GetRenderingCamera();
			if (m_remoteContextMenuCloseDistance > 0.0f)
			{
				const Vec3_tpl<double> worldContextMenuPos = m_pRemoteContextMenuHost ? m_pRemoteContextMenuHost->GetWorldPos() : m_remoteContextMenuPos;
				const Vec3_tpl<double> delta = worldContextMenuPos - renderingCamera.GetPosition();
				const double distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
				const double maxDistSq = static_cast<double>(m_remoteContextMenuCloseDistance * m_remoteContextMenuCloseDistance);
				if (distSq > maxDistSq)
				{
					TerminateContextMenu();
				}
				else
				{
					const Vec3_tpl<float> viewDir = renderingCamera.GetViewdir();
					const float dot = static_cast<float>(static_cast<double>(viewDir.x) * delta.x + static_cast<double>(viewDir.y) * delta.y + static_cast<double>(viewDir.z) * delta.z);
					if (dot < 0.0f)
					{
						m_pActiveContextMenuNode->SetDisabled(true);
					}
					else
					{
						m_pActiveContextMenuNode->SetDisabled(false);
						Vec3_tpl<float> projectedPos(ZERO);
						renderingCamera.Project(m_remoteContextMenuPos, projectedPos, Vec2_tpl<int>(0, 0), Vec2_tpl<int>(0, 0), false);
						m_pActiveContextMenuNode->SetLocalPosition(projectedPos);
					}
				}
			}
			else
			{
				m_pActiveContextMenuNode->SetDisabled(false);
				Vec3_tpl<float> projectedPos(ZERO);
				renderingCamera.Project(m_remoteContextMenuPos, projectedPos, Vec2_tpl<int>(0, 0), Vec2_tpl<int>(0, 0), false);
				m_pActiveContextMenuNode->SetLocalPosition(projectedPos);
			}
		}

		UpdateNodes();

		if (m_paintRenderComponentPtr)
		{
			m_paintRenderComponentPtr->Update();
		}
		if (m_pickableCanvas2D != nullptr)
		{
			m_pickableCanvas2D->FlushCursorUpdate();
		}
		if (m_flashService != nullptr)
		{
			m_flashService->FlushDestroyList();
		}
	}

	{
		CryAutoLock<CIGCriticalSection> contextMenuLock(m_externalContextMenuCS);
		if (m_pQueuedContextMenuDef != nullptr)
		{
			const Vec2_tpl<float> cursorPos = m_pickableCanvas2D != nullptr ? m_pickableCanvas2D->GetCursorPos() : Vec2_tpl<float>(ZERO);
			OpenQueuedContextMenu(cursorPos);
		}
	}

	m_cachedTooltipCounter = m_tooltipCounter;
}

void CBuildingBlocksInstance::DebugGUI_ReloadCanvas()
{
	CRY_ASSERT(m_canvasStatus == static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1) || m_canvasStatus == IBuildingBlocksCanvasEnvironment::EStatus::Reloading);
	m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
}

bool CBuildingBlocksInstance::DebugGUI_IsReloading() const
{
	return m_canvasStatus == IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
}

void CBuildingBlocksInstance::DebugGUI_DumpFlashObjects()
{
	if (m_flashService != nullptr)
	{
		m_flashService->DebugGUI_DumpObjects();
	}
}

void CBuildingBlocksInstance::DebugGUI_CollectStats()
{
	m_debugGUI.m_collectStats = true;
}

IDebugGUI_BuildingBlocksSceneNode* CBuildingBlocksInstance::DebugGUI_GetRootNode()
{
	if (m_pRootNode != nullptr)
	{
		return m_pRootNode;
	}
	return nullptr;
}

const IFlashPlayer* CBuildingBlocksInstance::DebugGUI_GetFlashPlayer() const
{
	if (m_flashService != nullptr)
	{
		return m_flashService->GetFlashPlayer();
	}
	return nullptr;
}

void CBuildingBlocksInstance::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_InstanceInfo& rResult) const
{
	rResult.m_pViewName = m_pContextName;
	rResult.m_aspectRatio = m_hostAspectRatio;
	const Vec2_tpl<float> cursorPos = m_pickableCanvas2D != nullptr ? m_pickableCanvas2D->GetCursorPos() : Vec2_tpl<float>(ZERO);
	rResult.m_cursorPos = Vec3_tpl<float>(cursorPos.x, cursorPos.y, 0.0f);
	rResult.m_sceneNodeCount = static_cast<int>(m_registeredSceneNodes.size());
	rResult.m_sceneNodePreparePhaseCount = static_cast<int>(m_processSceneNodes_PreparePhase.size());
	rResult.m_sceneNodeConcludePhaseCount = static_cast<int>(m_processSceneNodes_ConcludePhase.size());
	rResult.m_flashObjectCount = m_flashService != nullptr ? m_flashService->GetObjectCount() : 0;
	rResult.m_activeRenderType = m_previewSceneService != nullptr ? static_cast<int>(m_previewSceneService->GetActiveRenderType()) : 0;
	rResult.m_renderTargetID = GetDefaultRTTOID();
	rResult.m_rootCacheSize = static_cast<int>(m_rootNodeCache.size());
	rResult.m_pRecordName = m_debugGUI.m_canvasName.c_str();
	rResult.m_perfPreparePhaseTicks = m_debugGUI.m_perfPreparePhaseTicks;
	rResult.m_perfUpdatePhaseTicks = m_debugGUI.m_perfUpdatePhaseTicks;
	rResult.m_perfConcludePhaseTicks = m_debugGUI.m_perfConcludePhaseTicks;
	rResult.m_sceneNodeUpdatePhaseCount = m_debugGUI.m_sceneNodeDirtyCount;
	rResult.m_sceneNodeCreatedTotal = m_debugGUI.m_sceneNodeCreatedTotal;
	rResult.m_renderersActiveCount = m_debugGUI.m_renderersActiveCount;
	rResult.m_renderersActivatedTotal = m_debugGUI.m_renderersActivatedTotal;
	rResult.m_sceneNodePreparePhaseCount_ReasonComponent = m_debugGUI.m_sceneNodePreparePhaseCount_ReasonComponent;
	rResult.m_sceneNodePreparePhaseCount_ReasonRenderer = m_debugGUI.m_sceneNodePreparePhaseCount_ReasonRenderer;
	rResult.m_sceneNodePreparePhaseCount_ReasonCustom = m_debugGUI.m_sceneNodePreparePhaseCount_ReasonCustom;
}

void CBuildingBlocksInstance::DebugGUI_ForEachRegisteredNode(const CigFunction<void(IDebugGUI_BuildingBlocksSceneNode&)>& cb) const
{
	for (CBuildingBlocks_SceneNode* pNode : m_registeredSceneNodes)
	{
		cb(*pNode);
	}
}

void CBuildingBlocksInstance::DebugGUI_ForEachProcessPhaseNode(
	ESceneNodeProcessPhaseId phaseID,
	const CigFunction<void(IDebugGUI_BuildingBlocksSceneNode&)>& cb) const
{
	switch (phaseID)
	{
	case ESceneNodeProcessPhaseId::Prepare:
	{
		for (CBuildingBlocks_SceneNode* pNode : m_processSceneNodes_PreparePhase)
		{
			if (pNode != nullptr)
			{
				cb(*pNode);
			}
		}
		break;
	}
	case ESceneNodeProcessPhaseId::Update:
	{
		for (CBuildingBlocks_SceneNode* pNode : m_debugGUI.m_dirtyNodes)
		{
			if (pNode != nullptr)
			{
				cb(*pNode);
			}
		}
		break;
	}
	case ESceneNodeProcessPhaseId::Conclude:
	{
		for (CBuildingBlocks_SceneNode* pNode : m_processSceneNodes_ConcludePhase)
		{
			if (pNode != nullptr)
			{
				cb(*pNode);
			}
		}
		break;
	}
	}
}

void CBuildingBlocksInstance::DebugGUI_ForEachVariable(
	const CigFunction<void(const IBindingsVariable&, const CBindingsURL&, const IBindingsNode&, size_t, bool)>& cb) const
{
	if (m_bindingsConsumerPtr)
	{
		IEntityComponentUIBindingsConsumer* pConsumer = m_bindingsConsumerPtr.get();
		if (pConsumer != nullptr)
		{
			pConsumer->DebugGUI_ForEachVariable([pConsumer, cb](const CBindingsURL& url, size_t listenerCount, bool isWatched)
			{
				if (const IBindingsVariable* pVar = pConsumer->GetVariable(url))
				{
					cb(*pVar, url, *pConsumer, listenerCount, isWatched);
				}
			});
			pConsumer->DebugGUI_ForEachContainer([pConsumer, cb](const CBindingsURL& url, size_t listenerCount, bool isWatched)
			{
				if (const IBindingsVariable* pVar = pConsumer->GetVariable(url))
				{
					cb(*pVar, url, *pConsumer, listenerCount, isWatched);
				}
			});
		}
	}
}

void CBuildingBlocksInstance::DebugGUI_SetupHighlightDef(const char* recordName)
{
	SetupHighlightDef(recordName);
}

void CBuildingBlocksInstance::SetupHighlightDef(const char* recordName)
{
	RemoveRecordObserver(m_calloutHighlight.m_highlightRecordName);

	if (m_calloutHighlight.m_pHighlightNode != nullptr)
	{
		m_calloutHighlight.m_pHighlightNode->SetParent(m_pOverlayNode);
		CBuildingBlocks_SceneNode::DeleteNode(m_calloutHighlight.m_pHighlightNode);
		if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
		{
			m_flashService->FlushDestroyList();
		}
	}

	SAFE_DELETE(m_calloutHighlight.m_pHighlightDef);
	m_calloutHighlight.m_highlightRecordName = recordName;

	if (recordName != nullptr)
	{
		DataCoreRecordRef<SBuildingBlocks_CanvasDef> pCanvasDef;
		if (recordName[0] != '\0')
		{
			CryStackStringT<char, 512> fullRecordName("BuildingBlocks_Canvas.");
			fullRecordName += recordName;
			pCanvasDef = gEnv->pDataCore->GetRecord<SBuildingBlocks_CanvasDef>(fullRecordName.c_str());
		}
		else
		{
			const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
			if (const SBuildingBlocks_CanvasDef* pMainCanvasDef = bbParams.m_pCanvas.GetRootStruct())
			{
				if (pMainCanvasDef->m_defaultHighlightCanvas.GetRootStruct() != nullptr)
				{
					pCanvasDef = pMainCanvasDef->m_defaultHighlightCanvas;
				}
				else
				{
					pCanvasDef = gEnv->pSystem->GetIDataCore()->GetRecord<SBuildingBlocks_CanvasDef>(CryGUID::Construct("984775dc-0255-44c0-98f8-3d2f92de2eab"));
				}
			}
			else
			{
				pCanvasDef = gEnv->pSystem->GetIDataCore()->GetRecord<SBuildingBlocks_CanvasDef>(CryGUID::Construct("984775dc-0255-44c0-98f8-3d2f92de2eab"));
			}
		}

		if (pCanvasDef.GetRootStruct() != nullptr)
		{
			m_calloutHighlight.m_pHighlightDef = new SBuildingBlocks_WidgetCanvasDef();
			m_calloutHighlight.m_pHighlightDef->ResetToDefault();
			m_calloutHighlight.m_pHighlightDef->m_instantiated = true;
			m_calloutHighlight.m_pHighlightDef->m_canvas = pCanvasDef;
			m_calloutHighlight.m_pHighlightDef->m_name = "__debugGUI_highlght__";
			m_calloutHighlight.m_pHighlightDef->m_index = 2;
			m_calloutHighlight.m_pHighlightDef->m_rendererType = static_cast<EBuildingBlocks_RendererType::Enum>(2);
			m_calloutHighlight.m_pHighlightDef->m_anchor.m_x = 0.5f;
			m_calloutHighlight.m_pHighlightDef->m_anchor.m_y = 0.5f;
			m_calloutHighlight.m_pHighlightDef->m_pivot.m_x = 0.5f;
			m_calloutHighlight.m_pHighlightDef->m_pivot.m_y = 0.5f;
			m_calloutHighlight.m_pHighlightDef->m_layer = 10;
			m_calloutHighlight.m_pHighlightDef->m_sizing.m_width.m_value = 1.0f;
			m_calloutHighlight.m_pHighlightDef->m_sizing.m_height.m_value = 1.0f;
			m_calloutHighlight.m_pHighlightDef->m_sizing.m_width.m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(1);
			m_calloutHighlight.m_pHighlightDef->m_sizing.m_height.m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(1);
			m_calloutHighlight.m_pHighlightDef->m_affectsLayout = false;
			m_calloutHighlight.m_pHighlightDef->m_affectsAutosize = false;
			m_calloutHighlight.m_pHighlightDef->m_inheritsAlpha = false;
			m_calloutHighlight.m_pHighlightDef->PostLoad();

			AddRecordObserver(pCanvasDef.GetName());

			if (m_canvasStatus != IBuildingBlocksCanvasEnvironment::EStatus::Reloading && m_pOverlayNode != nullptr && m_calloutHighlight.m_pHighlightNode == nullptr)
			{
				m_calloutHighlight.m_pHighlightNode = m_calloutHighlight.m_pHighlightDef->Instantiate(*this, m_pOverlayNode, m_pOverlayNode->GetNamespace());
			}
		}
	}
}

void CBuildingBlocksInstance::SetInitialCalloutNode(CBuildingBlocks_SceneNode& rNode)
{
	m_pInitialCalloutNode = &rNode;
}

void CBuildingBlocksInstance::ResetInitialCalloutNode(CBuildingBlocks_SceneNode& rNode)
{
	if (m_pInitialCalloutNode == &rNode)
	{
		m_pInitialCalloutNode = nullptr;
	}
}

void CBuildingBlocksInstance::DebugGUI_ResetHighlightAnimation()
{
	if (m_calloutHighlight.m_pHighlightNode != nullptr)
	{
		m_calloutHighlight.m_pHighlightNode->SetDirty(~0ULL, false);
	}
}

void CBuildingBlocksInstance::OnLocalizationReload()
{
	CRY_ASSERT(m_canvasStatus == static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1) || m_canvasStatus == IBuildingBlocksCanvasEnvironment::EStatus::Reloading);
	m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
}

void CBuildingBlocksInstance::DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const
{
	rResult.m_valueName = "Instance";
	rResult.m_col = Color_tpl<float>(0.66299999f, 0.66299999f, 0.66299999f, 1.0f);
	rResult.m_hasListeners = false;
}

IEntityComponentUIBindingsConsumer* CBuildingBlocksInstance::GetBindingsConsumer() const
{
	if (m_bindingsConsumerPtr)
	{
		return m_bindingsConsumerPtr.get();
	}
	return nullptr;
}

IUIAudioComponent* CBuildingBlocksInstance::GetAudioService() const
{
	if (m_audioComponentPtr)
	{
		return m_audioComponentPtr.get();
	}
	return nullptr;
}

IBuildingBlocksFlashService* CBuildingBlocksInstance::GetFlashService() const
{
	if (BaseContextComponent().IsLinked())
	{
		return m_flashService.get();
	}
	return nullptr;
}

IEntityComponentUIPrimitiveRenderNode* CBuildingBlocksInstance::GetPrimitiveService() const
{
	if (m_primitiveRenderComponentPtr)
	{
		return m_primitiveRenderComponentPtr.get();
	}
	return nullptr;
}

IEntityComponentUIPaintRenderNode* CBuildingBlocksInstance::GetPaintService() const
{
	if (m_paintRenderComponentPtr)
	{
		return m_paintRenderComponentPtr.get();
	}
	return nullptr;
}

IEntityComponentUIEntityService* CBuildingBlocksInstance::GetEntityService() const
{
	if (m_entityServiceComponentPtr)
	{
		return m_entityServiceComponentPtr.get();
	}
	return nullptr;
}

IBuildingBlocksPreviewSceneService& CBuildingBlocksInstance::GetPreviewSceneService() const
{
	return *m_previewSceneService;
}

IEntityComponentUIRenderToTexture* CBuildingBlocksInstance::GetRenderToTextureService() const
{
	if (m_rttComponentPtr)
	{
		return m_rttComponentPtr.get();
	}
	return nullptr;
}

TComponentPtr<IEntityComponentUIBindingsConsumer> CBuildingBlocksInstance::GetBindingsConsumerPtr() const
{
	return m_bindingsConsumerPtr;
}

IBindingsVariableService* CBuildingBlocksInstance::GetVariableService() const
{
	if (m_variableService != nullptr)
	{
		return m_variableService.get();
	}
	if (m_bindingsConsumerPtr)
	{
		return m_bindingsConsumerPtr.get();
	}
	return nullptr;
}

IBuildingBlocksJobManager& CBuildingBlocksInstance::GetJobManager() const
{
	return *m_jobManager;
}

IBuildingBlocksCardManager* CBuildingBlocksInstance::GetCardManager() const
{
	return m_cardManager.get();
}

const SBuildingBlocks_CanvasDef& CBuildingBlocksInstance::GetCanvasDef() const
{
	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	CRY_ASSERT(m_currentCanvas == bbParams.m_pCanvas.GetGUID());
	return *bbParams.m_pCanvas.GetRootStruct();
}

const SBuildingBlocks_StyleDef* CBuildingBlocksInstance::GetStyleDef() const
{
	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	CRY_ASSERT(m_currentCanvas == bbParams.m_pCanvas.GetGUID());
	if (m_styleOverride.GetRootStruct() != nullptr)
	{
		return m_styleOverride.GetRootStruct();
	}
	if (const SBuildingBlocks_CanvasDef* pCanvasDef = bbParams.m_pCanvas.GetRootStruct())
	{
		return pCanvasDef->m_style.GetRootStruct();
	}
	return nullptr;
}

const CryGUID CBuildingBlocksInstance::GetStyleDefGUID() const
{
	const DataCoreRecordRef<SBuildingBlocks_StyleDef> styleDef = m_styleOverride.GetRootStruct() != nullptr ? m_styleOverride : GetCanvasDef().m_style;
	if (styleDef.GetRootStruct() != nullptr)
	{
		return styleDef.GetGUID();
	}
	return CryGUID::Null();
}

const DataCoreArray<SBuildingBlocks_StyleEntryDef>& CBuildingBlocksInstance::GetEmbeddedStyles() const
{
	return GetCanvasDef().m_embeddedStyles;
}

const SBuildingBlocks_DefaultStylesDef& CBuildingBlocksInstance::GetDefaultStyles() const
{
	return GetCanvasDef().m_defaultStyles;
}

const DataCoreArray<SBuildingBlocks_BrandStylesDef>& CBuildingBlocksInstance::GetBrandStyles() const
{
	return GetCanvasDef().m_brandStyles;
}

CBuildingBlocks_SceneNode* CBuildingBlocksInstance::GetRootNode() const
{
	return m_pRootNode;
}

CBuildingBlocks_SceneNode* CBuildingBlocksInstance::GetOverlayNode() const
{
	return m_pOverlayNode;
}

IBuildingBlocksRenderToTextureOwner* CBuildingBlocksInstance::GetRootRenderToTextureOwner(ERootRenderToTextureOwnerID id) const
{
	switch (static_cast<int>(id))
	{
	case 1:
		return &CBuildingBlocks_AugmentedRealityRenderToTextureOwner::s_instance;
	case 2:
		return m_enhancedRealityRTTOwner.get();
	case 3:
		return m_entityComponentRTTOwner.get();
	default:
		return nullptr;
	}
}

void CBuildingBlocksInstance::OnCanvasRecordChanged(const char* recordName, RecordUpdateType updateType)
{
	if (recordName != nullptr && recordName[0] != '\0')
	{
		const uint32 crc = CCrc32::ComputeLowercase(recordName);
		if (m_development.m_observedRecords.find(crc) != m_development.m_observedRecords.end())
		{
			SetPerformReload(true);
		}
	}
}

void CBuildingBlocksInstance::OnStyleRecordChanged(const char* recordName, RecordUpdateType updateType)
{
	if (recordName != nullptr && recordName[0] != '\0')
	{
		bool shouldReload = false;
		if (m_styleOverride.GetRootStruct() != nullptr)
		{
			shouldReload = m_styleOverride.GetName().compare(recordName) == 0;
		}
		else
		{
			const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
			if (const SBuildingBlocks_CanvasDef* pCanvasDef = bbParams.m_pCanvas.GetRootStruct())
			{
				if (pCanvasDef->m_style.GetName().compare(recordName) == 0)
				{
					shouldReload = true;
				}
			}
		}

		if (!shouldReload)
		{
			const uint32 crc = CCrc32::ComputeLowercase(recordName);
			if (m_development.m_observedRecords.find(crc) != m_development.m_observedRecords.end())
			{
				shouldReload = true;
			}
		}

		SetPerformReload(shouldReload);
	}
}

void CBuildingBlocksInstance::OnColorRecordChanged(const char* recordName, RecordUpdateType updateType)
{
	SetPerformReload(updateType == eRecordUpdateType_Updated);
}

void CBuildingBlocksInstance::OnTimelineRecordChanged(const char* recordName, RecordUpdateType updateType)
{
	SetPerformReload(updateType == eRecordUpdateType_Updated);
}

void CBuildingBlocksInstance::OnFontRecordChanged(const char* recordName, RecordUpdateType updateType)
{
	SetPerformReload(updateType == eRecordUpdateType_Updated);
}

void CBuildingBlocksInstance::SetPerformReload(bool performReload)
{
	if (performReload && m_canvasStatus != IBuildingBlocksCanvasEnvironment::EStatus::Reloading)
	{
		m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
		if (gEnv->pDevTools != nullptr)
		{
			DebugGuiUser::IBuildingBlocksInstanceMonitor* pMonitor = static_cast<DebugGuiUser::IBuildingBlocksInstanceMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_BuildingBlocksInstance));
			if (pMonitor != nullptr)
			{
				pMonitor->ResetInstance(BaseContextComponent().GetComponentHostPtr(), this);
			}
		}
	}
}

void CBuildingBlocksInstance::ClearCanvas()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> rootNodeStorage;
	for (const std::pair<const SBuildingBlocks_WidgetBaseDef* const, std::list<CBuildingBlocks_SceneNode*>>& entry : m_rootNodeCache)
	{
		for (CBuildingBlocks_SceneNode* pNode : entry.second)
		{
			rootNodeStorage.push_back(pNode);
		}
	}

	while (!rootNodeStorage.empty())
	{
		CBuildingBlocks_SceneNode* pNode = rootNodeStorage.back();
		rootNodeStorage.pop_back();
		pNode->DeleteResources();
		delete pNode;
	}

	m_rootNodeCache.clear();
	m_styleEntryElements.clear();
	m_iCurrentFocusIterator = m_focusChain.end();

	if (m_flashService != nullptr)
	{
		if (BaseContextComponent().IsLinked())
		{
			m_flashService->DestroyAll();
		}
		else
		{
			m_flashService->ReleaseDestroyList();
		}
		m_flashService->EnableDestroy(false);
	}

	if (m_paintRenderComponentPtr)
	{
		m_paintRenderComponentPtr->Clear();
	}

	if (m_pOverlayNode != nullptr)
	{
		m_pOverlayNode->SetParent(nullptr);
	}

	m_debugGUI.m_renderersActiveCount = 0;
	m_debugGUI.m_renderersActivatedTotal = 0;
	m_debugGUI.m_sceneNodeCreatedTotal = 0;

	CBuildingBlocks_SceneNode::DeleteNode(m_calloutHighlight.m_pHighlightNode);
	CBuildingBlocks_SceneNode::DeleteNode(m_pRootNode);
	CBuildingBlocks_SceneNode::DeleteNode(m_pOverlayNode);

	m_processSceneNodes_PreparePhase.clear();
	m_processSceneNodes_ConcludePhase.clear();
	m_processSceneNodes_UpdatePhase.clear();
	m_registeredSceneNodes.clear();
	m_updateListState = EUpdateListState::Cleared;

	if (m_flashService != nullptr)
	{
		m_flashService->SetCanvasPickable(nullptr);
	}

	m_pickableCanvas2D.reset();

	if (m_cardManager != nullptr)
	{
		m_cardManager->ClearAllTextureGroups();
	}

	m_previewSceneService.reset();
	m_variableService.reset();
	m_shouldUpdateStyleTag.clear();
}

void CBuildingBlocksInstance::SetHostBounds(const AABB_tpl<float>& bounds, const QuatT_tpl<float>& offset)
{
	const float width = m_pRootNode->GetField(EBuildingBlocksNumberField::SizeX);
	const float height = m_pRootNode->GetField(EBuildingBlocksNumberField::SizeY);
	const float depth = m_pRootNode->GetField(EBuildingBlocksNumberField::SizeZ);
	m_previewSceneService->SetRootParams(bounds, offset, width, height, depth, 2.0f, BaseContextComponent().GetComponentHostPtr()->GetName());
	if (m_pRootNode != nullptr)
	{
		m_pRootNode->SetDirty(0xCu, true);
	}
}

void CBuildingBlocksInstance::SetAspectRatio(float aspectRatio)
{
	if (aspectRatio > 0.0f)
	{
		m_hostAspectRatio = aspectRatio;
		m_pRootNode->SetAspectRatio(aspectRatio);

		const SBuildingBlocksPreviewSceneID worldRootId(SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance(), nullptr);
		if (IBuildingBlocksPreviewScene* pWorldRoot = m_previewSceneService->FindPreviewScene(worldRootId))
		{
			const Vec3_tpl<float> scale = m_pRootNode->GetScale(ESceneNodeCoordinateSpace::Canvas);
			const Quat_tpl<float> rotation = m_pRootNode->GetRotation(ESceneNodeCoordinateSpace::Canvas);
			const Vec3_tpl<float> translation = m_pRootNode->GetTranslation(ESceneNodeCoordinateSpace::Canvas);
			const QuatTS_tpl<float> root(rotation, translation, scale.x);
			pWorldRoot->SetSceneTransform(QuatTS_tpl<double>(root.GetInverted()));
		}
	}
}

void CBuildingBlocksInstance::UpdateCanvas()
{
	m_updateListState = EUpdateListState::Unmodified;

	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	if (bbParams.m_pCanvas.GetRootStruct() == nullptr)
	{
		return;
	}

	CIG_PROFILE_SCOPE_ENTITY(
		"CBuildingBlocksInstance::UpdateCanvas",
		BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(),
		"%s",
		gEnv->pDataCore->GetNameFromRecordStruct_Development(bbParams.m_pCanvas.GetRootStruct()));

	const SBuildingBlocks_CanvasDef* pCanvasDef = bbParams.m_pCanvas.GetRootStruct();
	if (pCanvasDef->GetStaticVariableCount() != 0 || pCanvasDef->GetStaticArrayCount() != 0)
	{
		m_variableService = std::make_unique<CBuildingBlocks_VariableService>(GetBindingsConsumer(), &GetCanvasDef(), nullptr, CBindingsURL());
	}

	const IBuildingBlocks_PreviewSceneBaseDef* pDefaultPreviewSceneDef = nullptr;
	IBuildingBlocksRenderToTextureOwner* pDefaultRttOwner = nullptr;
	IEntityPtr hostPtr = BaseContextComponent().GetComponentHostPtr();
	TComponentPtr<const IEntityComponentUIBuildingBlocks> uiBuildingBlocksPtr = hostPtr.GetComponent<IEntityComponentUIBuildingBlocks>();
	if (uiBuildingBlocksPtr)
	{
		pDefaultPreviewSceneDef = uiBuildingBlocksPtr->GetDefaultPreviewSceneDef();
		if (pDefaultPreviewSceneDef != nullptr)
		{
			pDefaultRttOwner = GetRootRenderToTextureOwner(pDefaultPreviewSceneDef->GetRootRenderToTextureOwnerID());
		}
	}

	m_previewSceneService = std::make_unique<CBuildingBlocks_PreviewSceneService>(GetPickableStorageNotifier(), pDefaultPreviewSceneDef, pDefaultRttOwner);
	if (m_previewSceneService != nullptr)
	{
		pCanvasDef->CreatePreviewScenes(*m_previewSceneService, *this);
	}

	if (m_flashService != nullptr)
	{
		m_flashService->EnableDestroy(true);
	}

	if (m_paintRenderComponentPtr)
	{
		if (const IBuildingBlocks_PreviewSceneBaseDef* pPaintPreviewSceneDef = m_paintRenderComponentPtr->GetPreviewSceneDef())
		{
			IBuildingBlocksRenderToTextureOwner* pRttOwner = GetRootRenderToTextureOwner(pPaintPreviewSceneDef->GetRootRenderToTextureOwnerID());
			m_previewSceneService->CreatePreviewScene(SBuildingBlocksPreviewSceneID(pPaintPreviewSceneDef, pRttOwner));
		}
	}

	if (SBuildingBlocks_WidgetBaseDef* pRootWidget = pCanvasDef->GetRootWidget())
	{
		BuildingBlocks_BuildStyleEntryElements(*this, m_styleEntryElements);

		CigFunction<void()> postInstantiationWork = [this]()
		{
			if (m_pRootNode == nullptr)
			{
				return;
			}

			m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("fb5b0d4f-16e5-42b1-8720-0a0603bde3ce"));

			const SUIGraph_BuildingBlocksContextComponentDef& params = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
			if (params.m_pCanvas.GetRootStruct()->GetUsesProxyRootNode())
			{
				m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("21788313-6aff-45b4-a3ad-fdc62b1cf849"));
			}

			if (m_primitiveRenderComponentPtr)
			{
				const int renderMode = m_primitiveRenderComponentPtr->GetRenderMode();
				if (renderMode == 1)
				{
					m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("8bba140b-a630-4893-ad4b-8908696914a7"));
					m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("5d226636-a315-458d-8969-70ae1d1833d2"));
				}
				else if (renderMode == 2)
				{
					m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("75aed851-e2cb-4d28-bb17-9d232b2a72ba"));
					m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("5d226636-a315-458d-8969-70ae1d1833d2"));
				}
				else
				{
					m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("8bba140b-a630-4893-ad4b-8908696914a7"));
					m_pRootNode->AddTag(gEnv->pTagDatabase->GetTagFromGUID("325f5540-69c4-4c8e-b269-3334c4d9bc95"));
				}
			}

			if (m_pOverlayWidgetDef != nullptr)
			{
				m_pOverlayNode = m_pOverlayWidgetDef->Instantiate(*this, m_pRootNode, m_pRootNode->GetNamespace());
			}

			if (m_calloutHighlight.m_pHighlightDef != nullptr)
			{
				m_calloutHighlight.m_pHighlightNode = m_calloutHighlight.m_pHighlightDef->Instantiate(*this, m_pRootNode, m_pRootNode->GetNamespace());
				if (m_pInitialCalloutNode != nullptr)
				{
					m_calloutHighlight.m_pHighlightNode->SetParent(m_pInitialCalloutNode);
					m_calloutHighlight.m_pHighlightNode->SetDirty(~0ULL, false);
					m_pInitialCalloutNode = nullptr;
				}
				else
				{
					m_calloutHighlight.m_pHighlightNode->SetParent(nullptr);
				}
			}

			IEntityPtr hostEntity = BaseContextComponent().GetComponentHostPtr();
			if (hostEntity && m_rttComponentPtr)
			{
				const UIRenderToTextureTarget::Enum renderDest = BaseContextComponent().GetRenderDestination();
				const float aspectRatio = m_rttComponentPtr->GetAspectRatio(renderDest);
				if (aspectRatio <= 0.0f)
				{
					if (hostEntity->GetComponent<IEntityRenderProxy>() && hostEntity->GetSlotCount() > 0)
					{
						m_pRootNode->SetField(EBuildingBlocksBooleanField::IsActive, false, true);
					}
				}
				else
				{
					SetAspectRatio(aspectRatio);
				}

				const QuatT_tpl<float>& boundsOffset = m_rttComponentPtr->GetBoundsOffset();
				const AABB_tpl<float>& bounds = m_rttComponentPtr->GetBounds(renderDest);
				SetHostBounds(bounds, boundsOffset);
			}

			{
				CIG_PROFILE_SCOPE_ENTITY("BuildingBlocks::RootUpdate", BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(), "%s", BaseContextComponent().GetContextName());
				UpdateNodes();
			}

			IPickableObject* pParentPickable = g_pCIGUI->GetInputFocusManager()->GetRootPickableObject();
			if (pParentPickable != nullptr)
			{
				const int contextId = BaseContextComponent().GetContextID();
				IEntityPtr currentHost = BaseContextComponent().GetComponentHostPtr();
				if (currentHost)
				{
					CryStackStringT<char, 512> debugName;
					debugName.append(BaseContextComponent().GetContextName());
					debugName.append(" (");
					debugName.append(currentHost->GetName());
					debugName.append(")");

					TComponentPtr<const IEntityComponentUIOwner> uiOwner = currentHost->GetComponent<IEntityComponentUIOwner>();
					if (!uiOwner || !m_rttComponentPtr || (pParentPickable = m_rttComponentPtr->GetPickableObject()) != nullptr)
					{
						const SBuildingBlocks_CanvasDef* pDef = params.m_pCanvas.GetRootStruct();
						if (m_previewSceneService != nullptr && pDef->m_pDefaultPreviewSceneDef != nullptr)
						{
							IBuildingBlocksRenderToTextureOwner* pRttOwner = GetRootRenderToTextureOwner(pDef->m_pDefaultPreviewSceneDef->GetRootRenderToTextureOwnerID());
							const SBuildingBlocksPreviewSceneID sceneId(pDef->m_pDefaultPreviewSceneDef, pRttOwner);
							if (IBuildingBlocksPreviewScene* pPreviewScene = m_previewSceneService->FindPreviewScene(sceneId))
							{
								if (IPickableObject* pScenePickable = pPreviewScene->GetPickableObject())
								{
									pScenePickable->SetParent(pParentPickable);
								}
							}
						}

						m_pickableCanvas2D = std::make_unique<CPickableObjectBuildingBlocksCanvas2D>(
							this,
							m_pRootNode,
							contextId,
							pDef->m_pickableCollision,
							debugName.c_str());
						m_pickableCanvas2D->SetParent(pParentPickable);

						if (m_flashService != nullptr)
						{
							m_flashService->SetCanvasPickable(m_pickableCanvas2D.get());
						}
					}
				}
			}
		};

		if (bbParams.m_canvasInstantiationMode != ECanvasInstantiationMode::Block || g_pCIGUICVars->ui_buildingBlocks.forceDeferredInstantiation == 1)
		{
			m_pRootNode = pRootWidget->BeginInstantiate(*this, nullptr, CBindingsURL());
			if (m_pRootNode != nullptr)
			{
				m_jobManager->AddConstructionJob(m_pRootNode, postInstantiationWork);
			}
		}
		else
		{
			m_pRootNode = pRootWidget->Instantiate(*this, nullptr, CBindingsURL());
			postInstantiationWork();
		}
	}
}

void CBuildingBlocksInstance::UpdateNodes()
{
	m_debugGUI.m_sceneNodeDirtyCount = m_totalDirty;
	m_debugGUI.m_dirtyNodes.clear();
	m_totalDirty = 0;

	if (m_shouldCloseExternalTooltip)
	{
		m_shouldCloseExternalTooltip = false;
		TerminateTooltip();
	}

	{
		CryAutoLock<CIGCriticalSection> tooltipLock(m_externalTooltipCS);
		if (m_pQueuedExternalTooltip != nullptr)
		{
			const CBindingsURL& rootNamespace = m_pRootNode->GetNamespace();
			const bool shouldUseParentOffsets = m_pQueuedExternalTooltip->m_shouldUseParentOffsets;

			if (m_pActiveTooltipNode != nullptr)
			{
				CBuildingBlocks_SceneNode::DeleteNode(m_pActiveTooltipNode);
				if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
				{
					m_flashService->FlushDestroyList();
				}
			}

			++m_tooltipCounter;
			m_pTooltipCanvasDef->m_inheritsTranslation = shouldUseParentOffsets;
			m_pTooltipCanvasDef->m_inheritsScale = shouldUseParentOffsets;
			m_pTooltipCanvasDef->m_inheritsRotation = shouldUseParentOffsets;
			m_pTooltipCanvasDef->m_canvas = m_pQueuedExternalTooltip->m_canvas;

			if (ObtainVariableService() != nullptr)
			{
				const CBindingsURL tooltipLabelURL("TooltipLabel");
				m_variableService->CreateOrModifyVariable(tooltipLabelURL, m_pQueuedExternalTooltip->m_text);
			}

			m_pActiveTooltipNode = m_pTooltipCanvasDef->Instantiate(*this, m_pOverlayNode, rootNamespace);
			Vec2_tpl<float> tooltipPos = m_pQueuedExternalTooltip->m_offset;
			if (m_pickableCanvas2D != nullptr)
			{
				tooltipPos = tooltipPos + m_pickableCanvas2D->GetCursorPos();
			}

			if (m_pActiveTooltipNode != nullptr)
			{
				Vec3_tpl<float> tooltipSize;
				m_pActiveTooltipNode->GetSize(tooltipSize);
				tooltipPos = TrimPositionToCanvasSize(tooltipPos, tooltipSize);
				m_cachedTooltipPos = tooltipPos;
				m_pActiveTooltipNode->SetLocalPosition(Vec3_tpl<float>(tooltipPos.x, tooltipPos.y, 0.0f));
			}

			SAFE_DELETE(m_pQueuedExternalTooltip);
		}
	}

	m_debugGUI.m_perfPreparePhaseTicks = CryGetTicks();
	{
		CIG_PROFILE_SCOPE_ENTITY("CBuildingBlocksInstance::UpdateNodes", GetHostProfileHandle(), "%s-Prepare", BaseContextComponent().GetContextName());

		m_debugGUI.m_sceneNodePreparePhaseCount_ReasonCustom = 0;
		m_debugGUI.m_sceneNodePreparePhaseCount_ReasonComponent = 0;
		m_debugGUI.m_sceneNodePreparePhaseCount_ReasonRenderer = 0;

		if (!m_processSceneNodes_PreparePhase.empty())
		{
			size_t activeCount = 0;
			bool hasInactive = false;

			for (size_t index = 0; index < m_processSceneNodes_PreparePhase.size(); ++index)
			{
				CBuildingBlocks_SceneNode* pSceneNode = m_processSceneNodes_PreparePhase[index];
				if (pSceneNode != nullptr)
				{
					CRY_ASSERT(pSceneNode->m_parentNode != static_cast<CBuildingBlocks_SceneNode*>(reinterpret_cast<void*>(-1)));
					CRY_ASSERT(pSceneNode->GetProcessPhaseIndex(ESceneNodeProcessPhaseId::Prepare) == index);
					CRY_ASSERT(pSceneNode->IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId::Prepare));

					if (pSceneNode->HasProcessPreparePhase(1u))
					{
						++m_debugGUI.m_sceneNodePreparePhaseCount_ReasonCustom;
					}
					if (pSceneNode->HasProcessPreparePhase(0x20u))
					{
						++m_debugGUI.m_sceneNodePreparePhaseCount_ReasonComponent;
					}
					if (pSceneNode->HasProcessPreparePhase(2u))
					{
						++m_debugGUI.m_sceneNodePreparePhaseCount_ReasonRenderer;
					}

					if (pSceneNode->IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId::Prepare))
					{
						pSceneNode->PrepareUpdate(false);
						++activeCount;
					}
					else
					{
						hasInactive = true;
					}
				}
				else
				{
					hasInactive = true;
				}
			}

			if (activeCount == 0)
			{
				m_processSceneNodes_PreparePhase.clear();
			}
			else if (hasInactive)
			{
				std::vector<CBuildingBlocks_SceneNode*> processNextPass;
				processNextPass.reserve(activeCount);
				for (size_t i = 0; i < m_processSceneNodes_PreparePhase.size(); ++i)
				{
					CBuildingBlocks_SceneNode* pSceneNode = m_processSceneNodes_PreparePhase[i];
					if (pSceneNode != nullptr && pSceneNode->IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId::Prepare))
					{
						pSceneNode->SetProcessPhaseIndex(ESceneNodeProcessPhaseId::Prepare, processNextPass.size());
						processNextPass.push_back(pSceneNode);
					}
				}
				m_processSceneNodes_PreparePhase = std::move(processNextPass);
			}
		}
	}
	m_debugGUI.m_perfPreparePhaseTicks = CryGetTicks() - m_debugGUI.m_perfPreparePhaseTicks;

	m_debugGUI.m_perfUpdatePhaseTicks = CryGetTicks();
	{
		CIG_PROFILE_SCOPE_ENTITY("CBuildingBlocksInstance::UpdateNodes", BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(), "%s-Update", BaseContextComponent().GetContextName());

		if (!m_shouldUpdateStyleTag.empty())
		{
			for (CBuildingBlocks_SceneNode* pNode : m_shouldUpdateStyleTag)
			{
				pNode->FlushPendingSyleTags();
			}
			m_shouldUpdateStyleTag.clear();
		}

		while (!m_processSceneNodes_UpdatePhase.empty())
		{
			if (m_updateListState == EUpdateListState::Modified)
			{
				for (CBuildingBlocks_SceneNode* pNode : m_registeredSceneNodes)
				{
					pNode->SetDependencyID(0);
				}

				std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> visitedNodes;
				for (CBuildingBlocks_SceneNode* pNode : m_registeredSceneNodes)
				{
					if (pNode->GetDependencyID() == 0)
					{
						RecurseAssignDependency(pNode, 0, visitedNodes);
					}
				}
			}

			m_jobManager->SetPaused(true);
			m_updateListState = EUpdateListState::Locked;

			while (m_currentDependencyId <= m_maxDependencyId)
			{
				std::map<uint16, eastl::vector_set<CBuildingBlocks_SceneNode*, cig::less<CBuildingBlocks_SceneNode*>>>::iterator mapIt = m_processSceneNodes_UpdatePhase.find(m_currentDependencyId);
				if (mapIt != m_processSceneNodes_UpdatePhase.end())
				{
					eastl::vector_set<CBuildingBlocks_SceneNode*, cig::less<CBuildingBlocks_SceneNode*>>* pSet = &mapIt->second;
					if (m_debugGUI.m_collectStats)
					{
						m_debugGUI.m_dirtyNodes.reserve(m_debugGUI.m_dirtyNodes.size() + pSet->size());
						for (CBuildingBlocks_SceneNode* pNode : *pSet)
						{
							m_debugGUI.m_dirtyNodes.push_back(pNode);
						}
					}

					while (!pSet->empty())
					{
						CBuildingBlocks_SceneNode* pNode = *pSet->begin();
						const uint16 depId = pNode->GetDependencyID();
						if (depId == m_currentDependencyId)
						{
							pNode->Update(false);
							pNode->DisableUpdatePhase(ESceneNodeProcessPhaseId::Update);
							--m_totalDirty;
						}
						else
						{
							m_processSceneNodes_UpdatePhase[depId].insert(pNode);
						}

						if (pSet->erase(pNode) == 0)
						{
							CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s : m_dirtySceneNode set # %i has gone haywire - clearing this set to prevent hang / crash, may result in some SceneNodes not updating when they should", "CBuildingBlocksInstance::UpdateNodes", m_currentDependencyId);
							break;
						}

						if (m_pendingDependencyIdChange > -1)
						{
							if (m_pendingDependencyIdChange < m_currentDependencyId)
							{
								m_currentDependencyId = static_cast<uint16>(m_pendingDependencyIdChange);
								pSet = &m_processSceneNodes_UpdatePhase[m_currentDependencyId];
							}
							if (m_pendingDependencyIdChange > m_maxDependencyId)
							{
								m_maxDependencyId = static_cast<uint16>(m_pendingDependencyIdChange);
							}
							m_pendingDependencyIdChange = -1;
						}

						if (depId < m_currentDependencyId)
						{
							m_currentDependencyId = depId;
							pSet = &m_processSceneNodes_UpdatePhase[m_currentDependencyId];
						}
						if (depId > m_maxDependencyId)
						{
							m_maxDependencyId = depId;
						}
					}

					m_processSceneNodes_UpdatePhase.erase(m_currentDependencyId);
				}

				++m_currentDependencyId;
			}

			m_processSceneNodes_UpdatePhase.clear();
			m_currentDependencyId = 0;
			m_totalDirty = 0;
			m_updateListState = EUpdateListState::Unmodified;
			m_jobManager->SetPaused(false);

			if (m_cardManager != nullptr)
			{
				m_cardManager->PerformTextureGroupChanges();
				m_cardManager->RepackCards();
			}

			if (m_processSceneNodes_UpdatePhase.empty())
			{
				break;
			}

			m_pRootNode->PrepareUpdate(true);
		}
	}
	m_debugGUI.m_perfUpdatePhaseTicks = CryGetTicks() - m_debugGUI.m_perfUpdatePhaseTicks;

	m_debugGUI.m_perfConcludePhaseTicks = CryGetTicks();
	{
		CIG_PROFILE_SCOPE_ENTITY("CBuildingBlocksInstance::UpdateNodes", BaseContextComponent().GetComponentHostPtr().GetProfilingHandle(), "%s-Conclude", BaseContextComponent().GetContextName());

		if (!m_processSceneNodes_ConcludePhase.empty())
		{
			std::vector<CBuildingBlocks_SceneNode*> processNextPass;
			processNextPass.reserve(m_processSceneNodes_ConcludePhase.size());

			for (size_t index = 0; index < m_processSceneNodes_ConcludePhase.size(); ++index)
			{
				CBuildingBlocks_SceneNode* pSceneNode = m_processSceneNodes_ConcludePhase[index];
				if (pSceneNode != nullptr)
				{
					CRY_ASSERT(pSceneNode->m_parentNode != static_cast<CBuildingBlocks_SceneNode*>(reinterpret_cast<void*>(-1)));
					CRY_ASSERT(pSceneNode->GetProcessPhaseIndex(ESceneNodeProcessPhaseId::Conclude) == index);
					CRY_ASSERT(pSceneNode->IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId::Conclude));

					pSceneNode->IncrementAnimation(0.0f);
					if (pSceneNode->IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId::Conclude))
					{
						pSceneNode->SetProcessPhaseIndex(ESceneNodeProcessPhaseId::Conclude, processNextPass.size());
						processNextPass.push_back(pSceneNode);
					}
				}
			}

			processNextPass.shrink_to_fit();
			m_processSceneNodes_ConcludePhase = std::move(processNextPass);
		}
	}
	m_debugGUI.m_perfConcludePhaseTicks = CryGetTicks() - m_debugGUI.m_perfConcludePhaseTicks;
	m_debugGUI.m_collectStats = false;
}

void CBuildingBlocksInstance::AddNodeToFocusChain(CBuildingBlocks_SceneNode& rSceneNode)
{
	if (m_focusChain.empty())
	{
		m_focusChain.push_back(&rSceneNode);
	}
	else if (std::find(m_focusChain.begin(), m_focusChain.end(), &rSceneNode) == m_focusChain.end())
	{
		std::list<CBuildingBlocks_SceneNode*>::iterator insertPos = m_focusChain.begin();
		const uint16 newFocusIndex = rSceneNode.GetFocusIndex();
		while (insertPos != m_focusChain.end())
		{
			if (newFocusIndex < (*insertPos)->GetFocusIndex())
			{
				break;
			}
			++insertPos;
		}
		m_focusChain.insert(insertPos, &rSceneNode);

		if (m_inputEventObject == nullptr)
		{
			m_inputEventObject = std::make_unique<CInputEventObjectBuildingBlocksInstance>(this);
			IInputFocusManager* pInputFocusManager = g_pCIGUI->GetInputFocusManager();
			m_inputEventObject->SetParent(pInputFocusManager->GetRootInputEventObject());
			m_focusChainEnabled = pInputFocusManager->GetFocusChainEnabled();
		}
	}

	if (m_iCurrentFocusIterator == m_focusChain.end() && !m_focusChain.empty())
	{
		m_iCurrentFocusIterator = m_focusChain.begin();
		(*m_iCurrentFocusIterator)->SetFocused(true);
	}
}

void CBuildingBlocksInstance::RemoveNodeFromFocusChain(CBuildingBlocks_SceneNode& rSceneNode)
{
	if (m_iCurrentFocusIterator != m_focusChain.end() && *m_iCurrentFocusIterator == &rSceneNode)
	{
		rSceneNode.SetFocused(false);
		if (m_focusChain.size() > 1)
		{
			++m_iCurrentFocusIterator;
			if (!m_focusChainEnabled)
			{
				if (m_iCurrentFocusIterator == m_focusChain.end())
				{
					m_iCurrentFocusIterator = m_focusChain.begin();
				}
			}
			else
			{
				if (m_iCurrentFocusIterator == m_focusChain.end())
				{
					m_iCurrentFocusIterator = m_focusChain.begin();
				}
				if (*m_iCurrentFocusIterator != nullptr)
				{
					(*m_iCurrentFocusIterator)->SetFocused(true);
				}
			}
			m_focusChain.remove(&rSceneNode);
			if (!m_focusChain.empty())
			{
				return;
			}
		}
		else
		{
			m_focusChain.remove(&rSceneNode);
			m_iCurrentFocusIterator = m_focusChain.end();
		}
	}
	else
	{
		m_focusChain.remove(&rSceneNode);
		if (!m_focusChain.empty())
		{
			return;
		}
	}

	if (m_inputEventObject != nullptr)
	{
		m_inputEventObject->SetParent(nullptr);
		m_inputEventObject.reset();
	}
}

void CBuildingBlocksInstance::SendUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (m_focusChainEnabled && !m_focusChain.empty() && activationMode == 2)
	{
		const int actionInt = static_cast<int>(actionId);
		if (actionInt == 927)
		{
			if (m_focusChain.size() <= 1)
			{
				return;
			}
			if (m_iCurrentFocusIterator != m_focusChain.end() && *m_iCurrentFocusIterator != nullptr)
			{
				(*m_iCurrentFocusIterator)->SetFocused(false);
			}
			++m_iCurrentFocusIterator;
			if (m_iCurrentFocusIterator == m_focusChain.end())
			{
				m_iCurrentFocusIterator = m_focusChain.begin();
			}
			if (*m_iCurrentFocusIterator != nullptr)
			{
				(*m_iCurrentFocusIterator)->SetFocused(true);
			}
		}
		else if (actionInt == 928 && m_focusChain.size() > 1)
		{
			if (*m_iCurrentFocusIterator != nullptr)
			{
				(*m_iCurrentFocusIterator)->SetFocused(false);
			}
			if (m_iCurrentFocusIterator == m_focusChain.begin())
			{
				m_iCurrentFocusIterator = m_focusChain.end();
			}
			--m_iCurrentFocusIterator;
			if (*m_iCurrentFocusIterator != nullptr)
			{
				(*m_iCurrentFocusIterator)->SetFocused(true);
			}
		}
	}
}

bool CBuildingBlocksInstance::IsNodeCachingEnabled()
{
	const uint16 rootCacheAmount = GetCanvasDef().m_rootCacheAmount;
	return rootCacheAmount != 0 && m_rootNodeCache.size() < rootCacheAmount;
}

void CBuildingBlocksInstance::IncrementFocus(bool bSkipLoseFocusStep)
{
	if (m_focusChain.size() > 1)
	{
		if (!bSkipLoseFocusStep && m_iCurrentFocusIterator != m_focusChain.end() && *m_iCurrentFocusIterator != nullptr)
		{
			(*m_iCurrentFocusIterator)->SetFocused(false);
		}
		++m_iCurrentFocusIterator;
		if (m_iCurrentFocusIterator == m_focusChain.end())
		{
			m_iCurrentFocusIterator = m_focusChain.begin();
		}
		if (*m_iCurrentFocusIterator != nullptr)
		{
			(*m_iCurrentFocusIterator)->SetFocused(true);
		}
	}
}

void CBuildingBlocksInstance::SetFocus(CBuildingBlocks_SceneNode* newFocus)
{
	if (!m_focusChain.empty())
	{
		std::list<CBuildingBlocks_SceneNode*>::iterator it = std::find(m_focusChain.begin(), m_focusChain.end(), newFocus);
		if (it != m_iCurrentFocusIterator)
		{
			if (m_iCurrentFocusIterator != m_focusChain.end() && *m_iCurrentFocusIterator != nullptr)
			{
				(*m_iCurrentFocusIterator)->SetFocused(false);
			}
			m_iCurrentFocusIterator = it;
		}
	}

	if (newFocus != nullptr)
	{
		newFocus->SetFocused(true);
	}
}

void CBuildingBlocksInstance::EnableFocusChain(bool enabled)
{
	if (!m_focusChain.empty())
	{
		if (enabled)
		{
			if (!m_focusChainEnabled && m_iCurrentFocusIterator == m_focusChain.end())
			{
				std::list<CBuildingBlocks_SceneNode*>::iterator firstIt = m_focusChain.begin();
				CBuildingBlocks_SceneNode* pFirstNode = *firstIt;
				if (firstIt != m_iCurrentFocusIterator)
				{
					m_iCurrentFocusIterator = firstIt;
				}
				if (pFirstNode != nullptr)
				{
					pFirstNode->SetFocused(true);
				}
			}
		}
		else if (m_focusChainEnabled)
		{
			if (m_variableService == nullptr || m_variableService->GetCurrentSelectedEditBox() == nullptr)
			{
				if (m_iCurrentFocusIterator != m_focusChain.end() && *m_iCurrentFocusIterator != nullptr)
				{
					(*m_iCurrentFocusIterator)->SetFocused(false);
				}
			}
			else
			{
				return;
			}
		}
	}

	m_focusChainEnabled = enabled;
}

void CBuildingBlocksInstance::RegisterStyleTagUpdate(CBuildingBlocks_SceneNode& rSceneNode)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);
	if (!rSceneNode.HasBoolFlag(0x100000u))
	{
		CRY_ASSERT_MESSAGE(
			std::find(m_shouldUpdateStyleTag.cbegin(), m_shouldUpdateStyleTag.cend(), &rSceneNode) == m_shouldUpdateStyleTag.cend(),
			"[BuildingBlocks] %s : Already added '%s'",
			"CBuildingBlocksInstance::RegisterStyleTagUpdate",
			rSceneNode.GetName());
		m_shouldUpdateStyleTag.push_back(&rSceneNode);
		rSceneNode.SetBoolFlag(0x100000u, true);
	}
}

bool CBuildingBlocksInstance::AddNodeToCache(CBuildingBlocks_SceneNode*& rpSceneNode)
{
	if (rpSceneNode == nullptr || !IsNodeCachingEnabled())
	{
		return false;
	}

	m_rootNodeCache[rpSceneNode->m_rDef].push_back(rpSceneNode);

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodeStorage;
	nodeStorage.push_back(rpSceneNode);
	rpSceneNode->ForEachChild([&nodeStorage](CBuildingBlocks_SceneNode* pChild) -> bool
	{
		nodeStorage.push_back(pChild);
		return true;
	}, true);

	while (!nodeStorage.empty())
	{
		CBuildingBlocks_SceneNode* pNode = nodeStorage.back();
		nodeStorage.pop_back();
		if (pNode != nullptr)
		{
			pNode->Kill();
		}
	}

	rpSceneNode->SetParent(nullptr);
	rpSceneNode->ClearNamespace(true);
	rpSceneNode = nullptr;
	return true;
}

bool CBuildingBlocksInstance::RemoveNodeFromCache(
	const SBuildingBlocks_WidgetBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	CBuildingBlocks_SceneNode* pParent,
	const CBindingsURL& rNamespaceURL,
	CBuildingBlocks_SceneNode*& rpSceneNode)
{
	std::unordered_map<const SBuildingBlocks_WidgetBaseDef*, std::list<CBuildingBlocks_SceneNode*>>::iterator it = m_rootNodeCache.find(&rDef);
	if (it == m_rootNodeCache.end())
	{
		return false;
	}

	rpSceneNode = it->second.front();
	rpSceneNode->SetParent(pParent);
	rpSceneNode->SetNamespace(rNamespaceURL, true);

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodeStorage;
	nodeStorage.push_back(rpSceneNode);
	rpSceneNode->ForEachChild([&nodeStorage](CBuildingBlocks_SceneNode* pChild) -> bool
	{
		nodeStorage.push_back(pChild);
		return true;
	}, true);

	for (CBuildingBlocks_SceneNode* pNode : nodeStorage)
	{
		pNode->SetEnvironment(&rEnvironment);
		pNode->Revive();
	}

	SBuildingBlocks_WidgetBaseDef::CreateBindingsOperations(rEnvironment, rNamespaceURL, nodeStorage, *rpSceneNode);

	it->second.pop_front();
	if (it->second.empty())
	{
		m_rootNodeCache.erase(it);
	}

	return true;
}

bool CBuildingBlocksInstance::IsSceneNodeRegistered(CBuildingBlocks_SceneNode& rSceneNode)
{
	return std::find(m_registeredSceneNodes.begin(), m_registeredSceneNodes.end(), &rSceneNode) != m_registeredSceneNodes.end();
}

void CBuildingBlocksInstance::RegisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode)
{
	if (m_updateListState == EUpdateListState::Cleared)
	{
		CryFatalError(
			"[BuildingBlocks] %s : Entity '%s' Registering '%s' when in cleared state.",
			"CBuildingBlocksInstance::RegisterSceneNode",
			BaseContextComponent().GetComponentHostPtr()->GetName(),
			rSceneNode.m_rDef->m_name.c_str());
	}
	else if (m_updateListState == EUpdateListState::Locked)
	{
		CryFatalError(
			"[BuildingBlocks] %s : Entity '%s' Registering '%s' when in locked state.",
			"CBuildingBlocksInstance::RegisterSceneNode",
			BaseContextComponent().GetComponentHostPtr()->GetName(),
			rSceneNode.m_rDef->m_name.c_str());
	}
	else
	{
		m_updateListState = EUpdateListState::Modified;
		m_registeredSceneNodes.push_back(&rSceneNode);
		++m_debugGUI.m_sceneNodeCreatedTotal;
	}
}

void CBuildingBlocksInstance::UnregisterSceneNode(CBuildingBlocks_SceneNode& rSceneNode)
{
	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IBuildingBlocksInstanceMonitor* pInstanceMonitor = static_cast<DebugGuiUser::IBuildingBlocksInstanceMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_BuildingBlocksInstance));
		if (pInstanceMonitor != nullptr)
		{
			pInstanceMonitor->SceneNodeRemoved(&rSceneNode);
		}
		DebugGuiUser::IBuildingBlocksHostMonitor* pHostMonitor = static_cast<DebugGuiUser::IBuildingBlocksHostMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_BuildingBlocksHost));
		if (pHostMonitor != nullptr)
		{
			pHostMonitor->SceneNodeRemoved(BaseContextComponent().GetComponentHostPtr(), &rSceneNode);
		}
	}

	if (m_updateListState == EUpdateListState::Cleared)
	{
		return;
	}

	if (m_updateListState == EUpdateListState::Locked)
	{
		CryFatalError(
			"[BuildingBlocks] %s : Entity '%s' Unregistering '%s' when in locked state.",
			"CBuildingBlocksInstance::UnregisterSceneNode",
			BaseContextComponent().GetComponentHostPtr()->GetName(),
			rSceneNode.m_rDef->m_name.c_str());
	}

	std::list<CBuildingBlocks_SceneNode*>::iterator it = std::find(m_registeredSceneNodes.begin(), m_registeredSceneNodes.end(), &rSceneNode);
	if (it == m_registeredSceneNodes.end())
	{
		CryFatalError(
			"[BuildingBlocks] %s : 'Entity '%s': Failed to find registered scene node '%s'",
			"CBuildingBlocksInstance::UnregisterSceneNode",
			BaseContextComponent().GetComponentHostPtr()->GetName(),
			rSceneNode.m_rDef->m_name.c_str());
	}

	m_updateListState = EUpdateListState::Modified;
	m_registeredSceneNodes.erase(it);

	const uint16 depId = rSceneNode.GetDependencyID();
	std::map<uint16, eastl::vector_set<CBuildingBlocks_SceneNode*, cig::less<CBuildingBlocks_SceneNode*>>>::iterator updateIt = m_processSceneNodes_UpdatePhase.find(depId);
	if (updateIt != m_processSceneNodes_UpdatePhase.end())
	{
		m_totalDirty -= static_cast<int>(updateIt->second.erase(&rSceneNode));
	}

	m_shouldUpdateStyleTag.remove(&rSceneNode);
}

void CBuildingBlocksInstance::RegisterForProcess(ESceneNodeProcessPhaseId phaseID, CBuildingBlocks_SceneNode& rSceneNode)
{
	if (m_updateListState == EUpdateListState::Cleared)
	{
		return;
	}

	switch (phaseID)
	{
	case ESceneNodeProcessPhaseId::Prepare:
	{
		rSceneNode.SetProcessPhaseIndex(ESceneNodeProcessPhaseId::Prepare, m_processSceneNodes_PreparePhase.size());
		m_processSceneNodes_PreparePhase.push_back(&rSceneNode);
		break;
	}
	case ESceneNodeProcessPhaseId::Update:
	{
		const uint16 depId = rSceneNode.GetDependencyID();
		if (m_updateListState == EUpdateListState::Locked)
		{
			m_pendingDependencyIdChange = depId;
		}
		else
		{
			if (depId < m_currentDependencyId)
			{
				m_currentDependencyId = depId;
			}
			if (depId > m_maxDependencyId)
			{
				m_maxDependencyId = depId;
			}
		}

		m_processSceneNodes_UpdatePhase[depId].insert(&rSceneNode);
		++m_totalDirty;
		break;
	}
	case ESceneNodeProcessPhaseId::Conclude:
	{
		rSceneNode.SetProcessPhaseIndex(ESceneNodeProcessPhaseId::Conclude, m_processSceneNodes_ConcludePhase.size());
		m_processSceneNodes_ConcludePhase.push_back(&rSceneNode);
		break;
	}
	default:
	{
		CRY_ASSERT_MESSAGE(false, "Unsupported");
		break;
	}
	}
}

void CBuildingBlocksInstance::UnregisterForProcess(ESceneNodeProcessPhaseId phaseID, CBuildingBlocks_SceneNode& rSceneNode)
{
	if (m_updateListState == EUpdateListState::Cleared)
	{
		return;
	}

	switch (phaseID)
	{
	case ESceneNodeProcessPhaseId::Prepare:
	{
		const size_t index = rSceneNode.GetProcessPhaseIndex(ESceneNodeProcessPhaseId::Prepare);
		CRY_ASSERT(index < m_processSceneNodes_PreparePhase.size() && m_processSceneNodes_PreparePhase[index] == &rSceneNode);
		m_processSceneNodes_PreparePhase[index] = nullptr;
		break;
	}
	case ESceneNodeProcessPhaseId::Update:
	{
		if (m_updateListState != EUpdateListState::Locked)
		{
			const uint16 depId = rSceneNode.GetDependencyID();
			std::map<uint16, eastl::vector_set<CBuildingBlocks_SceneNode*, cig::less<CBuildingBlocks_SceneNode*>>>::iterator it = m_processSceneNodes_UpdatePhase.find(depId);
			if (it != m_processSceneNodes_UpdatePhase.end())
			{
				it->second.erase(&rSceneNode);
			}
			else
			{
				CRY_ASSERT_MESSAGE(false, "Failed find node '%s' to unregister from Update phase", rSceneNode.GetName());
			}
		}
		break;
	}
	case ESceneNodeProcessPhaseId::Conclude:
	{
		const size_t index = rSceneNode.GetProcessPhaseIndex(ESceneNodeProcessPhaseId::Conclude);
		CRY_ASSERT(index < m_processSceneNodes_ConcludePhase.size() && m_processSceneNodes_ConcludePhase[index] == &rSceneNode);
		m_processSceneNodes_ConcludePhase[index] = nullptr;
		break;
	}
	default:
	{
		CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s : Not supported", "CBuildingBlocksInstance::UnregisterForProcess");
		break;
	}
	}

	rSceneNode.ClearProcessPhaseIndex(phaseID);
}

void CBuildingBlocksInstance::OnGeomBoundsChange(const SCEvtNotify_GeomBoundsChange& evt)
{
	if (m_pRootNode != nullptr)
	{
		const UIRenderToTextureTarget::Enum renderDest = BaseContextComponent().GetRenderDestination();
		if (renderDest == 3 || renderDest == evt.m_targetId)
		{
			SetHostBounds(evt.m_bounds, evt.m_offset);
		}
	}
}

IPickableStorageNotifier* CBuildingBlocksInstance::GetPickableStorageNotifier() const
{
	IEntityPtr hostPtr = BaseContextComponent().GetComponentHostPtr();
	if (hostPtr)
	{
		if (TComponentPtr<const IEntityComponentUIOwner> uiOwner = hostPtr->GetComponent<IEntityComponentUIOwner>())
		{
			return uiOwner.get();
		}
		if (TComponentPtr<const IEntityComponentUIBuildingBlocks> uiBuildingBlocks = hostPtr->GetComponent<IEntityComponentUIBuildingBlocks>())
		{
			return uiBuildingBlocks.get();
		}
	}
	return nullptr;
}

const std::vector<SBuildingBlocks_StyleEntryElement>& CBuildingBlocksInstance::GetStyleEntryElements() const
{
	return m_styleEntryElements;
}

CBuildingBlocks_SceneNode* CBuildingBlocksInstance::CreateNode(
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

	if (instantiationFeatures == IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures::Enabled && GetCanvasInstantiationMode() == static_cast<ECanvasInstantiationMode>(1))
	{
		return rDef.BeginInstantiate(*this, pParent, rNamespaceURL);
	}

	return rDef.Instantiate(*this, pParent, rNamespaceURL);
}

void CBuildingBlocksInstance::DestroyNode(CBuildingBlocks_SceneNode*& rpSceneNode)
{
	if (!AddNodeToCache(rpSceneNode))
	{
		CBuildingBlocks_SceneNode::DeleteNode(rpSceneNode);
	}
}

void CBuildingBlocksInstance::OnAspectRatioChange(const SCEvtNotify_AspectRatioChange& evt)
{
	if (m_pRootNode != nullptr)
	{
		const UIRenderToTextureTarget::Enum renderDest = BaseContextComponent().GetRenderDestination();
		if (renderDest == 3 || renderDest == evt.m_targetId)
		{
			const bool isValid = evt.m_aspectRatio > 0.0f;
			if (isValid)
			{
				SetAspectRatio(evt.m_aspectRatio);
			}
			m_pRootNode->SetField(EBuildingBlocksBooleanField::IsActive, isValid, true);
		}
	}
}

void CBuildingBlocksInstance::AddRecordObserver(const CryStringT<char>& recordName)
{
	if (!recordName.empty())
	{
		const uint32 crc = CCrc32::ComputeLowercase(recordName.c_str());
		std::unordered_map<uint32, uint32>::iterator it = m_development.m_observedRecords.find(crc);
		if (it == m_development.m_observedRecords.end())
		{
			m_development.m_observedRecords.emplace(crc, 1);
		}
		else
		{
			++it->second;
		}
	}
}

void CBuildingBlocksInstance::RemoveRecordObserver(const CryStringT<char>& recordName)
{
	if (!recordName.empty())
	{
		const uint32 crc = CCrc32::ComputeLowercase(recordName.c_str());
		std::unordered_map<uint32, uint32>::iterator it = m_development.m_observedRecords.find(crc);
		if (it != m_development.m_observedRecords.end())
		{
			if (it->second == 1)
			{
				m_development.m_observedRecords.erase(it);
			}
			else
			{
				--it->second;
			}
		}
	}
}

void CBuildingBlocksInstance::DebugGUI_FetchRootCacheListSizes(
	std::vector<std::tuple<CryStringT<char>, size_t>>& rOUT_CacheListSizes) const
{
	rOUT_CacheListSizes.clear();
	for (const std::pair<const SBuildingBlocks_WidgetBaseDef* const, std::list<CBuildingBlocks_SceneNode*>>& entry : m_rootNodeCache)
	{
		rOUT_CacheListSizes.emplace_back(CryStringT<char>(entry.first->m_name.c_str()), entry.second.size());
	}
}

void CBuildingBlocksInstance::OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	CAutoExclusiveAccessCheck stateLock(m_stateAccess);

	if (rStaticURL == m_selectionReferenceURL)
	{
		if ((rVariable.GetTransformFlags() & 0x408) == 8)
		{
			m_exclusiveSelectionURL = CBindingsURL(rVariable.AsString().c_str());
			for (CBuildingBlocks_SceneNode* pNode : m_registeredSceneNodes)
			{
				if (pNode->HasBoolFlag(0x800000u))
				{
					pNode->SetSelected(pNode->GetReferenceURL() == m_exclusiveSelectionURL);
				}
			}
		}
	}
	else if (rStaticURL == m_overrideStyleURL)
	{
		const char* pStyleName = rVariable.AsString().c_str();
		if (pStyleName != nullptr)
		{
			const DataCoreRecordRef<SBuildingBlocks_StyleDef> newStyle = gEnv->pDataCore->GetRecord<SBuildingBlocks_StyleDef>(pStyleName);
			if (m_styleOverride.GetGUID() != newStyle.GetGUID())
			{
				m_styleOverride = newStyle;
				if (m_pRootNode != nullptr && m_canvasStatus == static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1))
				{
					m_canvasStatus = IBuildingBlocksCanvasEnvironment::EStatus::Reloading;
					ClearCanvas();
					m_canvasStatus = static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1);
					UpdateCanvas();
				}
			}
		}
		else
		{
			CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s : null pointer passed for canvas override", "CBuildingBlocksInstance::OnVariableUpdated");
		}
	}
}

const DataCoreRecordRef<SBuildingBlocks_CanvasDef> CBuildingBlocksInstance::GetTooltipDefaultCanvas() const
{
	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	if (const SBuildingBlocks_CanvasDef* pCanvasDef = bbParams.m_pCanvas.GetRootStruct())
	{
		if (pCanvasDef->m_defaultTooltipCanvas.GetRootStruct() != nullptr)
		{
			return pCanvasDef->m_defaultTooltipCanvas;
		}
	}
	return gEnv->pSystem->GetIDataCore()->GetRecord<SBuildingBlocks_CanvasDef>(CryGUID::Construct("0b3f80ef-ab9e-4f1a-a2dc-ad99148a0608"));
}

ECanvasInstantiationMode CBuildingBlocksInstance::GetCanvasInstantiationMode() const
{
	const SUIGraph_BuildingBlocksContextComponentDef& bbParams = static_cast<const SUIGraph_BuildingBlocksContextComponentDef&>(Params());
	return bbParams.m_canvasInstantiationMode;
}

void CBuildingBlocksInstance::UpdateTooltipLabel(const CLocString& label)
{
	if (ObtainVariableService() != nullptr)
	{
		const CBindingsURL tooltipLabelURL("TooltipLabel");
		m_variableService->CreateOrModifyVariable(tooltipLabelURL, label);
	}
}

void CBuildingBlocksInstance::UpdateTooltipPos(Vec2_tpl<float>& pos)
{
	if (m_pActiveTooltipNode != nullptr)
	{
		Vec3_tpl<float> tooltipSize;
		m_pActiveTooltipNode->GetSize(tooltipSize);
		pos = TrimPositionToCanvasSize(pos, tooltipSize);
		m_cachedTooltipPos = pos;
		m_pActiveTooltipNode->SetLocalPosition(Vec3_tpl<float>(pos.x, pos.y, 0.0f));
	}
}

void CBuildingBlocksInstance::InstantiateTooltip(
	const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& rCanvas,
	const CLocString& rTooltipString,
	bool shouldUseParentOffsets,
	const CBindingsURL& bindingsURL)
{
	if (m_pActiveTooltipNode != nullptr)
	{
		CBuildingBlocks_SceneNode::DeleteNode(m_pActiveTooltipNode);
		if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
		{
			m_flashService->FlushDestroyList();
		}
	}

	++m_tooltipCounter;
	m_pTooltipCanvasDef->m_inheritsTranslation = shouldUseParentOffsets;
	m_pTooltipCanvasDef->m_inheritsScale = shouldUseParentOffsets;
	m_pTooltipCanvasDef->m_inheritsRotation = shouldUseParentOffsets;
	m_pTooltipCanvasDef->m_canvas = rCanvas;

	if (ObtainVariableService() != nullptr)
	{
		const CBindingsURL tooltipLabelURL("TooltipLabel");
		m_variableService->CreateOrModifyVariable(tooltipLabelURL, rTooltipString);
	}

	m_pActiveTooltipNode = m_pTooltipCanvasDef->Instantiate(*this, m_pOverlayNode, bindingsURL);
}

void CBuildingBlocksInstance::TerminateTooltip()
{
	if (--m_tooltipCounter < 1 && m_pActiveTooltipNode != nullptr)
	{
		CBuildingBlocks_SceneNode::DeleteNode(m_pActiveTooltipNode);
		if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
		{
			m_flashService->FlushDestroyList();
		}
	}
}

int CBuildingBlocksInstance::GetTooltipCount()
{
	return m_cachedTooltipCounter;
}

void CBuildingBlocksInstance::QueueExternalTooltip(SQueuedExternalTooltip* pNewTooltip)
{
	CryAutoLock<CIGCriticalSection> tooltipLock(m_externalTooltipCS);
	SAFE_DELETE(m_pQueuedExternalTooltip);
	m_pQueuedExternalTooltip = pNewTooltip;
}

void CBuildingBlocksInstance::RequestCloseExternalTooltip()
{
	m_shouldCloseExternalTooltip = true;
}

void CBuildingBlocksInstance::TerminateContextMenu()
{
	if (m_pActiveContextMenuNode != nullptr)
	{
		CBuildingBlocks_SceneNode::DeleteNode(m_pActiveContextMenuNode);
		if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
		{
			m_flashService->FlushDestroyList();
		}
		if (m_variableService != nullptr)
		{
			m_variableService->ClearContextMenuTriggers();
		}
	}

	if (m_pTemporaryLinkedConsumer)
	{
		IEntitySystem* pEntitySystem = gEnv->pEntitySystem;
		SCEvtControl_BindingsUnlinkConsumer unlinkEvt;
		unlinkEvt.m_consumerId = m_pTemporaryLinkedConsumer->GetConsumerId();
		unlinkEvt.m_callstack = pEntitySystem->StoreEventCallstack();

		IEntityComponentUIBindingsConsumer* pTargetConsumer = m_bindingsConsumerPtr ? m_bindingsConsumerPtr.get() : nullptr;
		pEntitySystem->QueueEventToComponent(pTargetConsumer, unlinkEvt);
		m_pTemporaryLinkedConsumer.reset();
	}

	m_shouldContextMenuClose = false;
}

bool CBuildingBlocksInstance::IsContextMenuOpen() const
{
	return m_pActiveContextMenuNode != nullptr;
}

void CBuildingBlocksInstance::InstantiateContextMenu()
{
	CryAutoLock<CIGCriticalSection> contextMenuLock(m_externalContextMenuCS);
	if (m_pQueuedContextMenuDef != nullptr)
	{
		if (m_pActiveContextMenuNode != nullptr)
		{
			CBuildingBlocks_SceneNode::DeleteNode(m_pActiveContextMenuNode);
			if (BaseContextComponent().IsLinked() && m_flashService != nullptr)
			{
				m_flashService->FlushDestroyList();
			}
		}

		if (ObtainVariableService() != nullptr)
		{
			m_variableService->SetContextMenuTriggers(*m_pQueuedContextMenuDef, m_queuedContextMenuNamespace);
		}

		const CBindingsURL& menuNamespace = m_queuedContextMenuNamespace.IsValid() ? m_queuedContextMenuNamespace : m_pRootNode->GetNamespace();
		m_pActiveContextMenuNode = m_pQueuedContextMenuDef->CreateMenu(*this, m_pOverlayNode, menuNamespace);
		m_pQueuedContextMenuDef = nullptr;
		m_queuedContextMenuNamespace = CBindingsURL();
	}
}

void CBuildingBlocksInstance::OpenQueuedContextMenu(const Vec2_tpl<float>& cursorPos)
{
	if (m_pQueuedContextMenuDef != nullptr)
	{
		InstantiateContextMenu();
		m_cachedContextMenuPos = cursorPos;
		m_pActiveContextMenuNode->SetLocalPosition(Vec3_tpl<float>(cursorPos.x, cursorPos.y, 0.0f));
	}
}

void CBuildingBlocksInstance::QueueContextMenu(
	const SBuildingBlocks_ContextMenuPolicyDef& menuDef,
	const CBindingsURL& rNamespace,
	TComponentPtr<IEntityComponentUIBindingsConsumer> pSourceConsumer,
	IEntityPtr pRemoteHost,
	Vec3_tpl<double> mouseWorldIntersect)
{
	CRY_ASSERT_MESSAGE(
		m_pQueuedContextMenuDef == nullptr,
		"[BuildingBlocks] %s : We have already got a Context Menu Queued to be opened!",
		"CBuildingBlocksInstance::QueueContextMenu");

	if (m_pQueuedContextMenuDef == nullptr)
	{
		m_pQueuedContextMenuDef = &menuDef;
		m_queuedContextMenuNamespace = rNamespace;
		if (pSourceConsumer)
		{
			IEntitySystem* pEntitySystem = gEnv->pEntitySystem;
			SCEvtControl_BindingsLinkConsumer linkEvt;
			linkEvt.m_consumerId = pSourceConsumer->GetConsumerId();
			linkEvt.m_namespace = CBindingsURL();
			linkEvt.m_callstack = pEntitySystem->StoreEventCallstack();

			IEntityComponentUIBindingsConsumer* pTargetConsumer = m_bindingsConsumerPtr ? m_bindingsConsumerPtr.get() : nullptr;
			pEntitySystem->QueueEventToComponent(pTargetConsumer, linkEvt);

			m_pRemoteContextMenuHost = pRemoteHost;
			m_pTemporaryLinkedConsumer = pSourceConsumer;
			m_remoteContextMenuPos = mouseWorldIntersect;
		}
	}
}

void CBuildingBlocksInstance::QueueCloseContextMenu()
{
	m_shouldContextMenuClose = true;
}

void CBuildingBlocksInstance::QueueExternalContextMenu(SQueuedExternalContextMenu* pNewContextMenu)
{
	m_remoteContextMenuCloseDistance = pNewContextMenu->m_rPolicyDef->m_closeDistance;
	QueueContextMenu(
		*pNewContextMenu->m_rPolicyDef,
		pNewContextMenu->m_rNamespace,
		pNewContextMenu->m_pSourceConsumer,
		pNewContextMenu->m_pRemoteHost,
		pNewContextMenu->m_mouseWorldIntersect);
}

bool CBuildingBlocksInstance::ShouldClickCloseContextMenu() const
{
	return m_shouldContextMenuClose || m_pActiveContextMenuNode == nullptr || !m_pActiveContextMenuNode->HasBoolFlag(1u);
}

void CBuildingBlocksInstance::UpdateContextMenuPos()
{
	if (m_pActiveContextMenuNode != nullptr)
	{
		Vec3_tpl<float> contextMenuSize;
		m_pActiveContextMenuNode->GetSize(contextMenuSize);
		const Vec2_tpl<float> clampedPos = TrimPositionToCanvasSize(m_cachedContextMenuPos, contextMenuSize);
		if (clampedPos != m_cachedContextMenuPos)
		{
			m_cachedContextMenuPos = clampedPos;
			m_pActiveContextMenuNode->SetLocalPosition(Vec3_tpl<float>(clampedPos.x, clampedPos.y, 0.0f));
		}
	}
}

IBindingsVariableService* CBuildingBlocksInstance::ObtainVariableService()
{
	if (m_variableService == nullptr)
	{
		const SBuildingBlocks_CanvasDef& canvasDef = GetCanvasDef();
		IEntityComponentUIBindingsConsumer* pConsumer = m_bindingsConsumerPtr ? m_bindingsConsumerPtr.get() : nullptr;
		m_variableService = std::make_unique<CBuildingBlocks_VariableService>(pConsumer, &canvasDef, nullptr, CBindingsURL());
	}
	return m_variableService.get();
}

void CBuildingBlocksInstance::SetCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox)
{
	if (ObtainVariableService() != nullptr)
	{
		m_variableService->SetCurrentFocusedEditBox(pEditBox);
	}
}

void CBuildingBlocksInstance::ClearCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox)
{
	if (m_variableService != nullptr)
	{
		m_variableService->ClearCurrentFocusedEditBox(pEditBox);
	}
}

Vec2_tpl<float> CBuildingBlocksInstance::TrimPositionToCanvasSize(
	const Vec2_tpl<float>& pos,
	const Vec3_tpl<float>& elementSize) const
{
	Vec2_tpl<float> result = pos;
	Vec3_tpl<float> canvasSize;
	m_pRootNode->GetSize(canvasSize);
	Vec3_tpl<float> canvasScale;
	m_pRootNode->GetScale(canvasScale, ESceneNodeCoordinateSpace::Canvas);

	const float margin = 10.0f;
	const float scaledWidth = canvasSize.x * canvasScale.x;
	const float scaledHeight = canvasSize.y * canvasScale.y;

	if (pos.x < margin)
	{
		result.x = margin;
	}
	else
	{
		const float maxX = scaledWidth - elementSize.x - margin;
		if (pos.x > maxX)
		{
			result.x = maxX;
		}
	}

	if (pos.y < margin)
	{
		result.y = margin;
	}
	else
	{
		const float maxY = scaledHeight - elementSize.y - margin;
		if (pos.y > maxY)
		{
			result.y = maxY;
		}
	}

	return result;
}

void CBuildingBlocksInstance::KeyboardCancelled()
{
	if (m_pVirtualKeyboardCallback != nullptr)
	{
		m_pVirtualKeyboardCallback->KeyboardCancelled();
		m_pVirtualKeyboardCallback = nullptr;
	}
}

void CBuildingBlocksInstance::KeyboardFinished(const wchar_t* pInString)
{
	if (m_pVirtualKeyboardCallback != nullptr)
	{
		m_pVirtualKeyboardCallback->KeyboardFinished(pInString);
		m_pVirtualKeyboardCallback = nullptr;
	}
}

bool CBuildingBlocksInstance::DisplayVirtualKeyboard(
	unsigned int flags,
	const wchar_t* title,
	const wchar_t* initialInput,
	int maxInputLength,
	IVirtualKeyboardEvents* pInCallback)
{
	IPlatformOS* pPlatformOS = gEnv->pSystem->GetPlatformOS();
	if (pPlatformOS == nullptr || gEnv->pGame == nullptr || gEnv->pGame->GetIGameFramework() == nullptr)
	{
		return false;
	}

	const unsigned int userIndex = gEnv->pGame->GetIGameFramework()->GetIPlayerProfileManager()->GetCurrentUserIndex();
	if (userIndex == static_cast<unsigned int>(-1))
	{
		return false;
	}

	if (!pPlatformOS->KeyboardStart(userIndex, flags, title, initialInput, maxInputLength, this))
	{
		return false;
	}

	m_pVirtualKeyboardCallback = pInCallback;
	return true;
}

bool CBuildingBlocksInstance::IsVirtualKeyboardRunning()
{
	IPlatformOS* pPlatformOS = gEnv->pSystem->GetPlatformOS();
	return pPlatformOS != nullptr && pPlatformOS->KeyboardIsRunning();
}

bool CBuildingBlocksInstance::CancelVirtualKeyboard(IVirtualKeyboardEvents* pInCallback)
{
	if (m_pVirtualKeyboardCallback != pInCallback)
	{
		return false;
	}

	m_pVirtualKeyboardCallback = nullptr;
	IPlatformOS* pPlatformOS = gEnv->pSystem->GetPlatformOS();
	return pPlatformOS != nullptr && pPlatformOS->KeyboardCancel();
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"

SStaticFieldUpdaterSettings CBuildingBlocks_SceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_SceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_SceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_SceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_SceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_SceneNode::s_kStringFieldUpdaterSettings[57];

static thread_local uint64 s_tlsDeleteResourcesTicks = 0;
static thread_local uint64 s_tlsSetParentNullTicks = 0;
static thread_local uint64 s_tlsPolicyDestroyTicks = 0;
static thread_local uint32 s_tlsDeletedNodeCount = 0;

void CBindingsFieldModifierNode::OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	CRY_ASSERT_MESSAGE(
		m_pFieldNode,
		"[BuildingBlocks] %s : Field '%s' not initialized",
		"CBindingsFieldModifierNode::OnVariableUpdated",
		rStaticURL.GetDebugString());

	if (m_value.Update(rVariable, rStaticURL))
	{
		m_pFieldNode->OnVariableUpdated(m_value, *m_pSceneNode);
	}
}

void CBindingsFieldModifierNode::DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const
{
	rResult.m_title = "Modify (";
	rResult.m_title += m_pSceneNode->m_rDef->m_name.c_str();
	CryStackStringT<char, 512> targetName;
	m_pFieldNode->DebugGUI_FetchTargetName(targetName);
	rResult.m_title += "." + targetName;
	rResult.m_title += ")";
	rResult.m_hasListeners = false;
	rResult.m_pSceneNode = m_pSceneNode;
}

void CBindingsFieldModifierNode::Init(CBuildingBlocks_SceneNode& rSceneNode, const SBuildingBlocks_NodeDef& rNode)
{
	m_pSceneNode = &rSceneNode;
	m_pFieldNode = &rNode;
}

CBuildingBlocks_SceneNode::CBuildingBlocks_SceneNode(
	const SBuildingBlocks_WidgetBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: m_rDef(&rDef)
	, m_pEnvironment(&rEnvironment)
	, m_calculatedPosition(NAN, NAN, NAN)
	, m_cachedScale(NAN, NAN, NAN)
	, m_cachedTranslation(NAN, NAN, NAN)
	, m_cachedRotation(NAN, NAN, NAN, NAN)
	, m_calculatedSize(ZERO)
	, m_prevCalculatedSize(ZERO)
	, m_contentSize(ZERO)
	, m_contentBoxOffset(ZERO)
	, m_normalisedCursorPos(ZERO)
	, m_namespaceURL(rNamespaceURL)
	, m_adjacentSpacing(ZERO)
	, m_postTransformSizeOffset(ZERO)
	, m_layoutSize(ZERO)
	, m_layoutPosition(ZERO)
	, m_dirtyFlags(0)
	, m_reactivateDirtyFlags(0)
	, m_appliedRadialPositionalAngle(0.0f)
	, m_appliedRadialTransform(0.0f)
	, m_appliedRadialTransformRatio(0.0f)
	, m_appliedInnerRadius(0.0f)
	, m_appliedRadialRotation(0.0f)
	, m_appliedRadialPositionOffset(0.0f)
	, m_calculatedAlpha(1.0f)
	, m_overflowFadeMultiplier(1.0f)
	, m_processPhaseIndex_Prepare(0xFFFFu)
	, m_processPhaseIndex_Conclude(0xFFFFu)
	, m_elementIndex(0xFFFFu)
	, m_updatePhaseEnabledFlags(0)
{
	if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_ConstructDestruct)
	{
		const char* const pNamespaceDebug = m_namespaceURL.IsValid() ? m_namespaceURL.GetDebugString() : "<root>";
		const CryStackStringT<char, 512> longName = m_rDef->BuildLongName();
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[BuildingBlocks] + '%s' @ '%s'", longName.c_str(), pNamespaceDebug);
	}

	m_policies.reserve(5);

	m_localPrimitiveMaterialPath = m_rDef->m_primitiveSettings.m_materialPath.c_str();
	m_localAlpha = m_rDef->m_alpha;
	m_localIsActive = m_rDef->m_isActive;
	m_localAffectsLayout = m_rDef->m_affectsLayout;
	m_localAffectsAutosize = m_rDef->m_affectsAutosize;
	m_localPositionX = m_rDef->m_position.x;
	m_localPositionY = m_rDef->m_position.y;
	m_localPositionZ = m_rDef->m_position.z;
	m_localPositionOffsetX = m_rDef->m_positionOffset.x;
	m_localPositionOffsetY = m_rDef->m_positionOffset.y;
	m_localPositionOffsetZ = m_rDef->m_positionOffset.z;
	m_localScaleX = m_rDef->m_scale.x;
	m_localScaleY = m_rDef->m_scale.y;
	m_localScaleZ = m_rDef->m_scale.z;
	m_localOrientationX = m_rDef->m_orientation.x;
	m_localOrientationY = m_rDef->m_orientation.y;
	m_localOrientationZ = m_rDef->m_orientation.z;
	m_localOrientationOffsetX = m_rDef->m_orientationOffset.x;
	m_localOrientationOffsetY = m_rDef->m_orientationOffset.y;
	m_localOrientationOffsetZ = m_rDef->m_orientationOffset.z;
	m_localPivotX = m_rDef->m_pivot.x;
	m_localPivotY = m_rDef->m_pivot.y;
	m_localPivotZ = m_rDef->m_pivot.z;

	m_calculatedSize.x = m_rDef->m_sizing.m_width.m_value;
	m_calculatedSize.y = m_rDef->m_sizing.m_height.m_value;
	m_calculatedSize.z = m_rDef->m_sizing.m_depth.m_value;
	m_prevCalculatedSize = m_calculatedSize;
	m_contentSize = m_calculatedSize;

	m_localAnchorX = m_rDef->m_anchor.x;
	m_localAnchorY = m_rDef->m_anchor.y;
	m_localAnchorZ = m_rDef->m_anchor.z;
	m_localWidth = m_rDef->m_sizing.m_width.m_value;
	m_localHeight = m_rDef->m_sizing.m_height.m_value;
	m_localDepth = m_rDef->m_sizing.m_depth.m_value;
	m_localWidthBehavior = m_rDef->m_sizing.m_width.m_behavior;
	m_localHeightBehavior = m_rDef->m_sizing.m_height.m_behavior;
	m_localDepthBehavior = m_rDef->m_sizing.m_depth.m_behavior;
	m_localMinWidth = m_rDef->m_sizing.m_minWidth.m_value;
	m_localMinHeight = m_rDef->m_sizing.m_minHeight.m_value;
	m_localMaxWidth = m_rDef->m_sizing.m_maxWidth.m_value;
	m_localMaxHeight = m_rDef->m_sizing.m_maxHeight.m_value;
	m_localMinWidthBehavior = m_rDef->m_sizing.m_minWidth.m_behavior;
	m_localMinHeightBehavior = m_rDef->m_sizing.m_minHeight.m_behavior;
	m_localMaxWidthBehavior = m_rDef->m_sizing.m_maxWidth.m_behavior;
	m_localMaxHeightBehavior = m_rDef->m_sizing.m_maxHeight.m_behavior;
	m_localEnableMinWidth = m_rDef->m_sizing.m_enableMinWidth;
	m_localEnableMinHeight = m_rDef->m_sizing.m_enableMinHeight;
	m_localEnableMaxWidth = m_rDef->m_sizing.m_enableMaxWidth;
	m_localEnableMaxHeight = m_rDef->m_sizing.m_enableMaxHeight;

	m_focusIndex = m_rDef->m_focusIndex;
	if (m_focusIndex != 0xFFFFu)
	{
		m_inputEventObject = std::make_unique<CInputEventObjectBuildingBlocksSceneNode>(this);
	}

	m_localLayoutPolicy = 0;
	m_localScrollPolicy = 0;
	m_localDropTargetPolicy = 0;
	m_localDraggablePolicy = 0;
	m_localRadialTransformChildInheritRotation = m_rDef->m_radialTransformChild.m_inheritRotation;
	m_localRadialTransformChildInheritShapeWarp = m_rDef->m_radialTransformChild.m_inheritShapeWarp;
	m_localRadialTransformChildMaintainGapLength = m_rDef->m_radialTransformChild.m_maintainGapLength;
	m_selectionActivationEvent = static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0);
	m_localPrimitiveIsGrouped = m_rDef->m_primitiveSettings.m_isGrouped;
	m_localIncludeInGroundingEffects = true;

	if (rDef.m_interactions.m_onLeftClick.size() > 0 && rDef.m_interactions.m_onLeftClick[0])
	{
		m_localInteractionsOnLeftClickTriggerURL0 = rDef.m_interactions.m_onLeftClick[0]->GetTargetName();
	}
	if (rDef.m_interactions.m_onLeftClick.size() > 1 && rDef.m_interactions.m_onLeftClick[1])
	{
		m_localInteractionsOnLeftClickTriggerURL1 = rDef.m_interactions.m_onLeftClick[1]->GetTargetName();
	}

	if (const SBuildingBlocks_FlashRendererPolicyDef* const pFlashPolicy = QueryRendererPolicy<SBuildingBlocks_FlashRendererPolicyDef>())
	{
		SetBoolFlag(eFlashTransformFrom3D, pFlashPolicy->m_transformFrom3D);
		SetBoolFlag(eFlashRenderThreadUpdate, pFlashPolicy->m_useFlashRenderThreadUpdate);
	}
	if (const SBuildingBlocks_PrimitiveRendererPolicyDef* const pPrimitivePolicy = QueryRendererPolicy<SBuildingBlocks_PrimitiveRendererPolicyDef>())
	{
		m_localIncludeInGroundingEffects = pPrimitivePolicy->m_includeInGroundingEffects;
	}
	if (const SBuildingBlocks_EntityRendererPolicyDef* const pEntityPolicy = QueryRendererPolicy<SBuildingBlocks_EntityRendererPolicyDef>())
	{
		m_localIncludeInGroundingEffects = m_localIncludeInGroundingEffects && pEntityPolicy->m_includeInGroundingEffects;
	}

	SetBoolFlag(eAllowCulling, m_rDef->m_cullingLevel != 0);
	m_styleConditionInterests = 0xFFu;

	for (const DataCoreRecordRef<SDCTag>& rTagRef : m_rDef->m_styleTags)
	{
		if (const SDCTag* const pTagStruct = rTagRef.GetRootStruct())
		{
			m_styleTagList.AddTag(pTagStruct->tag);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::Disabled))
	{
		const STag disabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
		m_styleTagList.AddTag(disabledTag);
	}
	if (GetField(EBuildingBlocksBooleanField::Selected))
	{
		const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
		m_styleTagList.AddTag(selectedTag);
	}

	EnableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
	m_pEnvironment->RegisterSceneNode(*this);
}

void CBuildingBlocks_SceneNode::Initialize()
{
	CIG_PROFILE_SCOPE_ENTITY("NodeInitialize", GetProxyEnvironment()->GetHostProfileHandle(), "%s", m_rDef->m_name.c_str());

	SetDirty(~GetInitialNonDirtyFlags(), false);
	RequestProcessPreparePhase(~GetInitialClearedProcessPreparePhaseFlags() & 0xFFE0u);

	if (IsDirty(0x1000ULL))
	{
		if (CBuildingBlocks_BorderPolicy* const pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
		{
			pBorderPolicy->ValidateBorders();
		}
	}

	m_pRenderer = CreateRenderer();
	m_pPickableObject.reset(CreatePickable());

	if (m_rDef->m_interactions.m_twoVariablePicker)
	{
		m_pPicker = std::make_unique<SPicker>();
		if (const SBuildingBlocks_WidgetBaseDef* const pMarkerDef = m_rDef->m_interactions.m_twoVariablePicker->m_markerNodeDef.get())
		{
			m_pPicker->m_pMarkerSceneNode = GetChildSceneNodeFromDef(pMarkerDef);
			if (m_pPicker->m_pMarkerSceneNode == nullptr)
			{
				m_pPicker->m_pMarkerSceneNode = m_pEnvironment->CreateNode(
					*pMarkerDef,
					this,
					m_namespaceURL,
					static_cast<IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures>(1));
			}
			if (m_pPicker->m_pMarkerSceneNode != nullptr)
			{
				IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
				AddAsListener(CryStringT<char>(m_rDef->m_interactions.m_twoVariablePicker->m_variableXURL.c_str()), m_pPicker->m_outputVariableX, pVariableService);
				AddAsListener(CryStringT<char>(m_rDef->m_interactions.m_twoVariablePicker->m_variableYURL.c_str()), m_pPicker->m_outputVariableY, pVariableService);
			}
		}
	}

	if (m_rDef->m_animation.m_animationTimeline)
	{
		AddAnimation(m_rDef->m_animation);
	}

	if (m_parentNode != nullptr)
	{
		const EBuildingBlocks_WidgetType parentWidgetType = m_parentNode->m_rDef->GetWidgetType();
		if ((!m_rDef->m_previewScene && (parentWidgetType == eWT_HoloVolume || parentWidgetType == eWT_Window)) || m_rDef->m_index == 3)
		{
			SetBoolFlag(eIgnoreParentTransform, true);
		}
		else
		{
			SetBoolFlag(eIgnoreParentTransform, false);
			SetBoolFlag(eInheritScale, m_rDef->m_inheritsScale);
			SetBoolFlag(eInheritRotation, m_rDef->m_inheritsRotation);
			SetBoolFlag(eInheritTranslation, m_rDef->m_inheritsTranslation);
			SetBoolFlag(eInheritAlpha, m_rDef->m_inheritsAlpha);
		}
	}
}

void CBuildingBlocks_SceneNode::PostInitialize()
{
	if (m_rDef->m_layoutPolicy)
	{
		AddPolicy(m_rDef->m_layoutPolicy->CreatePolicy(*this, *m_pEnvironment));
		UpdateIntegerField(EBuildingBlocksIntegerField::LayoutPolicy, m_rDef->m_layoutPolicy->GetType());
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(84 + EBuildingBlocksIntegerField::LayoutPolicy), static_cast<EFieldModifyReason::Enum>(1));
	}
	if (m_rDef->m_layoutPolicyItem)
	{
		AddPolicy(m_rDef->m_layoutPolicyItem->CreatePolicy(*this, *m_pEnvironment));
	}
	if (m_rDef->m_layoutItemCommon)
	{
		AddPolicy(m_rDef->m_layoutItemCommon->CreatePolicy(*this, *m_pEnvironment));
	}
	if (m_rDef->m_dropTargetPolicy)
	{
		AddPolicy(m_rDef->m_dropTargetPolicy->CreatePolicy(*this, *m_pEnvironment));
		UpdateIntegerField(EBuildingBlocksIntegerField::DropTargetPolicy, m_rDef->m_dropTargetPolicy->GetType());
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(84 + EBuildingBlocksIntegerField::DropTargetPolicy), static_cast<EFieldModifyReason::Enum>(1));
	}
	if (m_rDef->m_draggablePolicy)
	{
		AddPolicy(m_rDef->m_draggablePolicy->CreatePolicy(*this, *m_pEnvironment));
		UpdateIntegerField(EBuildingBlocksIntegerField::DraggablePolicy, m_rDef->m_draggablePolicy->GetType());
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(84 + EBuildingBlocksIntegerField::DraggablePolicy), static_cast<EFieldModifyReason::Enum>(1));
	}
	if (m_rDef->m_scrollPolicy)
	{
		AddPolicy(m_rDef->m_scrollPolicy->CreatePolicy(*this, *m_pEnvironment));
		UpdateIntegerField(EBuildingBlocksIntegerField::ScrollPolicy, m_rDef->m_scrollPolicy->GetType());
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(84 + EBuildingBlocksIntegerField::ScrollPolicy), static_cast<EFieldModifyReason::Enum>(1));
	}
	if (m_rDef->m_tooltipPolicy)
	{
		AddPolicy(m_rDef->m_tooltipPolicy->CreatePolicy(*this, *m_pEnvironment));
	}
	if (m_rDef->m_contextMenuPolicy)
	{
		AddPolicy(m_rDef->m_contextMenuPolicy->CreatePolicy(*this, *m_pEnvironment));
	}
	if (m_rDef->m_grabControlsPolicy)
	{
		AddPolicy(m_rDef->m_grabControlsPolicy->CreatePolicy(*this, *m_pEnvironment));
	}

	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_top.m_width >= 0.0f,
		"[BuildingBlocks] %s - Top Border with negative size detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_right.m_width >= 0.0f,
		"[BuildingBlocks] %s - Right side Border with negative size detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_bottom.m_width >= 0.0f,
		"[BuildingBlocks] %s - Bottom Border with negative size detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_left.m_width >= 0.0f,
		"[BuildingBlocks] %s - Left side Border with negative size detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_topLeftRadius.m_radius.m_value >= 0.0f,
		"[BuildingBlocks] %s - Top Left Border with negative radius detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_topRightRadius.m_radius.m_value >= 0.0f,
		"[BuildingBlocks] %s - Top Right Border with negative radius detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_bottomRightRadius.m_radius.m_value >= 0.0f,
		"[BuildingBlocks] %s - Bottom Right Border with negative radius detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());
	CRY_DATA_ASSERT_MESSAGE(
		Development_GetAssetName(),
		EDevTeam::UI,
		m_rDef->m_border.m_bottomLeftRadius.m_radius.m_value >= 0.0f,
		"[BuildingBlocks] %s - Bottom Left side Border with negative radius detected, please correct this in this assets record.",
		m_rDef->m_name.c_str());

	if (m_rDef->m_border.m_top.m_width > 0.0f
		|| m_rDef->m_border.m_right.m_width > 0.0f
		|| m_rDef->m_border.m_bottom.m_width > 0.0f
		|| m_rDef->m_border.m_left.m_width > 0.0f
		|| m_rDef->m_border.m_topLeftRadius.m_radius.m_value > 0.0f
		|| m_rDef->m_border.m_topRightRadius.m_radius.m_value > 0.0f
		|| m_rDef->m_border.m_bottomRightRadius.m_radius.m_value > 0.0f
		|| m_rDef->m_border.m_bottomLeftRadius.m_radius.m_value > 0.0f
		|| m_rDef->m_border.m_topLeftRadius.m_chamfer
		|| m_rDef->m_border.m_topRightRadius.m_chamfer
		|| m_rDef->m_border.m_bottomRightRadius.m_chamfer
		|| m_rDef->m_border.m_bottomLeftRadius.m_chamfer)
	{
		AddPolicy(m_rDef->m_border.CreatePolicy(*this, *m_pEnvironment));
		SetDirty(0x1000ULL, false);
	}

	if (!m_rDef->m_interactions.HasDefaultFieldSettings() || m_rDef->m_contextMenuPolicy)
	{
		AddPolicy(m_rDef->m_interactions.CreatePolicy(*this, *m_pEnvironment));
	}
	if (!m_rDef->m_margin.IsAllZero())
	{
		QueryOrCreatePolicy<CBuildingBlocks_MarginPolicy>();
	}
	if (!m_rDef->m_overflow.HasDefaultFieldSettings())
	{
		QueryOrCreatePolicy<CBuildingBlocks_OverflowPolicy>();
	}
	if (!m_rDef->m_primitiveSettings.HasDefaultFieldSettings())
	{
		AddPolicy(m_rDef->m_primitiveSettings.CreatePolicy(*this, *m_pEnvironment));
	}
	if (!m_rDef->m_padding.IsAllZero())
	{
		QueryOrCreatePolicy<CBuildingBlocks_PaddingPolicy>();
	}
	if (m_rDef->m_radialTransform.m_transformMultiplier != 0.0f)
	{
		AddPolicy(m_rDef->m_radialTransform.CreatePolicy(*this, *m_pEnvironment));
	}
	if (m_rDef->m_segmentedFill.m_enable)
	{
		AddPolicy(m_rDef->m_segmentedFill.CreatePolicy(*this, *m_pEnvironment));
	}
	if (m_rDef->m_background.m_enable)
	{
		AddPolicy(m_rDef->m_background.CreatePolicy(*this, *m_pEnvironment));
	}
	if (!m_rDef->m_svgFill.m_svgPath.empty())
	{
		QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>();
	}
	if (m_rDef->m_calloutSettings && !m_rDef->m_calloutSettings->m_activationVariableURL.empty())
	{
		SetBoolFlag(eCalloutSettingsValid, true);
		AddAsListener(
			CryStringT<char>(m_rDef->m_calloutSettings->m_activationVariableURL.c_str()),
			m_calloutHighlightActivationVariableURL,
			m_pEnvironment->GetVariableService());
	}

	EvaluatePerformCursorOver(true);
	OnPostInitialize();

	if (HasBoolFlag(eExclusivelySelected))
	{
		const CBindingsURL& rExclusiveSelectionURL = GetProxyEnvironment()->GetExclusiveSelectionURL();
		if (rExclusiveSelectionURL.IsValid())
		{
			SetSelected(GetReferenceURL().GetVariableID() == rExclusiveSelectionURL.GetVariableID());
		}
	}
}

void CBuildingBlocks_SceneNode::SetEnvironment(IBuildingBlocksCanvasEnvironment* pEnvironment)
{
	if (pEnvironment != m_pEnvironment)
	{
		for (eastl::pair<uint32, IBuildingBlocksPolicyBase*>& rEntry : m_policies)
		{
			rEntry.second->UpdateEnvironment(pEnvironment);
		}
		m_pEnvironment = pEnvironment;
	}
}

bool CBuildingBlocks_SceneNode::DoesSupportCursor() const
{
	return m_pPickableObject == nullptr;
}

bool CBuildingBlocks_SceneNode::GetRequiresPickable() const
{
	if (GetProxyEnvironment()->GetPrimitiveService() != nullptr)
	{
		const EBuildingBlocks_RendererType::Enum rendererType = GetRendererType();
		if (rendererType != static_cast<EBuildingBlocks_RendererType::Enum>(0))
		{
			return ((RendererBit(rendererType) >> 4) & (GetSupportedRenderers() >> 4) & 1u) != 0;
		}
	}
	return false;
}

bool CBuildingBlocks_SceneNode::ShouldCreate2DRenderer() const
{
	if (m_rDef->m_rendererType == static_cast<EBuildingBlocks_RendererType::Enum>(4) && !m_rDef->m_previewSceneFlattened)
	{
		if (IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			return pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D;
		}
	}
	return false;
}

IPickableObject* CBuildingBlocks_SceneNode::CreatePickable()
{
	if (GetRequiresPickable())
	{
		return new CPickableObjectBuildingBlocksSceneNode(this);
	}
	return nullptr;
}

IBuildingBlocksRenderer* CBuildingBlocks_SceneNode::CreateRenderer()
{
	const EBuildingBlocks_RendererType::Enum rendererType = GetRendererType();
	if (rendererType != static_cast<EBuildingBlocks_RendererType::Enum>(0))
	{
		const uint8 supportedMask = RendererBit(rendererType) & GetSupportedRenderers();
		if ((supportedMask & 2u) != 0)
		{
			if (IEntityComponentUIEntityService* const pEntityService = GetProxyEnvironment()->GetEntityService())
			{
				return CreateEntityRenderer(*pEntityService);
			}
			CRY_DATA_ASSERT_MESSAGE(
				Development_GetAssetName(),
				EDevTeam::UI,
				false,
				"[BuildingBlocks] %s - Requested a Entity Renderer when no Entity Service exists",
				m_rDef->m_name.c_str());
		}
		if ((supportedMask & 4u) != 0 || ShouldCreate2DRenderer())
		{
			if (IBuildingBlocksFlashService* const pFlashService = GetProxyEnvironment()->GetFlashService())
			{
				return CreateFlashRenderer(*pFlashService);
			}
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s - Requested a Flash Renderer when no Flash Service exists in Canvas %s",
				m_rDef->m_name.c_str(),
				Development_GetAssetName());
		}
		if ((supportedMask & 0x10u) != 0)
		{
			if (IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = GetProxyEnvironment()->GetPrimitiveService())
			{
				return CreatePrimitiveRenderer(*pPrimitiveService);
			}
			CRY_DATA_ASSERT_MESSAGE(
				Development_GetAssetName(),
				EDevTeam::UI,
				false,
				"[BuildingBlocks] %s - Requested a Primitive Renderer when no Primitive Service exists",
				m_rDef->m_name.c_str());
		}
		if ((supportedMask & 8u) != 0)
		{
			if (IEntityComponentUIPaintRenderNode* const pPaintService = GetProxyEnvironment()->GetPaintService())
			{
				return CreatePaintRenderer(*pPaintService);
			}
			CRY_DATA_ASSERT_MESSAGE(
				Development_GetAssetName(),
				EDevTeam::UI,
				false,
				"[BuildingBlocks] %s - Requested a Paint Renderer when no Paint Service exists",
				m_rDef->m_name.c_str());
		}
	}
	return nullptr;
}

void CBuildingBlocks_SceneNode::CalculateIsActive()
{
	if (GetField(EBuildingBlocksBooleanField::IsActive))
	{
		for (CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
		{
			if (!pParent->HasBoolFlag(eCalculatedIsActive))
			{
				return;
			}
		}

		SetBoolFlag(eCalculatedIsActive, true);
		SetDirty(2ULL, false);

		ForEachChild(
			[](CBuildingBlocks_SceneNode* pChild) -> bool
			{
				if (pChild->m_parentNode->HasBoolFlag(eCalculatedIsActive)
					&& !pChild->HasBoolFlag(eCalculatedIsActive)
					&& pChild->GetField(EBuildingBlocksBooleanField::IsActive))
				{
					pChild->SetBoolFlag(eCalculatedIsActive, true);
					pChild->SetDirty(2ULL, false);
				}
				return true;
			},
			true);
	}
	else if (HasBoolFlag(eCalculatedIsActive))
	{
		const CigFunction<bool(CBuildingBlocks_SceneNode*)> fnDisableNode =
			[](CBuildingBlocks_SceneNode* pNode) -> bool
			{
				if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = pNode->QueryPolicy<CBuildingBlocks_TooltipPolicy>())
				{
					pTooltipPolicy->TerminateActiveTooltip();
				}
				pNode->DeactivateRenderer();
				pNode->SetBoolFlag(eCalculatedIsActive, false);
				pNode->DisableUpdatePhase(ESceneNodeProcessPhaseId::Update);
				pNode->DisableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
				return true;
			};

		fnDisableNode(this);
		ForEachChild(fnDisableNode, true);
	}
}

void CBuildingBlocks_SceneNode::AddPolicy(IBuildingBlocksPolicyBase* pPolicy)
{
	if (pPolicy != nullptr)
	{
		m_policies[pPolicy->GetType()] = pPolicy;
		RequestProcessPreparePhase(0x20u);
	}
}

void CBuildingBlocks_SceneNode::StaticInitialize()
{
	SStaticFieldUpdaterSettings settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localIsActive));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 1;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::IsActive] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localAffectsLayout));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eForceReflowParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::AffectsLayout] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localAffectsAutosize));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eAutosizeParent | eForceReflowParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::AffectsAutosize] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localEnableMinWidth));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableMinWidth] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localEnableMinHeight));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableMinHeight] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localEnableMaxWidth));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableMaxWidth] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localEnableMaxHeight));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableMaxHeight] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localRadialTransformChildInheritRotation));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::InheritRadialRotation] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localRadialTransformChildInheritShapeWarp));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::InheritRadialShapeWarp] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localRadialTransformChildMaintainGapLength));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::MaintainGapLength] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPrimitiveIsGrouped));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::PrimitiveIsGrouped] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localIncludeInGroundingEffects));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::IncludeInGroundingEffects] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localWidthBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 16;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::WidthBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localHeightBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 16;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::HeightBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localDepthBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 16;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::DepthBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMinWidthBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::MinWidthBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMinHeightBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::MinHeightBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMaxWidthBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::MaxWidthBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMaxHeightBehavior));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::MaxHeightBehavior] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localLayoutPolicy));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 3;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::LayoutPolicy] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localScrollPolicy));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 4;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::ScrollPolicy] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localDropTargetPolicy));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 5;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::DropTargetPolicy] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localDraggablePolicy));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 6;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::DraggablePolicy] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_focusIndex));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 7;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::FocusIndex] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPositionX));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eAutosizeParent | eReflowParentIfParentWidthAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PosX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPositionY));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eAutosizeParent | eReflowParentIfParentHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PosY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPositionZ));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PosZ] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPositionOffsetX));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eAutosizeParent | eReflowParentIfParentWidthAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PosXOffset] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPositionOffsetY));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eAutosizeParent | eReflowParentIfParentHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PosYOffset] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPositionOffsetZ));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PosZOffset] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localOrientationX));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = eDegToRad;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OrientationX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localOrientationY));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = eDegToRad;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OrientationY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localOrientationZ));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = eDegToRad;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OrientationZ] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localOrientationOffsetX));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = eDegToRad;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OrientationXOffset] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localOrientationOffsetY));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = eDegToRad;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OrientationYOffset] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localOrientationOffsetZ));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = eDegToRad;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OrientationZOffset] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localScaleX));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ScaleX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localScaleY));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ScaleY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localScaleZ));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ScaleZ] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localAlpha));
	settings.m_recursiveDirtyFlags = 1;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::Alpha] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localWidth));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eDirtyTransformRecursiveIfWidthNotAuto | eLayoutParent | eAutosizeParent | eReflowParentIfWidthNotAuto | eReflowSelfIfWidthNotAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SizeX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localHeight));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eDirtyTransformRecursiveIfHeightNotAuto | eLayoutParent | eAutosizeParent | eReflowParentIfHeightNotAuto | eReflowSelfIfHeightNotAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SizeY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localDepth));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SizeZ] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMinWidth));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MinSizeX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMinHeight));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MinSizeY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMaxWidth));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MaxSizeX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localMaxHeight));
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MaxSizeY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPivotX));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PivotX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPivotY));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PivotY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPivotZ));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PivotZ] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localAnchorX));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AnchorX] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localAnchorY));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AnchorY] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localAnchorZ));
	settings.m_recursiveDirtyFlags = 4;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AnchorZ] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localPrimitiveMaterialPath));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 16640;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::PrimitiveMaterialPath] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localInteractionsOnLeftClickTriggerURL0));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::InteractionsOnLeftClickTriggerURL0] = settings;

	settings.m_memberOffset = static_cast<int64>(offsetof(CBuildingBlocks_SceneNode, m_localInteractionsOnLeftClickTriggerURL1));
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = 0xFFFFFFFFu;
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::InteractionsOnLeftClickTriggerURL1] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableSegmentedFill] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableSegmentedBarFill] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SegmentSizeBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SegmentSpacingSizeBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SegmentAngle] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SegmentSize] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SegmentSpacingSize] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SegmentXOffset] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::SegmentColor] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SolidFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableBackground] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SolidFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BackgroundColor] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SolidFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BackgroundColorTopLeft] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SolidFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BackgroundColorTopRight] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SolidFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BackgroundColorBottomLeft] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SolidFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BackgroundColorBottomRight] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceTop] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceRight] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceBottom] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceLeft] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::SvgPath] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 64;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::RenderShape] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::SvgFlipHorizontal] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::SvgFlipVertical] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableColorOverlay] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableNineSliceRect] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SvgScalingBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgContainPositionX] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgContainPositionY] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgPlayhead] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 64;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StrokeExtent] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceScale] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::FillColor] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 128;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_SvgFillPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 9;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[static_cast<EBuildingBlocksBooleanField::Enum>(47)] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 10;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::Disabled] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 11;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::Selected] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 8;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::PropagateInteractionStates] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 12;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::InheritHoverState] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 13;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::InheritDownState] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 14;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::InheritSelectedState] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 15;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::InheritDisabledState] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_InteractionPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::HitDetectionOffset] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_MarginPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MarginTop] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_MarginPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MarginRight] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_MarginPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MarginBottom] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_MarginPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MarginLeft] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_MarginPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MarginFront] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_MarginPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MarginBack] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 2;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_OverflowPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::FadeXAxis] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 2;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_OverflowPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::FadeYAxis] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 2;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_OverflowPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::FadeZAxis] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 2;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_OverflowPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OverflowWidthFadeThreshold] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 2;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_OverflowPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OverflowHeightFadeThreshold] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 2;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_OverflowPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::OverflowDepthFadeThreshold] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PaddingPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PaddingTop] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfWidthAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PaddingPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PaddingRight] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PaddingPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PaddingBottom] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfWidthAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PaddingPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PaddingLeft] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PaddingPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PaddingFront] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfWidthAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PaddingPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PaddingBack] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0x20000;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PrimitivePolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::UStart] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0x20000;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PrimitivePolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::VStart] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0x20000;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PrimitivePolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::USize] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0x20000;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PrimitivePolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::VSize] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0x40000;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_PrimitivePolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::PrimitiveInterferenceEffect] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_RadialTransformPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::MouseTestRadialShape] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 268;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_RadialTransformPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::CurvatureAxis] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 256;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_RadialTransformPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::RadialPolyResolution] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 260;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_RadialTransformPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::RadialTransformMultiplier] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 260;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_RadialTransformPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ConicSlantFactor] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 18;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_TooltipPolicy>();
	s_kLocalizationFieldUpdaterSettings[EBuildingBlocksLocalizationField::TooltipText] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_StackContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::StackDirection] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_StackContainerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StackSpacing] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 17;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_LayoutItemCommonPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::LayoutDisplayOrder] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_LayoutItemCommonPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LayoutTransitionDelay] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_LayoutItemCommonPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LayoutTransitionDuration] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 306;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_GridPackContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::GridPackDirection] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 306;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_GridPackContainerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GridPackGutter] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexItemPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::FlexGrowProportion] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexItemPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::FlexShrinkProportion] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::FlexDirection] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::FlexWrap] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::FlexAxisJustification] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::FlexCrossAxisJustification] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 435;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::FlexItemAlignment] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 177;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::FlexColumnSpacing] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 1024;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 306;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_FlexContainerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::FlexRowSpacing] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_DropTargetItemPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::CenterDragProxyOnCursor] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableTopLeftBorderChamfer] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableTopRightBorderChamfer] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableBottomRightBorderChamfer] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableBottomLeftBorderChamfer] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::BorderTopLeftRadiusBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::BorderTopRightRadiusBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::BorderBottomRightRadiusBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::BorderBottomLeftRadiusBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderTopWidth] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderRightWidth] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderBottomWidth] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 12;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = eLayoutParent | eAutosizeParent | eReflowParentIfHeightAuto;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderLeftWidth] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderTopLeftRadius] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderTopRightRadius] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderBottomRightRadius] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 4352;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::BorderBottomLeftRadius] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BorderColorLeft] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BorderColorRight] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BorderColorTop] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 256;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_BorderPolicy>();
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::BorderColorBottom] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::ScrollBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::ScrollDirection] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::ScrollEasingType] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ScrollPixelIncrement] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ScrollEasingTime] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::AutoScroll] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::AutoScrollBehavior] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AutoScrollSpeed] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AutoScrollStartPause] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AutoScrollEndPause] = settings;

	settings.m_memberOffset = -1;
	settings.m_recursiveDirtyFlags = 0;
	settings.m_localDirtyFlags = 0;
	settings.m_processPreparePhaseFlags = 0;
	settings.m_postUpdateFuncId = 0;
	settings.m_postUpdateCommandFlags = 0;
	settings.m_preTransformFlags = 0;
	settings.m_policyType = GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::AutoScrollFadeSpeed] = settings;
}

void CBuildingBlocks_SceneNode::OnCallFunction(uint8 functionID)
{
	switch (functionID)
	{
	case 1:
	{
		CalculateIsActive();
		return;
	}
	case 2:
	{
		CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = QueryPolicy<CBuildingBlocks_OverflowPolicy>();
		if (pOverflowPolicy != nullptr)
		{
			const EBuildingBlocks_OverflowBehavior::Enum overflowBehavior = pOverflowPolicy->GetOverflowBehavior();
			if (overflowBehavior == static_cast<EBuildingBlocks_OverflowBehavior::Enum>(1)
				|| overflowBehavior == static_cast<EBuildingBlocks_OverflowBehavior::Enum>(3))
			{
				for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
				{
					pChild->SetDirty(4ULL, true);
				}
			}
		}
		return;
	}
	case 3:
	{
		switch (GetLayoutPolicyAsEnum())
		{
		case static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(1):
			QueryOrCreatePolicy<CBuildingBlocks_FlexContainerPolicy>();
			break;
		case static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(2):
			QueryOrCreatePolicy<CBuildingBlocks_GridPackContainerPolicy>();
			break;
		case static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(3):
			QueryOrCreatePolicy<CBuildingBlocks_SpacerContainerPolicy>();
			break;
		case static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(4):
			QueryOrCreatePolicy<CBuildingBlocks_StackContainerPolicy>();
			break;
		default:
			break;
		}
		return;
	}
	case 4:
	{
		const EBuildingBlocks_ScrollPolicyType::Enum scrollPolicy = GetScrollPolicyAsEnum();
		if (scrollPolicy == static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(0))
		{
			SetBoolFlag(eScroll, false);
		}
		else if (scrollPolicy == static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(1))
		{
			QueryOrCreatePolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>();
		}
		return;
	}
	case 5:
	{
		if (GetDropTargetPolicyAsEnum() == static_cast<EBuildingBlocks_DropTargetPolicyType::Enum>(1))
		{
			QueryOrCreatePolicy<CBuildingBlocks_DropTargetPolicy>();
		}
		return;
	}
	case 6:
	{
		if (GetDraggablePolicyAsEnum() == static_cast<EBuildingBlocks_DraggablePolicyType::Enum>(1))
		{
			QueryOrCreatePolicy<CBuildingBlocks_DropTargetItemPolicy>();
		}
		return;
	}
	case 7:
	{
		m_pEnvironment->RemoveNodeFromFocusChain(*this);
		if (static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) != 0xFFFFu)
		{
			ObtainInputEventObject();
			m_pEnvironment->AddNodeToFocusChain(*this);
		}
		return;
	}
	case 8:
	{
		if (GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
		{
			PropagateAllInteractionStates(nullptr);
		}
		else
		{
			for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
			{
				pChild->ResetAllInteractionStates();
			}
		}
		return;
	}
	case 9:
	{
		EvaluatePerformCursorOver(false);
		if (GetRequiresPickable())
		{
			SetDirty(0x100ULL, false);
		}
		return;
	}
	case 10:
	{
		const bool bDisabled = GetField(EBuildingBlocksBooleanField::Disabled);
		UpdateBooleanField(EBuildingBlocksBooleanField::Disabled, bDisabled);
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(EBuildingBlocksBooleanField::Disabled), static_cast<EFieldModifyReason::Enum>(1));
		EvaluatePerformCursorOver(false);
		const STag disabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
		if (bDisabled)
		{
			AddTag(disabledTag);
			if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
			{
				pTooltipPolicy->SetCursorOver(false);
			}
		}
		else
		{
			RemoveTag(disabledTag);
		}
		if (GetRequiresPickable())
		{
			SetDirty(0x100ULL, false);
		}
		return;
	}
	case 11:
	{
		SetSelected(GetField(EBuildingBlocksBooleanField::Selected));
		return;
	}
	case 12:
	{
		if (GetField(EBuildingBlocksBooleanField::InheritHoverState))
		{
			if (m_parentNode != nullptr)
			{
				m_parentNode->PropagateInteractionState(Hover, this);
			}
			return;
		}
		const STag hoverTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
		const bool hasHoverTag = HasBoolFlag(eTagsChanged)
			? (!m_removedTags.HasTag(hoverTag) && (m_styleTagList.HasTag(hoverTag) || m_addedTags.HasTag(hoverTag)))
			: m_styleTagList.HasTag(hoverTag);
		if (hasHoverTag && !HasBoolFlag(eCursorOver))
		{
			RemoveTag(hoverTag);
			PropagateInteractionState(Hover, nullptr);
		}
		return;
	}
	case 13:
	{
		if (GetField(EBuildingBlocksBooleanField::InheritDownState))
		{
			if (m_parentNode != nullptr)
			{
				m_parentNode->PropagateInteractionState(Down, this);
			}
			return;
		}
		const STag downTag = gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb");
		const bool hasDownTag = HasBoolFlag(eTagsChanged)
			? (!m_removedTags.HasTag(downTag) && (m_styleTagList.HasTag(downTag) || m_addedTags.HasTag(downTag)))
			: m_styleTagList.HasTag(downTag);
		if (hasDownTag)
		{
			RemoveTag(downTag);
			PropagateInteractionState(Down, nullptr);
		}
		return;
	}
	case 14:
	{
		if (GetField(EBuildingBlocksBooleanField::InheritSelectedState))
		{
			if (m_parentNode == nullptr || !m_parentNode->GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
			{
				return;
			}
			const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
			if (!selectedTag.IsValid())
			{
				return;
			}
			const bool parentSelected = m_parentNode->HasBoolFlag(eTagsChanged)
				? (!m_parentNode->m_removedTags.HasTag(selectedTag) && (m_parentNode->m_styleTagList.HasTag(selectedTag) || m_parentNode->m_addedTags.HasTag(selectedTag)))
				: m_parentNode->m_styleTagList.HasTag(selectedTag);
			if (!GetField(EBuildingBlocksBooleanField::InheritSelectedState))
			{
				return;
			}
			const bool selfSelected = HasBoolFlag(eTagsChanged)
				? (!m_removedTags.HasTag(selectedTag) && (m_styleTagList.HasTag(selectedTag) || m_addedTags.HasTag(selectedTag)))
				: m_styleTagList.HasTag(selectedTag);
			if (parentSelected)
			{
				if (!selfSelected)
				{
					AddTag(selectedTag);
				}
			}
			else if (selfSelected && !GetField(EBuildingBlocksBooleanField::Selected))
			{
				RemoveTag(selectedTag);
			}
			PropagateInteractionState(Selected, nullptr);
			return;
		}

		const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
		const bool selfHasSelected = HasBoolFlag(eTagsChanged)
			? (!m_removedTags.HasTag(selectedTag) && (m_styleTagList.HasTag(selectedTag) || m_addedTags.HasTag(selectedTag)))
			: m_styleTagList.HasTag(selectedTag);
		if (!selfHasSelected || GetField(EBuildingBlocksBooleanField::Selected))
		{
			return;
		}
		RemoveTag(selectedTag);
		if (!GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
		{
			return;
		}
		const STag propSelectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
		if (!propSelectedTag.IsValid())
		{
			return;
		}
		const bool propagateSelected = HasBoolFlag(eTagsChanged)
			? (!m_removedTags.HasTag(propSelectedTag) && (m_styleTagList.HasTag(propSelectedTag) || m_addedTags.HasTag(propSelectedTag)))
			: m_styleTagList.HasTag(propSelectedTag);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (!pChild->GetField(EBuildingBlocksBooleanField::InheritSelectedState))
			{
				continue;
			}
			const bool childHasSelected = pChild->HasBoolFlag(eTagsChanged)
				? (!pChild->m_removedTags.HasTag(propSelectedTag) && (pChild->m_styleTagList.HasTag(propSelectedTag) || pChild->m_addedTags.HasTag(propSelectedTag)))
				: pChild->m_styleTagList.HasTag(propSelectedTag);
			if (propagateSelected)
			{
				if (!childHasSelected)
				{
					pChild->AddTag(propSelectedTag);
				}
			}
			else if (childHasSelected && !pChild->GetField(EBuildingBlocksBooleanField::Selected))
			{
				pChild->RemoveTag(propSelectedTag);
			}
			pChild->PropagateInteractionState(Selected, nullptr);
		}
		return;
	}
	case 15:
	{
		if (GetField(EBuildingBlocksBooleanField::InheritDisabledState))
		{
			if (m_parentNode == nullptr || !m_parentNode->GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
			{
				return;
			}
			const STag disabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
			if (!disabledTag.IsValid())
			{
				return;
			}
			const bool parentDisabled = m_parentNode->HasBoolFlag(eTagsChanged)
				? (!m_parentNode->m_removedTags.HasTag(disabledTag) && (m_parentNode->m_styleTagList.HasTag(disabledTag) || m_parentNode->m_addedTags.HasTag(disabledTag)))
				: m_parentNode->m_styleTagList.HasTag(disabledTag);
			if (!GetField(EBuildingBlocksBooleanField::InheritDisabledState))
			{
				return;
			}
			const bool selfDisabled = HasBoolFlag(eTagsChanged)
				? (!m_removedTags.HasTag(disabledTag) && (m_styleTagList.HasTag(disabledTag) || m_addedTags.HasTag(disabledTag)))
				: m_styleTagList.HasTag(disabledTag);
			if (parentDisabled)
			{
				if (!selfDisabled)
				{
					AddTag(disabledTag);
				}
			}
			else if (selfDisabled && !GetField(EBuildingBlocksBooleanField::Disabled))
			{
				RemoveTag(disabledTag);
			}
			PropagateInteractionState(Disabled, nullptr);
			return;
		}

		const STag disabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
		const bool selfHasDisabled = HasBoolFlag(eTagsChanged)
			? (!m_removedTags.HasTag(disabledTag) && (m_styleTagList.HasTag(disabledTag) || m_addedTags.HasTag(disabledTag)))
			: m_styleTagList.HasTag(disabledTag);
		if (!selfHasDisabled || GetField(EBuildingBlocksBooleanField::Disabled))
		{
			return;
		}
		RemoveTag(disabledTag);
		if (!GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
		{
			return;
		}
		const STag propDisabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
		if (!propDisabledTag.IsValid())
		{
			return;
		}
		const bool propagateDisabled = HasBoolFlag(eTagsChanged)
			? (!m_removedTags.HasTag(propDisabledTag) && (m_styleTagList.HasTag(propDisabledTag) || m_addedTags.HasTag(propDisabledTag)))
			: m_styleTagList.HasTag(propDisabledTag);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (!pChild->GetField(EBuildingBlocksBooleanField::InheritDisabledState))
			{
				continue;
			}
			const bool childHasDisabled = pChild->HasBoolFlag(eTagsChanged)
				? (!pChild->m_removedTags.HasTag(propDisabledTag) && (pChild->m_styleTagList.HasTag(propDisabledTag) || pChild->m_addedTags.HasTag(propDisabledTag)))
				: pChild->m_styleTagList.HasTag(propDisabledTag);
			if (propagateDisabled)
			{
				if (!childHasDisabled)
				{
					pChild->AddTag(propDisabledTag);
				}
			}
			else if (childHasDisabled && !pChild->GetField(EBuildingBlocksBooleanField::Disabled))
			{
				pChild->RemoveTag(propDisabledTag);
			}
			pChild->PropagateInteractionState(Disabled, nullptr);
		}
		return;
	}
	case 16:
	{
		return;
	}
	case 17:
	{
		if (CBuildingBlocks_LayoutItemCommonPolicy* const pLayoutItemPolicy = QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>())
		{
			pLayoutItemPolicy->OrderChanged(GetField(EBuildingBlocksIntegerField::LayoutDisplayOrder));
		}
		return;
	}
	case 18:
	{
		if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
		{
			pTooltipPolicy->UpdateTooltipLabel();
		}
		return;
	}
	default:
	{
		CRY_ASSERT_MESSAGE(
			false,
			"[BuildingBlocks] %s : Unhandled function ID: %u for '%s'",
			"CBuildingBlocks_SceneNode::OnCallFunction",
			static_cast<uint32>(functionID),
			m_rDef->m_name.c_str());
		return;
	}
	}
}

void CBuildingBlocks_SceneNode::DestroyOperations()
{
	m_fieldModifiers.clear();
	m_operations.clear();
}

CBuildingBlocks_SceneNode::~CBuildingBlocks_SceneNode()
{
	if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_ConstructDestruct)
	{
		const char* const pNamespaceDebug = m_namespaceURL.IsValid() ? m_namespaceURL.GetDebugString() : "<root>";
		const CryStackStringT<char, 512> longName = m_rDef->BuildLongName();
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[BuildingBlocks] - '%s' @ '%s'", longName.c_str(), pNamespaceDebug);
	}

	DisableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
	DisableUpdatePhase(ESceneNodeProcessPhaseId::Conclude);

	if (g_pCIGUICVars->ui_buildingBlocks.cullingFlags == 0 || m_pEnvironment->IsSceneNodeRegistered(*this))
	{
		m_pEnvironment->UnregisterSceneNode(*this);
	}

	if (HasBoolFlag(eCalloutSettingsValid))
	{
		if (IBuildingBlocksHighlightEnvironment* const pHighlightEnv = m_pEnvironment->GetHighlightEnvironment())
		{
			pHighlightEnv->ResetInitialCalloutNode(this);
		}
	}

	m_pEnvironment->GetJobManager()->CancelOwnedJobs(this);
	m_pEnvironment->GetRootEnvironment()->GetJobManager()->CancelOwnedJobs(this);

	if (!m_pulledVariables.empty())
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			for (const CBindingsURL& rPulledVar : m_pulledVariables)
			{
				pVariableService->RemovePulledVariable(rPulledVar);
			}
		}
	}

	DestroyOperations();

	const uint64 policyDestroyStartTicks = __rdtsc();
	for (eastl::pair<uint32, IBuildingBlocksPolicyBase*>& rEntry : m_policies)
	{
		delete rEntry.second;
		rEntry.second = nullptr;
	}
	s_tlsPolicyDestroyTicks += __rdtsc() - policyDestroyStartTicks;

	if (m_inputEventObject != nullptr)
	{
		m_inputEventObject->SetParent(nullptr);
	}

	if (HasBoolFlag(eFocused))
	{
		g_pCIGUI->GetInputFocusManager()->GetRootPickableObject()->RemoveNavigable();
	}

	if (static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) != 0xFFFFu)
	{
		m_pEnvironment->RemoveNodeFromFocusChain(*this);
	}

	UnregisterRenderer();
	SAFE_DELETE(m_pRenderer);

	m_prevSiblingNode = reinterpret_cast<CBuildingBlocks_SceneNode*>(-1);
	m_siblingNode = reinterpret_cast<CBuildingBlocks_SceneNode*>(-1);
	m_lastChildNode = reinterpret_cast<CBuildingBlocks_SceneNode*>(-1);
	m_childNode = reinterpret_cast<CBuildingBlocks_SceneNode*>(-1);
	m_parentNode = reinterpret_cast<CBuildingBlocks_SceneNode*>(-1);

	if (m_timeToStopMovementAudio.GetValue() != 0)
	{
		TriggerMovementStopAudio();
	}

	if (m_inputEventObject != nullptr)
	{
		m_inputEventObject->SetParent(nullptr);
	}
}

void CBuildingBlocks_SceneNode::SetLocalPosition(const Vec3& rPosition)
{
	UpdateNumberField(EBuildingBlocksNumberField::PosX, rPosition.x);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(150 + EBuildingBlocksNumberField::PosX), static_cast<EFieldModifyReason::Enum>(1));
	UpdateNumberField(EBuildingBlocksNumberField::PosY, rPosition.y);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(150 + EBuildingBlocksNumberField::PosY), static_cast<EFieldModifyReason::Enum>(1));
	UpdateNumberField(EBuildingBlocksNumberField::PosZ, rPosition.z);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(150 + EBuildingBlocksNumberField::PosZ), static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_SceneNode::DeleteResources()
{
	const uint64 startTicks = __rdtsc();
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodeStorage;
	ForEachChild(
		[&nodeStorage](CBuildingBlocks_SceneNode* pChild) -> bool
		{
			nodeStorage.push_back(pChild);
			return true;
		},
		true);

	DeactivateRenderer();
	PreDelete();
	s_tlsDeleteResourcesTicks += __rdtsc() - startTicks;

	const IBuildingBlocksCanvasEnvironment::EStatus canvasStatus = m_pEnvironment->GetCanvasStatus();
	while (!nodeStorage.empty())
	{
		CBuildingBlocks_SceneNode* const pChildNode = nodeStorage.back();
		nodeStorage.pop_back();
		if (pChildNode != nullptr)
		{
			if (canvasStatus == static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1))
			{
				const uint64 setParentStartTicks = __rdtsc();
				pChildNode->SetParent(nullptr);
				s_tlsSetParentNullTicks += __rdtsc() - setParentStartTicks;
			}
			delete pChildNode;
			++s_tlsDeletedNodeCount;
		}
	}
}

void CBuildingBlocks_SceneNode::RegisterRenderer()
{
	if (!HasBoolFlag(eRendererRegistered))
	{
		if (m_pRenderer != nullptr)
		{
			m_pRenderer->Register();
		}
		SetBoolFlag(eRendererRegistered, true);
		if (g_pCIGUICVars->ui_buildingBlocks.cullingFlags == 0)
		{
			ActivateRenderer();
		}
	}
}

void CBuildingBlocks_SceneNode::UnregisterRenderer()
{
	CRY_ASSERT_MESSAGE(
		!HasBoolFlag(eRendererActivated),
		"[BuildingBlocks] %s : Renderer needs deactivating first for '%s'",
		"CBuildingBlocks_SceneNode::UnregisterRenderer",
		m_rDef->m_name.c_str());

	if (HasBoolFlag(eRendererRegistered))
	{
		if (m_pRenderer != nullptr)
		{
			m_pRenderer->Unregister();
		}
		SetBoolFlag(eRendererRegistered, false);
	}
}

void CBuildingBlocks_SceneNode::ActivateRenderer()
{
	if (!HasBoolFlag(eRendererActivated))
	{
		if (m_pRenderer != nullptr)
		{
			if (IBuildingBlocksPreviewScene* const pPreviewScene = GetPreviewScene())
			{
				m_pRenderer->Activate(*pPreviewScene);
				m_pEnvironment->DebugGUI_RendererActivated();
				if (!m_watchedURLs.empty())
				{
					if (IEntityComponentUIBindingsConsumer* const pConsumer = GetProxyEnvironment()->GetBindingsConsumer())
					{
						for (const CBindingsURL& rWatchedURL : m_watchedURLs)
						{
							pConsumer->AddVisualizedVariable(rWatchedURL);
						}

						for (CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
						{
							if (m_namespaceURL.m_variableID != pParent->m_namespaceURL.m_variableID)
							{
								break;
							}
							if (pParent->m_containerURL.IsValid())
							{
								pConsumer->AddVisualizedIndex(pParent->m_containerURL, pParent->m_elementIndex);
								break;
							}
						}
					}
				}
			}
			else
			{
				CRY_ASSERT_MESSAGE(
					false,
					"[BuildingBlocks] %s : Renderer failed to Activate for '%s'",
					"CBuildingBlocks_SceneNode::ActivateRenderer",
					m_rDef->m_name.c_str());
				SAFE_DELETE(m_pRenderer);
			}
		}

		SetBoolFlag(eRendererActivated, true);
		OnRendererActivated();
	}
}

void CBuildingBlocks_SceneNode::DeactivateRenderer()
{
	if (HasBoolFlag(eRendererActivated))
	{
		if (m_pRenderer != nullptr)
		{
			m_pRenderer->Deactivate();
			m_pEnvironment->DebugGUI_RendererDeactivated();
			RemoveWatchedVariables();
		}
		OnRendererDeactivated();
		SetBoolFlag(eRendererActivated, false);
	}
}

void CBuildingBlocks_SceneNode::Kill()
{
	DisableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
	DisableUpdatePhase(ESceneNodeProcessPhaseId::Update);
	DisableUpdatePhase(ESceneNodeProcessPhaseId::Conclude);

	m_pEnvironment->UnregisterSceneNode(*this);

	if (HasBoolFlag(eCalloutSettingsValid))
	{
		if (IBuildingBlocksHighlightEnvironment* const pHighlightEnv = m_pEnvironment->GetHighlightEnvironment())
		{
			pHighlightEnv->ResetInitialCalloutNode(this);
		}
	}

	m_pEnvironment->GetJobManager()->CancelOwnedJobs(this);
	m_pEnvironment->GetRootEnvironment()->GetJobManager()->CancelOwnedJobs(this);

	if (!m_pulledVariables.empty())
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->RemoveVariableListener(m_calloutHighlightActivationVariableURL, this, true);
			for (const CBindingsURL& rPulledVar : m_pulledVariables)
			{
				pVariableService->RemovePulledVariable(rPulledVar);
			}
		}
	}

	if (!m_dynamicStartTimeListeners.empty())
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			for (const SDynamicStartTimeListener& rListener : m_dynamicStartTimeListeners)
			{
				pVariableService->RemoveVariableListener(rListener.m_dynamicStartTimeURL, this, true);
			}
		}
	}

	if (static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) != 0xFFFFu)
	{
		m_pEnvironment->RemoveNodeFromFocusChain(*this);
	}

	DeactivateRenderer();
	UnregisterRenderer();

	if (m_timeToStopMovementAudio.GetValue() != 0)
	{
		TriggerMovementStopAudio();
	}
	m_timeToStopMovementAudio.SetValue(0);

	OnKilled();
}

void CBuildingBlocks_SceneNode::Revive()
{
	ResetAllFields();

	m_calculatedSize.x = m_rDef->m_sizing.m_width.m_value;
	m_calculatedSize.y = m_rDef->m_sizing.m_height.m_value;
	m_calculatedSize.z = m_rDef->m_sizing.m_depth.m_value;
	m_prevCalculatedSize = m_calculatedSize;
	m_contentSize = m_calculatedSize;

	if (const SBuildingBlocks_FlashRendererPolicyDef* const pFlashPolicy = QueryRendererPolicy<SBuildingBlocks_FlashRendererPolicyDef>())
	{
		SetBoolFlag(eFlashRenderThreadUpdate, pFlashPolicy->m_useFlashRenderThreadUpdate);
	}

	SetBoolFlag(eAllowCulling, m_rDef->m_cullingLevel != 0);
	m_styleConditionInterests = 0xFFu;

	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		for (const CBindingsURL& rPulledVar : m_pulledVariables)
		{
			pVariableService->AddPulledVariable(rPulledVar);
		}
	}

	for (const DataCoreRecordRef<SDCTag>& rTagRef : m_rDef->m_styleTags)
	{
		if (const SDCTag* const pTagStruct = rTagRef.GetRootStruct())
		{
			m_styleTagList.AddTag(pTagStruct->tag);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::Disabled))
	{
		const STag disabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
		m_styleTagList.AddTag(disabledTag);
	}
	if (GetField(EBuildingBlocksBooleanField::Selected))
	{
		const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
		m_styleTagList.AddTag(selectedTag);
	}

	m_pEnvironment->RegisterSceneNode(*this);
	EnableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
	EnableUpdatePhase(ESceneNodeProcessPhaseId::Update);

	if (m_rDef->m_animation.m_animationTimeline)
	{
		RestartAllAnimations();
	}

	if (!m_dynamicStartTimeListeners.empty())
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			for (const SDynamicStartTimeListener& rListener : m_dynamicStartTimeListeners)
			{
				pVariableService->AddVariableListener(rListener.m_dynamicStartTimeURL, this);
			}
		}
	}

	if (HasBoolFlag(eExclusivelySelected))
	{
		const CBindingsURL& rExclusiveSelectionURL = GetProxyEnvironment()->GetExclusiveSelectionURL();
		if (rExclusiveSelectionURL.IsValid())
		{
			const bool isSelected = GetReferenceURL().GetVariableID() == rExclusiveSelectionURL.GetVariableID();
			const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
			UpdateBooleanField(EBuildingBlocksBooleanField::Selected, isSelected);
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(EBuildingBlocksBooleanField::Selected), static_cast<EFieldModifyReason::Enum>(1));
			if (isSelected)
			{
				AddTag(selectedTag);
			}
			else
			{
				RemoveTag(selectedTag);
			}
			OnSetSelected(isSelected);
		}
	}

	EvaluatePerformCursorOver(true);
	OnRevived();
}

void CBuildingBlocks_SceneNode::SetNamespace(const CBindingsURL& rNamespaceURL, bool bIncludeChildren)
{
	m_namespaceURL = rNamespaceURL;
	OnSetNamespace(rNamespaceURL);
	if (bIncludeChildren)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->SetNamespace(rNamespaceURL, true);
		}
	}
}

void CBuildingBlocks_SceneNode::ClearNamespace(bool bIncludeChildren)
{
	RemoveWatchedVariables();
	m_watchedURLs.clear();
	DestroyOperations();
	OnClearNamespace();
	if (bIncludeChildren)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->ClearNamespace(true);
		}
	}
}

void CBuildingBlocks_SceneNode::ChangeNamespace(const CBindingsURL& rNamespaceURL)
{
	ClearNamespace(true);
	SetNamespace(rNamespaceURL, true);
}

void CBuildingBlocks_SceneNode::PrepareUpdate(bool bIncludeChildren)
{
	const uint64 prepareStartTicks = __rdtsc();
	m_debugGUI.m_preparePhaseTicks = prepareStartTicks;
	m_debugGUI.m_prepareFrameID = gEnv->_real_nMainFrameID;

	if (!HasBoolFlag(eRendererRegistered))
	{
		RegisterRenderer();
	}

	bool anyPolicyNeedsPrepare = false;
	for (eastl::pair<uint32, IBuildingBlocksPolicyBase*>& rEntry : m_policies)
	{
		anyPolicyNeedsPrepare |= rEntry.second->PrepareUpdate();
	}

	OnPrepareUpdatePreStyle();
	UpdateStyles();
	OnPrepareUpdatePostStyle(true);

	if (m_pRenderer != nullptr && HasBoolFlag(eRendererActivated))
	{
		m_pRenderer->PrepareUpdate();
	}

	m_processPrepareFlags &= 0x1Fu;
	if (anyPolicyNeedsPrepare)
	{
		m_processPrepareFlags |= 0x20u;
	}

	const bool needsStylePrepare = (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles != 0)
		? (HasBoolFlag(eHierarchyChanged) || m_styleConditionInterests != 0)
		: HasBoolFlag(eTagsChanged | eHierarchyChanged);
	if (needsStylePrepare)
	{
		m_processPrepareFlags |= 0x40u;
	}

	if (m_processPrepareFlags == 0)
	{
		DisableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
	}

	if (m_timeToStopMovementAudio.GetValue() != 0)
	{
		if (gEnv->pTimer->GetFrameStartTime() > m_timeToStopMovementAudio)
		{
			m_processPrepareFlags &= ~0x10u;
			if (m_processPrepareFlags == 0)
			{
				DisableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
			}
			m_timeToStopMovementAudio.SetValue(0);
			TriggerMovementStopAudio();
		}
	}

	m_debugGUI.m_preparePhaseTicks = __rdtsc() - m_debugGUI.m_preparePhaseTicks;

	if (bIncludeChildren)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->PrepareUpdate(bIncludeChildren);
		}
	}
}

void CBuildingBlocks_SceneNode::Update(bool bIncludeChildren)
{
	m_debugGUI.m_updatePhaseTicks = __rdtsc();
	UpdateImpl();
	m_debugGUI.m_updatePhaseTicks = __rdtsc() - m_debugGUI.m_updatePhaseTicks;

	if (bIncludeChildren)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->Update(bIncludeChildren);
		}
	}
}

void CBuildingBlocks_SceneNode::UpdateImpl()
{
	if (m_parentNode != nullptr)
	{
		if (m_dependencyID != 0 && m_parentNode->m_dependencyID >= m_dependencyID)
		{
			CRY_ASSERT_MESSAGE(
				false,
				"Node %s is has higher dependency than %s",
				m_rDef->m_name.c_str(),
				m_parentNode->m_rDef->m_name.c_str());
			return;
		}
		if (!m_parentNode->HasBoolFlag(ePerformedInitialUpdate))
		{
			CRY_ASSERT_MESSAGE(
				false,
				"Node %s is requesting an update when %s hasn't been updated",
				m_rDef->m_name.c_str(),
				m_parentNode->m_rDef->m_name.c_str());
			return;
		}
	}

	OnPreUpdate();
	CalculateSize();

	if (IsDirty(0x1000ULL))
	{
		if (CBuildingBlocks_BorderPolicy* const pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
		{
			pBorderPolicy->ValidateBorders();
		}
	}

	if (IsDirty(0x400ULL))
	{
		IBuildingBlocksLayoutPolicy* const pLayoutPolicy = GetLayoutPolicy();
		if (pLayoutPolicy != nullptr)
		{
			pLayoutPolicy->ProcessLayout(0);
		}
		if (GetScrollPolicyAsEnum() == static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(1))
		{
			if (IBuildingBlocksScrollPolicy* const pScrollPolicy = GetScrollPolicy())
			{
				if (pLayoutPolicy == nullptr)
				{
					for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
					{
						pChild->CalculateSize();
					}
				}
				pScrollPolicy->OnLayoutUpdated();
			}
		}
	}

	if (IsDirty(0x800ULL) && GetScrollPolicyAsEnum() == static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(1))
	{
		if (IBuildingBlocksScrollPolicy* const pScrollPolicy = GetScrollPolicy())
		{
			pScrollPolicy->UpdateScrollIndex();
		}
	}

	CalculateTransformTree();
	UpdateAlphaState();
	UpdateActiveState();

	if (IsDirty(4ULL))
	{
		STag newAspectTag = m_aspectRatioTag;
		if (const SBuildingBlocks_AspectRatioLibraryDef* const pAspectLib = m_rDef->m_aspectRatioLibrary.GetRootStruct())
		{
			newAspectTag = pAspectLib->GetTagForAspectRatio(m_calculatedSize.x, m_calculatedSize.y);
		}
		if (newAspectTag != m_aspectRatioTag)
		{
			RemoveTag(m_aspectRatioTag);
			m_aspectRatioTag = newAspectTag;
			AddTag(m_aspectRatioTag);
		}
	}

	if (m_pRenderer != nullptr)
	{
		if (HasBoolFlag(eRendererActivated))
		{
			m_pRenderer->Update();
		}
		else
		{
			m_reactivateDirtyFlags |= m_dirtyFlags;
		}
	}

	OnPostUpdate();

	const bool needsCullCheck = HasBoolFlag(ePreCulled)
		|| ((m_pRenderer != nullptr || m_rDef->UsesNodeCulling()) && IsDirty(0x4FULL));

	m_debugGUI.m_dirtyFlags = m_dirtyFlags;
	m_debugGUI.m_updateFrameID = gEnv->_real_nMainFrameID;
	m_dirtyFlags = 0;

	if (needsCullCheck && g_pCIGUICVars->ui_buildingBlocks.cullingFlags != 0)
	{
		SetCulled(ShouldBeCulled());
	}

	SetBoolFlag(ePerformedInitialUpdate, true);
}

void CBuildingBlocks_SceneNode::SetParent(CBuildingBlocks_SceneNode* pParent)
{
	if (pParent == m_parentNode)
	{
		return;
	}

	m_inlineStyles.clear();
	DeactivateRenderer();
	UnregisterRenderer();

	if (m_parentNode != nullptr)
	{
		ResetAllInteractionStates();
		if (m_parentNode->m_childNode == this)
		{
			m_parentNode->m_childNode = m_siblingNode;
			m_parentNode->m_lastChildNode = m_siblingNode;
			if (m_siblingNode != nullptr)
			{
				m_siblingNode->m_prevSiblingNode = nullptr;
			}
		}
		else
		{
			CBuildingBlocks_SceneNode* pPrev = m_parentNode->m_childNode;
			for (CBuildingBlocks_SceneNode* pIter = pPrev->m_siblingNode; pIter != this; pIter = pIter->m_siblingNode)
			{
				if (pIter == nullptr)
				{
					break;
				}
				pPrev = pIter;
			}
			if (pPrev->m_siblingNode == this)
			{
				pPrev->m_siblingNode = m_siblingNode;
				if (m_siblingNode != nullptr)
				{
					m_siblingNode->m_prevSiblingNode = pPrev;
				}
				else
				{
					m_parentNode->m_lastChildNode = pPrev;
				}
			}
		}
		if (GetField(EBuildingBlocksBooleanField::IsActive))
		{
			ReflowParent(true, true);
		}
	}

	m_parentNode = pParent;
	m_siblingNode = nullptr;
	m_prevSiblingNode = nullptr;

	if (pParent != nullptr)
	{
		pParent->m_lastChildNode = this;
		if (CBuildingBlocks_SceneNode* pTail = m_parentNode->m_childNode)
		{
			while (pTail->m_siblingNode != nullptr)
			{
				pTail = pTail->m_siblingNode;
			}
			pTail->m_siblingNode = this;
			m_prevSiblingNode = pTail;
		}
		else
		{
			m_parentNode->m_childNode = this;
		}

		if (GetField(EBuildingBlocksBooleanField::IsActive))
		{
			ReflowParent(true, true);
		}

		m_parentNode->PropagateAllInteractionStates(this);

		if (!m_parentNode->m_inlineStyles.empty())
		{
			m_inlineStyles.reserve(m_parentNode->m_inlineStyles.size() + (m_rDef->m_inlineStyles.empty() ? 0 : 1));
			for (const DataCoreArray<SBuildingBlocks_StyleEntryDef>* pParentStyleArray : m_parentNode->m_inlineStyles)
			{
				m_inlineStyles.push_back(pParentStyleArray);
			}
		}
	}

	if (!m_rDef->m_inlineStyles.empty())
	{
		m_inlineStyles.push_back(&m_rDef->m_inlineStyles);
	}

	const bool flashRenderThread = HasBoolFlag(eFlashRenderThreadUpdate)
		|| (m_parentNode != nullptr && m_parentNode->HasBoolFlag(eFlashRenderThreadUpdate));
	SetBoolFlag(eFlashRenderThreadUpdate, flashRenderThread);
}

void CBuildingBlocks_SceneNode::ForEachChild(const CigFunction<bool(CBuildingBlocks_SceneNode*)>& rCallback, bool bRecursive)
{
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (rCallback(pChild) && bRecursive)
		{
			pChild->ForEachChild(rCallback, true);
		}
	}
}

void CBuildingBlocks_SceneNode::SortSceneNodesByLayers(std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rSceneNodes)
{
	if (rSceneNodes.size() > 1)
	{
		std::vector<uint32, TempAllocator<uint32>> leftSubLayerList;
		std::vector<uint32, TempAllocator<uint32>> rightSubLayerList;
		leftSubLayerList.reserve(16);
		rightSubLayerList.reserve(16);

		std::sort(
			rSceneNodes.begin(),
			rSceneNodes.end(),
			[&leftSubLayerList, &rightSubLayerList](CBuildingBlocks_SceneNode* pLeft, CBuildingBlocks_SceneNode* pRight) -> bool
			{
				if (pLeft->m_rDef->m_layer != pRight->m_rDef->m_layer)
				{
					return pLeft->m_rDef->m_layer < pRight->m_rDef->m_layer;
				}
				leftSubLayerList.clear();
				rightSubLayerList.clear();
				pLeft->CreateSubLayerList(leftSubLayerList);
				pRight->CreateSubLayerList(rightSubLayerList);
				return leftSubLayerList < rightSubLayerList;
			});
	}
}

void CBuildingBlocks_SceneNode::DeleteNode(CBuildingBlocks_SceneNode*& rpSceneNode)
{
	if (rpSceneNode != nullptr)
	{
		rpSceneNode->DeleteResources();
		const uint64 startTicks = __rdtsc();
		rpSceneNode->SetParent(nullptr);
		s_tlsSetParentNullTicks += __rdtsc() - startTicks;
		delete rpSceneNode;
		rpSceneNode = nullptr;
		++s_tlsDeletedNodeCount;
	}
}

void CBuildingBlocks_SceneNode::GetFlaggedNodes(
	uint32 flags,
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rOUT_sceneNodes,
	bool bActiveOnly,
	bool bSortByLayer) const
{
	const CigFunction<bool(CBuildingBlocks_SceneNode*)> fnCollectFlagged =
		[flags, bActiveOnly, &rOUT_sceneNodes](CBuildingBlocks_SceneNode* pNode) -> bool
		{
			if (!bActiveOnly || pNode->HasBoolFlag(eCalculatedIsActive))
			{
				if (pNode->HasBoolFlag(flags))
				{
					rOUT_sceneNodes.push_back(pNode);
				}
				return true;
			}
			return false;
		};

	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (fnCollectFlagged(pChild))
		{
			pChild->ForEachChild(fnCollectFlagged, true);
		}
	}

	if (bSortByLayer)
	{
		SortSceneNodesByLayers(rOUT_sceneNodes);
	}
}

void CBuildingBlocks_SceneNode::GetTaggedNodes(
	const STag& rTag,
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rOUT_sceneNodes) const
{
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (pChild->m_styleTagList.HasTag(rTag))
		{
			rOUT_sceneNodes.push_back(pChild);
		}
		pChild->GetTaggedNodes(rTag, rOUT_sceneNodes);
	}
}

void CBuildingBlocks_SceneNode::ReflowParent(bool bReflowLayout, bool bForce)
{
	for (CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
	{
		if (bReflowLayout
			&& (pParent->GetLayoutPolicyAsEnum() != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0)
				|| pParent->GetScrollPolicyAsEnum() != static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(0)))
		{
			pParent->SetDirty(0x400ULL, false);
		}
		else if (!bForce)
		{
			return;
		}

		if (pParent->GetWidthBehaviorAsEnum() != static_cast<EBuildingBlocks_SizeBehavior::Enum>(5)
			&& pParent->GetHeightBehaviorAsEnum() != static_cast<EBuildingBlocks_SizeBehavior::Enum>(5))
		{
			break;
		}

		pParent->SetDirty(0xCULL, false);
		bReflowLayout = pParent->GetField(EBuildingBlocksBooleanField::AffectsLayout);
		bForce = true;
	}
}

void CBuildingBlocks_SceneNode::ReflowSelf()
{
	if (GetLayoutPolicyAsEnum() != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0))
	{
		SetDirty(0x400ULL, false);
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_SceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return m_rDef->CreateFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_SceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rRenderNode)
{
	return m_rDef->CreatePrimitiveRenderer(*this, rRenderNode);
}

IBuildingBlocksRenderer* CBuildingBlocks_SceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return m_rDef->CreatePaintRenderer(*this, rRenderNode);
}

uint8 CBuildingBlocks_SceneNode::GetSupportedRenderers() const
{
	if (ShouldCreate2DRenderer())
	{
		return 4;
	}
	return 28;
}

std::weak_ptr<SBuildingBlocks_SceneNodeWrapper> CBuildingBlocks_SceneNode::GetHandlePtr()
{
	if (m_handlePtr == nullptr)
	{
		m_handlePtr = std::make_shared<SBuildingBlocks_SceneNodeWrapper>();
		m_handlePtr->m_rValue = this;
	}
	return std::weak_ptr<SBuildingBlocks_SceneNodeWrapper>(m_handlePtr);
}

bool CBuildingBlocks_SceneNode::DoesSortViaPivot() const
{
	if (const SBuildingBlocks_EntityRendererPolicyDef* const pEntityPolicy = QueryRendererPolicy<SBuildingBlocks_EntityRendererPolicyDef>())
	{
		return pEntityPolicy->m_sortViaPivot;
	}
	if (const SBuildingBlocks_PrimitiveRendererPolicyDef* const pPrimitivePolicy = QueryRendererPolicy<SBuildingBlocks_PrimitiveRendererPolicyDef>())
	{
		return pPrimitivePolicy->m_sortViaPivot;
	}
	if (const SBuildingBlocks_PaintRendererPolicyDef* const pPaintPolicy = QueryRendererPolicy<SBuildingBlocks_PaintRendererPolicyDef>())
	{
		return pPaintPolicy->m_sortViaPivot;
	}
	return false;
}

void CBuildingBlocks_SceneNode::UnregisterChildRenderers()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> children;
	ForEachChild(
		[&children](CBuildingBlocks_SceneNode* pChild) -> bool
		{
			children.push_back(pChild);
			return true;
		},
		true);

	for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = children.rbegin();
		it != children.rend();
		++it)
	{
		(*it)->DeactivateRenderer();
		(*it)->UnregisterRenderer();
	}
}

void CBuildingBlocks_SceneNode::CalculateTransformTree()
{
	if (!IsDirty(4ULL))
	{
		return;
	}

	const bool bUseLayoutPosition = m_parentNode != nullptr
		&& m_parentNode->GetLayoutPolicyAsEnum() != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0)
		&& GetField(EBuildingBlocksBooleanField::AffectsLayout);

	const Vec3 localSize = m_calculatedSize;
	const Vec3 pivot(
		GetField(EBuildingBlocksNumberField::PivotX),
		GetField(EBuildingBlocksNumberField::PivotY),
		GetField(EBuildingBlocksNumberField::PivotZ));
	const Vec3 localScale(
		GetField(EBuildingBlocksNumberField::ScaleX),
		GetField(EBuildingBlocksNumberField::ScaleY),
		GetField(EBuildingBlocksNumberField::ScaleZ));
	const Vec3 anchor(
		GetField(EBuildingBlocksNumberField::AnchorX),
		GetField(EBuildingBlocksNumberField::AnchorY),
		GetField(EBuildingBlocksNumberField::AnchorZ));
	const Quat localRotation = GetRotation(static_cast<ESceneNodeCoordinateSpace>(1));

	const Vec3 scaledPivot(
		pivot.x * localSize.x * localScale.x,
		pivot.y * localSize.y * localScale.y,
		pivot.z * localSize.z * localScale.z);
	const Vec3 rotatedPivot = Matrix33(localRotation) * scaledPivot;

	Vec3 localPosition;
	if (bUseLayoutPosition)
	{
		localPosition.x = GetField(EBuildingBlocksNumberField::PosXOffset) + m_layoutPosition.x;
		localPosition.y = GetField(EBuildingBlocksNumberField::PosYOffset) + m_layoutPosition.y;
		localPosition.z = GetField(EBuildingBlocksNumberField::PosZOffset) + m_layoutPosition.z;
	}
	else
	{
		localPosition.x = GetField(EBuildingBlocksNumberField::PosX) + GetField(EBuildingBlocksNumberField::PosXOffset);
		localPosition.y = GetField(EBuildingBlocksNumberField::PosY) + GetField(EBuildingBlocksNumberField::PosYOffset);
		localPosition.z = GetField(EBuildingBlocksNumberField::PosZ) + GetField(EBuildingBlocksNumberField::PosZOffset);
	}

	Vec3 calculatedPos = HasBoolFlag(eFlashTransformFrom3D) ? localPosition : (localPosition - rotatedPivot);

	Quat finalRotation = localRotation;
	Vec3 finalScale = localScale;
	Vec3 finalTranslation = calculatedPos;

	if (m_parentNode != nullptr)
	{
		const Vec3 parentFullSize = m_parentNode->m_calculatedSize;
		const Vec3 parentContentSize = m_parentNode->m_contentSize;
		const SBuildingBlocks_BoxData parentPadding = m_parentNode->GetPaddingValues();
		const CBuildingBlocks_BorderPolicy* pParentBorder = m_parentNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
		const Vec4 parentBorderWidths = (pParentBorder != nullptr) ? pParentBorder->GetBorderWidths() : Vec4(ZERO);

		const Vec3 parentScale = HasBoolFlag(eIgnoreParentTransform | eInheritScale)
			? Vec3(1.0f, 1.0f, 1.0f)
			: m_parentNode->m_cachedScale;

		Vec3 parentOriginOffset(
			anchor.x * parentContentSize.x * parentScale.x + parentBorderWidths.w + parentPadding.m_left,
			anchor.y * parentContentSize.y * parentScale.y + parentBorderWidths.x + parentPadding.m_top,
			anchor.z * parentContentSize.z * parentScale.z + parentPadding.m_front);

		float parentRadialTransform = m_parentNode->m_appliedRadialTransform;
		if (parentRadialTransform == 0.0f)
		{
			parentRadialTransform = m_parentNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
		}

		Vec3 pivotPos = localPosition + parentOriginOffset;
		calculatedPos += parentOriginOffset;
		Vec3 translationPos = localPosition + parentOriginOffset;

		if (GetField(EBuildingBlocksBooleanField::AffectsLayout))
		{
			if (IBuildingBlocksScrollPolicy* pScrollPolicy = m_parentNode->GetScrollPolicy())
			{
				const Vec3 scrollOffsets = pScrollPolicy->GetOffsets();
				pivotPos -= scrollOffsets;
				calculatedPos -= scrollOffsets;
				translationPos -= scrollOffsets;
			}
		}

		const float newOverflowAlpha = m_rDef->m_inheritsOverflow
			? m_parentNode->m_overflowFadeMultiplier
			: CalculateOverflowAlpha(pivotPos, localRotation);

		if (newOverflowAlpha != m_overflowFadeMultiplier)
		{
			if ((newOverflowAlpha <= FLT_EPSILON && m_overflowFadeMultiplier > FLT_EPSILON)
				|| (newOverflowAlpha > FLT_EPSILON && m_overflowFadeMultiplier <= FLT_EPSILON))
			{
				SetDirty(2ULL, true);
			}
			m_overflowFadeMultiplier = newOverflowAlpha;
			SetDirty(1ULL, true);
		}

		m_calculatedPosition = calculatedPos;

		if (parentRadialTransform != 0.0f && HasBoolFlag(eInheritTranslation))
		{
			Vec3 radialBasePos = calculatedPos + rotatedPivot;
			const EBuildingBlocks_CurvatureAxis::Enum rootCurvatureAxis = GetRootCurvatureAxisAsEnum();
			const float rootSlantFactor = GetRootConicSlantFactor();
			if (rootSlantFactor != 0.0f)
			{
				const float slantSign = (rootSlantFactor > 0.0f) ? 1.0f : -1.0f;
				const float radialSign = (parentRadialTransform > 0.0f) ? 1.0f : -1.0f;
				const float slantHalfAngle = fabsf(rootSlantFactor) * gf_PI * 0.5f;
				const float cosSlant = cosf(slantHalfAngle);
				const float sinSlant = sinf(slantHalfAngle);
				const float radialSignScaled = sinSlant * m_calculatedPosition.z * slantSign * radialSign;
				const float zDelta = (m_calculatedPosition.z != 0.0f)
					? (m_calculatedPosition.z - cosSlant * m_calculatedPosition.z)
					: 0.0f;
				Vec3 slantOffset(ZERO);

				if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(0))
				{
					float spanX = m_calculatedPosition.x;
					if (rootSlantFactor < 0.0f)
					{
						spanX = parentFullSize.x - (m_calculatedPosition.x + localSize.x);
					}
					if (spanX != 0.0f)
					{
						slantOffset.y = (spanX - spanX * cosSlant) * radialSign;
						slantOffset.x = -(spanX * sinSlant) * slantSign;
					}
				}
				else if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
				{
					float spanY = m_calculatedPosition.y;
					if (rootSlantFactor < 0.0f)
					{
						spanY = parentFullSize.y - (m_calculatedPosition.y + localSize.y);
					}
					if (spanY != 0.0f)
					{
						slantOffset.y = spanY - spanY * cosSlant;
						slantOffset.z = spanY * sinSlant * slantSign;
					}
				}
				else
				{
					float spanX = m_calculatedPosition.x;
					if (rootSlantFactor < 0.0f)
					{
						spanX = parentFullSize.x - (m_calculatedPosition.x + localSize.x);
					}
					if (spanX != 0.0f)
					{
						slantOffset.x = spanX - spanX * cosSlant;
						slantOffset.y = spanX * sinSlant * slantSign;
					}
				}

				if (m_calculatedPosition.z != 0.0f)
				{
					if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(0))
					{
						slantOffset.x -= zDelta;
					}
					else if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
					{
						slantOffset.y -= zDelta;
						slantOffset.x -= radialSignScaled;
					}
					else
					{
						slantOffset.z -= zDelta;
					}
				}

				m_calculatedPosition += slantOffset;
				radialBasePos += slantOffset;
			}

			const bool bPositiveRadialTransform = parentRadialTransform > 0.0f;
			float radialAxisCoord = radialBasePos.y;
			float radialDepthCoord = radialBasePos.z;
			float localAxisSize = localSize.y;
			float pivotAxis = pivot.y;
			float pivotAxisCoord = scaledPivot.y;
			float depthPivotCoord = scaledPivot.z;
			float parentAxisSpan = parentFullSize.y;
			float parentPostOffsetSpan = m_parentNode->m_postTransformSizeOffset.y;
			float parentPostOffsetDepth = m_parentNode->m_postTransformSizeOffset.z;

			if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
			{
				depthPivotCoord = scaledPivot.x;
				radialDepthCoord = radialBasePos.x;
				parentPostOffsetDepth = m_parentNode->m_postTransformSizeOffset.x;
			}
			else if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
			{
				radialAxisCoord = radialBasePos.x;
				localAxisSize = localSize.x;
				pivotAxis = pivot.x;
				pivotAxisCoord = scaledPivot.x;
				parentAxisSpan = parentFullSize.x;
				parentPostOffsetSpan = m_parentNode->m_postTransformSizeOffset.x;
			}

			const float safeParentAxisSpan = (parentAxisSpan > FLT_EPSILON) ? parentAxisSpan : 1.0f;
			const float radialAngleScale = ((safeParentAxisSpan - parentPostOffsetSpan) > FLT_EPSILON)
				? (safeParentAxisSpan - parentPostOffsetSpan)
				: 1.0f;
			const float prevRadialPositionOffset = m_appliedRadialPositionOffset;
			const float signedDepth = bPositiveRadialTransform ? radialDepthCoord : -radialDepthCoord;
			const float innerRadius = signedDepth + m_parentNode->m_appliedInnerRadius;
			const float angleHalf = fabsf(parentRadialTransform) * -gf_PI;
			const float angleFull = fabsf(angleHalf * 2.0f);
			const float axisPos = radialAxisCoord - pivotAxisCoord;
			const float axisPosAngle = (axisPos / radialAngleScale) * angleFull + angleHalf;
			const float radialPosAngle = (radialAxisCoord / radialAngleScale) * angleFull + angleHalf;
			const float scaledWidthAngle = ((axisPos + localAxisSize * 0.5f) / radialAngleScale) * angleFull + angleHalf;
			const float scaledCenterAngle = (((localAxisSize * 0.5f - localAxisSize * pivotAxis) + radialAxisCoord) / radialAngleScale) * angleFull + angleHalf;
			const float orientedAngle = bPositiveRadialTransform ? radialPosAngle : (-gf_PI - radialPosAngle);
			const float axisRotationSign = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(0)) ? 1.0f : -1.0f;

			float targetCenterCos = 0.0f;
			float targetCenterSin = 0.0f;
			if (m_parentNode->GetIsRadialRoot())
			{
				targetCenterSin = safeParentAxisSpan * 0.5f;
				targetCenterCos = bPositiveRadialTransform
					? ((radialDepthCoord + parentPostOffsetDepth) - innerRadius)
					: (radialDepthCoord + innerRadius);
			}
			else
			{
				float parentAngle = m_parentNode->m_appliedRadialPositionalAngle;
				if (!bPositiveRadialTransform)
				{
					parentAngle = -gf_PI - parentAngle;
				}
				targetCenterCos = cosf(parentAngle) * (-m_parentNode->m_appliedInnerRadius);
				targetCenterSin = sinf(parentAngle) * (-m_parentNode->m_appliedInnerRadius);
			}

			m_appliedRadialPositionOffset = radialDepthCoord + m_parentNode->m_appliedRadialPositionOffset;

			Vec3 radialPos(ZERO);
			if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
			{
				radialPos.x = cosf(orientedAngle) * innerRadius + targetCenterCos;
			}
			else
			{
				radialPos.z = cosf(orientedAngle) * innerRadius + targetCenterCos;
			}
			if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
			{
				radialPos.x = sinf(orientedAngle) * innerRadius + targetCenterSin;
			}
			else
			{
				radialPos.y = sinf(orientedAngle) * innerRadius + targetCenterSin;
			}

			Ang3 pivotRotation(localRotation);
			Ang3 radialRotAngles(pivotRotation);
			if (HasBoolFlag(eInheritRotation))
			{
				if (GetField(EBuildingBlocksBooleanField::InheritRadialRotation))
				{
					const float sizeRatio = localAxisSize / safeParentAxisSpan;
					m_appliedRadialTransform = sizeRatio * parentRadialTransform;
					m_appliedRadialPositionalAngle = axisPosAngle - scaledWidthAngle;
					m_appliedRadialTransformRatio = sizeRatio * m_parentNode->m_appliedRadialTransformRatio;
					m_appliedInnerRadius = innerRadius - depthPivotCoord;

					if (GetField(EBuildingBlocksBooleanField::InheritRadialShapeWarp))
					{
						const float pivotAngleDelta = (bPositiveRadialTransform ? radialPosAngle : -radialPosAngle) * axisRotationSign;
						const float centerAngleDelta = (bPositiveRadialTransform ? scaledCenterAngle : -scaledCenterAngle) * axisRotationSign;
						if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(0))
						{
							pivotRotation.x += pivotAngleDelta;
							radialRotAngles.x += centerAngleDelta;
						}
						else if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
						{
							pivotRotation.y += pivotAngleDelta;
							radialRotAngles.y += centerAngleDelta;
						}
						else
						{
							pivotRotation.z += pivotAngleDelta;
							radialRotAngles.z += centerAngleDelta;
						}

						m_appliedRadialRotation = centerAngleDelta + m_parentNode->m_appliedRadialRotation;
						const float localRadialAngle = radialPosAngle - axisPosAngle;
						const float radialCosOffset = bPositiveRadialTransform
							? (innerRadius - cosf(localRadialAngle) * m_appliedInnerRadius)
							: (depthPivotCoord - (1.0f - cosf(localRadialAngle)) * m_appliedInnerRadius);
						if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
						{
							radialPos.x = radialCosOffset;
						}
						else
						{
							radialPos.z = radialCosOffset;
						}
						if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
						{
							radialPos.x = sinf(localRadialAngle) * m_appliedInnerRadius;
						}
						else
						{
							radialPos.y = sinf(localRadialAngle) * m_appliedInnerRadius;
						}

						radialPos -= Matrix33::CreateRotationXYZ(pivotRotation).GetInverted() * scaledPivot;
					}
					else
					{
						const float angleDelta = (bPositiveRadialTransform ? radialPosAngle : -radialPosAngle) * axisRotationSign;
						if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(0))
						{
							radialRotAngles.x += angleDelta;
						}
						else if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
						{
							radialRotAngles.y += angleDelta;
						}
						else
						{
							radialRotAngles.z += angleDelta;
						}

						m_appliedRadialRotation = angleDelta + m_parentNode->m_appliedRadialRotation;
						radialPos -= Matrix33::CreateRotationXYZ(radialRotAngles).GetInverted() * scaledPivot;
					}

					if (GetField(EBuildingBlocksBooleanField::InheritRadialShapeWarp)
						&& m_appliedRadialPositionOffset != prevRadialPositionOffset)
					{
						SetDirty(0x100ULL, false);
					}
				}
				else
				{
					m_appliedRadialRotation = 0.0f;
					m_appliedRadialPositionOffset = 0.0f;
					m_appliedInnerRadius = 0.0f;
					m_appliedRadialPositionalAngle = 0.0f;
					m_appliedRadialTransform = 0.0f;

					if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(0))
					{
						radialRotAngles.x -= m_parentNode->m_appliedRadialRotation;
					}
					else if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
					{
						radialRotAngles.y -= m_parentNode->m_appliedRadialRotation;
					}
					else
					{
						radialRotAngles.z -= m_parentNode->m_appliedRadialRotation;
					}

					radialPos -= Matrix33::CreateRotationXYZ(radialRotAngles).GetInverted() * scaledPivot;
				}
			}

			finalRotation = Quat::CreateRotationXYZ(radialRotAngles);
			finalTranslation = radialPos;
		}
		else
		{
			if (GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f)
			{
				m_appliedRadialRotation = 0.0f;
				m_appliedRadialPositionOffset = 0.0f;
				m_appliedInnerRadius = 0.0f;
				m_appliedRadialPositionalAngle = 0.0f;
				m_appliedRadialTransform = 0.0f;
			}
		}
	}
	else
	{
		m_calculatedPosition = calculatedPos;
		if (GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f)
		{
			m_appliedRadialRotation = 0.0f;
			m_appliedRadialPositionOffset = 0.0f;
			m_appliedInnerRadius = 0.0f;
			m_appliedRadialPositionalAngle = 0.0f;
			m_appliedRadialTransform = 0.0f;
		}
	}

	m_cachedScale = localScale;
	m_cachedRotation = finalRotation;
	m_cachedTranslation = finalTranslation;

	if (m_parentNode != nullptr && (m_boolFlags & (eInheritScale | eInheritRotation | eInheritTranslation)) != 0)
	{
		if (HasBoolFlag(eInheritScale))
		{
			m_cachedScale.x *= m_parentNode->m_cachedScale.x;
			m_cachedScale.y *= m_parentNode->m_cachedScale.y;
			m_cachedScale.z *= m_parentNode->m_cachedScale.z;
		}
		if (HasBoolFlag(eInheritRotation))
		{
			m_cachedRotation = m_parentNode->m_cachedRotation * m_cachedRotation;
		}
		if (HasBoolFlag(eInheritTranslation))
		{
			const Vec3 parentTranslationScale = HasBoolFlag(eInheritScale)
				? m_parentNode->m_cachedScale
				: Vec3(1.0f, 1.0f, 1.0f);
			const Matrix34 parentMatrix(parentTranslationScale, m_parentNode->m_cachedRotation, m_parentNode->m_cachedTranslation);
			m_cachedTranslation = parentMatrix.TransformPoint(m_cachedTranslation);
		}
	}

	if (HasBoolFlag(eFlashTransformFrom3D))
	{
		if (IBuildingBlocksPreviewScene* pPreviewScene = GetPreviewScene())
		{
			if (IBuildingBlocksRenderToTextureOwner* pOwner = pPreviewScene->GetRenderToTextureOwner())
			{
				if (const CCamera* pRenderCamera = pOwner->GetRenderCamera())
				{
					if (GetEnvironment()->GetFlashService() != nullptr)
					{
						const float aspectRatio = pOwner->GetRenderAspectRatio();
						const QuatTS_tpl<double> sceneTransform = pPreviewScene->GetSceneTransform();
						const Vec3_tpl<double> worldPos = sceneTransform * Vec3_tpl<double>(m_cachedTranslation);
						pRenderCamera->Project(worldPos, m_cachedTranslation, Vec2_tpl<int>(0, 0), Vec2_tpl<int>(0, 0), false);
						m_cachedTranslation -= rotatedPivot;
						m_cachedTranslation.x += (aspectRatio * 1080.0f - 1920.0f) * 0.5f;
						const float baseAspect = 16.0f / 9.0f;
						if (aspectRatio > baseAspect && aspectRatio > 0.0f)
						{
							const float aspectScale = baseAspect / aspectRatio;
							m_cachedTranslation.x *= aspectScale;
							m_cachedTranslation.y *= aspectScale;
							m_cachedScale *= aspectScale;
						}
						m_cachedRotation = localRotation;
					}
				}
			}
		}
	}

	if (HasBoolFlag(eCalculatedIsActive))
	{
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(1));
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
	}
	m_dirtyFlags |= 0x10ULL;
	m_pEnvironment->RequestCursorUpdate();

	if (m_pPickableObject != nullptr)
	{
		m_pPickableObject->UpdateRadialTransformOffset(m_appliedRadialPositionalAngle, true);
	}
}

void CBuildingBlocks_SceneNode::CalculateSize()
{
	if (!IsDirty(4ULL))
	{
		return;
	}
	if (g_pCIGUICVars->ui_buildingBlocks.transformAffectsSize <= 0 && !IsDirty(8ULL))
	{
		return;
	}

	const bool bHasAutoSize = GetWidthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto
		|| GetHeightBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto;
	if (GetRendererType() == static_cast<EBuildingBlocks_RendererType::Enum>(0)
		&& HasBoolFlag(eHasBeenNodeCulled)
		&& bHasAutoSize)
	{
		return;
	}

	const Vec3 prevContentSize = m_contentSize;
	bool bPrecalculatedSizeUsed = false;

	if (m_parentNode != nullptr
		&& m_parentNode->GetLayoutPolicyAsEnum() != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0)
		&& GetField(EBuildingBlocksBooleanField::AffectsLayout)
		&& GetField(EBuildingBlocksBooleanField::IsActive))
	{
		if (!HasBoolFlag(eSizePrecalculated))
		{
			m_calculatedSize = m_layoutSize;
		}
		else
		{
			bPrecalculatedSizeUsed = true;
		}
	}
	else if (HasBoolFlag(eSizePrecalculated))
	{
		bPrecalculatedSizeUsed = true;
	}
	else
	{
		m_calculatedSize = CalculateSizeDimensions();
		if (bHasAutoSize && m_calculatedSize == m_prevCalculatedSize)
		{
			return;
		}
	}

	if (m_calculatedSize != m_prevCalculatedSize)
	{
		if (m_pRenderer != nullptr && HasBoolFlag(eRendererActivated) && m_childNode != nullptr)
		{
			m_childNode->SetDirty(0xCULL, true);
		}

		Vec4 localBorderWidths(ZERO);
		if (const CBuildingBlocks_BorderPolicy* pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
		{
			localBorderWidths = pBorderPolicy->GetLocalBorderWidths();
		}

		if (GetField(EBuildingBlocksBooleanField::EnableBackground)
			|| GetField(EBuildingBlocksBooleanField::EnableSegmentedFill)
			|| !GetField(EBuildingBlocksStringField::SvgPath).empty()
			|| localBorderWidths.x > 0.0f
			|| localBorderWidths.y > 0.0f
			|| localBorderWidths.z > 0.0f
			|| localBorderWidths.w > 0.0f
			|| GetIsContentClipped())
		{
			bool bNeedsFullSizeDirty = true;
			if (HasBoolFlag(eCalculatedIsActive)
				&& !IsDirty(0x100ULL)
				&& m_pRenderer != nullptr
				&& HasBoolFlag(eRendererActivated))
			{
				bNeedsFullSizeDirty = !m_pRenderer->OptimizedBaseResize(m_calculatedSize, m_prevCalculatedSize);
			}

			if (bNeedsFullSizeDirty)
			{
				SetDirty(0x100ULL, false);
				SetDirty(0x1000ULL, false);
				SetDirty(0x40ULL, false);
			}
		}

		if (IsDirty(0x1000ULL))
		{
			if (CBuildingBlocks_BorderPolicy* pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
			{
				pBorderPolicy->ValidateBorders();
			}
		}

		Vec4 borderWidths(ZERO);
		if (const CBuildingBlocks_BorderPolicy* pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
		{
			borderWidths = pBorderPolicy->GetBorderWidths();
		}

		const float paddingLeft = GetField(EBuildingBlocksNumberField::PaddingLeft);
		const float paddingRight = GetField(EBuildingBlocksNumberField::PaddingRight);
		const float paddingBottom = GetField(EBuildingBlocksNumberField::PaddingBottom);
		const float paddingTop = GetField(EBuildingBlocksNumberField::PaddingTop);
		const float paddingBack = GetField(EBuildingBlocksNumberField::PaddingBack);
		const float paddingFront = GetField(EBuildingBlocksNumberField::PaddingFront);

		m_contentSize.x = m_calculatedSize.x - (borderWidths.y + borderWidths.w + paddingLeft + paddingRight) - m_postTransformSizeOffset.x;
		m_contentSize.y = m_calculatedSize.y - (borderWidths.z + borderWidths.x + paddingBottom + paddingTop) - m_postTransformSizeOffset.y;
		m_contentSize.z = m_calculatedSize.z - (paddingBack + paddingFront) - m_postTransformSizeOffset.z;

		m_contentBoxOffset.x = paddingLeft + borderWidths.w;
		m_contentBoxOffset.y = paddingTop + borderWidths.x;
		m_contentBoxOffset.z = paddingFront;

		OnSizeChange(m_prevCalculatedSize);
		if (!bPrecalculatedSizeUsed)
		{
			ReflowSelf();
		}
		m_prevCalculatedSize = m_calculatedSize;

		if (m_contentSize != prevContentSize)
		{
			SetDirty(0x200ULL, false);
		}
		SetBoolFlag(eSizePrecalculated, false);
	}
	else
	{
		if (IsDirty(0x1000ULL))
		{
			if (CBuildingBlocks_BorderPolicy* pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
			{
				pBorderPolicy->ValidateBorders();
			}
		}

		Vec4 borderWidths(ZERO);
		if (const CBuildingBlocks_BorderPolicy* pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
		{
			borderWidths = pBorderPolicy->GetBorderWidths();
		}

		const float paddingLeft = GetField(EBuildingBlocksNumberField::PaddingLeft);
		const float paddingRight = GetField(EBuildingBlocksNumberField::PaddingRight);
		const float paddingBottom = GetField(EBuildingBlocksNumberField::PaddingBottom);
		const float paddingTop = GetField(EBuildingBlocksNumberField::PaddingTop);
		const float paddingBack = GetField(EBuildingBlocksNumberField::PaddingBack);
		const float paddingFront = GetField(EBuildingBlocksNumberField::PaddingFront);

		m_contentSize.x = m_calculatedSize.x - (borderWidths.y + borderWidths.w + paddingLeft + paddingRight) - m_postTransformSizeOffset.x;
		m_contentSize.y = m_calculatedSize.y - (borderWidths.z + borderWidths.x + paddingBottom + paddingTop) - m_postTransformSizeOffset.y;
		m_contentSize.z = m_calculatedSize.z - (paddingBack + paddingFront) - m_postTransformSizeOffset.z;

		m_contentBoxOffset.x = paddingLeft + borderWidths.w;
		m_contentBoxOffset.y = paddingTop + borderWidths.x;
		m_contentBoxOffset.z = paddingFront;

		if (m_contentSize != prevContentSize)
		{
			SetDirty(0x200ULL, false);
		}
		SetBoolFlag(eSizePrecalculated, false);
	}
}

void CBuildingBlocks_SceneNode::UpdateAlphaState()
{
	if (!IsDirty(1ULL))
	{
		return;
	}

	m_calculatedAlpha = GetField(EBuildingBlocksNumberField::Alpha) * m_overflowFadeMultiplier;
	if (m_parentNode != nullptr)
	{
		if (HasBoolFlag(eInheritAlpha))
		{
			m_calculatedAlpha *= m_parentNode->m_calculatedAlpha;
		}
		if (m_parentNode->GetScrollPolicyAsEnum() == static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(1))
		{
			if (const CBuildingBlocks_UnidirectionalScrollerPolicy* pScroller = m_parentNode->QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
			{
				m_calculatedAlpha *= pScroller->GetAlphaOverride();
			}
		}
	}

	if (HasBoolFlag(eCalculatedIsActive))
	{
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(1));
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
	}
	m_dirtyFlags |= 0x10ULL;
}

void CBuildingBlocks_SceneNode::UpdateActiveState()
{
	if (!IsDirty(2ULL))
	{
		return;
	}

	bool bNewIsActive = false;
	if (GetField(EBuildingBlocksBooleanField::IsActive))
	{
		bNewIsActive = (m_parentNode == nullptr) || m_parentNode->HasBoolFlag(eCalculatedIsActive);
	}

	if (!bNewIsActive && HasBoolFlag(eCursorOver))
	{
		SetBoolFlag(eCursorOver, false);
		IBuildingBlocksCanvasEnvironment* const pHostEnvironment = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
		PerformTriggers(m_rDef->m_interactions.m_onRollOff, pHostEnvironment->GetHostPtr(), nullptr);

		if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
		{
			pTooltipPolicy->SetCursorOver(false);
		}

		RemoveTag(gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb"));
		RemoveTag(gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389"));
	}

	if (HasBoolFlag(eCalculatedIsActive))
	{
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(1));
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
	}
	m_dirtyFlags |= 0x10ULL;

	if (static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) != 0xFFFF)
	{
		if (bNewIsActive)
		{
			ObtainInputEventObject();
			m_pEnvironment->AddNodeToFocusChain(*this);
		}
		else
		{
			if (m_inputEventObject != nullptr)
			{
				m_inputEventObject->SetParent(nullptr);
			}
			m_pEnvironment->RemoveNodeFromFocusChain(*this);
		}
	}

	m_pEnvironment->RequestCursorUpdate();
}

CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* CBuildingBlocks_SceneNode::GetFieldUpdater(
	EBuildingBlocksBooleanField::Enum field,
	bool bCreateIfNotFound)
{
	const std::unordered_map<EBuildingBlocksBooleanField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>>>::const_iterator existingIt = m_booleanFieldUpdaters.find(field);
	if (existingIt != m_booleanFieldUpdaters.end())
	{
		CRY_ASSERT_MESSAGE(
			existingIt->second.get(),
			"[BuildingBlocks] %s : Updater is nullptr for %s in %s",
			"CBuildingBlocks_SceneNode::GetFieldUpdater",
			EBuildingBlocksBooleanField::FromEnum(field, "UNDEFINED"),
			m_rDef->m_name.c_str());
		return existingIt->second.get();
	}

	if (bCreateIfNotFound)
	{
		const SStaticFieldUpdaterSettings& rSettings = GetFieldUpdaterSettings(field);
		if (!rSettings.IsValid())
		{
			return nullptr;
		}

		std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>> pUpdater(
			new CBuildingBlocksUninterpolatedFieldValueUpdater<bool>(
				*this,
				rSettings,
				GetField(field)));
		CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pResult = pUpdater.get();
		if (pResult == nullptr)
		{
			CRY_ASSERT_MESSAGE(
				pResult,
				"[BuildingBlocks] %s : failed to create field %s on %s ",
				"CBuildingBlocks_SceneNode::GetFieldUpdater",
				EBuildingBlocksBooleanField::FromEnum(field, "UNDEFINED"),
				m_rDef->m_name.c_str());
		}
		m_booleanFieldUpdaters.emplace(field, std::move(pUpdater));
		return pResult;
	}

	return nullptr;
}

CBuildingBlocksIntegerFieldUpdater* CBuildingBlocks_SceneNode::GetFieldUpdater(
	EBuildingBlocksIntegerField::Enum field,
	bool bCreateIfNotFound)
{
	const std::unordered_map<EBuildingBlocksIntegerField::Enum, std::unique_ptr<CBuildingBlocksIntegerFieldUpdater>>::const_iterator existingIt = m_integerFieldUpdaters.find(field);
	if (existingIt != m_integerFieldUpdaters.end())
	{
		CRY_ASSERT_MESSAGE(
			existingIt->second.get(),
			"[BuildingBlocks] %s : Updater is nullptr for %s in %s",
			__FUNCTION__,
			s_kIntegerFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return existingIt->second.get();
	}

	if (bCreateIfNotFound)
	{
		const SStaticFieldUpdaterSettings& rSettings = GetFieldUpdaterSettings(field);
		if (!rSettings.IsValid())
		{
			return nullptr;
		}

		std::unique_ptr<CBuildingBlocksIntegerFieldUpdater> pUpdater(
			new CBuildingBlocksIntegerFieldUpdater(
				*this,
				rSettings,
				GetField(field)));
		CBuildingBlocksIntegerFieldUpdater* const pResult = pUpdater.get();
		m_integerFieldUpdaters.emplace(field, std::move(pUpdater));
		CRY_ASSERT_MESSAGE(
			pResult,
			"[BuildingBlocks] %s : Failed to create field updater %s in %s",
			__FUNCTION__,
			s_kIntegerFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return pResult;
	}

	return nullptr;
}

CBuildingBlocksNumberFieldUpdater* CBuildingBlocks_SceneNode::GetFieldUpdater(
	EBuildingBlocksNumberField::Enum field,
	bool bCreateIfNotFound)
{
	const std::unordered_map<EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>>::const_iterator existingIt = m_numberFieldUpdaters.find(field);
	if (existingIt != m_numberFieldUpdaters.end())
	{
		CRY_ASSERT_MESSAGE(
			existingIt->second.get(),
			"[BuildingBlocks] %s : Updater is nullptr for %s in %s",
			__FUNCTION__,
			s_kNumberFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return existingIt->second.get();
	}

	if (bCreateIfNotFound)
	{
		const SStaticFieldUpdaterSettings& rSettings = GetFieldUpdaterSettings(field);
		if (!rSettings.IsValid())
		{
			return nullptr;
		}

		std::unique_ptr<CBuildingBlocksNumberFieldUpdater> pUpdater(
			new CBuildingBlocksNumberFieldUpdater(
				*this,
				rSettings,
				GetField(field)));
		CBuildingBlocksNumberFieldUpdater* const pResult = pUpdater.get();
		m_numberFieldUpdaters.emplace(field, std::move(pUpdater));
		CRY_ASSERT_MESSAGE(
			pResult,
			"[BuildingBlocks] %s : Failed to create field updater %s in %s",
			__FUNCTION__,
			s_kNumberFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return pResult;
	}

	return nullptr;
}

CBuildingBlocksStringFieldUpdater* CBuildingBlocks_SceneNode::GetFieldUpdater(
	EBuildingBlocksStringField::Enum field,
	bool bCreateIfNotFound)
{
	const std::unordered_map<EBuildingBlocksStringField::Enum, std::unique_ptr<CBuildingBlocksStringFieldUpdater>>::const_iterator existingIt = m_stringFieldUpdaters.find(field);
	if (existingIt != m_stringFieldUpdaters.end())
	{
		CRY_ASSERT_MESSAGE(
			existingIt->second.get(),
			"[BuildingBlocks] %s : Updater is nullptr for %s in %s",
			__FUNCTION__,
			s_kStringFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return existingIt->second.get();
	}

	if (bCreateIfNotFound)
	{
		const SStaticFieldUpdaterSettings& rSettings = GetFieldUpdaterSettings(field);
		if (!rSettings.IsValid())
		{
			return nullptr;
		}

		std::unique_ptr<CBuildingBlocksStringFieldUpdater> pUpdater(
			new CBuildingBlocksStringFieldUpdater(
				*this,
				rSettings,
				GetField(field)));
		CBuildingBlocksStringFieldUpdater* const pResult = pUpdater.get();
		m_stringFieldUpdaters.emplace(field, std::move(pUpdater));
		CRY_ASSERT_MESSAGE(
			pResult,
			"[BuildingBlocks] %s : Failed to create field updater %s in %s",
			__FUNCTION__,
			s_kStringFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return pResult;
	}

	return nullptr;
}

CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* CBuildingBlocks_SceneNode::GetFieldUpdater(
	EBuildingBlocksLocalizationField::Enum field,
	bool bCreateIfNotFound)
{
	const std::unordered_map<EBuildingBlocksLocalizationField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>>>::const_iterator existingIt = m_localizationFieldUpdaters.find(field);
	if (existingIt != m_localizationFieldUpdaters.end())
	{
		CRY_ASSERT_MESSAGE(
			existingIt->second.get(),
			"[BuildingBlocks] %s : Updater is nullptr for %s in %s",
			__FUNCTION__,
			s_kLocalizationFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return existingIt->second.get();
	}

	if (bCreateIfNotFound)
	{
		const SStaticFieldUpdaterSettings& rSettings = GetFieldUpdaterSettings(field);
		if (!rSettings.IsValid())
		{
			return nullptr;
		}

		std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>> pUpdater(
			new CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>(
				*this,
				rSettings,
				GetField(field)));
		CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* const pResult = pUpdater.get();
		m_localizationFieldUpdaters.emplace(field, std::move(pUpdater));
		CRY_ASSERT_MESSAGE(
			pResult,
			"[BuildingBlocks] %s : Failed to create field updater %s in %s",
			__FUNCTION__,
			s_kLocalizationFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return pResult;
	}

	return nullptr;
}

CBuildingBlocksColorFieldUpdater* CBuildingBlocks_SceneNode::GetFieldUpdater(
	EBuildingBlocksColorField::Enum field,
	bool bCreateIfNotFound)
{
	const std::unordered_map<EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>>::const_iterator existingIt = m_colorFieldUpdaters.find(field);
	if (existingIt != m_colorFieldUpdaters.end())
	{
		CRY_ASSERT_MESSAGE(
			existingIt->second.get(),
			"[BuildingBlocks] %s : Updater is nullptr for %s in %s",
			__FUNCTION__,
			s_kColorFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return existingIt->second.get();
	}

	if (bCreateIfNotFound)
	{
		const SStaticFieldUpdaterSettings& rSettings = GetFieldUpdaterSettings(field);
		if (!rSettings.IsValid())
		{
			return nullptr;
		}

		std::unique_ptr<CBuildingBlocksColorFieldUpdater> pUpdater(
			new CBuildingBlocksColorFieldUpdater(
				*this,
				rSettings,
				GetField(field)));
		CBuildingBlocksColorFieldUpdater* const pResult = pUpdater.get();
		m_colorFieldUpdaters.emplace(field, std::move(pUpdater));
		CRY_ASSERT_MESSAGE(
			pResult,
			"[BuildingBlocks] %s : Failed to create field updater %s in %s",
			__FUNCTION__,
			s_kColorFieldUpdaterSettings[field].m_szFieldName,
			GetName());
		return pResult;
	}

	return nullptr;
}

bool CBuildingBlocks_SceneNode::ShouldBeCulled() const
{
	if (!HasBoolFlag(eAllowCulling))
	{
		return false;
	}

	if (m_rDef->m_cullingLevel != EBuildingBlocks_CullingLevel::Node && g_pCIGUICVars->ui_buildingBlocks.forceNodeCulling == 0)
	{
		return false;
	}

	if (!HasBoolFlag(eCalculatedIsActive))
	{
		return true;
	}

	if (GetAlpha() <= FLT_EPSILON)
	{
		return true;
	}

	if (OnShouldBeCulled())
	{
		return true;
	}

	if (m_parentNode != nullptr)
	{
		bool bShouldClipCheck = m_parentNode->HasBoolFlag(ePreCulled);
		if (!bShouldClipCheck)
		{
			if (const CBuildingBlocks_OverflowPolicy* pOverflowPolicy = m_parentNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>())
			{
				const EBuildingBlocks_OverflowBehavior::Enum overflowBehavior = pOverflowPolicy->GetOverflowBehavior();
				bShouldClipCheck = (overflowBehavior == EBuildingBlocks_OverflowBehavior::Clip
					|| overflowBehavior == EBuildingBlocks_OverflowBehavior::ClipFade);
			}
		}

		if (bShouldClipCheck)
		{
			const Matrix34 parentMatrix(
				m_parentNode->m_cachedScale,
				m_parentNode->m_cachedRotation,
				m_parentNode->m_cachedTranslation);
			const Matrix34 nodeMatrix(
				Vec3(
					GetField(EBuildingBlocksNumberField::ScaleX),
					GetField(EBuildingBlocksNumberField::ScaleY),
					GetField(EBuildingBlocksNumberField::ScaleZ)),
				GetRotation(static_cast<ESceneNodeCoordinateSpace>(1)),
				m_cachedTranslation);
			const Matrix34 relativeMatrix = parentMatrix.GetInverted() * nodeMatrix;

			AABB bounds(Vec3(0.0f, 0.0f, 0.0f), m_calculatedSize);
			bounds.SetTransformedAABB(relativeMatrix, bounds);

			const Vec3& rParentSize = m_parentNode->m_calculatedSize;
			if (bounds.max.x < 0.0f
				|| bounds.max.y < 0.0f
				|| (bounds.max.z < 0.0f && m_calculatedSize.z > 0.0f)
				|| bounds.min.x > rParentSize.x
				|| bounds.min.y > rParentSize.y
				|| (bounds.min.z > rParentSize.z && m_calculatedSize.z > 0.0f))
			{
				return true;
			}
		}
	}

	return false;
}

void CBuildingBlocks_SceneNode::SetCulled(bool bCulled)
{
	if (bCulled)
	{
		if (m_rDef->UsesNodeCulling() && !HasBoolFlag(ePreCulled | eHasBeenNodeCulled))
		{
			m_pEnvironment->GetJobManager()->AddJob(
				*this,
				[this]() -> void
				{
					CullChildrenNodes();
				});
			SetBoolFlag(eHasBeenNodeCulled, true);
		}

		if (HasBoolFlag(eRendererActivated))
		{
			CIG_PROFILE_SCOPE_ENTITY("RendererDeactivate", GetProxyEnvironment()->GetHostProfileHandle(), "%s", m_rDef->m_name.c_str());

			std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> renderableChildren;
			ForEachChild(
				[&renderableChildren](CBuildingBlocks_SceneNode* pChild) -> bool
				{
					if (pChild->m_pRenderer != nullptr)
					{
						renderableChildren.push_back(pChild);
					}
					return true;
				},
				true);

			for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = renderableChildren.rbegin();
				it != renderableChildren.rend();
				++it)
			{
				CBuildingBlocks_SceneNode* const pChild = *it;
				if (pChild != nullptr)
				{
					pChild->SetCulled(HasBoolFlag(eAllowCulling));
				}
			}

			DeactivateRenderer();
		}
	}
	else
	{
		if (m_rDef->UsesNodeCulling() && HasBoolFlag(ePreCulled | eHasBeenNodeCulled))
		{
			SetBoolFlag(ePreCulled | eHasBeenNodeCulled, false);
			m_pEnvironment->GetJobManager()->AddJob(
				*this,
				[this]() -> void
				{
					UncullChildrenNodes();
				});
		}

		if (HasBoolFlag(eRendererActivated))
		{
			return;
		}

		CIG_PROFILE_SCOPE_ENTITY("RendererActivate", GetProxyEnvironment()->GetHostProfileHandle(), "%s", m_rDef->m_name.c_str());

		RegisterRenderer();
		ActivateRenderer();

		ForEachChild(
			[](CBuildingBlocks_SceneNode* pChild) -> bool
			{
				if (pChild->m_pRenderer != nullptr && (pChild->m_updatePhaseEnabledFlags & 2) == 0)
				{
					pChild->SetCulled(pChild->ShouldBeCulled());
				}
				return true;
			},
			true);

		if (m_pRenderer != nullptr)
		{
			SetDirty(m_reactivateDirtyFlags | GetDirtyFlagsWhenActivated(), false);
			const uint16 prepareFlags = GetProcessPreparePhaseFlagsWhenActivated();
			if (prepareFlags != 0)
			{
				RequestProcessPreparePhase(prepareFlags);
			}
			m_reactivateDirtyFlags = 0;
			OnPrepareUpdatePreStyle();
			UpdateStyles();
			OnPrepareUpdatePostStyle(false);
			m_pRenderer->PrepareUpdate();
			UpdateImpl();
		}
	}
}

void CBuildingBlocks_SceneNode::PreDelete()
{
	if (!m_fieldModifiers.empty()
		&& m_operationsNode != nullptr
		&& m_pEnvironment->GetCanvasStatus() == static_cast<IBuildingBlocksCanvasEnvironment::EStatus>(1))
	{
		std::vector<CBindingsOperations_StandardNode>& rOperations = m_operationsNode->m_operations;
		if (!rOperations.empty())
		{
			const std::vector<SBuildingBlocks_CanvasDef::SFieldTarget> fieldTargets = m_pEnvironment->GetCanvasDef().GetFieldTargets();
			const SBuildingBlocks_CanvasDef::SFieldTarget& rTarget = fieldTargets[m_rDef->m_index];

			for (CBindingsFieldModifierNode& rModifier : m_fieldModifiers)
			{
				if (rModifier.m_pFieldNode != nullptr)
				{
					const size_t operationCount = rModifier.m_pFieldNode->GetInputCount();
					for (size_t i = 0; i < operationCount; ++i)
					{
						if (const SBuildingBlocks_InputDef* pInput = rModifier.m_pFieldNode->GetInput(i))
						{
							rOperations[pInput->m_operationIndex].RemoveListener(&rModifier);
						}
					}
				}
			}

			rTarget.m_operationBits.ForEachBitSet(
				[&rOperations](size_t bitIndex) -> bool
				{
					if (rOperations[bitIndex].InUse())
					{
						rOperations[bitIndex].StopUse();
					}
					return true;
				});
		}
		m_fieldModifiers.clear();
	}

	OnPreDelete();
}

void CBuildingBlocks_SceneNode::ProcessLayoutPolicy(uint8 autoSizeComputePass)
{
	if (!IsDirty(0x400ULL))
	{
		return;
	}

	IBuildingBlocksLayoutPolicy* const pLayoutPolicy = GetLayoutPolicy();
	if (pLayoutPolicy != nullptr)
	{
		pLayoutPolicy->ProcessLayout(autoSizeComputePass);
	}

	if (GetScrollPolicyAsEnum() == 1)
	{
		if (CBuildingBlocks_UnidirectionalScrollerPolicy* const pScrollerPolicy = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
		{
			IBuildingBlocksScrollPolicy* const pScrollPolicy = pScrollerPolicy;
			if (pLayoutPolicy == nullptr)
			{
				for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
				{
					pChild->CalculateSize();
				}
			}
			pScrollPolicy->OnLayoutUpdated();
		}
	}
}

CInputEventObjectBuildingBlocksSceneNode* CBuildingBlocks_SceneNode::ObtainInputEventObject()
{
	if (m_inputEventObject == nullptr)
	{
		m_inputEventObject.reset(new CInputEventObjectBuildingBlocksSceneNode(*this));
	}
	return static_cast<CInputEventObjectBuildingBlocksSceneNode*>(m_inputEventObject.get());
}

void CBuildingBlocks_SceneNode::PerformTriggers(
	const DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>& rTriggers,
	IEntityPtr userPtr,
	const char* szParam) const
{
	for (uint32 i = 0; i < rTriggers.m_Count; ++i)
	{
		if (const SBuildingBlocks_TriggerBaseDef* pTrigger = rTriggers[i].get())
		{
			const char* const targetName = (i == 0 && szParam != nullptr) ? szParam : pTrigger->GetTargetName();
			const CBindingsURL targetURL = Bindings_CreateRelativePathURL(m_namespaceURL, targetName);
			pTrigger->Call(*m_pEnvironment, targetURL, userPtr);
			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
			{
				const CBindingsURL logURL = Bindings_CreateRelativePathURL(m_namespaceURL, pTrigger->GetTargetName());
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] '%s' : Requested trigger '%s'",
					m_rDef->m_name.c_str(),
					logURL.GetDebugName());
			}
		}
	}
}

void CBuildingBlocks_SceneNode::LinearToRadial(Vec3& rOUT_pos, bool bFlipDirection, float radiusOffset) const
{
	if (!GetField(EBuildingBlocksBooleanField::InheritRadialRotation) || !GetField(EBuildingBlocksBooleanField::InheritRadialShapeWarp))
	{
		return;
	}

	const EBuildingBlocks_CurvatureAxis::Enum rootCurvatureAxis = GetRootCurvatureAxisAsEnum();
	const float axisSpan = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
		? m_calculatedSize.x
		: m_calculatedSize.y;
	const float posDepth = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
		? rOUT_pos.x
		: rOUT_pos.z;

	float radialTransform = GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
	float halfSpanAngle = 0.0f;
	float baseCenterDepth = 0.0f;
	float halfAxisSpan = 0.0f;
	float parentInnerRadius = 0.0f;
	float radialRadiusSigned = 0.0f;

	if (radialTransform != 0.0f)
	{
		const float sizeDepthCoord = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
			? m_calculatedSize.x
			: m_calculatedSize.z;
		const float depthOffset = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
			? m_postTransformSizeOffset.x
			: m_postTransformSizeOffset.z;
		const float depthRatio = (sizeDepthCoord > FLT_EPSILON) ? (posDepth / sizeDepthCoord) : 0.0f;
		parentInnerRadius = m_appliedInnerRadius;
		const float adjustedDepth = posDepth - depthOffset * depthRatio;

		if (radialTransform <= 0.0f)
		{
			radialRadiusSigned = (parentInnerRadius - adjustedDepth) - radiusOffset;
			baseCenterDepth = parentInnerRadius;
		}
		else
		{
			radialRadiusSigned = adjustedDepth + parentInnerRadius + radiusOffset;
			baseCenterDepth = (((1.0f - depthRatio) * depthOffset) + posDepth + radiusOffset) - radialRadiusSigned;
		}

		halfAxisSpan = axisSpan * 0.5f;
		halfSpanAngle = fabsf(radialTransform) * -gf_PI;
	}
	else if (m_parentNode != nullptr)
	{
		radialTransform = m_parentNode->m_appliedRadialTransform;
		const float nodeDepthPos = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
			? m_calculatedPosition.x
			: m_calculatedPosition.z;
		parentInnerRadius = m_parentNode->m_appliedInnerRadius;
		const float nodeAngle = m_appliedRadialPositionalAngle;
		halfSpanAngle = nodeAngle;

		if (radialTransform <= 0.0f)
		{
			radialRadiusSigned = (parentInnerRadius - nodeDepthPos) - posDepth;
			const float invAngle = -gf_PI - nodeAngle;
			const float negRadius = -(radialRadiusSigned + posDepth);
			baseCenterDepth = cosf(invAngle) * negRadius;
			halfAxisSpan = sinf(invAngle) * negRadius;
		}
		else
		{
			radialRadiusSigned = nodeDepthPos + parentInnerRadius + posDepth;
			const float negRadius = -(radialRadiusSigned - posDepth);
			baseCenterDepth = cosf(nodeAngle) * negRadius;
			halfAxisSpan = sinf(nodeAngle) * negRadius;
		}
	}

	if (radialTransform != 0.0f)
	{
		const float axisCoord = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
			? rOUT_pos.x
			: rOUT_pos.y;
		const float safeAxisSpan = (axisSpan > FLT_EPSILON) ? axisSpan : 1.0f;
		const float fullSpanAngle = halfSpanAngle * 2.0f;
		float targetAngle = halfSpanAngle - (axisCoord / safeAxisSpan) * fullSpanAngle;
		const float safeRadius = (fabsf(radialRadiusSigned) > FLT_EPSILON) ? radialRadiusSigned : 1.0f;
		const float axisMidPoint = axisSpan * 0.5f;

		float gapHeightAngleOffset = 0.0f;
		if (GetField(EBuildingBlocksBooleanField::MaintainGapLength))
		{
			float clampedParentRadius = (fabsf(parentInnerRadius) > FLT_EPSILON) ? parentInnerRadius : 1.0f;
			if (m_parentNode != nullptr)
			{
				const float parentPostOffset = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
					? m_parentNode->m_postTransformSizeOffset.x
					: m_parentNode->m_postTransformSizeOffset.z;
				const float parentSizeSpan = (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
					? m_parentNode->m_calculatedSize.x
					: m_parentNode->m_calculatedSize.z;
				const float candidateRadius = clampedParentRadius - (parentSizeSpan - parentPostOffset);
				clampedParentRadius = (fabsf(candidateRadius) > FLT_EPSILON) ? candidateRadius : 1.0f;
			}
			gapHeightAngleOffset = std::max(0.0f, (m_adjacentSpacing.z / clampedParentRadius) - (m_adjacentSpacing.z / safeRadius));
		}

		if (axisCoord > axisMidPoint)
		{
			if (bFlipDirection)
			{
				targetAngle = (halfSpanAngle - fullSpanAngle) - ((axisSpan - axisCoord) / safeRadius);
			}
			targetAngle += gapHeightAngleOffset;
		}

		if (radialTransform < 0.0f)
		{
			targetAngle = -gf_PI - targetAngle;
		}

		const float outDepth = cosf(targetAngle) * safeRadius + baseCenterDepth;
		const float outAxis = sinf(targetAngle) * safeRadius + halfAxisSpan;
		if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
		{
			rOUT_pos.x = outDepth;
		}
		else
		{
			rOUT_pos.z = outDepth;
		}
		if (rootCurvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1))
		{
			rOUT_pos.x = outAxis;
		}
		else
		{
			rOUT_pos.y = outAxis;
		}
	}
}

bool CBuildingBlocks_SceneNode::IsDirty(uint64 flags) const
{
	return (m_dirtyFlags & flags) != 0;
}

void CBuildingBlocks_SceneNode::SetDirty(uint64 flags, bool bIncludeChildren)
{
	if (HasBoolFlag(eCalculatedIsActive))
	{
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(1));
		EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
	}
	m_dirtyFlags |= flags;

	if (bIncludeChildren)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->SetDirty(flags, true);
		}
	}
}

void CBuildingBlocks_SceneNode::SetChildrenDirty(uint64 flags, bool bRecursive)
{
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->SetDirty(flags, bRecursive);
	}
}

void CBuildingBlocks_SceneNode::CleanDirty(uint64 flags)
{
	m_dirtyFlags &= ~flags;
}

uint64 CBuildingBlocks_SceneNode::GetDirtyFlags() const
{
	return m_dirtyFlags;
}

bool CBuildingBlocks_SceneNode::HasBoolFlag(uint32 flag) const
{
	return (m_boolFlags & flag) != 0;
}

bool CBuildingBlocks_SceneNode::HasAllBoolFlags(uint32 flags) const
{
	return (m_boolFlags & flags) == flags;
}

void CBuildingBlocks_SceneNode::SetBoolFlag(uint32 flag, bool bEnable)
{
	if (bEnable)
	{
		m_boolFlags |= flag;
	}
	else
	{
		m_boolFlags &= ~flag;
	}
}

void CBuildingBlocks_SceneNode::RequestProcessPreparePhase(uint16 flags)
{
	EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
	m_processPrepareFlags |= flags;
}

bool CBuildingBlocks_SceneNode::HasProcessPreparePhase(uint16 flags) const
{
	return (m_processPrepareFlags & flags) != 0;
}

bool CBuildingBlocks_SceneNode::DoesBlockCursorOver() const
{
	return !GetField(EBuildingBlocksBooleanField::IsActive) || HasBoolFlag(eCursorOver);
}

void CBuildingBlocks_SceneNode::SetElementIndex(
	uint16 index,
	const CBindingsURL& rSelectedIndexURL,
	const CBindingsURL& rContainerURL)
{
	m_elementIndex = index;
	m_selectedIndexURL = rSelectedIndexURL;
	m_containerURL = rContainerURL;

	if (!GetField(EBuildingBlocksBooleanField::Instantiated))
	{
		ForEachChild(
			[index, &rSelectedIndexURL, &rContainerURL](CBuildingBlocks_SceneNode* pChild) -> bool
			{
				pChild->SetElementIndex(index, rSelectedIndexURL, rContainerURL);
				return true;
			},
			true);
	}
}

CBuildingBlocks_SceneNode* CBuildingBlocks_SceneNode::GetChildByElementIndex(uint16 index) const
{
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (pChild->m_elementIndex == index)
		{
			return pChild;
		}
	}
	return nullptr;
}

void CBuildingBlocks_SceneNode::AddPullBinding(const CBindingsURL& rVariable)
{
	if (std::find(m_pulledVariables.begin(), m_pulledVariables.end(), rVariable) == m_pulledVariables.end())
	{
		m_pulledVariables.push_back(rVariable);
	}
}

void CBuildingBlocks_SceneNode::AddNumberTransition(
	EBuildingBlocksNumberField::Enum field,
	float duration,
	float delay,
	bool timescaleIndependent,
	const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction)
{
	if (GetFieldUpdaterSettings(field).IsValid())
	{
		if (CBuildingBlocksNumberFieldUpdater* pUpdater = GetFieldUpdater(field, true))
		{
			pUpdater->SetTransition(duration, delay, timescaleIndependent, &rTimingFunction);
			if (pUpdater->GetHasTransition())
			{
				EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
				m_processPrepareFlags |= 4;
			}
		}
	}
}

void CBuildingBlocks_SceneNode::AddColorTransition(
	EBuildingBlocksColorField::Enum field,
	float duration,
	float delay,
	bool timescaleIndependent,
	const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction)
{
	if (GetFieldUpdaterSettings(field).IsValid())
	{
		if (CBuildingBlocksColorFieldUpdater* pUpdater = GetFieldUpdater(field, true))
		{
			pUpdater->SetTransition(duration, delay, timescaleIndependent, &rTimingFunction);
			if (pUpdater->GetHasTransition())
			{
				EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
				m_processPrepareFlags |= 4;
			}
		}
	}
}

void CBuildingBlocks_SceneNode::InitializeNumberTransition(EBuildingBlocksNumberField::Enum field)
{
	if (CBuildingBlocksNumberFieldUpdater* pUpdater = GetFieldUpdater(field, false))
	{
		pUpdater->InitializeTransition();
	}
}

void CBuildingBlocks_SceneNode::InitializeColorTransition(EBuildingBlocksColorField::Enum field)
{
	if (CBuildingBlocksColorFieldUpdater* pUpdater = GetFieldUpdater(field, false))
	{
		pUpdater->InitializeTransition();
	}
}

void CBuildingBlocks_SceneNode::ClearTransitions()
{
	for (std::pair<const EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>>& rEntry : m_numberFieldUpdaters)
	{
		rEntry.second->ClearTransition();
	}

	for (std::pair<const EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>>& rEntry : m_colorFieldUpdaters)
	{
		rEntry.second->ClearTransition();
	}
}

void CBuildingBlocks_SceneNode::AddAnimation(const SBuildingBlocks_Animation& rAnimation)
{
	if (rAnimation.m_duration <= 0.0f)
	{
		return;
	}

	const SBuildingBlocks_TimelineTypeBaseDef* pTimeline = rAnimation.m_animationTimeline.get();
	if (pTimeline == nullptr)
	{
		return;
	}

	if (!rAnimation.m_additive)
	{
		for (std::pair<const EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>>& rEntry : m_colorFieldUpdaters)
		{
			rEntry.second->ClearAnimation();
		}

		for (std::pair<const EBuildingBlocksLocalizationField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>>>& rEntry : m_localizationFieldUpdaters)
		{
			rEntry.second->ClearAnimation();
		}

		for (std::pair<const EBuildingBlocksStringField::Enum, std::unique_ptr<CBuildingBlocksStringFieldUpdater>>& rEntry : m_stringFieldUpdaters)
		{
			rEntry.second->ClearAnimation();
		}

		for (std::pair<const EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>>& rEntry : m_numberFieldUpdaters)
		{
			rEntry.second->ClearAnimation();
		}

		for (std::pair<const EBuildingBlocksIntegerField::Enum, std::unique_ptr<CBuildingBlocksIntegerFieldUpdater>>& rEntry : m_integerFieldUpdaters)
		{
			rEntry.second->ClearAnimation();
		}

		for (std::pair<const EBuildingBlocksBooleanField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>>>& rEntry : m_booleanFieldUpdaters)
		{
			rEntry.second->ClearAnimation();
		}
	}

	const DataCoreArray<SBuildingBlocks_KeyframeDef>* pKeyframes = pTimeline->GetKeyframes();
	if (pKeyframes == nullptr)
	{
		return;
	}

	std::array<std::vector<SBuildingBlocks_FieldAnimationKeyframeData<bool>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<bool>*>>, 84> booleanFieldKeyframes;
	std::array<std::vector<SBuildingBlocks_FieldAnimationKeyframeData<int64>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<int64>*>>, 66> integerFieldKeyframes;
	std::array<std::vector<SBuildingBlocks_FieldAnimationKeyframeData<float>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<float>*>>, 147> numberFieldKeyframes;
	std::array<std::vector<SBuildingBlocks_FieldAnimationKeyframeData<CryStringT<char>>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<CryStringT<char>>*>>, 57> stringFieldKeyframes;
	std::array<std::vector<SBuildingBlocks_FieldAnimationKeyframeData<CLocString>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<CLocString>*>>, 12> localizationFieldKeyframes;
	std::array<std::vector<SBuildingBlocks_FieldAnimationKeyframeData<ColorB>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<ColorB>*>>, 27> colorFieldKeyframes;

	const uint32 animationUID = rAnimation.GetUID();
	const bool bHasDynamicStartTime = !rAnimation.m_DynamicStartTimeBindingName.empty();
	bool bHasStartTimeOverride = false;
	CTimeValue animationStartTime;

	for (const SBuildingBlocks_KeyframeDef& rKeyframe : *pKeyframes)
	{
		for (const SBuildingBlocks_KeyframeModifierDataDef& rModifierData : rKeyframe.m_modifiers)
		{
			const SBuildingBlocks_FieldModifierBaseDef* pModifier = rModifierData.m_modifier.get();
			if (pModifier == nullptr)
			{
				continue;
			}

			const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction = rModifierData.m_timingFunction.get();
			switch (pModifier->GetType())
			{
			case static_cast<EBindingsVariantType>(6):
			{
				if (const SBuildingBlocks_FieldModifierColorDef* pColorModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierColorDef>(pModifier))
				{
					const EBuildingBlocksColorField::Enum field = pColorModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 27,
						"EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
					if (field >= 0 && field < 27)
					{
						SBuildingBlocks_FieldAnimationKeyframeData<ColorB>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<ColorB>();
						pKeyframeData->m_pTimingFunction = pTimingFunction;
						pKeyframeData->m_value = pColorModifier->m_color.Get().GetColor(GetEnvironment(), false);
						pKeyframeData->m_percent = rKeyframe.m_percent;
						colorFieldKeyframes[field].push_back(pKeyframeData);
						if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
						{
							if (const CBuildingBlocksColorFieldUpdater* pExisting = GetFieldUpdater(field, false))
							{
								if (pExisting->HasAnimationUID(animationUID))
								{
									animationStartTime = pExisting->GetAnimationStartTime();
									bHasStartTimeOverride = true;
								}
							}
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(5):
			{
				if (const SBuildingBlocks_FieldModifierLocalizationDef* pLocModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierLocalizationDef>(pModifier))
				{
					const EBuildingBlocksLocalizationField::Enum field = pLocModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 12,
						"EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
					if (field >= 0 && field < 12)
					{
						SBuildingBlocks_FieldAnimationKeyframeData<CLocString>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<CLocString>();
						pKeyframeData->m_pTimingFunction = pTimingFunction;
						pKeyframeData->m_value = CLocString(pLocModifier->m_value);
						pKeyframeData->m_percent = rKeyframe.m_percent;
						localizationFieldKeyframes[field].push_back(pKeyframeData);
						if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
						{
							if (const CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* pExisting = GetFieldUpdater(field, false))
							{
								if (pExisting->HasAnimationUID(animationUID))
								{
									animationStartTime = pExisting->GetAnimationStartTime();
									bHasStartTimeOverride = true;
								}
							}
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(4):
			{
				if (const SBuildingBlocks_FieldModifierStringDef* pStrModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierStringDef>(pModifier))
				{
					const EBuildingBlocksStringField::Enum field = pStrModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 57,
						"EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
					if (field >= 0 && field < 57)
					{
						SBuildingBlocks_FieldAnimationKeyframeData<CryStringT<char>>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<CryStringT<char>>();
						pKeyframeData->m_pTimingFunction = pTimingFunction;
						pKeyframeData->m_value = pStrModifier->m_value.c_str();
						pKeyframeData->m_percent = rKeyframe.m_percent;
						stringFieldKeyframes[field].push_back(pKeyframeData);
						if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
						{
							if (const CBuildingBlocksStringFieldUpdater* pExisting = GetFieldUpdater(field, false))
							{
								if (pExisting->HasAnimationUID(animationUID))
								{
									animationStartTime = pExisting->GetAnimationStartTime();
									bHasStartTimeOverride = true;
								}
							}
						}
					}
				}
				else if (const SBuildingBlocks_FieldModifierRecordRefDef* pRecordRefModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierRecordRefDef>(pModifier))
				{
					if (const SBuildingBlocks_FieldModifierRecordRefBaseDef* pRefBase = pRecordRefModifier->m_field.get())
					{
						const EBuildingBlocksStringField::Enum field = pRefBase->GetField();
						CRY_ASSERT_MESSAGE(
							field >= 0 && field < 57,
							"EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
						if (field >= 0 && field < 57)
						{
							SBuildingBlocks_FieldAnimationKeyframeData<CryStringT<char>>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<CryStringT<char>>();
							pKeyframeData->m_pTimingFunction = pTimingFunction;
							pKeyframeData->m_value = pRefBase->GetValue();
							pKeyframeData->m_percent = rKeyframe.m_percent;
							stringFieldKeyframes[field].push_back(pKeyframeData);
							if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
							{
								if (const CBuildingBlocksStringFieldUpdater* pExisting = GetFieldUpdater(field, false))
								{
									if (pExisting->HasAnimationUID(animationUID))
									{
										animationStartTime = pExisting->GetAnimationStartTime();
										bHasStartTimeOverride = true;
									}
								}
							}
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(3):
			{
				if (const SBuildingBlocks_FieldModifierNumberDef* pNumModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierNumberDef>(pModifier))
				{
					const EBuildingBlocksNumberField::Enum field = pNumModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 147,
						"EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
					if (field >= 0 && field < 147)
					{
						SBuildingBlocks_FieldAnimationKeyframeData<float>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<float>();
						pKeyframeData->m_pTimingFunction = pTimingFunction;
						pKeyframeData->m_value = pNumModifier->m_value;
						pKeyframeData->m_percent = rKeyframe.m_percent;
						numberFieldKeyframes[field].push_back(pKeyframeData);
						if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
						{
							if (const CBuildingBlocksNumberFieldUpdater* pExisting = GetFieldUpdater(field, false))
							{
								if (pExisting->HasAnimationUID(animationUID))
								{
									animationStartTime = pExisting->GetAnimationStartTime();
									bHasStartTimeOverride = true;
								}
							}
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(2):
			{
				if (const SBuildingBlocks_FieldModifierIntegerDef* pIntModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierIntegerDef>(pModifier))
				{
					const EBuildingBlocksIntegerField::Enum field = pIntModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 66,
						"EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
					if (field >= 0 && field < 66)
					{
						SBuildingBlocks_FieldAnimationKeyframeData<int64>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<int64>();
						pKeyframeData->m_pTimingFunction = pTimingFunction;
						pKeyframeData->m_value = pIntModifier->m_value;
						pKeyframeData->m_percent = rKeyframe.m_percent;
						integerFieldKeyframes[field].push_back(pKeyframeData);
						if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
						{
							if (const CBuildingBlocksIntegerFieldUpdater* pExisting = GetFieldUpdater(field, false))
							{
								if (pExisting->HasAnimationUID(animationUID))
								{
									animationStartTime = pExisting->GetAnimationStartTime();
									bHasStartTimeOverride = true;
								}
							}
						}
					}
				}
				else if (const SBuildingBlocks_FieldModifierEnumeratedDef* pEnumModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierEnumeratedDef>(pModifier))
				{
					if (const SBuildingBlocks_FieldModifierEnumeratedBaseDef* pEnumBase = pEnumModifier->m_field.get())
					{
						const EBuildingBlocksIntegerField::Enum field = pEnumBase->GetField();
						CRY_ASSERT_MESSAGE(
							field >= 0 && field < 66,
							"EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
						if (field >= 0 && field < 66)
						{
							SBuildingBlocks_FieldAnimationKeyframeData<int64>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<int64>();
							pKeyframeData->m_pTimingFunction = pTimingFunction;
							pKeyframeData->m_value = pEnumBase->GetValue();
							pKeyframeData->m_percent = rKeyframe.m_percent;
							integerFieldKeyframes[field].push_back(pKeyframeData);
							if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
							{
								if (const CBuildingBlocksIntegerFieldUpdater* pExisting = GetFieldUpdater(field, false))
								{
									if (pExisting->HasAnimationUID(animationUID))
									{
										animationStartTime = pExisting->GetAnimationStartTime();
										bHasStartTimeOverride = true;
									}
								}
							}
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(1):
			{
				if (const SBuildingBlocks_FieldModifierBooleanDef* pBoolModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierBooleanDef>(pModifier))
				{
					const EBuildingBlocksBooleanField::Enum field = pBoolModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 84,
						"EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
					if (field >= 0 && field < 84)
					{
						SBuildingBlocks_FieldAnimationKeyframeData<bool>* const pKeyframeData = new SBuildingBlocks_FieldAnimationKeyframeData<bool>();
						pKeyframeData->m_pTimingFunction = pTimingFunction;
						pKeyframeData->m_value = pBoolModifier->m_value;
						pKeyframeData->m_percent = rKeyframe.m_percent;
						booleanFieldKeyframes[field].push_back(pKeyframeData);
						if (!bHasDynamicStartTime && !rAnimation.m_timeSync)
						{
							if (const CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* pExisting = GetFieldUpdater(field, false))
							{
								if (pExisting->HasAnimationUID(animationUID))
								{
									animationStartTime = pExisting->GetAnimationStartTime();
									bHasStartTimeOverride = true;
								}
							}
						}
					}
				}
				break;
			}
			default:
				break;
			}
		}
	}

	std::vector<IBuildingBlocksAnimationUpdater*>* pDynamicStartTimeUpdaters = nullptr;
	if (bHasDynamicStartTime)
	{
		CBindingsURL staticURL;
		const CBindingsURL dynamicStartTimeURL = ResolveAndRegisterDynamicURL(rAnimation.m_DynamicStartTimeBindingName.c_str(), staticURL);
		SDynamicStartTimeListener* pListener = nullptr;
		for (SDynamicStartTimeListener& rListener : m_dynamicStartTimeListeners)
		{
			if (rListener.m_dynamicStartTimeURL == dynamicStartTimeURL)
			{
				pListener = &rListener;
				break;
			}
		}
		if (pListener == nullptr)
		{
			m_dynamicStartTimeListeners.emplace_back(dynamicStartTimeURL, std::vector<IBuildingBlocksAnimationUpdater*>());
			pListener = &m_dynamicStartTimeListeners.back();
		}
		pDynamicStartTimeUpdaters = &pListener->m_fieldUpdaters;

		if (IBindingsVariableService* pVariableService = m_pEnvironment->ObtainVariableService())
		{
			if (const IBindingsVariable* pVariable = pVariableService->GetVariable(dynamicStartTimeURL))
			{
				animationStartTime = CTimeValue(static_cast<float>(pVariable->GetAsDouble()));
				bHasStartTimeOverride = true;
			}
		}
	}

	for (size_t i = 0; i < colorFieldKeyframes.size(); ++i)
	{
		if (!colorFieldKeyframes[i].empty())
		{
			if (CBuildingBlocksColorFieldUpdater* pUpdater = GetFieldUpdater(static_cast<EBuildingBlocksColorField::Enum>(i), true))
			{
				if (!pUpdater->HasAnimationUID(animationUID))
				{
					pUpdater->SetAnimation(rAnimation, colorFieldKeyframes[i]);
					if (pDynamicStartTimeUpdaters != nullptr
						&& std::find(pDynamicStartTimeUpdaters->begin(), pDynamicStartTimeUpdaters->end(), pUpdater) == pDynamicStartTimeUpdaters->end())
					{
						pDynamicStartTimeUpdaters->push_back(pUpdater);
					}
					if (bHasStartTimeOverride)
					{
						pUpdater->SetAnimationStartTime(animationStartTime);
					}
				}
			}
		}
	}

	for (size_t i = 0; i < localizationFieldKeyframes.size(); ++i)
	{
		if (!localizationFieldKeyframes[i].empty())
		{
			if (CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* pUpdater = GetFieldUpdater(static_cast<EBuildingBlocksLocalizationField::Enum>(i), true))
			{
				if (!pUpdater->HasAnimationUID(animationUID))
				{
					pUpdater->SetAnimation(rAnimation, localizationFieldKeyframes[i]);
					if (pDynamicStartTimeUpdaters != nullptr
						&& std::find(pDynamicStartTimeUpdaters->begin(), pDynamicStartTimeUpdaters->end(), pUpdater) == pDynamicStartTimeUpdaters->end())
					{
						pDynamicStartTimeUpdaters->push_back(pUpdater);
					}
					if (bHasStartTimeOverride)
					{
						pUpdater->SetAnimationStartTime(animationStartTime);
					}
				}
			}
		}
	}

	for (size_t i = 0; i < stringFieldKeyframes.size(); ++i)
	{
		if (!stringFieldKeyframes[i].empty())
		{
			if (CBuildingBlocksStringFieldUpdater* pUpdater = GetFieldUpdater(static_cast<EBuildingBlocksStringField::Enum>(i), true))
			{
				if (!pUpdater->HasAnimationUID(animationUID))
				{
					pUpdater->SetAnimation(rAnimation, stringFieldKeyframes[i]);
					if (pDynamicStartTimeUpdaters != nullptr
						&& std::find(pDynamicStartTimeUpdaters->begin(), pDynamicStartTimeUpdaters->end(), pUpdater) == pDynamicStartTimeUpdaters->end())
					{
						pDynamicStartTimeUpdaters->push_back(pUpdater);
					}
					if (bHasStartTimeOverride)
					{
						pUpdater->SetAnimationStartTime(animationStartTime);
					}
				}
			}
		}
	}

	for (size_t i = 0; i < numberFieldKeyframes.size(); ++i)
	{
		if (!numberFieldKeyframes[i].empty())
		{
			if (CBuildingBlocksNumberFieldUpdater* pUpdater = GetFieldUpdater(static_cast<EBuildingBlocksNumberField::Enum>(i), true))
			{
				if (!pUpdater->HasAnimationUID(animationUID))
				{
					pUpdater->SetAnimation(rAnimation, numberFieldKeyframes[i]);
					if (pDynamicStartTimeUpdaters != nullptr
						&& std::find(pDynamicStartTimeUpdaters->begin(), pDynamicStartTimeUpdaters->end(), pUpdater) == pDynamicStartTimeUpdaters->end())
					{
						pDynamicStartTimeUpdaters->push_back(pUpdater);
					}
					if (bHasStartTimeOverride)
					{
						pUpdater->SetAnimationStartTime(animationStartTime);
					}
				}
			}
		}
	}

	for (size_t i = 0; i < integerFieldKeyframes.size(); ++i)
	{
		if (!integerFieldKeyframes[i].empty())
		{
			if (CBuildingBlocksIntegerFieldUpdater* pUpdater = GetFieldUpdater(static_cast<EBuildingBlocksIntegerField::Enum>(i), true))
			{
				if (!pUpdater->HasAnimationUID(animationUID))
				{
					pUpdater->SetAnimation(rAnimation, integerFieldKeyframes[i]);
					if (pDynamicStartTimeUpdaters != nullptr
						&& std::find(pDynamicStartTimeUpdaters->begin(), pDynamicStartTimeUpdaters->end(), pUpdater) == pDynamicStartTimeUpdaters->end())
					{
						pDynamicStartTimeUpdaters->push_back(pUpdater);
					}
					if (bHasStartTimeOverride)
					{
						pUpdater->SetAnimationStartTime(animationStartTime);
					}
				}
			}
		}
	}

	for (size_t i = 0; i < booleanFieldKeyframes.size(); ++i)
	{
		if (!booleanFieldKeyframes[i].empty())
		{
			if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* pUpdater = GetFieldUpdater(static_cast<EBuildingBlocksBooleanField::Enum>(i), true))
			{
				if (!pUpdater->HasAnimationUID(animationUID))
				{
					pUpdater->SetAnimation(rAnimation, booleanFieldKeyframes[i]);
					if (pDynamicStartTimeUpdaters != nullptr
						&& std::find(pDynamicStartTimeUpdaters->begin(), pDynamicStartTimeUpdaters->end(), pUpdater) == pDynamicStartTimeUpdaters->end())
					{
						pDynamicStartTimeUpdaters->push_back(pUpdater);
					}
					if (bHasStartTimeOverride)
					{
						pUpdater->SetAnimationStartTime(animationStartTime);
					}
				}
			}
		}
	}

	EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(2));
	IncrementAnimation(false);
}

void CBuildingBlocks_SceneNode::ClearAnimation(const SBuildingBlocks_Animation& rAnimation)
{
	const SBuildingBlocks_TimelineTypeBaseDef* pTimeline = rAnimation.m_animationTimeline.get();
	if (pTimeline == nullptr)
	{
		return;
	}

	const DataCoreArray<SBuildingBlocks_KeyframeDef>* pKeyframes = pTimeline->GetKeyframes();
	if (pKeyframes == nullptr)
	{
		return;
	}

	for (const SBuildingBlocks_KeyframeDef& rKeyframe : *pKeyframes)
	{
		for (const SBuildingBlocks_KeyframeModifierDataDef& rModifierData : rKeyframe.m_modifiers)
		{
			const SBuildingBlocks_FieldModifierBaseDef* pModifier = rModifierData.m_modifier.get();
			if (pModifier == nullptr)
			{
				continue;
			}

			switch (pModifier->GetType())
			{
			case static_cast<EBindingsVariantType>(6):
			{
				if (const SBuildingBlocks_FieldModifierColorDef* pColorModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierColorDef>(pModifier))
				{
					const EBuildingBlocksColorField::Enum field = pColorModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 27,
						"EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
					if (CBuildingBlocksColorFieldUpdater* pUpdater = GetFieldUpdater(field, false))
					{
						pUpdater->ClearAnimation();
						pUpdater->UpdateValue(pUpdater->GetDefaultValue());
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(5):
			{
				if (const SBuildingBlocks_FieldModifierLocalizationDef* pLocModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierLocalizationDef>(pModifier))
				{
					const EBuildingBlocksLocalizationField::Enum field = pLocModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 12,
						"EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
					if (CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* pUpdater = GetFieldUpdater(field, false))
					{
						pUpdater->ClearAnimation();
						pUpdater->UpdateValue(pUpdater->GetDefaultValue());
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(4):
			{
				if (const SBuildingBlocks_FieldModifierStringDef* pStrModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierStringDef>(pModifier))
				{
					const EBuildingBlocksStringField::Enum field = pStrModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 57,
						"EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
					if (CBuildingBlocksStringFieldUpdater* pUpdater = GetFieldUpdater(field, false))
					{
						pUpdater->ClearAnimation();
						pUpdater->UpdateValue(pUpdater->GetDefaultValue());
					}
				}
				else if (const SBuildingBlocks_FieldModifierRecordRefDef* pRecordRefModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierRecordRefDef>(pModifier))
				{
					if (const SBuildingBlocks_FieldModifierRecordRefBaseDef* pRefBase = pRecordRefModifier->m_field.get())
					{
						const EBuildingBlocksStringField::Enum field = pRefBase->GetField();
						CRY_ASSERT_MESSAGE(
							field >= 0 && field < 57,
							"EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
						if (CBuildingBlocksStringFieldUpdater* pUpdater = GetFieldUpdater(field, false))
						{
							pUpdater->ClearAnimation();
							pUpdater->UpdateValue(pUpdater->GetDefaultValue());
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(3):
			{
				if (const SBuildingBlocks_FieldModifierNumberDef* pNumModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierNumberDef>(pModifier))
				{
					const EBuildingBlocksNumberField::Enum field = pNumModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 147,
						"EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
					if (CBuildingBlocksNumberFieldUpdater* pUpdater = GetFieldUpdater(field, false))
					{
						pUpdater->ClearAnimation();
						pUpdater->UpdateValue(pUpdater->GetDefaultValue());
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(2):
			{
				if (const SBuildingBlocks_FieldModifierIntegerDef* pIntModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierIntegerDef>(pModifier))
				{
					const EBuildingBlocksIntegerField::Enum field = pIntModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 66,
						"EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
					if (CBuildingBlocksIntegerFieldUpdater* pUpdater = GetFieldUpdater(field, false))
					{
						pUpdater->ClearAnimation();
						pUpdater->UpdateValue(pUpdater->GetDefaultValue());
					}
				}
				else if (const SBuildingBlocks_FieldModifierEnumeratedDef* pEnumModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierEnumeratedDef>(pModifier))
				{
					if (const SBuildingBlocks_FieldModifierEnumeratedBaseDef* pEnumBase = pEnumModifier->m_field.get())
					{
						const EBuildingBlocksIntegerField::Enum field = pEnumBase->GetField();
						CRY_ASSERT_MESSAGE(
							field >= 0 && field < 66,
							"EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
						if (CBuildingBlocksIntegerFieldUpdater* pUpdater = GetFieldUpdater(field, false))
						{
							pUpdater->ClearAnimation();
							pUpdater->UpdateValue(pUpdater->GetDefaultValue());
						}
					}
				}
				break;
			}
			case static_cast<EBindingsVariantType>(1):
			{
				if (const SBuildingBlocks_FieldModifierBooleanDef* pBoolModifier = DataCore_DynamicCast<SBuildingBlocks_FieldModifierBooleanDef>(pModifier))
				{
					const EBuildingBlocksBooleanField::Enum field = pBoolModifier->m_field;
					CRY_ASSERT_MESSAGE(
						field >= 0 && field < 84,
						"EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
					if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* pUpdater = GetFieldUpdater(field, false))
					{
						pUpdater->ClearAnimation();
						pUpdater->UpdateValue(pUpdater->GetDefaultValue());
					}
				}
				break;
			}
			default:
				break;
			}
		}
	}
}

void CBuildingBlocks_SceneNode::RestartAllAnimations()
{
	for (std::pair<const EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>>& rEntry : m_colorFieldUpdaters)
	{
		rEntry.second->ResetAnimation();
	}

	for (std::pair<const EBuildingBlocksLocalizationField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>>>& rEntry : m_localizationFieldUpdaters)
	{
		rEntry.second->ResetAnimation();
	}

	for (std::pair<const EBuildingBlocksStringField::Enum, std::unique_ptr<CBuildingBlocksStringFieldUpdater>>& rEntry : m_stringFieldUpdaters)
	{
		rEntry.second->ResetAnimation();
	}

	for (std::pair<const EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>>& rEntry : m_numberFieldUpdaters)
	{
		rEntry.second->ResetAnimation();
	}

	for (std::pair<const EBuildingBlocksIntegerField::Enum, std::unique_ptr<CBuildingBlocksIntegerFieldUpdater>>& rEntry : m_integerFieldUpdaters)
	{
		rEntry.second->ResetAnimation();
	}

	for (std::pair<const EBuildingBlocksBooleanField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>>>& rEntry : m_booleanFieldUpdaters)
	{
		rEntry.second->ResetAnimation();
	}
}

bool CBuildingBlocks_SceneNode::ShouldRenderDebug() const
{
	const char* const szWidgetFilter = g_pCIGUICVars->ui_buildingBlocks.widgetFilter;
	if (szWidgetFilter != nullptr && szWidgetFilter[0] != '\0')
	{
		CryStringT<char> widgetFilter(szWidgetFilter);
		CryStringT<char> widgetName(m_rDef->m_name.c_str());
		widgetFilter.MakeLower();
		widgetName.MakeLower();
		return strstr(widgetFilter.c_str(), widgetName.c_str()) == nullptr;
	}
	return true;
}

bool CBuildingBlocks_SceneNode::HasSubObjectOrdering() const
{
	if ((GetSupportedRenderers() & (RendererBit(static_cast<EBuildingBlocks_RendererType::Enum>(2)) | RendererBit(EBuildingBlocks_RendererType::Paint))) != 0)
	{
		if (m_rDef->GetWidgetType() == EBuildingBlocks_WidgetType::eWT_Canvas)
		{
			return true;
		}
		if (const CBuildingBlocks_OverflowPolicy* pOverflowPolicy = QueryPolicy<CBuildingBlocks_OverflowPolicy>())
		{
			const EBuildingBlocks_OverflowBehavior::Enum overflowBehavior = pOverflowPolicy->GetOverflowBehavior();
			if (overflowBehavior == EBuildingBlocks_OverflowBehavior::Clip
				|| overflowBehavior == EBuildingBlocks_OverflowBehavior::ClipFade)
			{
				return true;
			}
		}
	}
	return false;
}

IBuildingBlocksCanvasEnvironment* CBuildingBlocks_SceneNode::GetEnvironment() const
{
	return (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetWidthBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::WidthBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::WidthBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::WidthBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetHeightBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::HeightBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::HeightBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::HeightBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetDepthBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::DepthBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::DepthBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::DepthBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetMinWidthBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::MinWidthBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::MinWidthBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::MinWidthBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetMinHeightBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::MinHeightBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::MinHeightBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::MinHeightBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetMaxWidthBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::MaxWidthBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::MaxWidthBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::MaxWidthBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetMaxHeightBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::MaxHeightBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::MaxHeightBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::MaxHeightBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetBorderTopLeftRadiusBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::BorderTopLeftRadiusBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::BorderTopLeftRadiusBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::BorderTopLeftRadiusBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetBorderTopRightRadiusBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::BorderTopRightRadiusBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::BorderTopRightRadiusBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::BorderTopRightRadiusBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetBorderBottomRightRadiusBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::BorderBottomRightRadiusBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::BorderBottomRightRadiusBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::BorderBottomRightRadiusBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetBorderBottomLeftRadiusBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::BorderBottomLeftRadiusBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::BorderBottomLeftRadiusBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::BorderBottomLeftRadiusBehavior));
}

EBuildingBlocks_LayoutPolicyType::Enum CBuildingBlocks_SceneNode::GetLayoutPolicyAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::LayoutPolicy) >= 0 && GetField(EBuildingBlocksIntegerField::LayoutPolicy) < EBuildingBlocks_LayoutPolicyType::COUNT,
		"EBuildingBlocks_LayoutPolicyType : Type out of bounds");
	return static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(GetField(EBuildingBlocksIntegerField::LayoutPolicy));
}

EBuildingBlocks_ScrollPolicyType::Enum CBuildingBlocks_SceneNode::GetScrollPolicyAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::ScrollPolicy) >= 0 && GetField(EBuildingBlocksIntegerField::ScrollPolicy) < EBuildingBlocks_ScrollPolicyType::COUNT,
		"EBuildingBlocks_ScrollPolicyType : Type out of bounds");
	return static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(GetField(EBuildingBlocksIntegerField::ScrollPolicy));
}

EBuildingBlocks_DropTargetPolicyType::Enum CBuildingBlocks_SceneNode::GetDropTargetPolicyAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::DropTargetPolicy) >= 0 && GetField(EBuildingBlocksIntegerField::DropTargetPolicy) < EBuildingBlocks_DropTargetPolicyType::COUNT,
		"EBuildingBlocks_DropTargetPolicyType : Type out of bounds");
	return static_cast<EBuildingBlocks_DropTargetPolicyType::Enum>(GetField(EBuildingBlocksIntegerField::DropTargetPolicy));
}

EBuildingBlocks_DraggablePolicyType::Enum CBuildingBlocks_SceneNode::GetDraggablePolicyAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::DraggablePolicy) >= 0 && GetField(EBuildingBlocksIntegerField::DraggablePolicy) < EBuildingBlocks_DraggablePolicyType::COUNT,
		"EBuildingBlocks_DraggablePolicyType : Type out of bounds");
	return static_cast<EBuildingBlocks_DraggablePolicyType::Enum>(GetField(EBuildingBlocksIntegerField::DraggablePolicy));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetSegmentSizeBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::SegmentSizeBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::SegmentSizeBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::SegmentSizeBehavior));
}

EBuildingBlocks_SizeBehavior::Enum CBuildingBlocks_SceneNode::GetSegmentSpacingBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::SegmentSpacingSizeBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::SegmentSpacingSizeBehavior) < EBuildingBlocks_SizeBehavior::COUNT,
		"EBuildingBlocks_SizeBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SizeBehavior::Enum>(GetField(EBuildingBlocksIntegerField::SegmentSpacingSizeBehavior));
}

EBuildingBlocks_CurvatureAxis::Enum CBuildingBlocks_SceneNode::GetCurvatureAxisAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::CurvatureAxis) >= 0 && GetField(EBuildingBlocksIntegerField::CurvatureAxis) < EBuildingBlocks_CurvatureAxis::COUNT,
		"EBuildingBlocks_CurvatureAxis : Type out of bounds");
	return static_cast<EBuildingBlocks_CurvatureAxis::Enum>(GetField(EBuildingBlocksIntegerField::CurvatureAxis));
}

EBuildingBlocks_CurvatureAxis::Enum CBuildingBlocks_SceneNode::GetRootCurvatureAxisAsEnum() const
{
	const CBuildingBlocks_SceneNode* pNode = this;
	while (pNode->m_parentNode != nullptr && pNode->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f)
	{
		pNode = pNode->m_parentNode;
	}
	return pNode->GetCurvatureAxisAsEnum();
}

EBuildingBlocks_StrokeAlignment::Enum CBuildingBlocks_SceneNode::GetStrokeAlignmentAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::StrokeAlignment) >= 0 && GetField(EBuildingBlocksIntegerField::StrokeAlignment) < EBuildingBlocks_StrokeAlignment::COUNT,
		"EBuildingBlocks_StrokeAlignment : Type out of bounds");
	return static_cast<EBuildingBlocks_StrokeAlignment::Enum>(GetField(EBuildingBlocksIntegerField::StrokeAlignment));
}

EBuildingBlocks_SegmentProgressBehavior::Enum CBuildingBlocks_SceneNode::GetSegmentProgressBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::SegmentProgressBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::SegmentProgressBehavior) < EBuildingBlocks_SegmentProgressBehavior::COUNT,
		"EBuildingBlocks_SegmentProgressBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SegmentProgressBehavior::Enum>(GetField(EBuildingBlocksIntegerField::SegmentProgressBehavior));
}

EBuildingBlocks_SVGScalingBehavior::Enum CBuildingBlocks_SceneNode::GetScalingBehaviorAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::SvgScalingBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::SvgScalingBehavior) < EBuildingBlocks_SVGScalingBehavior::COUNT,
		"EBuildingBlocks_SVGScalingBehavior : Type out of bounds");
	return static_cast<EBuildingBlocks_SVGScalingBehavior::Enum>(GetField(EBuildingBlocksIntegerField::SvgScalingBehavior));
}

EBuildingBlocks_DustParticleMovementRestriction::Enum CBuildingBlocks_SceneNode::GetMovementRestrictionAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::DustParticleMovementRestriction) >= 0 && GetField(EBuildingBlocksIntegerField::DustParticleMovementRestriction) < EBuildingBlocks_DustParticleMovementRestriction::COUNT,
		"EBuildingBlocks_DustParticleMovementRestriction : Type out of bounds");
	return static_cast<EBuildingBlocks_DustParticleMovementRestriction::Enum>(GetField(EBuildingBlocksIntegerField::DustParticleMovementRestriction));
}

EBuildingBlocks_CaseModifierType::Enum CBuildingBlocks_SceneNode::GetCaseModifierAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::CaseModifier) >= 0 && GetField(EBuildingBlocksIntegerField::CaseModifier) < EBuildingBlocks_CaseModifierType::COUNT,
		"EBuildingBlocks_CaseModifierType : Type out of bounds");
	return static_cast<EBuildingBlocks_CaseModifierType::Enum>(GetField(EBuildingBlocksIntegerField::CaseModifier));
}

EBuildingBlocks_ImageScalingMethod::Enum CBuildingBlocks_SceneNode::GetImageScalingMethodAsEnum() const
{
	CRY_ASSERT_MESSAGE(
		GetField(EBuildingBlocksIntegerField::ImageScalingBehavior) >= 0 && GetField(EBuildingBlocksIntegerField::ImageScalingBehavior) < EBuildingBlocks_ImageScalingMethod::COUNT,
		"EBuildingBlocks_ImageScalingMethod : Type out of bounds");
	return static_cast<EBuildingBlocks_ImageScalingMethod::Enum>(GetField(EBuildingBlocksIntegerField::ImageScalingBehavior));
}

const char* CBuildingBlocks_SceneNode::GetName() const
{
	return m_rDef->m_name.c_str();
}

const CTagList& CBuildingBlocks_SceneNode::GetStyleTags() const
{
	return m_styleTagList;
}

void CBuildingBlocks_SceneNode::UpdateStyles()
{
	if (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles != 0)
	{
		if (HasBoolFlag(eHierarchyChanged) || m_styleConditionInterests != 0)
		{
			const bool bTagsAdded = HasBoolFlag(eTagsAdded) && !HasBoolFlag(eTagsRemoved);
			ApplyStyleDef_V1(HasBoolFlag(eTagsRemoved), bTagsAdded);
			SetBoolFlag(eHierarchyChanged | eTagsAdded | eTagsRemoved, false);
			m_styleConditionInterests = 0;
		}
		return;
	}

	if ((m_boolFlags & (eTagsChanged | eHierarchyChanged)) == 0)
	{
		return;
	}

	const bool bHasRemovedTags = m_removedTags.HasTags();
	const bool bHasAddedTags = m_addedTags.HasTags();
	if (bHasRemovedTags)
	{
		SBuildingBlocks_StyleDef::ResetStylesByTag(*this, m_removedTags);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->ResetStyleDefByTag(m_removedTags, true);
		}
		AddAnimation(m_rDef->m_animation);
		m_styleTagList.RemoveTags(m_removedTags);
	}

	bool bSkipResetTransitions = false;
	if (bHasAddedTags)
	{
		m_styleTagList.AddTags(m_addedTags);
		if (!bHasRemovedTags)
		{
			bSkipResetTransitions = true;
		}
	}

	SBuildingBlocks_StyleDef::ApplyStyles(*this, bSkipResetTransitions);
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->ApplyStyleDef(bSkipResetTransitions, true);
	}

	m_removedTags.Clear();
	m_addedTags.Clear();
	SetBoolFlag(eTagsChanged | eHierarchyChanged, false);
}

void CBuildingBlocks_SceneNode::AddTag(const STag& rTag)
{
	if (HasBoolFlag(eTagsChanged) && m_removedTags.HasTag(rTag))
	{
		m_removedTags.RemoveTag(rTag);
		if (m_removedTags.IsEmpty() && m_addedTags.IsEmpty())
		{
			SetBoolFlag(eTagsChanged, false);
		}
	}

	if (!m_addedTags.HasTag(rTag) && !m_styleTagList.HasTag(rTag))
	{
		m_addedTags.AddTag(rTag);
		SetBoolFlag(eTagsChanged, true);
		m_processPrepareFlags |= 0x40u;
		if ((m_updatePhaseEnabledFlags & 1u) == 0)
		{
			m_updatePhaseEnabledFlags |= 1u;
			m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
		}
		if (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles != 0)
		{
			m_pEnvironment->RegisterStyleTagUpdate(this);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
	{
		PropagateInteractionStateByTag(rTag);
	}
}

void CBuildingBlocks_SceneNode::RemoveTag(const STag& rTag)
{
	if (HasBoolFlag(eTagsChanged) && m_addedTags.HasTag(rTag))
	{
		m_addedTags.RemoveTag(rTag);
		if (m_removedTags.IsEmpty() && m_addedTags.IsEmpty())
		{
			SetBoolFlag(eTagsChanged, false);
		}
	}

	if (!m_removedTags.HasTag(rTag) && m_styleTagList.HasTag(rTag))
	{
		m_removedTags.AddTag(rTag);
		SetBoolFlag(eTagsChanged, true);
		m_processPrepareFlags |= 0x40u;
		if ((m_updatePhaseEnabledFlags & 1u) == 0)
		{
			m_updatePhaseEnabledFlags |= 1u;
			m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
		}
		if (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles != 0)
		{
			m_pEnvironment->RegisterStyleTagUpdate(this);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
	{
		PropagateInteractionStateByTag(rTag);
	}
}

void CBuildingBlocks_SceneNode::FlushPendingSyleTags()
{
	SetBoolFlag(eFlushTags, false);
	if (!HasBoolFlag(eTagsChanged))
	{
		return;
	}

	uint32 tagChangeFlags = 0u;
	if (m_removedTags.HasTags())
	{
		m_styleTagList.RemoveTags(m_removedTags);
		m_removedTags.Clear();
		tagChangeFlags = eTagsRemoved;
	}
	if (m_addedTags.HasTags())
	{
		m_styleTagList.AddTags(m_addedTags);
		m_addedTags.Clear();
		tagChangeFlags |= eTagsAdded;
	}

	SetBoolFlag(tagChangeFlags, true);
	if (tagChangeFlags != 0u)
	{
		m_processPrepareFlags |= 0x40u;
		if ((m_updatePhaseEnabledFlags & 1u) == 0)
		{
			m_updatePhaseEnabledFlags |= 1u;
			m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
		}
		for (CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
		{
			pParent->m_styleConditionInterests |= 8u;
		}
		m_styleConditionInterests |= 1u;
		RecursiveChildrenAssignStyleInterest(this, tagChangeFlags, 0);
	}
}

void CBuildingBlocks_SceneNode::ApplyStyleDef(bool bSkipResetTransitions, bool bRecursive)
{
	SBuildingBlocks_StyleDef::ApplyStyles(*this, bSkipResetTransitions);
	if (bRecursive)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->ApplyStyleDef(bSkipResetTransitions, true);
		}
	}
}

void CBuildingBlocks_SceneNode::ResetStyleDefByTag(const CTagList& rTags, bool bRecursive)
{
	SBuildingBlocks_StyleDef::ResetStylesByTag(*this, rTags);
	if (bRecursive)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->ResetStyleDefByTag(rTags, true);
		}
	}
	AddAnimation(m_rDef->m_animation);
}

void CBuildingBlocks_SceneNode::ChangeTagState(const CryStringT<char>& rOldGUID, const CryStringT<char>& rNewGUID)
{
	if (!rOldGUID.empty())
	{
		RemoveTag(gEnv->pTagDatabase->GetTagFromGUID(rOldGUID.c_str()));
	}
	if (!rNewGUID.empty())
	{
		AddTag(gEnv->pTagDatabase->GetTagFromGUID(rNewGUID.c_str()));
	}
}

void CBuildingBlocks_SceneNode::RecursiveChildrenAssignStyleInterest(CBuildingBlocks_SceneNode* pSceneNode, uint32 boolFlags, int depth)
{
	const uint8 childInterest = depth == 0 ? 4u : 2u;
	const uint32 prepareRelevantFlags = boolFlags & (eTagsChanged | eHierarchyChanged | eTagsAdded | eTagsRemoved);
	const int nextDepth = depth + 1;

	for (CBuildingBlocks_SceneNode* pChild = pSceneNode->m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->SetBoolFlag(boolFlags, true);
		if (prepareRelevantFlags != 0u)
		{
			pChild->m_processPrepareFlags |= 0x40u;
			if ((pChild->m_updatePhaseEnabledFlags & 1u) == 0)
			{
				pChild->m_updatePhaseEnabledFlags |= 1u;
				pChild->m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, pChild);
			}
		}
		pChild->m_styleConditionInterests |= childInterest;
		RecursiveChildrenAssignStyleInterest(pChild, boolFlags, nextDepth);
	}
}

void CBuildingBlocks_SceneNode::IncrementAnimation(bool bClearOnComplete)
{
	m_debugGUI.m_concludePhaseTicks = __rdtsc();
	m_debugGUI.m_concludeFrameID = gEnv->_real_nMainFrameID;

	bool bAllAnimationsComplete = true;

	for (std::pair<const EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>>& rPair : m_colorFieldUpdaters)
	{
		CRY_ASSERT_MESSAGE(rPair.second, "[BuildingBlocks] Invalid Color updater");
		if (rPair.second->IncrementValue())
		{
			bAllAnimationsComplete = false;
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(rPair.first) + 366u, static_cast<EFieldModifyReason::Enum>(2));
		}
		else if (bClearOnComplete)
		{
			rPair.second->RestoreAnimationFillValue();
		}
	}

	for (std::pair<const EBuildingBlocksLocalizationField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>>>& rPair : m_localizationFieldUpdaters)
	{
		CRY_ASSERT_MESSAGE(rPair.second, "[BuildingBlocks] Invalid Localization updater");
		if (rPair.second->IncrementValue())
		{
			bAllAnimationsComplete = false;
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(rPair.first) + 354u, static_cast<EFieldModifyReason::Enum>(2));
		}
		else if (bClearOnComplete)
		{
			rPair.second->RestoreAnimationFillValue();
		}
	}

	for (std::pair<const EBuildingBlocksStringField::Enum, std::unique_ptr<CBuildingBlocksStringFieldUpdater>>& rPair : m_stringFieldUpdaters)
	{
		CRY_ASSERT_MESSAGE(rPair.second, "[BuildingBlocks] Invalid String updater");
		if (rPair.second->IncrementValue())
		{
			bAllAnimationsComplete = false;
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(rPair.first) + 297u, static_cast<EFieldModifyReason::Enum>(2));
		}
		else if (bClearOnComplete)
		{
			rPair.second->RestoreAnimationFillValue();
		}
	}

	for (std::pair<const EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>>& rPair : m_numberFieldUpdaters)
	{
		CRY_ASSERT_MESSAGE(rPair.second, "[BuildingBlocks] Invalid Number updater");
		if (rPair.second->IncrementValue())
		{
			bAllAnimationsComplete = false;
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(rPair.first) + 150u, static_cast<EFieldModifyReason::Enum>(2));
		}
		else if (bClearOnComplete)
		{
			rPair.second->RestoreAnimationFillValue();
		}
	}

	for (std::pair<const EBuildingBlocksIntegerField::Enum, std::unique_ptr<CBuildingBlocksIntegerFieldUpdater>>& rPair : m_integerFieldUpdaters)
	{
		CRY_ASSERT_MESSAGE(rPair.second, "[BuildingBlocks] Invalid Integer updater");
		if (rPair.second->IncrementValue())
		{
			bAllAnimationsComplete = false;
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(rPair.first) + 84u, static_cast<EFieldModifyReason::Enum>(2));
		}
		else if (bClearOnComplete)
		{
			rPair.second->RestoreAnimationFillValue();
		}
	}

	for (std::pair<const EBuildingBlocksBooleanField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>>>& rPair : m_booleanFieldUpdaters)
	{
		CRY_ASSERT_MESSAGE(rPair.second, "[BuildingBlocks] Invalid Boolean updater");
		if (rPair.second->IncrementValue())
		{
			bAllAnimationsComplete = false;
			DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(rPair.first), static_cast<EFieldModifyReason::Enum>(2));
		}
		else if (bClearOnComplete)
		{
			rPair.second->RestoreAnimationFillValue();
		}
	}

	CBuildingBlocks_LayoutItemCommonPolicy* const pLayoutItemPolicy = QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>();
	if ((pLayoutItemPolicy == nullptr || !pLayoutItemPolicy->IncrementTransition()) && bAllAnimationsComplete)
	{
		if ((m_updatePhaseEnabledFlags & 4u) != 0)
		{
			m_updatePhaseEnabledFlags &= ~4u;
			m_pEnvironment->UnregisterForProcess(ESceneNodeProcessPhaseId::Conclude, this);
		}
	}

	m_debugGUI.m_concludePhaseTicks = __rdtsc() - m_debugGUI.m_concludePhaseTicks;
}

SBuildingBlocks_BoxData CBuildingBlocks_SceneNode::GetPaddingValues() const
{
	return SBuildingBlocks_BoxData(
		GetField(EBuildingBlocksNumberField::PaddingTop),
		GetField(EBuildingBlocksNumberField::PaddingRight),
		GetField(EBuildingBlocksNumberField::PaddingBottom),
		GetField(EBuildingBlocksNumberField::PaddingLeft),
		GetField(EBuildingBlocksNumberField::PaddingFront),
		GetField(EBuildingBlocksNumberField::PaddingBack));
}

SBuildingBlocks_BoxData CBuildingBlocks_SceneNode::GetMarginValues() const
{
	return SBuildingBlocks_BoxData(
		GetField(EBuildingBlocksNumberField::MarginTop),
		GetField(EBuildingBlocksNumberField::MarginRight),
		GetField(EBuildingBlocksNumberField::MarginBottom),
		GetField(EBuildingBlocksNumberField::MarginLeft),
		GetField(EBuildingBlocksNumberField::MarginFront),
		GetField(EBuildingBlocksNumberField::MarginBack));
}

Vec4 CBuildingBlocks_SceneNode::GetLocalBorderWidths() const
{
	if (const CBuildingBlocks_BorderPolicy* const pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
	{
		return pBorderPolicy->GetLocalBorderWidths();
	}
	return Vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

Vec4 CBuildingBlocks_SceneNode::GetBorderWidths() const
{
	if (const CBuildingBlocks_BorderPolicy* const pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>())
	{
		return pBorderPolicy->GetBorderWidths();
	}
	return Vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

Vec3 CBuildingBlocks_SceneNode::GetCalculatedPosition() const
{
	return m_calculatedPosition;
}

Vec4 CBuildingBlocks_SceneNode::GetSizeConstraints() const
{
	Vec4 constraints(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);

	if (GetField(EBuildingBlocksBooleanField::EnableMinWidth))
	{
		if (GetMinWidthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			constraints.x = GetField(EBuildingBlocksNumberField::MinSizeX) * m_parentNode->m_contentSize.x;
		}
		else
		{
			constraints.x = GetField(EBuildingBlocksNumberField::MinSizeX);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::EnableMinHeight))
	{
		if (GetMinHeightBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			constraints.y = GetField(EBuildingBlocksNumberField::MinSizeY) * m_parentNode->m_contentSize.y;
		}
		else
		{
			constraints.y = GetField(EBuildingBlocksNumberField::MinSizeY);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::EnableMaxWidth))
	{
		if (GetMaxWidthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			constraints.z = GetField(EBuildingBlocksNumberField::MaxSizeX) * m_parentNode->m_contentSize.x;
		}
		else
		{
			constraints.z = GetField(EBuildingBlocksNumberField::MaxSizeX);
		}
	}

	if (GetField(EBuildingBlocksBooleanField::EnableMaxHeight))
	{
		if (GetMaxHeightBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			constraints.w = GetField(EBuildingBlocksNumberField::MaxSizeY) * m_parentNode->m_contentSize.y;
		}
		else
		{
			constraints.w = GetField(EBuildingBlocksNumberField::MaxSizeY);
		}
	}

	return constraints;
}

Vec3 CBuildingBlocks_SceneNode::GetLocalSize() const
{
	return Vec3(
		GetField(EBuildingBlocksNumberField::SizeX),
		GetField(EBuildingBlocksNumberField::SizeY),
		GetField(EBuildingBlocksNumberField::SizeZ));
}

Vec3 CBuildingBlocks_SceneNode::GetSize() const
{
	return m_calculatedSize;
}

Vec3 CBuildingBlocks_SceneNode::GetContentSize() const
{
	return m_contentSize;
}

Vec3 CBuildingBlocks_SceneNode::GetPivot() const
{
	return Vec3(
		GetField(EBuildingBlocksNumberField::PivotX),
		GetField(EBuildingBlocksNumberField::PivotY),
		GetField(EBuildingBlocksNumberField::PivotZ));
}

Vec3 CBuildingBlocks_SceneNode::GetAnchor() const
{
	return Vec3(
		GetField(EBuildingBlocksNumberField::AnchorX),
		GetField(EBuildingBlocksNumberField::AnchorY),
		GetField(EBuildingBlocksNumberField::AnchorZ));
}

Vec3 CBuildingBlocks_SceneNode::GetScale(ESceneNodeCoordinateSpace space) const
{
	if (space == static_cast<ESceneNodeCoordinateSpace>(0))
	{
		return m_cachedScale;
	}
	return Vec3(
		GetField(EBuildingBlocksNumberField::ScaleX),
		GetField(EBuildingBlocksNumberField::ScaleY),
		GetField(EBuildingBlocksNumberField::ScaleZ));
}

Quat CBuildingBlocks_SceneNode::GetRotation(ESceneNodeCoordinateSpace space) const
{
	if (space == static_cast<ESceneNodeCoordinateSpace>(0))
	{
		return m_cachedRotation;
	}
	return Quat::CreateRotationXYZ(Ang3(
		GetField(EBuildingBlocksNumberField::OrientationX) + GetField(EBuildingBlocksNumberField::OrientationXOffset),
		GetField(EBuildingBlocksNumberField::OrientationY) + GetField(EBuildingBlocksNumberField::OrientationYOffset),
		GetField(EBuildingBlocksNumberField::OrientationZ) + GetField(EBuildingBlocksNumberField::OrientationZOffset)));
}

Vec3 CBuildingBlocks_SceneNode::GetTranslation(ESceneNodeCoordinateSpace space) const
{
	if (space == static_cast<ESceneNodeCoordinateSpace>(0))
	{
		return m_cachedTranslation;
	}
	return Vec3(
		GetField(EBuildingBlocksNumberField::PosX) + GetField(EBuildingBlocksNumberField::PosXOffset),
		GetField(EBuildingBlocksNumberField::PosY) + GetField(EBuildingBlocksNumberField::PosYOffset),
		GetField(EBuildingBlocksNumberField::PosZ) + GetField(EBuildingBlocksNumberField::PosZOffset));
}

Vec2 CBuildingBlocks_SceneNode::CalcScreenPosition() const
{
	const Matrix34 transform(m_cachedScale, m_cachedRotation, m_cachedTranslation);
	if (transform.Determinant() < FLT_EPSILON)
	{
		return Vec2(0.0f, 0.0f);
	}

	const Vec3 centerPos = transform.TransformPoint(m_calculatedSize * 0.5f);

	for (const CBuildingBlocks_SceneNode* pNode = this; pNode != nullptr; pNode = pNode->m_parentNode)
	{
		if (pNode->m_pPickableObject != nullptr)
		{
			const Vec3d screenPos = pNode->m_pPickableObject->TransformObjectPosition(Vec3d(centerPos));
			return Vec2(static_cast<float>(screenPos.x), static_cast<float>(screenPos.y));
		}
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		if (const IPickableObject* const pCanvasPickable = pFlashService->GetPickableObject())
		{
			const Vec3d screenPos = const_cast<IPickableObject*>(pCanvasPickable)->TransformObjectPosition(Vec3d(centerPos));
			return Vec2(static_cast<float>(screenPos.x), static_cast<float>(screenPos.y));
		}
	}

	return Vec2(m_cachedTranslation.x, m_cachedTranslation.y);
}

IBuildingBlocksPreviewScene* CBuildingBlocks_SceneNode::GetPreviewScene() const
{
	IBuildingBlocksCanvasEnvironment* const pEnvironment = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
	return pEnvironment->GetPreviewSceneService()->FindPreviewScene(GetTargetPreviewSceneUID());
}

IBuildingBlocks_SceneOrderingProfile* CBuildingBlocks_SceneNode::GetSceneOrderingProfile(bool bCheckSelf) const
{
	const CBuildingBlocks_SceneNode* pNode = this;
	while (pNode != nullptr)
	{
		if (pNode->m_pRenderer != nullptr && bCheckSelf)
		{
			if (IBuildingBlocks_SceneOrderingProfile* const pProfile = pNode->m_pRenderer->GetSceneOrderingProfile())
			{
				return pProfile;
			}
		}
		pNode = pNode->m_parentNode;
		bCheckSelf = true;
	}
	return nullptr;
}

bool CBuildingBlocks_SceneNode::DebugGUI_HasStyleTag(const STag& rTag) const
{
	return m_styleTagList.HasTag(rTag);
}

void CBuildingBlocks_SceneNode::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_SceneNodeInfo& rResult) const
{
	rResult.m_namespace = m_namespaceURL.GetDebugString();
	rResult.m_name = m_rDef->m_name.c_str();
	rResult.m_type = m_rDef->DebugGUI_GetTypeName();
	rResult.m_isActive = HasBoolFlag(eCalculatedIsActive);
	rResult.m_layer = m_rDef->m_layer;
	rResult.m_prepareFrameID = m_debugGUI.m_prepareFrameID;
	rResult.m_updateFrameID = m_debugGUI.m_updateFrameID;
	rResult.m_concludeFrameID = m_debugGUI.m_concludeFrameID;
	rResult.m_preparePhaseTicks = m_debugGUI.m_preparePhaseTicks;
	rResult.m_updatePhaseTicks = m_debugGUI.m_updatePhaseTicks;
	rResult.m_concludePhaseTicks = m_debugGUI.m_concludePhaseTicks;
}

void CBuildingBlocks_SceneNode::DebugGUI_DrawDirtyFlag(IDebugGUI& rDebugGUI, const char* szName, uint64 flags) const
{
	const ColorF setColor(0.502f, 0.502f, 0.502f, 1.0f);
	const ColorF clearColor(0.98f, 0.502f, 0.447f, 1.0f);
	const bool bIsSet = (m_debugGUI.m_dirtyFlags & flags) != 0;
	rDebugGUI.TextColored(bIsSet ? setColor : clearColor, "%c : %s", bIsSet ? '1' : '0', szName);
}

void CBuildingBlocks_SceneNode::DebugGUI_AddParams(IDebugGUI& rDebugGUI, DebugGuiUser::SBuildingBlocks_AddParamsOptions& rOptions) const
{
	std::vector<const char*, TempAllocator<const char*>> hierarchyNames;
	hierarchyNames.push_back(m_rDef->m_name.c_str());

	size_t hierarchyLength = 0;
	for (const CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
	{
		const char* const szParentName = pParent->m_rDef->m_name.c_str();
		hierarchyLength += strlen(szParentName) + 3;
		hierarchyNames.push_back(szParentName);
	}

	CryStringT<char> hierarchyName;
	hierarchyName.reserve(hierarchyLength);
	CryStackStringT<char, 512> depth;

	for (size_t i = hierarchyNames.size(); i > 0; --i)
	{
		if (i != hierarchyNames.size())
		{
			hierarchyName += "\n";
			depth += "  ";
			hierarchyName += CryStringT<char>(depth.c_str());
		}
		hierarchyName += hierarchyNames[i - 1];
	}

	rDebugGUI.TextColored(
		ColorF(0.251f, 0.878f, 0.816f, 1.0f),
		"%s (%s)",
		m_rDef->m_name.c_str(),
		m_rDef->DebugGUI_GetTypeName());
	rDebugGUI.SetTooltip("%s", hierarchyName.c_str());

	if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Overview"))
	{
		IBuildingBlocksCanvasEnvironment* const pCanvasEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
		const char* const szRawCanvasName = gEnv->pDataCore->GetNameFromRecordStruct_Development(pCanvasEnv->GetCanvasDef());
		const char* const szCanvasName = strncmp(szRawCanvasName, "BuildingBlocks_Canvas", 21) == 0 ? szRawCanvasName + 22 : szRawCanvasName;
		rDebugGUI.Text("Host canvas: %s", szCanvasName);
		rDebugGUI.SetTooltip("(click to copy canvas name)");
		if (rDebugGUI.IsItemClicked(UniqueID(this, __LINE__), 0))
		{
			IBuildingBlocksCanvasEnvironment* const pClickedCanvasEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
			const char* const szClickedRawCanvasName = gEnv->pDataCore->GetNameFromRecordStruct_Development(pClickedCanvasEnv->GetCanvasDef());
			const char* const szClickedCanvasName = strncmp(szClickedRawCanvasName, "BuildingBlocks_Canvas", 21) == 0 ? szClickedRawCanvasName + 22 : szClickedRawCanvasName;
			rDebugGUI.SetClipboardText(szClickedCanvasName);
		}

		rDebugGUI.Text("Namespace: %s ", m_namespaceURL.GetDebugString());
		rDebugGUI.Text("Size   x:%.2f  y:%.2f  z:%.2f", m_calculatedSize.x, m_calculatedSize.y, m_calculatedSize.z);
		rDebugGUI.Text(
			"Pivot  x:%.2f  y:%.2f  z:%.2f",
			GetField(EBuildingBlocksNumberField::PivotX),
			GetField(EBuildingBlocksNumberField::PivotY),
			GetField(EBuildingBlocksNumberField::PivotZ));
		rDebugGUI.Text(
			"Anchor x:%.2f  y:%.2f  z:%.2f",
			GetField(EBuildingBlocksNumberField::AnchorX),
			GetField(EBuildingBlocksNumberField::AnchorY),
			GetField(EBuildingBlocksNumberField::AnchorZ));

		const float aspectRatio = m_calculatedSize.y > 0.0f ? (m_calculatedSize.x / m_calculatedSize.y) : 0.0f;
		rDebugGUI.Text("Aspect Ratio: %.8f", aspectRatio);

		if (m_styleTagList.IsEmpty())
		{
			rDebugGUI.Text("Style:  <none>");
		}
		else
		{
			rDebugGUI.Text("Style:  ");
			rDebugGUI.SetTooltip("(click to copy Tag full name)");
			const uint32 tagCount = static_cast<uint32>(m_styleTagList.size());
			for (uint32 i = 0; i < tagCount; ++i)
			{
				const STag tag = m_styleTagList.GetTag(i);
				rDebugGUI.SameLine(0.0f, -1.0f);
				rDebugGUI.Text("%s", gEnv->pTagDatabase->GetTagName(tag));
				const CryStringT<char> fullName = gEnv->pTagDatabase->GetTagFullName(tag);
				rDebugGUI.SetTooltip("%s", fullName.c_str());
				if (rDebugGUI.IsItemClicked(UniqueID(this, __LINE__, static_cast<int>(i)), 0))
				{
					rDebugGUI.SetClipboardText(fullName.c_str());
				}
			}
		}

		rDebugGUI.Text("Active: %s", HasBoolFlag(eCalculatedIsActive) ? "true" : "false");
		rDebugGUI.SetTooltip("Local: %s", GetField(EBuildingBlocksBooleanField::IsActive) ? "true" : "false");
		rDebugGUI.Text("Alpha:  %.2f", m_calculatedAlpha);
		rDebugGUI.SetTooltip("Local:%.2f Overflow:%.2f", GetField(EBuildingBlocksNumberField::Alpha), m_overflowFadeMultiplier);
		rDebugGUI.Text("Layer:  %u", m_rDef->m_layer);

		const ColorB& rBackgroundColor = GetField(EBuildingBlocksColorField::BackgroundColor);
		rDebugGUI.Text(
			"Background: %s (%u:%u:%u:%u)",
			GetField(EBuildingBlocksBooleanField::EnableBackground) ? "true" : "false",
			rBackgroundColor.r,
			rBackgroundColor.g,
			rBackgroundColor.b,
			rBackgroundColor.a);

		const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = QueryPolicy<CBuildingBlocks_OverflowPolicy>();
		const EBuildingBlocks_OverflowBehavior::Enum overflowBehavior = pOverflowPolicy != nullptr
			? pOverflowPolicy->GetOverflowBehavior()
			: EBuildingBlocks_OverflowBehavior::None;
		rDebugGUI.Text("Overflow: %s", EBuildingBlocks_OverflowBehavior::AllNames[overflowBehavior]);
		rDebugGUI.Text("Num Operation Nodes: %i", static_cast<int>(m_operations.size()));
		rDebugGUI.Text("Element index: %i", static_cast<int>(m_elementIndex));
		DebugGUI_OnDrawFields(rDebugGUI);

		if (IBuildingBlocksPreviewScene* const pPreviewScene = pCanvasEnv->GetPreviewSceneService()->FindPreviewScene(GetTargetPreviewSceneUID()))
		{
			if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "PreviewScene"))
			{
				const char* szRootType = "None";
				switch (pPreviewScene->GetRootEffectType())
				{
					case IBuildingBlocksPreviewScene::ERootEffect::Absolute:
						szRootType = "Scale";
						break;
					case IBuildingBlocksPreviewScene::ERootEffect::AbsoluteNoScalable:
						szRootType = "All";
						break;
					default:
						break;
				}

				rDebugGUI.Text("Id:                   %u", pPreviewScene->GetSlotId());
				rDebugGUI.Text("Attached To Parent:   %c", pPreviewScene->IsAttachedToParent() ? '1' : '0');
				rDebugGUI.Text("Uses Meters:          %c", pPreviewScene->UsesMeters() ? '1' : '0');
				rDebugGUI.Text("Has Pickable:         %c", pPreviewScene->GetPickableObject() != nullptr ? '1' : '0');
				rDebugGUI.Text("Root Type:            %s", szRootType);
				rDebugGUI.Text("Render Layer:         %d", static_cast<int>(pPreviewScene->GetRenderLayer()));

				if (IBuildingBlocksRenderToTextureOwner* const pRTTO = pPreviewScene->GetRenderToTextureOwner())
				{
					if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "RenderToTexture"))
					{
						rDebugGUI.Text("IsHolographic:        %c", pRTTO->IsHolographic() ? '1' : '0');
						rDebugGUI.Text("InheritHostTransform: %c", pRTTO->InheritHostTransform() ? '1' : '0');
						const IRenderToTextureObject* const pRTTObject = pRTTO->GetRenderToTextureObject();
						rDebugGUI.Text("Object Name:          %s", pRTTObject != nullptr ? pRTTObject->MT_GetName() : "<unknown>");
						rDebugGUI.TreePop();
					}
				}
				rDebugGUI.TreePop();
			}
		}

		rDebugGUI.TreePop();
	}

	if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Transform"))
	{
		const ESceneNodeCoordinateSpace space = rOptions.m_useLocalSpace
			? static_cast<ESceneNodeCoordinateSpace>(1)
			: static_cast<ESceneNodeCoordinateSpace>(0);
		const Vec3 translation = GetTranslation(space);
		const Ang3 orientation(GetRotation(space));
		const Vec3 scale = rOptions.m_useLocalSpace
			? Vec3(
				GetField(EBuildingBlocksNumberField::ScaleX),
				GetField(EBuildingBlocksNumberField::ScaleY),
				GetField(EBuildingBlocksNumberField::ScaleZ))
			: m_cachedScale;

		rDebugGUI.Checkbox(UniqueID(this, __LINE__), "Local coordinate space", &rOptions.m_useLocalSpace);
		rDebugGUI.Text("Position    x:%f  y:%f  z:%f", translation.x, translation.y, translation.z);
		rDebugGUI.Text(
			"Orientation x:%.2f  y:%.2f  z:%.2f",
			RAD2DEG(orientation.x),
			RAD2DEG(orientation.y),
			RAD2DEG(orientation.z));
		rDebugGUI.Text("Scale       x:%.2f  y:%.2f  z:%.2f", scale.x, scale.y, scale.z);

		if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Radial"))
		{
			rDebugGUI.Text("Applied Transform: %.2f", m_appliedRadialTransform);
			rDebugGUI.Text("Applied Transform Ratio: %.2f", m_appliedRadialTransformRatio);
			rDebugGUI.Text("Applied Rotation: %.2f", m_appliedRadialRotation);
			rDebugGUI.Text("Applied Position Offset: %.2f", m_appliedRadialPositionOffset);
			rDebugGUI.Text("Applied Position Angle: %.2f", m_appliedRadialPositionalAngle);
			rDebugGUI.TreePop();
		}

		rDebugGUI.TreePop();
	}

	if (m_pRenderer != nullptr)
	{
		if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Renderer"))
		{
			rDebugGUI.Text(
				"Renderer: %s (%s)",
				m_pRenderer->DebugGUI_GetName(),
				HasBoolFlag(eRendererActivated) ? "active" : "inactive");
			m_pRenderer->DebugGUI_OnDraw(rDebugGUI);
			rDebugGUI.TreePop();
		}
	}

	if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Flags"))
	{
		void (*const drawFlag)(IDebugGUI&, const char*, bool) = [](IDebugGUI& rGUI, const char* szLabel, bool bEnabled)
		{
			const ColorF enabledColor(1.0f, 1.0f, 1.0f, 1.0f);
			const ColorF disabledColor(0.502f, 0.502f, 0.502f, 1.0f);
			rGUI.TextColored(bEnabled ? enabledColor : disabledColor, "%c : %s", bEnabled ? '1' : '0', szLabel);
		};

		if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Boolean"))
		{
			drawFlag(rDebugGUI, "CursorOver", HasBoolFlag(eCursorOver));
			drawFlag(rDebugGUI, "PerformCursorOver", HasBoolFlag(ePerformCursorOver));
			drawFlag(rDebugGUI, "CalculatedIsActive", HasBoolFlag(eCalculatedIsActive));
			drawFlag(rDebugGUI, "SizePrecalculated", HasBoolFlag(eSizePrecalculated));
			drawFlag(rDebugGUI, "Scroll", HasBoolFlag(eScroll));
			drawFlag(rDebugGUI, "InheritScale", HasBoolFlag(eInheritScale));
			drawFlag(rDebugGUI, "InheritRotation", HasBoolFlag(eInheritRotation));
			drawFlag(rDebugGUI, "InheritTranslation", HasBoolFlag(eInheritTranslation));
			drawFlag(rDebugGUI, "InheritAlpha", HasBoolFlag(eInheritAlpha));
			drawFlag(rDebugGUI, "HierarchyChanged", HasBoolFlag(eHierarchyChanged));
			drawFlag(rDebugGUI, "AllowCulling", HasBoolFlag(eAllowCulling));
			drawFlag(rDebugGUI, "RendererRegistered", HasBoolFlag(eRendererRegistered));
			drawFlag(rDebugGUI, "RendererActivated", HasBoolFlag(eRendererActivated));
			drawFlag(rDebugGUI, "FlashRenderThreadUpdate", HasBoolFlag(eFlashRenderThreadUpdate));
			drawFlag(rDebugGUI, "ExclusivelySelected", HasBoolFlag(eExclusivelySelected));
			drawFlag(rDebugGUI, "IsCalledOut", HasBoolFlag(eIsCalledOut));
			drawFlag(rDebugGUI, "IgnoreParentTransform", HasBoolFlag(eIgnoreParentTransform));
			drawFlag(rDebugGUI, "FlashTransformFrom3D", HasBoolFlag(eFlashTransformFrom3D));
			if (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles != 0)
			{
				drawFlag(rDebugGUI, "TagsAdded", HasBoolFlag(eTagsAdded));
				drawFlag(rDebugGUI, "TagsRemoved", HasBoolFlag(eTagsRemoved));
				drawFlag(rDebugGUI, "FlushTags", HasBoolFlag(eFlushTags));
			}
			else
			{
				drawFlag(rDebugGUI, "TagsChanged", HasBoolFlag(eTagsChanged));
			}
			rDebugGUI.TreePop();
		}

		if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Phases"))
		{
			drawFlag(rDebugGUI, "Prepare", (m_updatePhaseEnabledFlags & 1u) != 0);
			drawFlag(rDebugGUI, "Update", m_debugGUI.m_dirtyFlags != 0);
			drawFlag(rDebugGUI, "Conclude", (m_updatePhaseEnabledFlags & 4u) != 0);

			if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Prepare"))
			{
				drawFlag(rDebugGUI, "Custom", (m_processPrepareFlags & 0x1u) != 0);
				drawFlag(rDebugGUI, "Renderer", (m_processPrepareFlags & 0x2u) != 0);
				drawFlag(rDebugGUI, "Typing", (m_processPrepareFlags & 0x4u) != 0);
				drawFlag(rDebugGUI, "ImageTag", (m_processPrepareFlags & 0x8u) != 0);
				drawFlag(rDebugGUI, "AudioTick", (m_processPrepareFlags & 0x10u) != 0);
				drawFlag(rDebugGUI, "Component", (m_processPrepareFlags & 0x20u) != 0);
				drawFlag(rDebugGUI, "Styles", (m_processPrepareFlags & 0x40u) != 0);
				drawFlag(rDebugGUI, "Custom", (m_processPrepareFlags & 0x80u) != 0);
				drawFlag(rDebugGUI, "Single", (m_processPrepareFlags & 0xFFE0u) != 0);
				rDebugGUI.TreePop();
			}

			if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Update"))
			{
				drawFlag(rDebugGUI, "Alpha", (m_debugGUI.m_dirtyFlags & 0x1uLL) != 0);
				drawFlag(rDebugGUI, "IsActive", (m_debugGUI.m_dirtyFlags & 0x2uLL) != 0);
				drawFlag(rDebugGUI, "Transform", (m_debugGUI.m_dirtyFlags & 0x4uLL) != 0);
				drawFlag(rDebugGUI, "Size", (m_debugGUI.m_dirtyFlags & 0x8uLL) != 0);
				drawFlag(rDebugGUI, "Object", (m_debugGUI.m_dirtyFlags & 0x10uLL) != 0);
				drawFlag(rDebugGUI, "Debug", (m_debugGUI.m_dirtyFlags & 0x20uLL) != 0);
				drawFlag(rDebugGUI, "Redraw", (m_debugGUI.m_dirtyFlags & 0x40uLL) != 0);
				drawFlag(rDebugGUI, "RebuildShape ", (m_debugGUI.m_dirtyFlags & 0x80uLL) != 0);
				drawFlag(rDebugGUI, "RebuildBase", (m_debugGUI.m_dirtyFlags & 0x100uLL) != 0);
				drawFlag(rDebugGUI, "ContentSizeChanged", (m_debugGUI.m_dirtyFlags & 0x200uLL) != 0);
				drawFlag(rDebugGUI, "Reflow", (m_debugGUI.m_dirtyFlags & 0x400uLL) != 0);
				drawFlag(rDebugGUI, "ScrollIndex", (m_debugGUI.m_dirtyFlags & 0x800uLL) != 0);
				drawFlag(rDebugGUI, "BorderValidation", (m_debugGUI.m_dirtyFlags & 0x1000uLL) != 0);
				drawFlag(rDebugGUI, "HoverIndex", (m_debugGUI.m_dirtyFlags & 0x2000uLL) != 0);
				drawFlag(rDebugGUI, "PrimitiveMaterialPath", (m_debugGUI.m_dirtyFlags & 0x4000uLL) != 0);
				drawFlag(rDebugGUI, "GrabRotationChanged", (m_debugGUI.m_dirtyFlags & 0x8000uLL) != 0);
				drawFlag(rDebugGUI, "VirtualScroll", (m_debugGUI.m_dirtyFlags & 0x10000uLL) != 0);
				drawFlag(rDebugGUI, "UVCoords", (m_debugGUI.m_dirtyFlags & 0x20000uLL) != 0);
				drawFlag(rDebugGUI, "PrimitiveInterferenceEffect", (m_debugGUI.m_dirtyFlags & 0x40000uLL) != 0);
				DebugGUI_OnDrawDirtyFlags(rDebugGUI);
				rDebugGUI.TreePop();
			}

			rDebugGUI.TreePop();
		}

		rDebugGUI.TreePop();
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachServiceVariable(
	const CigFunction<void(const IBindingsVariable*)>& rCallback,
	bool bIncludeNamespace,
	bool bIncludeWatched) const
{
	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		pVariableService->DebugGUI_ForEachServiceVariable(
			[rCallback](const IBindingsVariable* pVariable)
			{
				rCallback(pVariable);
			},
			bIncludeNamespace,
			bIncludeWatched);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachBooleanUpdater(
	const CigFunction<void(const char*, bool, bool, EFieldModifyReason::Enum)>& rCallback) const
{
	for (const std::pair<const EBuildingBlocksBooleanField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>>>& rPair : m_booleanFieldUpdaters)
	{
		const std::map<uint16, EFieldModifyReason::Enum>::const_iterator it = m_debugGUI.m_fieldModifyReasonMap.find(static_cast<uint16>(rPair.first));
		const EFieldModifyReason::Enum reason = it != m_debugGUI.m_fieldModifyReasonMap.end() ? it->second : static_cast<EFieldModifyReason::Enum>(0);
		rCallback(
			EBuildingBlocksBooleanField::FromEnum(rPair.first, "UNDEFINED"),
			rPair.second->m_defaultValue,
			rPair.second->m_updateVariable,
			reason);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachIntegerUpdater(
	const CigFunction<void(const char*, int64, int64, EFieldModifyReason::Enum)>& rCallback) const
{
	for (const std::pair<const EBuildingBlocksIntegerField::Enum, std::unique_ptr<CBuildingBlocksIntegerFieldUpdater>>& rPair : m_integerFieldUpdaters)
	{
		const std::map<uint16, EFieldModifyReason::Enum>::const_iterator it = m_debugGUI.m_fieldModifyReasonMap.find(static_cast<uint16>(rPair.first) + 84u);
		const EFieldModifyReason::Enum reason = it != m_debugGUI.m_fieldModifyReasonMap.end() ? it->second : static_cast<EFieldModifyReason::Enum>(0);
		rCallback(
			EBuildingBlocksIntegerField::FromEnum(rPair.first, "UNDEFINED"),
			rPair.second->m_defaultValue,
			rPair.second->m_updateVariable,
			reason);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachNumberUpdater(
	const CigFunction<void(const char*, float, float, EFieldModifyReason::Enum)>& rCallback) const
{
	for (const std::pair<const EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>>& rPair : m_numberFieldUpdaters)
	{
		const std::map<uint16, EFieldModifyReason::Enum>::const_iterator it = m_debugGUI.m_fieldModifyReasonMap.find(static_cast<uint16>(rPair.first) + 150u);
		const EFieldModifyReason::Enum reason = it != m_debugGUI.m_fieldModifyReasonMap.end() ? it->second : static_cast<EFieldModifyReason::Enum>(0);
		rCallback(
			EBuildingBlocksNumberField::FromEnum(rPair.first, "UNDEFINED"),
			rPair.second->m_defaultValue,
			rPair.second->m_updateVariable,
			reason);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachStringUpdater(
	const CigFunction<void(const char*, const CryStringT<char>&, const CryStringT<char>&, EFieldModifyReason::Enum)>& rCallback) const
{
	for (const std::pair<const EBuildingBlocksStringField::Enum, std::unique_ptr<CBuildingBlocksStringFieldUpdater>>& rPair : m_stringFieldUpdaters)
	{
		const std::map<uint16, EFieldModifyReason::Enum>::const_iterator it = m_debugGUI.m_fieldModifyReasonMap.find(static_cast<uint16>(rPair.first) + 297u);
		const EFieldModifyReason::Enum reason = it != m_debugGUI.m_fieldModifyReasonMap.end() ? it->second : static_cast<EFieldModifyReason::Enum>(0);
		rCallback(
			EBuildingBlocksStringField::FromEnum(rPair.first, "UNDEFINED"),
			rPair.second->m_defaultValue,
			rPair.second->m_updateVariable,
			reason);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachLocalizationUpdater(
	const CigFunction<void(const char*, const CLocString&, const CLocString&, EFieldModifyReason::Enum)>& rCallback) const
{
	for (const std::pair<const EBuildingBlocksLocalizationField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>>>& rPair : m_localizationFieldUpdaters)
	{
		const std::map<uint16, EFieldModifyReason::Enum>::const_iterator it = m_debugGUI.m_fieldModifyReasonMap.find(static_cast<uint16>(rPair.first) + 354u);
		const EFieldModifyReason::Enum reason = it != m_debugGUI.m_fieldModifyReasonMap.end() ? it->second : static_cast<EFieldModifyReason::Enum>(0);
		rCallback(
			EBuildingBlocksLocalizationField::FromEnum(rPair.first, "UNDEFINED"),
			rPair.second->m_defaultValue,
			rPair.second->m_updateVariable,
			reason);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachColorUpdater(
	const CigFunction<void(const char*, const ColorB&, const ColorB&, EFieldModifyReason::Enum)>& rCallback) const
{
	for (const std::pair<const EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>>& rPair : m_colorFieldUpdaters)
	{
		const std::map<uint16, EFieldModifyReason::Enum>::const_iterator it = m_debugGUI.m_fieldModifyReasonMap.find(static_cast<uint16>(rPair.first) + 366u);
		const EFieldModifyReason::Enum reason = it != m_debugGUI.m_fieldModifyReasonMap.end() ? it->second : static_cast<EFieldModifyReason::Enum>(0);
		rCallback(
			EBuildingBlocksColorField::FromEnum(rPair.first, "UNDEFINED"),
			rPair.second->m_defaultValue,
			rPair.second->m_updateVariable,
			reason);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachStyle(
	const CigFunction<void(const char*, const DataCoreArray<SBuildingBlocks_StyleEntryDef>&)>& rCallback) const
{
	const SBuildingBlocks_StyleDef* const pStyleDef = m_pEnvironment->GetStyleDef();
	const CryGUID styleDefGUID = m_pEnvironment->GetStyleDefGUID();
	const bool bHasStyleDefGUID = styleDefGUID != CryGUID::Null();

	if (pStyleDef != nullptr)
	{
		IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
		rCallback(pDataCore->GetRecordNameFromGUID(styleDefGUID), pStyleDef->m_entries);
	}

	const IBuildingBlocksCanvasEnvironment* pEnvironment = m_pEnvironment;
	while (pEnvironment != nullptr)
	{
		const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEmbeddedStyles = pEnvironment->GetEmbeddedStyles();
		if (rEmbeddedStyles.m_Count != 0)
		{
			rCallback("Embedded", rEmbeddedStyles);
		}

		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pEnvironment->GetBrandStyles();
		bool bMatchedBrand = false;
		if (bHasStyleDefGUID && rBrandStyles.m_Count != 0)
		{
			for (uint32 i = rBrandStyles.m_Count; i > 0; --i)
			{
				const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i - 1];
				if (rBrandStyle.m_brandIdentifier.GetRootStruct() != nullptr && rBrandStyle.m_brandIdentifier.GetGUID() == styleDefGUID)
				{
					bMatchedBrand = true;
					if (const SBuildingBlocks_StyleDef* const pSharedStyleDef = rBrandStyle.m_sharedStyles.GetRootStruct())
					{
						if (rBrandStyle.m_sharedStyles.GetGUID() != styleDefGUID && pSharedStyleDef->m_entries.m_Count != 0)
						{
							CryStackStringT<char, 512> sharedName("Shared: ");
							IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
							sharedName += pDataCore->GetRecordNameFromGUID(rBrandStyle.m_sharedStyles.GetGUID());
							rCallback(sharedName.c_str(), pSharedStyleDef->m_entries);
						}
					}
					if (rBrandStyle.m_entries.m_Count != 0)
					{
						const char* szBrandName = "Brand unknown";
						if (rBrandStyle.m_brandIdentifier.GetRootStruct() != nullptr)
						{
							const CryStringT<char>& rBrandIdentifierName = rBrandStyle.m_brandIdentifier.GetName();
							szBrandName = rBrandIdentifierName.length() > 20 ? rBrandIdentifierName.c_str() + 21 : "";
						}
						rCallback(szBrandName, rBrandStyle.m_entries);
					}
					break;
				}
			}
		}

		if (!bMatchedBrand)
		{
			const SBuildingBlocks_DefaultStylesDef& rDefaultStyles = pEnvironment->GetDefaultStyles();
			if (const SBuildingBlocks_StyleDef* const pSharedStyleDef = rDefaultStyles.m_sharedStyles.GetRootStruct())
			{
				if ((!bHasStyleDefGUID || rDefaultStyles.m_sharedStyles.GetGUID() != styleDefGUID) && pSharedStyleDef->m_entries.m_Count != 0)
				{
					CryStackStringT<char, 512> sharedName("Shared:");
					IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
					sharedName += pDataCore->GetRecordNameFromGUID(rDefaultStyles.m_sharedStyles.GetGUID());
					rCallback(sharedName.c_str(), pSharedStyleDef->m_entries);
				}
			}
			if (rDefaultStyles.m_entries.m_Count != 0)
			{
				rCallback("Default", rDefaultStyles.m_entries);
			}
		}

		pEnvironment = pEnvironment->GetParentEnvironment();
	}

	for (const DataCoreArray<SBuildingBlocks_StyleEntryDef>* const pInlineStyle : m_inlineStyles)
	{
		rCallback("Inline", *pInlineStyle);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachStyleEntry(
	const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEntries,
	const CigFunction<void(const char*, const DataCoreArray<SBuildingBlocks_StyleConditionListDef>&, const DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>&)>& rCallback) const
{
	for (uint32 i = 0; i < rEntries.m_Count; ++i)
	{
		const SBuildingBlocks_StyleEntryDef& rEntry = rEntries[i];
		rCallback(rEntry.m_name.c_str(), rEntry.m_conditionsList, rEntry.m_modifiers);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachStyleConditionList(
	const DataCoreArray<SBuildingBlocks_StyleConditionListDef>& rConditionLists,
	const CigFunction<void(const char*, const SBuildingBlocks_StyleConditionListDef&)>& rCallback) const
{
	for (uint32 i = 0; i < rConditionLists.m_Count; ++i)
	{
		const SBuildingBlocks_StyleConditionListDef& rListDef = rConditionLists[i];
		rCallback(rListDef.m_name.c_str(), rListDef);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachStyleCondition(
	const SBuildingBlocks_StyleConditionListDef& rConditionList,
	const CigFunction<void(const char*, const DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>&)>& rCallback) const
{
	for (uint32 i = 0; i < rConditionList.m_conditions.m_Count; ++i)
	{
		const DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>& rConditionOpt = rConditionList.m_conditions[i];
		CryStringT<char> conditionInfo;
		if (const SBuildingBlocks_StyleSelectorConditionBaseDef* const pCondition = rConditionOpt.GetPtr())
		{
			pCondition->DebugGUI_FetchInfo(conditionInfo);
		}
		rCallback(conditionInfo.c_str(), rConditionOpt);
	}
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachStyleModifier(
	const DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>& rModifiers,
	const CigFunction<void(const char*, const ColorB&)>& rCallback) const
{
	for (uint32 i = 0; i < rModifiers.m_Count; ++i)
	{
		DebugGuiUser::SBuildingBlocks_FieldModifierInfo info;
		info.m_color = ColorB(255u, 66u, 255u, 255u);
		if (const SBuildingBlocks_FieldModifierBaseDef* const pModifier = rModifiers[i].GetPtr())
		{
			pModifier->DebugGUI_FetchInfo(info);
		}
		rCallback(info.m_data.c_str(), info.m_color);
	}
}

bool CBuildingBlocks_SceneNode::DebugGUI_CompliesWithStyleCondition(
	const DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>& rCondition) const
{
	const SBuildingBlocks_StyleSelectorConditionBaseDef* const pCondition = rCondition.GetPtr();
	return pCondition != nullptr && pCondition->ShouldApply(*this);
}

void CBuildingBlocks_SceneNode::DebugGUI_ClearCounters()
{
	m_debugGUI.m_dirtyFlags = 0;
	m_debugGUI.m_preparePhaseTicks = 0;
	m_debugGUI.m_updatePhaseTicks = 0;
	m_debugGUI.m_concludePhaseTicks = 0;
}

void CBuildingBlocks_SceneNode::DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const
{
	rResult.m_title = "SceneNode ";
	rResult.m_title += m_rDef->m_name.c_str();
	rResult.m_hasListeners = false;
	rResult.m_pSceneNode = this;
}

IDebugGUI_BuildingBlocksSceneNode* CBuildingBlocks_SceneNode::DebugGUI_GetParentNode()
{
	return m_parentNode;
}

IDebugGUI_BuildingBlocksSceneNode* CBuildingBlocks_SceneNode::DebugGUI_GetFirstChildNode()
{
	CBuildingBlocks_SceneNode* pChildNode = m_childNode;
	if (IBuildingBlocksHighlightEnvironment* const pHighlightEnvironment = m_pEnvironment->GetHighlightEnvironment())
	{
		const CBuildingBlocks_SceneNode* const pHighlightNode = pHighlightEnvironment->GetHighlightNode(GetRendererType());
		if (pHighlightNode != nullptr && pChildNode == pHighlightNode)
		{
			pChildNode = pHighlightNode->m_siblingNode;
		}
	}
	return pChildNode;
}

IDebugGUI_BuildingBlocksSceneNode* CBuildingBlocks_SceneNode::DebugGUI_GetPrevSiblingNode()
{
	return m_prevSiblingNode;
}

IDebugGUI_BuildingBlocksSceneNode* CBuildingBlocks_SceneNode::DebugGUI_GetNextSiblingNode()
{
	return m_siblingNode;
}

void CBuildingBlocks_SceneNode::DebugGUI_ForEachChildNode(
	const CigFunction<void(IDebugGUI_BuildingBlocksSceneNode*)>& rCallback,
	bool bRecursive)
{
	CBuildingBlocks_SceneNode* pHighlightNode = nullptr;
	if (IBuildingBlocksHighlightEnvironment* const pHighlightEnvironment = m_pEnvironment->GetHighlightEnvironment())
	{
		pHighlightNode = pHighlightEnvironment->GetHighlightNode(static_cast<EBuildingBlocks_RendererType::Enum>(2));
	}

	ForEachChild(
		[rCallback, pHighlightNode](CBuildingBlocks_SceneNode* pChild) -> bool
		{
			if (pChild != pHighlightNode)
			{
				rCallback(pChild);
			}
			return true;
		},
		bRecursive);
}

Vec2 CBuildingBlocks_SceneNode::GetNormalisedCursorPos() const
{
	return m_normalisedCursorPos;
}

Vec2 CBuildingBlocks_SceneNode::GetUVSize() const
{
	const float uScale = m_rDef->m_primitiveSettings.m_isUValuePerPixel ? m_calculatedSize.x : 1.0f;
	const float vScale = m_rDef->m_primitiveSettings.m_isVValuePerPixel ? m_calculatedSize.y : 1.0f;
	if (QueryPolicy<CBuildingBlocks_PrimitivePolicy>() != nullptr)
	{
		return Vec2(
			GetField(EBuildingBlocksNumberField::USize) * uScale,
			GetField(EBuildingBlocksNumberField::VSize) * vScale);
	}
	return Vec2(uScale, vScale);
}

bool CBuildingBlocks_SceneNode::GetCanvasToLocalCoordinates(const Vec3& rCanvasPos, Vec3& rOUT_localPos) const
{
	const Matrix34 transform(m_cachedScale, m_cachedRotation, m_cachedTranslation);
	if (transform.Determinant() >= FLT_EPSILON)
	{
		rOUT_localPos = transform.GetInverted().TransformPoint(rCanvasPos);
		return true;
	}
	return false;
}

bool CBuildingBlocks_SceneNode::GetLocalIsActive() const
{
	return GetField(EBuildingBlocksBooleanField::IsActive);
}

Vec3 CBuildingBlocks_SceneNode::CalculateSizeDimensions()
{
	if (HasBoolFlag(eHasBeenNodeCulled))
	{
		return m_calculatedSize;
	}

	const Vec4 constraints = GetSizeConstraints();
	Vec3 ret(0.0f, 0.0f, 0.0f);
	ApplySizingBehavior(ret);

	if (m_parentNode != nullptr)
	{
		const Vec3& parentContentSize = m_parentNode->m_contentSize;
		const EBuildingBlocks_AutoScalingMethod::Enum autoScalingMethod = m_rDef->m_autoScalingMethod;
		if (autoScalingMethod == static_cast<EBuildingBlocks_AutoScalingMethod::Enum>(1))
		{
			ret = parentContentSize;
		}
		else if (autoScalingMethod == static_cast<EBuildingBlocks_AutoScalingMethod::Enum>(2))
		{
			const float safeX = (ret.x > FLT_EPSILON) ? ret.x : 1.0f;
			const float safeY = (ret.y > FLT_EPSILON) ? ret.y : 1.0f;
			const float scaleX = parentContentSize.x / safeX;
			const float scaleY = parentContentSize.y / safeY;
			if (parentContentSize.z > FLT_EPSILON && ret.z > FLT_EPSILON)
			{
				const float scaleZ = parentContentSize.z / ret.z;
				const float scale = std::min(scaleZ, std::min(scaleX, scaleY));
				ret.x *= scale;
				ret.y *= scale;
				ret.z *= scale;
			}
			else
			{
				const float scale = std::min(scaleX, scaleY);
				ret.x *= scale;
				ret.y *= scale;
			}
		}
	}

	ret.x = std::max(constraints.x, ret.x);
	ret.y = std::max(constraints.y, ret.y);

	if (m_parentNode != nullptr)
	{
		if (GetMaxWidthBehaviorAsEnum() != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) || m_parentNode->m_contentSize.x != 0.0f)
		{
			ret.x = std::min(constraints.z, ret.x);
		}
		if (GetMaxHeightBehaviorAsEnum() != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) || m_parentNode->m_contentSize.y != 0.0f)
		{
			ret.y = std::min(constraints.w, ret.y);
		}
	}

	m_postTransformSizeOffset = Vec3(0.0f, 0.0f, 0.0f);
	const float radialTransformMultiplier = GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
	if (radialTransformMultiplier != 0.0f)
	{
		const EBuildingBlocks_CurvatureAxis::Enum curvatureAxis = GetCurvatureAxisAsEnum();
		const float absMultiplier = fabsf(radialTransformMultiplier);
		const float arcAxisLength = (curvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(1)) ? ret.x : ret.y;
		const float depthAxisLength = (curvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2)) ? ret.x : ret.z;
		const float innerRadius = arcAxisLength / (absMultiplier * (2.0f * gf_PI));
		const float sagitta = 1.0f - cosf(-gf_PI * absMultiplier);
		const float radialOffset = ((0.5f * depthAxisLength) + innerRadius) * sagitta;

		if (curvatureAxis == static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2))
		{
			m_postTransformSizeOffset.x = radialOffset;
			if (constraints.z > ret.x && constraints.z < FLT_MAX)
			{
				const float clampedExcess = std::max(0.0f, (ret.x - constraints.z) + radialOffset);
				m_postTransformSizeOffset.x = radialOffset - clampedExcess;
			}
		}
		else
		{
			m_postTransformSizeOffset.z = radialOffset;
		}

		m_appliedRadialTransformRatio = 1.0f;
		m_appliedInnerRadius = innerRadius;
		if (radialTransformMultiplier < 0.0f)
		{
			m_appliedInnerRadius += depthAxisLength;
		}

		ret += m_postTransformSizeOffset;
	}

	return ret;
}

void CBuildingBlocks_SceneNode::ApplySizingBehavior(Vec3& rOUT_size) const
{
	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum depthBehavior = GetDepthBehaviorAsEnum();

	if (widthBehavior == EBuildingBlocks_SizeBehavior::Auto
		|| heightBehavior == EBuildingBlocks_SizeBehavior::Auto
		|| depthBehavior == EBuildingBlocks_SizeBehavior::Auto)
	{
		rOUT_size = const_cast<CBuildingBlocks_SceneNode*>(this)->CalculateAutosizeDimensions();
	}

	if (widthBehavior != EBuildingBlocks_SizeBehavior::Auto)
	{
		if (widthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			rOUT_size.x = GetField(EBuildingBlocksNumberField::SizeX) * m_parentNode->m_contentSize.x;
		}
		else
		{
			rOUT_size.x = GetField(EBuildingBlocksNumberField::SizeX);
		}
	}

	if (heightBehavior != EBuildingBlocks_SizeBehavior::Auto)
	{
		if (heightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			rOUT_size.y = GetField(EBuildingBlocksNumberField::SizeY) * m_parentNode->m_contentSize.y;
		}
		else
		{
			rOUT_size.y = GetField(EBuildingBlocksNumberField::SizeY);
		}
	}

	if (depthBehavior != EBuildingBlocks_SizeBehavior::Auto)
	{
		if (depthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
		{
			rOUT_size.z = GetField(EBuildingBlocksNumberField::SizeZ) * m_parentNode->m_contentSize.z;
		}
		else
		{
			rOUT_size.z = GetField(EBuildingBlocksNumberField::SizeZ);
		}
	}

	if (widthBehavior == EBuildingBlocks_SizeBehavior::PercentOfX)
	{
		CRY_ASSERT_DATA(Development_GetAssetName(), EDevTeam::UITech, false, "[BuildingBlocks] %s - Width behavior must not be percent of X", GetName());
	}
	else if (widthBehavior == EBuildingBlocks_SizeBehavior::PercentOfY)
	{
		rOUT_size.x *= rOUT_size.y;
	}
	else if (widthBehavior == EBuildingBlocks_SizeBehavior::PercentOfZ)
	{
		rOUT_size.x *= rOUT_size.z;
	}

	if (heightBehavior == EBuildingBlocks_SizeBehavior::PercentOfY)
	{
		CRY_ASSERT_DATA(Development_GetAssetName(), EDevTeam::UITech, false, "[BuildingBlocks] %s - Height behavior must not be percent of Y", GetName());
	}
	else if (heightBehavior == EBuildingBlocks_SizeBehavior::PercentOfX)
	{
		rOUT_size.y *= rOUT_size.x;
	}
	else if (heightBehavior == EBuildingBlocks_SizeBehavior::PercentOfZ)
	{
		rOUT_size.y *= rOUT_size.z;
	}

	if (depthBehavior == EBuildingBlocks_SizeBehavior::PercentOfZ)
	{
		CRY_ASSERT_DATA(Development_GetAssetName(), EDevTeam::UITech, false, "[BuildingBlocks] %s - Depth behavior must not be percent of Z", GetName());
	}
	else if (depthBehavior == EBuildingBlocks_SizeBehavior::PercentOfX)
	{
		rOUT_size.z *= rOUT_size.x;
	}
	else if (depthBehavior == EBuildingBlocks_SizeBehavior::PercentOfY)
	{
		rOUT_size.z *= rOUT_size.y;
	}
}

void CBuildingBlocks_SceneNode::EnableUpdatePhase(ESceneNodeProcessPhaseId phaseID)
{
	const uint8 phaseFlag = static_cast<uint8>(1 << static_cast<uint8>(phaseID));
	if ((m_updatePhaseEnabledFlags & phaseFlag) == 0)
	{
		m_updatePhaseEnabledFlags |= phaseFlag;
		m_pEnvironment->RegisterForProcess(phaseID, *this);
	}
}

void CBuildingBlocks_SceneNode::DisableUpdatePhase(ESceneNodeProcessPhaseId phaseID)
{
	const uint8 phaseFlag = static_cast<uint8>(1 << static_cast<uint8>(phaseID));
	if ((m_updatePhaseEnabledFlags & phaseFlag) != 0)
	{
		m_updatePhaseEnabledFlags &= ~phaseFlag;
		m_pEnvironment->UnregisterForProcess(phaseID, *this);
	}
}

bool CBuildingBlocks_SceneNode::IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId phaseID) const
{
	const uint8 phaseFlag = static_cast<uint8>(1 << static_cast<uint8>(phaseID));
	return (m_updatePhaseEnabledFlags & phaseFlag) != 0;
}

uint16 CBuildingBlocks_SceneNode::GetProcessPhaseIndex(ESceneNodeProcessPhaseId phaseID) const
{
	if (phaseID == ESceneNodeProcessPhaseId::Prepare)
	{
		return m_processPhaseIndex_Prepare;
	}
	if (phaseID == ESceneNodeProcessPhaseId::Conclude)
	{
		return m_processPhaseIndex_Conclude;
	}
	CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s : Not supported", "CBuildingBlocks_SceneNode::GetProcessPhaseIndex");
	return 0xFFFF;
}

void CBuildingBlocks_SceneNode::SetProcessPhaseIndex(ESceneNodeProcessPhaseId phaseID, size_t index)
{
	CRY_ASSERT(index < std::numeric_limits<TProcessPhaseIndex>::max());

	if (phaseID == ESceneNodeProcessPhaseId::Prepare)
	{
		m_processPhaseIndex_Prepare = static_cast<uint16>(index);
	}
	else if (phaseID == ESceneNodeProcessPhaseId::Conclude)
	{
		m_processPhaseIndex_Conclude = static_cast<uint16>(index);
	}
	else
	{
		CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s : Not supported", "CBuildingBlocks_SceneNode::SetProcessPhaseIndex");
	}
}

void CBuildingBlocks_SceneNode::ClearProcessPhaseIndex(ESceneNodeProcessPhaseId phaseID)
{
	if (phaseID == ESceneNodeProcessPhaseId::Prepare)
	{
		m_processPhaseIndex_Prepare = 0xFFFF;
	}
	else if (phaseID == ESceneNodeProcessPhaseId::Conclude)
	{
		m_processPhaseIndex_Conclude = 0xFFFF;
	}
}

void CBuildingBlocks_SceneNode::ClearProxyEnvironment()
{
	if (m_pProxyEnvironment != nullptr)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->ClearProxyEnvironment();
		}
	}
	m_pProxyEnvironment = nullptr;
}

void CBuildingBlocks_SceneNode::SetProxyEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment)
{
	m_pProxyEnvironment = &rEnvironment;
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->SetProxyEnvironment(rEnvironment);
	}
}

SBuildingBlocksPreviewSceneID CBuildingBlocks_SceneNode::GetTargetPreviewSceneUID() const
{
	const EBuildingBlocks_RendererType::Enum rendererType = GetRendererType();
	IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService();
	if (pPrimitiveService != nullptr)
	{
		const EBuildingBlocksFlattenBehavior::Enum flattenBehavior = pPrimitiveService->GetFlattenBehavior();
		if (flattenBehavior != static_cast<EBuildingBlocksFlattenBehavior::Enum>(0)
			&& rendererType != static_cast<EBuildingBlocks_RendererType::Enum>(0))
		{
			if ((RendererBit(rendererType) & GetSupportedRenderers() & RendererBit(static_cast<EBuildingBlocks_RendererType::Enum>(2))) == 0)
			{
				if (flattenBehavior == EBuildingBlocksFlattenBehavior::FlattenAs3D)
				{
					const IBuildingBlocks_PreviewSceneBaseDef* const pSceneDef =
						m_pEnvironment->GetCanvasDef().m_entityComponentRootRenderToTextureOwnerPreviewScene.GetPtr();
					return SBuildingBlocksPreviewSceneID(
						pSceneDef,
						m_pEnvironment->GetRootRenderToTextureOwner(pSceneDef->GetRootRenderToTextureOwnerID()));
				}
				if (flattenBehavior == EBuildingBlocksFlattenBehavior::FlattenAs2D)
				{
					if (!ShouldCreate2DRenderer())
					{
						if (const IBuildingBlocks_PreviewSceneBaseDef* const pFlattenedDef = m_rDef->m_previewSceneFlattened.GetPtr())
						{
							return SBuildingBlocksPreviewSceneID(
								pFlattenedDef,
								m_pEnvironment->GetRootRenderToTextureOwner(pFlattenedDef->GetRootRenderToTextureOwnerID()));
						}
						const IBuildingBlocks_PreviewSceneBaseDef* const pSceneDef =
							m_pEnvironment->GetCanvasDef().m_entityComponentRootRenderToTextureOwnerPreviewScene.GetPtr();
						return SBuildingBlocksPreviewSceneID(
							pSceneDef,
							m_pEnvironment->GetRootRenderToTextureOwner(pSceneDef->GetRootRenderToTextureOwnerID()));
					}
					if (const IBuildingBlocks_PreviewSceneBaseDef* const pFlattenedDef = m_rDef->m_previewSceneFlattened.GetPtr())
					{
						return SBuildingBlocksPreviewSceneID(
							pFlattenedDef,
							m_pEnvironment->GetRootRenderToTextureOwner(pFlattenedDef->GetRootRenderToTextureOwnerID()));
					}
				}
			}

			if (m_parentNode != nullptr)
			{
				return m_parentNode->GetHostPreviewSceneUID();
			}

			IBuildingBlocksCanvasEnvironment* const pEnv = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
			return pEnv->GetPreviewSceneService().GetDefaultPreviewSceneID();
		}
	}

	if (const IBuildingBlocks_PreviewSceneBaseDef* const pPreviewScene = m_rDef->m_previewScene.GetPtr())
	{
		return SBuildingBlocksPreviewSceneID(
			pPreviewScene,
			m_pEnvironment->GetRootRenderToTextureOwner(pPreviewScene->GetRootRenderToTextureOwnerID()));
	}

	if (m_parentNode != nullptr)
	{
		const SBuildingBlocksPreviewSceneID hostSceneUID = m_parentNode->GetHostPreviewSceneUID();
		IBuildingBlocksCanvasEnvironment* const pEnv = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
		if (hostSceneUID == pEnv->GetPreviewSceneService().GetDefaultPreviewSceneID()
			&& rendererType == static_cast<EBuildingBlocks_RendererType::Enum>(3))
		{
			if (IEntityComponentUIPaintRenderNode* const pPaintService = m_pEnvironment->GetPaintService())
			{
				if (const SBuildingBlocks_PreviewSceneBaseDef* const pPaintDefaultScene = pPaintService->GetDefaultPreviewScene())
				{
					const IBuildingBlocks_PreviewSceneBaseDef* const pBaseSceneDef = pPaintDefaultScene;
					return SBuildingBlocksPreviewSceneID(
						pBaseSceneDef,
						m_pEnvironment->GetRootRenderToTextureOwner(pBaseSceneDef->GetRootRenderToTextureOwnerID()));
				}
			}
		}
		return hostSceneUID;
	}

	IBuildingBlocksCanvasEnvironment* const pEnv = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
	return pEnv->GetPreviewSceneService().GetDefaultPreviewSceneID();
}

const IBuildingBlocks_PreviewSceneBaseDef& CBuildingBlocks_SceneNode::GetTargetPreviewSceneDef() const
{
	const EBuildingBlocks_RendererType::Enum rendererType = GetRendererType();
	if (IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
	{
		const EBuildingBlocksFlattenBehavior::Enum flattenBehavior = pPrimitiveService->GetFlattenBehavior();
		if (flattenBehavior != static_cast<EBuildingBlocksFlattenBehavior::Enum>(0)
			&& rendererType != static_cast<EBuildingBlocks_RendererType::Enum>(0))
		{
			if ((GetSupportedRenderers() & RendererBit(m_rDef->m_rendererType) & RendererBit(static_cast<EBuildingBlocks_RendererType::Enum>(2))) == 0)
			{
				if (flattenBehavior == EBuildingBlocksFlattenBehavior::FlattenAs3D)
				{
					return *m_pEnvironment->GetCanvasDef().m_entityComponentRootRenderToTextureOwnerPreviewScene.GetPtr();
				}
				if (flattenBehavior == EBuildingBlocksFlattenBehavior::FlattenAs2D)
				{
					if (!ShouldCreate2DRenderer())
					{
						if (const SBuildingBlocks_PreviewSceneBaseDef* const pFlattenedDef = m_rDef->m_previewSceneFlattened.GetPtr())
						{
							return *pFlattenedDef;
						}
						return *m_pEnvironment->GetCanvasDef().m_entityComponentRootRenderToTextureOwnerPreviewScene.GetPtr();
					}
					if (const SBuildingBlocks_PreviewSceneBaseDef* const pFlattenedDef = m_rDef->m_previewSceneFlattened.GetPtr())
					{
						return *pFlattenedDef;
					}
				}
			}

			if (m_parentNode != nullptr)
			{
				return m_parentNode->GetHostPreviewSceneDef();
			}
			return *SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance();
		}
	}

	if (const SBuildingBlocks_PreviewSceneBaseDef* const pPreviewScene = m_rDef->m_previewScene.GetPtr())
	{
		return *pPreviewScene;
	}

	if (m_parentNode == nullptr)
	{
		return *SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance();
	}

	const IBuildingBlocks_PreviewSceneBaseDef& rHostPreviewSceneDef = m_parentNode->GetHostPreviewSceneDef();
	if (rendererType == static_cast<EBuildingBlocks_RendererType::Enum>(3)
		&& &rHostPreviewSceneDef == SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance())
	{
		if (IEntityComponentUIPaintRenderNode* const pPaintService = m_pEnvironment->GetPaintService())
		{
			if (const SBuildingBlocks_PreviewSceneBaseDef* const pPaintDefaultScene = pPaintService->GetDefaultPreviewScene())
			{
				return *pPaintDefaultScene;
			}
		}
	}
	return rHostPreviewSceneDef;
}

const IBuildingBlocks_PreviewSceneBaseDef& CBuildingBlocks_SceneNode::GetHostPreviewSceneDef() const
{
	return GetTargetPreviewSceneDef();
}

SBuildingBlocksPreviewSceneID CBuildingBlocks_SceneNode::GetHostPreviewSceneUID() const
{
	return GetTargetPreviewSceneUID();
}

int CBuildingBlocks_SceneNode::GetRTTOID() const
{
	if (m_parentNode != nullptr)
	{
		return m_parentNode->GetRTTOID();
	}
	return m_pEnvironment->GetDefaultRTTOID();
}

Vec3 CBuildingBlocks_SceneNode::CalculateAutosizeDimensions()
{
	const Vec4 constraints = GetSizeConstraints();
	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum depthBehavior = GetDepthBehaviorAsEnum();
	const Vec3 initialMaxValues = GetInitialAutosizeCalculation();

	const CBuildingBlocks_BorderPolicy* const pBorderPolicy = QueryPolicy<CBuildingBlocks_BorderPolicy>();
	const Vec4 localBorderWidths = (pBorderPolicy != nullptr) ? pBorderPolicy->GetLocalBorderWidths() : Vec4(0.0f, 0.0f, 0.0f, 0.0f);

	const float horizontalPaddingAndBorder = GetField(EBuildingBlocksNumberField::PaddingLeft)
		+ GetField(EBuildingBlocksNumberField::PaddingRight)
		+ localBorderWidths.w
		+ localBorderWidths.y;
	const float verticalPaddingAndBorder = GetField(EBuildingBlocksNumberField::PaddingBottom)
		+ GetField(EBuildingBlocksNumberField::PaddingTop)
		+ localBorderWidths.x
		+ localBorderWidths.z;
	const float depthPadding = GetField(EBuildingBlocksNumberField::PaddingBack)
		+ GetField(EBuildingBlocksNumberField::PaddingFront);

	float maxChildExtentX = 0.0f;
	float maxChildExtentY = 0.0f;
	float maxChildExtentZ = 0.0f;
	float maxChildSizeX = initialMaxValues.x;
	float maxChildSizeY = initialMaxValues.y;
	float maxChildSizeZ = initialMaxValues.z;

	if (m_childNode != nullptr)
	{
		const Vec3 savedContentSize = m_contentSize;
		const EBuildingBlocks_LayoutPolicyType::Enum layoutPolicy = GetLayoutPolicyAsEnum();
		bool doSecondPass = false;

		if (widthBehavior == EBuildingBlocks_SizeBehavior::Auto)
		{
			m_contentSize.x = 0.0f;
		}
		else
		{
			const float rawWidth = (widthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
				? (GetField(EBuildingBlocksNumberField::SizeX) * m_parentNode->m_contentSize.x)
				: GetField(EBuildingBlocksNumberField::SizeX);
			float availableWidth = rawWidth - horizontalPaddingAndBorder;
			if (constraints.x > -FLT_MAX)
			{
				availableWidth = std::max(constraints.x - horizontalPaddingAndBorder, availableWidth);
			}
			if (constraints.z < FLT_MAX)
			{
				availableWidth = std::min(constraints.z - horizontalPaddingAndBorder, availableWidth);
			}
			m_contentSize.x = std::max(0.0f, availableWidth);
		}

		if (heightBehavior == EBuildingBlocks_SizeBehavior::Auto)
		{
			m_contentSize.y = 0.0f;
		}
		else
		{
			const float rawHeight = (heightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
				? (GetField(EBuildingBlocksNumberField::SizeY) * m_parentNode->m_contentSize.y)
				: GetField(EBuildingBlocksNumberField::SizeY);
			float availableHeight = rawHeight - verticalPaddingAndBorder;
			if (constraints.y > -FLT_MAX)
			{
				availableHeight = std::max(constraints.y - verticalPaddingAndBorder, availableHeight);
			}
			if (constraints.w < FLT_MAX)
			{
				availableHeight = std::min(constraints.w - verticalPaddingAndBorder, availableHeight);
			}
			m_contentSize.y = std::max(0.0f, availableHeight);
		}

		if (depthBehavior == EBuildingBlocks_SizeBehavior::Auto)
		{
			m_contentSize.z = 0.0f;
		}
		else
		{
			const float rawDepth = (depthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1) && m_parentNode != nullptr)
				? (GetField(EBuildingBlocksNumberField::SizeZ) * m_parentNode->m_contentSize.z)
				: GetField(EBuildingBlocksNumberField::SizeZ);
			m_contentSize.z = std::max(0.0f, rawDepth - depthPadding);
		}

		ProcessLayoutPolicy(1u);

		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (!pChild->GetField(EBuildingBlocksBooleanField::IsActive)
				|| !pChild->GetField(EBuildingBlocksBooleanField::AffectsAutosize))
			{
				continue;
			}

			const Vec4 childConstraints = pChild->GetSizeConstraints();
			const float childPivotX = pChild->GetField(EBuildingBlocksNumberField::PivotX);
			const float childPivotY = pChild->GetField(EBuildingBlocksNumberField::PivotY);
			const float childPivotZ = pChild->GetField(EBuildingBlocksNumberField::PivotZ);
			const EBuildingBlocks_LayoutPolicyType::Enum childLayoutPolicy = pChild->GetLayoutPolicyAsEnum();
			const EBuildingBlocks_SizeBehavior::Enum childWidthBehavior = pChild->GetWidthBehaviorAsEnum();
			const EBuildingBlocks_SizeBehavior::Enum childHeightBehavior = pChild->GetHeightBehaviorAsEnum();
			const EBuildingBlocks_SizeBehavior::Enum childDepthBehavior = pChild->GetDepthBehaviorAsEnum();

			const bool childHasMinWidthPercent = (childConstraints.x > -FLT_MAX)
				&& (pChild->GetMinWidthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1));
			const bool childHasMinHeightPercent = (childConstraints.y > -FLT_MAX)
				&& (pChild->GetMinHeightBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1));
			const bool childHasMaxWidthPercent = (childConstraints.z < FLT_MAX)
				&& (pChild->GetMaxWidthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1));
			const bool childHasMaxHeightPercent = (childConstraints.w < FLT_MAX)
				&& (pChild->GetMaxHeightBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1));

			const bool childDependsOnParent =
				(widthBehavior == EBuildingBlocks_SizeBehavior::Auto
					&& (childWidthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1)
						|| childHasMinWidthPercent
						|| childHasMaxWidthPercent))
				|| (heightBehavior == EBuildingBlocks_SizeBehavior::Auto
					&& (childHeightBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1)
						|| childHasMinHeightPercent
						|| childHasMaxHeightPercent))
				|| (depthBehavior == EBuildingBlocks_SizeBehavior::Auto
					&& childDepthBehavior == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1));

			if (childDependsOnParent)
			{
				doSecondPass = true;
				if (layoutPolicy != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0))
				{
					if (HasBoolFlag(eCalculatedIsActive))
					{
						EnableUpdatePhase(ESceneNodeProcessPhaseId::Update);
						EnableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
					}
					SetDirty(0x400u);
				}
				if (childLayoutPolicy != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0))
				{
					if (pChild->HasBoolFlag(eCalculatedIsActive))
					{
						pChild->EnableUpdatePhase(ESceneNodeProcessPhaseId::Update);
						pChild->EnableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
					}
					pChild->SetDirty(0x400u);
				}
			}

			Vec3 childSize;
			Vec3 childPos;
			if (layoutPolicy != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0)
				&& pChild->GetField(EBuildingBlocksBooleanField::AffectsLayout))
			{
				childSize = pChild->m_layoutSize;
				childPos.x = pChild->GetField(EBuildingBlocksNumberField::PosXOffset) + pChild->m_layoutPosition.x;
				childPos.y = pChild->GetField(EBuildingBlocksNumberField::PosYOffset) + pChild->m_layoutPosition.y;
				childPos.z = pChild->GetField(EBuildingBlocksNumberField::PosZOffset) + pChild->m_layoutPosition.z;
			}
			else
			{
				childSize = pChild->CalculateSizeDimensions();
				childPos.x = pChild->GetField(EBuildingBlocksNumberField::PosXOffset) + pChild->GetField(EBuildingBlocksNumberField::PosX);
				childPos.y = pChild->GetField(EBuildingBlocksNumberField::PosYOffset) + pChild->GetField(EBuildingBlocksNumberField::PosY);
				childPos.z = pChild->GetField(EBuildingBlocksNumberField::PosZOffset) + pChild->GetField(EBuildingBlocksNumberField::PosZ);

				if (doSecondPass && childLayoutPolicy != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0))
				{
					if (pChild->HasBoolFlag(eCalculatedIsActive))
					{
						pChild->EnableUpdatePhase(ESceneNodeProcessPhaseId::Update);
						pChild->EnableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
					}
					pChild->SetDirty(0x400u);
				}
			}

			if (!doSecondPass)
			{
				pChild->SetBoolFlag(eSizePrecalculated, true);
				pChild->m_calculatedSize = childSize;
			}

			maxChildExtentX = std::max(maxChildExtentX, (childPos.x - (childSize.x * childPivotX)) + childSize.x);
			maxChildExtentY = std::max(maxChildExtentY, (childPos.y - (childSize.y * childPivotY)) + childSize.y);
			maxChildExtentZ = std::max(maxChildExtentZ, (childPos.z - (childSize.z * childPivotZ)) + childSize.z);
			maxChildSizeX = std::max(maxChildSizeX, childSize.x);
			maxChildSizeY = std::max(maxChildSizeY, childSize.y);
			maxChildSizeZ = std::max(maxChildSizeZ, childSize.z);
		}

		if (doSecondPass)
		{
			if (widthBehavior == EBuildingBlocks_SizeBehavior::Auto)
			{
				float contentWidth = std::max(maxChildSizeX, maxChildExtentX);
				if (constraints.x > -FLT_MAX)
				{
					contentWidth = std::max(constraints.x - horizontalPaddingAndBorder, contentWidth);
				}
				if (constraints.z < FLT_MAX)
				{
					contentWidth = std::min(constraints.z - horizontalPaddingAndBorder, contentWidth);
				}
				m_contentSize.x = std::max(0.0f, contentWidth);
			}

			if (heightBehavior == EBuildingBlocks_SizeBehavior::Auto)
			{
				float contentHeight = std::max(maxChildSizeY, maxChildExtentY);
				if (constraints.y > -FLT_MAX)
				{
					contentHeight = std::max(constraints.y - verticalPaddingAndBorder, contentHeight);
				}
				if (constraints.w < FLT_MAX)
				{
					contentHeight = std::min(constraints.w - verticalPaddingAndBorder, contentHeight);
				}
				m_contentSize.y = std::max(0.0f, contentHeight);
			}

			if (depthBehavior == EBuildingBlocks_SizeBehavior::Auto)
			{
				const float contentDepth = std::max(maxChildSizeZ, maxChildExtentZ);
				m_contentSize.z = std::max(0.0f, contentDepth);
			}

			maxChildExtentX = 0.0f;
			maxChildExtentY = 0.0f;
			maxChildExtentZ = 0.0f;
			maxChildSizeX = initialMaxValues.x;
			maxChildSizeY = initialMaxValues.y;
			maxChildSizeZ = initialMaxValues.z;

			ProcessLayoutPolicy(2u);

			for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
			{
				if (!pChild->GetField(EBuildingBlocksBooleanField::IsActive)
					|| !pChild->GetField(EBuildingBlocksBooleanField::AffectsAutosize))
				{
					continue;
				}

				const float childPivotX = pChild->GetField(EBuildingBlocksNumberField::PivotX);
				const float childPivotY = pChild->GetField(EBuildingBlocksNumberField::PivotY);
				const float childPivotZ = pChild->GetField(EBuildingBlocksNumberField::PivotZ);

				Vec3 childSize;
				Vec3 childPos;
				if (layoutPolicy != static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0)
					&& pChild->GetField(EBuildingBlocksBooleanField::AffectsLayout))
				{
					childSize = pChild->m_layoutSize;
					childPos.x = pChild->GetField(EBuildingBlocksNumberField::PosXOffset) + pChild->m_layoutPosition.x;
					childPos.y = pChild->GetField(EBuildingBlocksNumberField::PosYOffset) + pChild->m_layoutPosition.y;
					childPos.z = pChild->GetField(EBuildingBlocksNumberField::PosZOffset) + pChild->m_layoutPosition.z;
				}
				else
				{
					childSize = pChild->CalculateSizeDimensions();
					childPos.x = pChild->GetField(EBuildingBlocksNumberField::PosXOffset) + pChild->GetField(EBuildingBlocksNumberField::PosX);
					childPos.y = pChild->GetField(EBuildingBlocksNumberField::PosYOffset) + pChild->GetField(EBuildingBlocksNumberField::PosY);
					childPos.z = pChild->GetField(EBuildingBlocksNumberField::PosZOffset) + pChild->GetField(EBuildingBlocksNumberField::PosZ);

					if (pChild->GetWidthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
					{
						childSize.x = std::min(m_contentSize.x, childSize.x);
					}
					if (pChild->GetHeightBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
					{
						childSize.y = std::min(m_contentSize.y, childSize.y);
					}
					if (pChild->GetDepthBehaviorAsEnum() == static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
					{
						childSize.z = std::min(m_contentSize.z, childSize.z);
					}
				}

				pChild->SetBoolFlag(eSizePrecalculated, true);
				pChild->m_calculatedSize = childSize;

				maxChildExtentX = std::max(maxChildExtentX, (childPos.x - (childSize.x * childPivotX)) + childSize.x);
				maxChildExtentY = std::max(maxChildExtentY, (childPos.y - (childSize.y * childPivotY)) + childSize.y);
				maxChildExtentZ = std::max(maxChildExtentZ, (childPos.z - (childSize.z * childPivotZ)) + childSize.z);
				maxChildSizeX = std::max(maxChildSizeX, childSize.x);
				maxChildSizeY = std::max(maxChildSizeY, childSize.y);
				maxChildSizeZ = std::max(maxChildSizeZ, childSize.z);
			}
		}

		m_contentSize = savedContentSize;
	}

	return Vec3(
		std::max(maxChildSizeX, maxChildExtentX) + horizontalPaddingAndBorder,
		std::max(maxChildSizeY, maxChildExtentY) + verticalPaddingAndBorder,
		std::max(maxChildSizeZ, maxChildExtentZ) + depthPadding);
}

uint64 CBuildingBlocks_SceneNode::GetInitialNonDirtyFlags() const
{
	return 18432;
}

uint64 CBuildingBlocks_SceneNode::GetDirtyFlagsWhenActivated() const
{
	return 464;
}

float CBuildingBlocks_SceneNode::GetAlpha() const
{
	return m_calculatedAlpha;
}

const CBindingsURL& CBuildingBlocks_SceneNode::GetNamespace() const
{
	return m_namespaceURL;
}

uint16 CBuildingBlocks_SceneNode::GetElementIndex() const
{
	return m_elementIndex;
}

CBuildingBlocks_SceneNode* CBuildingBlocks_SceneNode::GetChildSceneNodeFromDef(const SBuildingBlocks_WidgetBaseDef* pDef) const
{
	CBuildingBlocks_SceneNode* pReturnNode = nullptr;
	const_cast<CBuildingBlocks_SceneNode*>(this)->ForEachChild(
		[pDef, &pReturnNode](CBuildingBlocks_SceneNode* pChild) -> bool
		{
			if (pChild->m_rDef == pDef)
			{
				pReturnNode = pChild;
				return false;
			}
			return true;
		},
		true);
	return pReturnNode;
}

bool CBuildingBlocks_SceneNode::GetIsLeftClicked() const
{
	return (m_buttonDown & (1 << kButtonIdLeft)) != 0;
}

bool CBuildingBlocks_SceneNode::GetIsRightClicked() const
{
	return (m_buttonDown & (1 << kButtonIdRight)) != 0;
}

bool CBuildingBlocks_SceneNode::GetIsVirtualCursorHoverStateEnabled() const
{
	for (const CBuildingBlocks_SceneNode* pNode = this; pNode != nullptr; pNode = pNode->m_parentNode)
	{
		if (const SBuildingBlocks_VirtualCursorPolicyDef* const pVirtualCursorPolicy = pNode->m_rDef->m_virtualCursorPolicy.GetPtr())
		{
			if (!pVirtualCursorPolicy->m_hoverStateEnabled)
			{
				return false;
			}
		}
	}
	return true;
}

bool CBuildingBlocks_SceneNode::GetIsHoverFrictionEnabled() const
{
	for (const CBuildingBlocks_SceneNode* pNode = this; pNode != nullptr; pNode = pNode->m_parentNode)
	{
		if (const SBuildingBlocks_VirtualCursorPolicyDef* const pVirtualCursorPolicy = pNode->m_rDef->m_virtualCursorPolicy.GetPtr())
		{
			if (!pVirtualCursorPolicy->m_hoverFrictionEnabled)
			{
				return false;
			}
		}
	}
	return true;
}

bool CBuildingBlocks_SceneNode::GetIsNavigable() const
{
	if (GetField(static_cast<EBuildingBlocksBooleanField::Enum>(47)) && !ShouldBeCulled())
	{
		if (m_rDef->m_interactions.m_onLeftClick.m_Count != 0
			|| m_rDef->m_interactions.m_onRightClick.m_Count != 0
			|| m_rDef->m_interactions.m_onLeftDown.m_Count != 0
			|| QueryPolicy<CBuildingBlocks_ContextMenuPolicy>() != nullptr
			|| (m_elementIndex != 0xFFFF && m_selectedIndexURL.IsValid()))
		{
			return true;
		}
	}
	return false;
}

bool CBuildingBlocks_SceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	if (m_rDef->m_interactions.m_blocksNavigation
		|| GetField(EBuildingBlocksBooleanField::Disabled)
		|| !HasBoolFlag(eCalculatedIsActive))
	{
		return false;
	}

	bool hasNavigable = false;
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (pChild->m_pPickableObject != nullptr && pChild->m_pPickableObject->GetParent() != nullptr)
		{
			continue;
		}
		hasNavigable |= pChild->GetNavigableElements(rOUT_elements);
	}

	if (!GetIsNavigable())
	{
		return hasNavigable;
	}

	const Matrix34 transform(m_cachedScale, m_cachedRotation, m_cachedTranslation);
	if (transform.Determinant() < FLT_EPSILON)
	{
		return false;
	}

	const Vec3 localCentre = m_calculatedSize * 0.5f;
	const Vec3 worldCentre = transform.TransformPoint(localCentre);
	rOUT_elements.emplace_back(worldCentre, this);
	return true;
}

Vec3 CBuildingBlocks_SceneNode::GetHoverFrictionSize() const
{
	if (m_pRenderer != nullptr && static_cast<int>(m_pRenderer->GetBaseRendererType()) == 2)
	{
		return m_calculatedSize;
	}

	if (m_childNode != nullptr)
	{
		return m_childNode->GetHoverFrictionSize();
	}

	if (const CBuildingBlocks_CardRenderer* const pCardRenderer = QueryRenderer<CBuildingBlocks_CardRenderer>())
	{
		const Vec2i resolution = pCardRenderer->GetLastRequestedResolution();
		return Vec3(
			static_cast<float>(resolution.x) * m_calculatedSize.x,
			static_cast<float>(resolution.y) * m_calculatedSize.y,
			m_calculatedSize.z);
	}

	return Vec3(0.0f, 0.0f, 0.0f);
}

void CBuildingBlocks_SceneNode::SetDisabled(bool bDisabled)
{
	UpdateBooleanField(EBuildingBlocksBooleanField::Disabled, bDisabled);
	DebugGUI_ApplyFieldModificationReason(
		static_cast<uint16>(EBuildingBlocksBooleanField::Disabled),
		static_cast<EFieldModifyReason::Enum>(1));
	EvaluatePerformCursorOver(false);

	const STag disabledTag = gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a");
	if (bDisabled)
	{
		AddTag(disabledTag);
		if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
		{
			pTooltipPolicy->SetCursorOver(false);
		}
	}
	else
	{
		RemoveTag(disabledTag);
	}
}

void CBuildingBlocks_SceneNode::EvaluatePerformCursorOver(bool bSkipClearCursor)
{
	const bool isInteractable = GetField(static_cast<EBuildingBlocksBooleanField::Enum>(47))
		|| QueryPolicy<CBuildingBlocks_ContextMenuPolicy>() != nullptr;
	UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(47), isInteractable);
	DebugGUI_ApplyFieldModificationReason(47u, static_cast<EFieldModifyReason::Enum>(1));

	bool bPerformCursorOver = false;
	if (!GetField(EBuildingBlocksBooleanField::Disabled))
	{
		if (GetField(static_cast<EBuildingBlocksBooleanField::Enum>(47))
			|| GetScrollPolicyAsEnum() != static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(0)
			|| QueryPolicy<CBuildingBlocks_TooltipPolicy>() != nullptr
			|| QueryPolicy<CBuildingBlocks_ContextMenuPolicy>() != nullptr
			|| m_rDef->m_interactions.m_blocksCursor)
		{
			bPerformCursorOver = true;
		}
	}

	SetBoolFlag(ePerformCursorOver, bPerformCursorOver);
	if (bPerformCursorOver)
	{
		m_pEnvironment->RequestCursorUpdate();
	}
	else if (!bSkipClearCursor)
	{
		if (HasBoolFlag(eCursorOver))
		{
			SetBoolFlag(eCursorOver, false);
			IBuildingBlocksCanvasEnvironment* const pEnv = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
			PerformTriggers(m_rDef->m_interactions.m_onRollOff, pEnv->GetHostPtr(), nullptr);
		}
		const STag pressedTag = gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb");
		RemoveTag(pressedTag);
		const STag focusedTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
		RemoveTag(focusedTag);
	}
}

void CBuildingBlocks_SceneNode::SetFocused(bool bFocused)
{
	if (HasBoolFlag(eFocused) == bFocused && !CanMultiSelect())
	{
		return;
	}

	const STag focusedTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
	if (bFocused)
	{
		SetBoolFlag(eFocused, true);
		CInputEventObjectBuildingBlocksSceneNode* const pInputObject = ObtainInputEventObject();
		pInputObject->SetParent(g_pCIGUI->GetInputFocusManager().GetRootInputEventObject());
		AddTag(focusedTag);

		if (IsDirty(4u))
		{
			std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> dirtyParents;
			for (CBuildingBlocks_SceneNode* pNode = this; pNode != nullptr && pNode->IsDirty(4u); pNode = pNode->m_parentNode)
			{
				dirtyParents.push_back(pNode);
			}
			for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = dirtyParents.rbegin();
				it != dirtyParents.rend();
				++it)
			{
				(*it)->CalculateTransformTree();
			}
		}

		g_pCIGUI->GetInputFocusManager().SetFocusPosition(CalcScreenPosition());
	}
	else
	{
		SetBoolFlag(eFocused, false);
		if (m_pEnvironment->IsSceneNodeRegistered(*this))
		{
			if (m_inputEventObject != nullptr)
			{
				m_inputEventObject->SetParent(nullptr);
			}
			RemoveTag(focusedTag);
		}
	}

	OnSetFocused(bFocused);
}

void CBuildingBlocks_SceneNode::NavigableSetFocus()
{
	m_pEnvironment->SetFocus(this);
}

void CBuildingBlocks_SceneNode::NavigableClearFocus()
{
	SetFocused(false);
}

const char* CBuildingBlocks_SceneNode::NavigableGetName()
{
	return m_rDef->m_name.c_str();
}

void CBuildingBlocks_SceneNode::SetSelected(bool bSelected)
{
	const STag selectedTag = gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac");
	UpdateBooleanField(EBuildingBlocksBooleanField::Selected, bSelected);
	DebugGUI_ApplyFieldModificationReason(
		static_cast<uint16>(EBuildingBlocksBooleanField::Selected),
		static_cast<EFieldModifyReason::Enum>(1));

	if (bSelected)
	{
		AddTag(selectedTag);
	}
	else
	{
		RemoveTag(selectedTag);
	}

	OnSetSelected(bSelected);
}

void CBuildingBlocks_SceneNode::SendUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (HasBoolFlag(eFocused))
	{
		if (actionId == static_cast<EGameActions::Enum>(907))
		{
			FakeLeftClick(gEnv->pGame->GetClientActor(), false);
		}
		else if (actionId == static_cast<EGameActions::Enum>(908))
		{
			const IEntityPtr clientActor = gEnv->pGame->GetClientActor();
			if (HasBoolFlag(eCalculatedIsActive))
			{
				OnButtonUp(kButtonIdRight, Vec3(0.0f, 0.0f, 0.0f), clientActor);
				if (HasBoolFlag(ePerformCursorOver))
				{
					PerformButtonAction(kButtonIdRight, clientActor, static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0));
				}
			}
		}
	}

	OnUIAction(actionId, activationMode, value);
}

CBindingsURL CBuildingBlocks_SceneNode::ResolveAndRegisterDynamicURL(const CryStringT<char>& rOriginalStringURL, CBindingsURL& rOUT_staticURL)
{
	CBindingsDynamicURL dynamicPath;
	const DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> emptyPath;
	if (!BindingsOperations_BuildDynamicURL(DCString(rOriginalStringURL.c_str()), emptyPath, false, m_namespaceURL, dynamicPath))
	{
		return dynamicPath.GetStaticURL();
	}

	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		if (rOUT_staticURL.GetID() != dynamicPath.GetStaticURL().GetID())
		{
			if (rOUT_staticURL.IsValid())
			{
				pVariableService->RemoveVariableListener(rOUT_staticURL, this, true);
			}
			rOUT_staticURL = dynamicPath.GetStaticURL();
			if (IBindingsNode* const pListenerNode = pVariableService->GetOrCreateListenerNode(dynamicPath.GetStaticURL(), false))
			{
				pVariableService->RegisterVariableListener(pListenerNode, dynamicPath.GetStaticURL(), this);
			}
		}
		return dynamicPath.ResolvePath(*pVariableService);
	}

	return CBindingsURL();
}

void CBuildingBlocks_SceneNode::ClearCursor(IEntityPtr userPtr)
{
	if (!HasBoolFlag(eCalculatedIsActive) || !DoesSupportCursor())
	{
		return;
	}

	if (HasBoolFlag(ePerformCursorOver))
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
		SetCursorOver(false, pEnv->GetHostPtr());

		if (m_buttonDown != 0)
		{
			m_buttonDown = 0;
			const STag pressedTag = gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb");
			RemoveTag(pressedTag);
		}

		if (IBuildingBlocksDraggablePolicy* const pDraggablePolicy = GetDraggablePolicy())
		{
			pDraggablePolicy->HandleClearCursor(userPtr);
		}

		OnCursorClear();
	}

	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->ClearCursor(userPtr);
	}
}

bool CBuildingBlocks_SceneNode::CursorMove(const Vec2& rCursorPos, bool bRecursive, IEntityPtr userPtr)
{
	if (!HasBoolFlag(eCalculatedIsActive))
	{
		return false;
	}

	if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
	{
		pTooltipPolicy->UpdateCursorPos(rCursorPos);
	}

	if (!DoesSupportCursor())
	{
		return false;
	}

	const Vec3 localPos(rCursorPos.x, rCursorPos.y, 0.0f);
	if (HasBoolFlag(ePerformCursorOver))
	{
		if (isnan(m_cachedScale.x) || isnan(m_cachedScale.y) || isnan(m_cachedScale.z))
		{
			CRY_ASSERT_MESSAGE(false, "Node %s has NaNs as scale", m_rDef->m_name.c_str());
			return false;
		}

		if ((m_cachedScale.x * m_cachedScale.y * m_cachedScale.z) < FLT_EPSILON)
		{
			return false;
		}

		bool bCursorOver = CalculatePointOver(localPos, &m_normalisedCursorPos);
		if (bCursorOver)
		{
			for (CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
			{
				EBuildingBlocks_OverflowBehavior::Enum overflowBehavior = static_cast<EBuildingBlocks_OverflowBehavior::Enum>(0);
				if (const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = pParent->QueryPolicy<CBuildingBlocks_OverflowPolicy>())
				{
					overflowBehavior = pOverflowPolicy->GetOverflowBehavior();
				}

				if (pParent->m_rDef->GetWidgetType() == eWT_Card
					&& (pParent->GetSupportedRenderers() & RendererBit(static_cast<EBuildingBlocks_RendererType::Enum>(4))) != 0)
				{
					break;
				}

				if (static_cast<unsigned int>(overflowBehavior) - 2u <= 1u)
				{
					if (!pParent->CalculatePointOver(localPos, nullptr))
					{
						SetBoolFlag(eCursorOver, false);
						bCursorOver = false;
						if (CBuildingBlocks_TooltipPolicy* const pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
						{
							pTooltipPolicy->SetCursorOver(false);
						}
						break;
					}
				}
			}
		}

		SetCursorOver(bCursorOver, userPtr);

		if (IBuildingBlocksDraggablePolicy* const pDraggablePolicy = GetDraggablePolicy())
		{
			pDraggablePolicy->HandleCursorMove(localPos, userPtr);
		}

		if (m_buttonDown != 0 && m_pPicker != nullptr)
		{
			UpdateVariablePicker();
		}
	}

	OnCursorMove(localPos, userPtr);

	bool cursorOverAny = HasBoolFlag(eCursorOver);
	if (bRecursive)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			cursorOverAny |= pChild->CursorMove(rCursorPos, true, userPtr);
		}
	}

	return cursorOverAny;
}

bool CBuildingBlocks_SceneNode::CursorPointOver(const Vec2& rCursorPos)
{
	const bool bOver = CalculatePointOver(Vec3(rCursorPos.x, rCursorPos.y, 0.0f), &m_normalisedCursorPos);
	if (bOver)
	{
		for (CBuildingBlocks_SceneNode* pParent = m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
		{
			const CBuildingBlocks_OverflowPolicy* pOverflowPolicy = pParent->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
			const EBuildingBlocks_OverflowBehavior::Enum overflowBehavior = (pOverflowPolicy != nullptr)
				? pOverflowPolicy->GetOverflowBehavior()
				: static_cast<EBuildingBlocks_OverflowBehavior::Enum>(0);

			if (pParent->m_rDef->GetWidgetType() == static_cast<EBuildingBlocks_WidgetType>(3) &&
				(pParent->GetSupportedRenderers() & (1u << 4)) != 0)
			{
				break;
			}

			if (static_cast<uint32>(overflowBehavior) - 2u <= 1u &&
				!pParent->CalculatePointOver(Vec3(rCursorPos.x, rCursorPos.y, 0.0f), nullptr))
			{
				SetBoolFlag(eCursorOver, false);
				if (CBuildingBlocks_TooltipPolicy* pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
				{
					pTooltipPolicy->SetCursorOver(false);
				}
				return false;
			}
		}
	}
	return bOver;
}

void CBuildingBlocks_SceneNode::SetCursorOver(bool bNewCursorOver, IEntityPtr userPtr)
{
	const bool bWasCursorOver = HasBoolFlag(eCursorOver);
	SetBoolFlag(eCursorOver, bNewCursorOver);

	if (bWasCursorOver)
	{
		if (!bNewCursorOver)
		{
			PerformTriggers(m_rDef->m_interactions.m_onRollOff, userPtr, nullptr);
			const STag rollOverTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
			RemoveTag(rollOverTag);

			if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
			{
				const DataCoreRecordRef<SDCTag> rollOffSoundTag = m_rDef->m_interactions.m_rollOffSoundTag.GetRootStruct() != nullptr
					? m_rDef->m_interactions.m_rollOffSoundTag
					: (m_pEnvironment->GetCanvasDef().m_defaultRollOffSoundTag.GetRootStruct() != nullptr
						? m_pEnvironment->GetCanvasDef().m_defaultRollOffSoundTag
						: DataCoreRecordRef<SDCTag>());
				if (const SDCTag* pTag = rollOffSoundTag.GetRootStruct())
				{
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 6)
					{
						const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pTag->tag);
						const char* szNodeName = m_rDef->m_name.c_str();
						CRY_ASSERT(userPtr);
						const char* szUserName = userPtr->GetName();
						const uint32 frameId = gEnv->pRenderer->GetFrameID();
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - RollOffSound [%s]",
							frameId,
							szUserName,
							szNodeName,
							tagName.c_str());
					}
					pAudioService->TriggerEvent(pTag->tag);
				}
			}

			if (m_elementIndex != 0xFFFF && m_parentNode != nullptr)
			{
				m_parentNode->SetDirty(0x2000u, false);
			}
			if (CBuildingBlocks_TooltipPolicy* pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
			{
				pTooltipPolicy->SetCursorOver(false);
			}
			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] 'leave' : Cursor %s",
					m_rDef->m_name.c_str());
			}
		}
	}
	else if (bNewCursorOver)
	{
		PerformTriggers(m_rDef->m_interactions.m_onRollOver, userPtr, nullptr);
		const STag rollOverTag = gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389");
		AddTag(rollOverTag);

		if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
		{
			const DataCoreRecordRef<SDCTag> rollOverSoundTag = m_rDef->m_interactions.m_rollOverSoundTag.GetRootStruct() != nullptr
				? m_rDef->m_interactions.m_rollOverSoundTag
				: (m_pEnvironment->GetCanvasDef().m_defaultRollOverSoundTag.GetRootStruct() != nullptr
					? m_pEnvironment->GetCanvasDef().m_defaultRollOverSoundTag
					: DataCoreRecordRef<SDCTag>());
			if (const SDCTag* pTag = rollOverSoundTag.GetRootStruct())
			{
				if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 6)
				{
					const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pTag->tag);
					const char* szNodeName = m_rDef->m_name.c_str();
					CRY_ASSERT(userPtr);
					const char* szUserName = userPtr->GetName();
					const uint32 frameId = gEnv->pRenderer->GetFrameID();
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_LOG,
						"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - RollOverSound [%s]",
						frameId,
						szUserName,
						szNodeName,
						tagName.c_str());
				}
				pAudioService->TriggerEvent(pTag->tag);
			}
		}

		if (m_elementIndex != 0xFFFF && m_parentNode != nullptr)
		{
			m_parentNode->SetDirty(0x2000u, false);
		}
		if (CBuildingBlocks_TooltipPolicy* pTooltipPolicy = QueryPolicy<CBuildingBlocks_TooltipPolicy>())
		{
			pTooltipPolicy->SetCursorOver(true);
		}
		if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_LOG,
				"[BuildingBlocks] 'enter' : Cursor %s",
				m_rDef->m_name.c_str());
		}
	}
}

bool CBuildingBlocks_SceneNode::CalculatePointOver(const Vec3& rPos, Vec2* pOUT_NormalisedCursorPos) const
{
	Vec3 objectLoc;
	if (!GetCanvasToLocalCoordinates(rPos, objectLoc))
	{
		return false;
	}

	float appliedRadialTransform = m_appliedRadialTransform;
	if (appliedRadialTransform == 0.0f)
	{
		appliedRadialTransform = GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
	}

	if (appliedRadialTransform != 0.0f &&
		((GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f &&
		  GetField(EBuildingBlocksBooleanField::MouseTestRadialShape)) ||
		 GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f))
	{
		return CalculateRadialPointOver(objectLoc, pOUT_NormalisedCursorPos);
	}

	float minX = 0.0f;
	float minY = 0.0f;
	float maxX = m_calculatedSize.x + m_postTransformSizeOffset.x;
	float maxY = m_calculatedSize.y;

	if (GetField(EBuildingBlocksNumberField::HitDetectionOffset) != 1.0f)
	{
		const float minDimension = std::min(maxY, maxX);
		const float offset = ((GetField(EBuildingBlocksNumberField::HitDetectionOffset) * minDimension) - minDimension) * 0.5f;
		minX -= offset;
		minY -= offset;
		maxX += offset;
		maxY += offset;
	}

	if (pOUT_NormalisedCursorPos != nullptr)
	{
		const float extentX = maxX - minX;
		const float extentY = maxY - minY;
		pOUT_NormalisedCursorPos->x = (extentX > FLT_EPSILON) ? ((objectLoc.x - minX) / extentX) : 1.0f;
		pOUT_NormalisedCursorPos->y = (extentY > FLT_EPSILON) ? ((objectLoc.y - minY) / extentY) : 1.0f;
	}

	const bool bInBounds = (objectLoc.x >= minX && objectLoc.y >= minY && objectLoc.x <= maxX && objectLoc.y <= maxY);
	if (bInBounds && pOUT_NormalisedCursorPos != nullptr)
	{
		return IsWithinShapeBounds(*pOUT_NormalisedCursorPos);
	}
	return bInBounds;
}

bool CBuildingBlocks_SceneNode::IsWithinShapeBounds(const Vec2& rNormalisedCursorPos) const
{
	if (const SBuildingBlocks_ShapeBase* pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
	{
		return pShape->CursorInBounds(rNormalisedCursorPos, m_rDef->m_name.c_str());
	}
	return true;
}

bool CBuildingBlocks_SceneNode::CalculateRadialPointOver(const Vec3& rObjectLoc, Vec2* pOUT_NormalisedCursorPos) const
{
	float hitExpansion = 0.0f;
	if (GetField(EBuildingBlocksNumberField::HitDetectionOffset) != 1.0f)
	{
		const float minDimension = std::min(
			m_calculatedSize.y - m_postTransformSizeOffset.y,
			m_calculatedSize.x - m_postTransformSizeOffset.x);
		hitExpansion = ((GetField(EBuildingBlocksNumberField::HitDetectionOffset) * minDimension) - minDimension) * 0.5f;
	}

	float radialTransform = m_appliedRadialTransform;
	if (radialTransform == 0.0f)
	{
		radialTransform = GetField(EBuildingBlocksNumberField::RadialTransformMultiplier);
	}

	float innerRadius = m_appliedInnerRadius;
	const bool bPositiveTransform = (radialTransform > 0.0f);

	float startAngleGap = 0.0f;
	float endAngleGap = 0.0f;
	float hitStartAngleGap = 0.0f;
	float hitEndAngleGap = 0.0f;

	float originX = 0.0f;
	float originY = 0.0f;
	float radialAngle = 0.0f;
	float outerRadius = 0.0f;

	if (GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
	{
		const float adjustedWidth = m_calculatedSize.x - m_postTransformSizeOffset.x;
		if (bPositiveTransform)
		{
			outerRadius = adjustedWidth + innerRadius;
			originX = m_postTransformSizeOffset.x - innerRadius;
		}
		else
		{
			outerRadius = innerRadius;
			originX = innerRadius;
			innerRadius -= adjustedWidth;
		}
		originY = m_calculatedSize.y * 0.5f;
		radialAngle = -gf_PI * std::abs(radialTransform);
	}
	else
	{
		if (bPositiveTransform)
		{
			outerRadius = m_calculatedSize.x + innerRadius;
			originX = cosf(m_appliedRadialPositionalAngle) * -innerRadius;
			originY = sinf(m_appliedRadialPositionalAngle) * -innerRadius;
		}
		else
		{
			outerRadius = innerRadius;
			innerRadius -= (m_calculatedSize.x - m_postTransformSizeOffset.x);
			originX = cosf(-gf_PI - m_appliedRadialPositionalAngle) * -outerRadius;
			originY = sinf(-gf_PI - m_appliedRadialPositionalAngle) * -outerRadius;
		}
		radialAngle = m_appliedRadialPositionalAngle;
	}

	const float rawHitInnerR = innerRadius - hitExpansion;
	const float rawHitOuterR = outerRadius + hitExpansion;
	const float preOffsetInnerR = (std::abs(innerRadius) > FLT_EPSILON) ? innerRadius : 1.0f;
	const float preOffsetOuterR = (std::abs(outerRadius) > FLT_EPSILON) ? outerRadius : 1.0f;
	const float hitInnerR = (std::abs(rawHitInnerR) > FLT_EPSILON) ? rawHitInnerR : 1.0f;
	const float hitOuterR = (std::abs(rawHitOuterR) > FLT_EPSILON) ? rawHitOuterR : 1.0f;

	if (GetField(EBuildingBlocksBooleanField::MaintainGapLength))
	{
		if (m_parentNode != nullptr)
		{
			const float parentAdjustedWidth = m_parentNode->m_calculatedSize.x - m_parentNode->m_postTransformSizeOffset.x;
			const float rawParentInnerR = preOffsetOuterR - parentAdjustedWidth;
			const float parentInnerR = (std::abs(rawParentInnerR) > FLT_EPSILON) ? rawParentInnerR : 1.0f;
			const float rawParentHitInnerR = hitOuterR - parentAdjustedWidth;
			const float parentHitInnerR = (std::abs(rawParentHitInnerR) > FLT_EPSILON) ? rawParentHitInnerR : 1.0f;

			startAngleGap = std::max(0.0f, (m_adjacentSpacing.z / parentInnerR) - (m_adjacentSpacing.z / preOffsetOuterR));
			endAngleGap = std::max(0.0f, (m_adjacentSpacing.x / parentInnerR) - (m_adjacentSpacing.x / preOffsetOuterR));
			hitStartAngleGap = std::max(0.0f, (m_adjacentSpacing.z / parentHitInnerR) - (m_adjacentSpacing.z / hitOuterR));
			hitEndAngleGap = std::max(0.0f, (m_adjacentSpacing.x / parentHitInnerR) - (m_adjacentSpacing.x / hitOuterR));
		}
		else
		{
			startAngleGap = std::max(0.0f, (m_adjacentSpacing.x / preOffsetInnerR) - (m_adjacentSpacing.x / preOffsetOuterR));
			endAngleGap = std::max(0.0f, (m_adjacentSpacing.z / preOffsetInnerR) - (m_adjacentSpacing.z / preOffsetOuterR));
			hitStartAngleGap = std::max(0.0f, (m_adjacentSpacing.x / hitInnerR) - (m_adjacentSpacing.x / hitOuterR));
			hitEndAngleGap = std::max(0.0f, (m_adjacentSpacing.z / hitInnerR) - (m_adjacentSpacing.z / hitOuterR));
		}
	}

	const float startAngle = radialAngle - startAngleGap;
	const float endAngle = (radialAngle - (radialAngle * 2.0f)) + endAngleGap;
	const float angleRange = endAngle - startAngle;
	const float hitEndAngle = (radialAngle - (radialAngle * 2.0f)) + hitEndAngleGap;
	const float hitStartAngle = radialAngle - hitStartAngleGap;

	const float relX = rObjectLoc.x - originX;
	const float relY = rObjectLoc.y - originY;
	const float distSq = (relY * relY) + (relX * relX);

	const float preOffsetInnerRadiusSq = preOffsetInnerR * preOffsetInnerR;
	const float preOffsetOuterRadiusSq = preOffsetOuterR * preOffsetOuterR;
	const float hitInnerRadiusSq = hitInnerR * hitInnerR;
	const float hitOuterRadiusSq = hitOuterR * hitOuterR;

	const float startVecAngle = bPositiveTransform ? hitStartAngle : hitEndAngle;
	const float endVecAngle = bPositiveTransform ? hitEndAngle : hitStartAngle;
	const Vec2 startVec(hitOuterR * cosf(startVecAngle), hitOuterR * sinf(startVecAngle));
	const Vec2 endVec(hitOuterR * cosf(endVecAngle), hitOuterR * sinf(endVecAngle));

	bool bIsPointOver = false;
	const float endCross = (endVec.y * relX) - (endVec.x * relY);
	const float startCross = (startVec.y * relX) - (startVec.x * relY);

	if ((hitEndAngle - hitStartAngle) <= gf_PI)
	{
		if (endCross > 0.0f && startCross <= 0.0f && distSq >= hitInnerRadiusSq && distSq <= hitOuterRadiusSq)
		{
			bIsPointOver = true;
		}
	}
	else
	{
		const float midAngle = hitStartAngle + gf_PI;
		const Vec2 midVec(hitOuterR * cosf(midAngle), hitOuterR * sinf(midAngle));
		const float midCross = (midVec.y * relX) - (midVec.x * relY);
		if (((endCross > 0.0f && midCross <= 0.0f) || (midCross > 0.0f && startCross <= 0.0f)) &&
			distSq >= hitInnerRadiusSq &&
			distSq <= hitOuterRadiusSq)
		{
			bIsPointOver = true;
		}
	}

	if (pOUT_NormalisedCursorPos != nullptr)
	{
		const float radiusRangeSq = preOffsetOuterRadiusSq - preOffsetInnerRadiusSq;
		pOUT_NormalisedCursorPos->x = (radiusRangeSq > FLT_EPSILON) ? ((distSq - preOffsetInnerRadiusSq) / radiusRangeSq) : 1.0f;
		pOUT_NormalisedCursorPos->y = (angleRange > FLT_EPSILON) ? ((atan2f(relY, relX) - startAngle) / angleRange) : 1.0f;
	}

	return bIsPointOver;
}

AABB CBuildingBlocks_SceneNode::GetRelativeBoundingBox(const Vec3& rRelativePosition, const Quat& rRelativeRotation) const
{
	const float pivotX = GetField(EBuildingBlocksNumberField::PivotX);
	const float pivotY = GetField(EBuildingBlocksNumberField::PivotY);
	const float pivotZ = GetField(EBuildingBlocksNumberField::PivotZ);
	const float scaleX = GetField(EBuildingBlocksNumberField::ScaleX);
	const float scaleY = GetField(EBuildingBlocksNumberField::ScaleY);
	const float scaleZ = GetField(EBuildingBlocksNumberField::ScaleZ);

	const Vec3 scaledSize(
		m_calculatedSize.x * scaleX,
		m_calculatedSize.y * scaleY,
		m_calculatedSize.z * scaleZ);
	const Vec3 minOffset(
		-scaledSize.x * pivotX,
		-scaledSize.y * pivotY,
		-scaledSize.z * pivotZ);
	const Vec3 maxOffset(
		scaledSize.x + minOffset.x,
		scaledSize.y + minOffset.y,
		scaledSize.z + minOffset.z);

	const std::array<const Vec3, 8> points =
	{
		rRelativePosition + (rRelativeRotation * Vec3(minOffset.x, minOffset.y, minOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(maxOffset.x, minOffset.y, minOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(maxOffset.x, maxOffset.y, minOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(minOffset.x, maxOffset.y, minOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(minOffset.x, minOffset.y, maxOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(maxOffset.x, minOffset.y, maxOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(maxOffset.x, maxOffset.y, maxOffset.z)),
		rRelativePosition + (rRelativeRotation * Vec3(minOffset.x, maxOffset.y, maxOffset.z))
	};

	AABB boundingBox(AABB::RESET);
	for (const Vec3& rPoint : points)
	{
		boundingBox.Add(rPoint);
	}
	return boundingBox;
}

const char* CBuildingBlocks_SceneNode::Development_GetAssetName() const
{
	const IBuildingBlocksCanvasEnvironment* pEnv = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
	const SBuildingBlocks_CanvasDef& rCanvasDef = pEnv->GetCanvasDef();
	const char* szName = gEnv->pDataCore->GetNameFromRecordStruct_Development(&rCanvasDef);
	if (strncmp(szName, "BuildingBlocks_Canvas", 21) == 0)
	{
		return szName + 22;
	}
	return szName;
}

bool CBuildingBlocks_SceneNode::ButtonDown(int buttonId, const Vec3& rCursorPos, IEntityPtr userPtr, bool bIsDoubleClick)
{
	if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] '%s' : Button down",
			m_rDef->m_name.c_str());
	}

	m_buttonDown |= (1 << buttonId);
	const STag buttonDownTag = gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb");
	AddTag(buttonDownTag);

	if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
	{
		DataCoreRecordRef<SDCTag> buttonDownSoundTag;
		if (buttonId == kButtonIdLeft)
		{
			buttonDownSoundTag = m_rDef->m_interactions.m_buttonDownSoundTag.GetRootStruct() != nullptr
				? m_rDef->m_interactions.m_buttonDownSoundTag
				: (m_pEnvironment->GetCanvasDef().m_defaultButtonDownSoundTag.GetRootStruct() != nullptr
					? m_pEnvironment->GetCanvasDef().m_defaultButtonDownSoundTag
					: DataCoreRecordRef<SDCTag>());
		}
		else if (buttonId == kButtonIdRight)
		{
			buttonDownSoundTag = m_rDef->m_interactions.m_rightButtonDownSoundTag.GetRootStruct() != nullptr
				? m_rDef->m_interactions.m_rightButtonDownSoundTag
				: (m_pEnvironment->GetCanvasDef().m_defaultRightButtonDownSoundTag.GetRootStruct() != nullptr
					? m_pEnvironment->GetCanvasDef().m_defaultRightButtonDownSoundTag
					: DataCoreRecordRef<SDCTag>());
		}

		if (const SDCTag* pTag = buttonDownSoundTag.GetRootStruct())
		{
			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 6)
			{
				const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pTag->tag);
				const char* szNodeName = m_rDef->m_name.c_str();
				CRY_ASSERT(userPtr);
				const char* szUserName = userPtr->GetName();
				const uint32 frameId = gEnv->pRenderer->GetFrameID();
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - ButtonDownSound [%s]",
					frameId,
					szUserName,
					szNodeName,
					tagName.c_str());
			}
			pAudioService->TriggerEvent(pTag->tag);
		}
	}

	if (buttonId == kButtonIdLeft && GetDraggablePolicyAsEnum() == EBuildingBlocks_DraggablePolicyType::DropTargetItem)
	{
		if (CBuildingBlocks_DropTargetItemPolicy* pDropTargetItem = QueryPolicy<CBuildingBlocks_DropTargetItemPolicy>())
		{
			pDropTargetItem->HandleButtonDown(rCursorPos, userPtr);
		}
	}

	EBuildingBlocks_ActivationButtonAction::Enum activationAction = static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(1);
	if (bIsDoubleClick && m_rDef->m_interactions.m_onLeftDoubleClick.size() != 0)
	{
		m_doubleDown |= (1 << buttonId);
		OnDoubleClick(buttonId, rCursorPos, userPtr);
		activationAction = EBuildingBlocks_ActivationButtonAction::DoubleClick;
	}
	else
	{
		m_doubleDown &= ~(1 << buttonId);
		if (m_pPicker != nullptr)
		{
			UpdateVariablePicker();
		}
		OnButtonDown(buttonId, rCursorPos, userPtr);
	}

	PerformButtonAction(buttonId, userPtr, activationAction);

	if (buttonId == kButtonIdLeft && m_rDef->m_interactions.m_collideLeftClick)
	{
		return false;
	}
	if (buttonId == kButtonIdRight)
	{
		return !m_rDef->m_interactions.m_collideRightClick;
	}
	return true;
}

void CBuildingBlocks_SceneNode::ButtonUp(int buttonId, const Vec3& rCursorPos, IEntityPtr userPtr)
{
	OnButtonUp(buttonId, rCursorPos, userPtr);

	const int buttonMask = 1 << buttonId;
	if ((m_buttonDown & buttonMask) == 0)
	{
		return;
	}

	m_buttonDown &= ~buttonMask;
	const STag buttonDownTag = gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb");
	RemoveTag(buttonDownTag);

	IBuildingBlocksDraggablePolicy* pDraggablePolicy = (GetDraggablePolicyAsEnum() == EBuildingBlocks_DraggablePolicyType::DropTargetItem)
		? QueryPolicy<CBuildingBlocks_DropTargetItemPolicy>()
		: nullptr;

	if ((m_doubleDown & buttonMask) != 0)
	{
		m_doubleDown &= ~buttonMask;
	}
	else if (HasBoolFlag(eCursorOver))
	{
		if (pDraggablePolicy != nullptr && pDraggablePolicy->GetIsDragging())
		{
			pDraggablePolicy->HandleButtonUp(rCursorPos, userPtr);
			return;
		}
		PerformButtonAction(buttonId, userPtr, static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0));
	}

	if (pDraggablePolicy != nullptr)
	{
		pDraggablePolicy->HandleButtonUp(rCursorPos, userPtr);
	}
}

bool CBuildingBlocks_SceneNode::MouseWheel(float wheelDelta, IEntityPtr userPtr)
{
	OnMouseWheel(wheelDelta, userPtr);
	if (GetScrollPolicyAsEnum() == static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(1))
	{
		if (CBuildingBlocks_UnidirectionalScrollerPolicy* pScroller = QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>())
		{
			pScroller->HandleMouseWheel(wheelDelta, userPtr);
		}
	}
	return !m_rDef->m_interactions.m_collideMouseWheel;
}

void CBuildingBlocks_SceneNode::KeyDown(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
{
	if (HasBoolFlag(2u))
	{
		OnKeyDown(rKeyEvent, userPtr);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->KeyDown(rKeyEvent, userPtr);
		}
	}
}

void CBuildingBlocks_SceneNode::KeyHeld(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
{
	if (HasBoolFlag(2u))
	{
		OnKeyHeld(rKeyEvent, userPtr);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->KeyDown(rKeyEvent, userPtr);
		}
	}
}

void CBuildingBlocks_SceneNode::KeyUp(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
{
	if (HasBoolFlag(2u))
	{
		OnKeyUp(rKeyEvent, userPtr);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->KeyUp(rKeyEvent, userPtr);
		}
	}
}

void CBuildingBlocks_SceneNode::AnalogChange(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
{
	if (HasBoolFlag(2u))
	{
		OnAnalogChange(rKeyEvent, userPtr);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->AnalogChange(rKeyEvent, userPtr);
		}
	}
}

void CBuildingBlocks_SceneNode::UpdateVariablePicker()
{
	Vec2 localCursorPos = m_normalisedCursorPos;
	if (const SBuildingBlocks_ShapeBase* pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
	{
		pShape->RestrictCursor(localCursorPos, Development_GetAssetName());
	}

	if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
	{
		if (m_pPicker->m_outputVariableX.IsValid())
		{
			pVariableService->RequestModifyVariable(m_pPicker->m_outputVariableX, m_pEnvironment->GetUserPtr(), localCursorPos.x);
		}
		if (m_pPicker->m_outputVariableY.IsValid())
		{
			pVariableService->RequestModifyVariable(m_pPicker->m_outputVariableY, m_pEnvironment->GetUserPtr(), localCursorPos.y);
		}
	}

	if (CBuildingBlocks_SceneNode* pMarkerNode = m_pPicker->m_pMarkerSceneNode)
	{
		pMarkerNode->SetField(EBuildingBlocksNumberField::AnchorX, localCursorPos.x, static_cast<EFieldModifyReason::Enum>(1));
		pMarkerNode->SetField(EBuildingBlocksNumberField::AnchorY, localCursorPos.y, static_cast<EFieldModifyReason::Enum>(1));
	}
}

Vec3 CBuildingBlocks_SceneNode::GetLayoutSize() const
{
	return m_layoutSize;
}

Vec3 CBuildingBlocks_SceneNode::GetLayoutPosition() const
{
	return m_layoutPosition;
}

void CBuildingBlocks_SceneNode::SetLayoutSize(const Vec3& rValue)
{
	m_layoutSize = rValue;
	SetDirty(0xCu, true);
}

void CBuildingBlocks_SceneNode::SetLayoutPosition(const Vec3& rValue)
{
	m_layoutPosition = rValue;
	SetDirty(4u, true);
}

void CBuildingBlocks_SceneNode::SetAdjacentSpacing(const Vec4& rValue)
{
	m_adjacentSpacing = rValue;
}

float CBuildingBlocks_SceneNode::GetRootConicSlantFactor() const
{
	const CBuildingBlocks_SceneNode* pTargetNode = this;
	if (GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) == 0.0f && m_parentNode != nullptr)
	{
		const CBuildingBlocks_SceneNode* pParent = m_parentNode;
		while (pParent != nullptr)
		{
			if (pParent->GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f)
			{
				pTargetNode = pParent;
				break;
			}
			pParent = pParent->m_parentNode;
		}
	}
	return pTargetNode->GetField(EBuildingBlocksNumberField::ConicSlantFactor);
}

Vec3 CBuildingBlocks_SceneNode::GetPostTransformOffset() const
{
	return m_postTransformSizeOffset;
}

bool CBuildingBlocks_SceneNode::GetIsRadialRoot() const
{
	return GetField(EBuildingBlocksNumberField::RadialTransformMultiplier) != 0.0f;
}

bool CBuildingBlocks_SceneNode::GetIsContentClipped() const
{
	const CBuildingBlocks_OverflowPolicy* pOverflowPolicy = QueryPolicy<CBuildingBlocks_OverflowPolicy>();
	return pOverflowPolicy != nullptr && static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u <= 1u;
}

uint16 CBuildingBlocks_SceneNode::GetFocusIndex() const
{
	return static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex));
}

bool CBuildingBlocks_SceneNode::GetLocalAffectsLayout() const
{
	return GetField(EBuildingBlocksBooleanField::AffectsLayout);
}

uint8 CBuildingBlocks_SceneNode::GetStyleConditionInterests() const
{
	return m_styleConditionInterests;
}

const std::vector<const DataCoreArray<SBuildingBlocks_StyleEntryDef>*>& CBuildingBlocks_SceneNode::GetInlineStyles() const
{
	return m_inlineStyles;
}

bool CBuildingBlocks_SceneNode::GetDependentStyleRulesApplies(size_t index) const
{
	return m_dependentStyleRulesApplies.Test(static_cast<int>(index));
}

void CBuildingBlocks_SceneNode::SetDependentStyleRulesApplies(size_t index, bool bValue)
{
	m_dependentStyleRulesApplies[static_cast<int>(index)] = bValue;
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const
{
	return s_kBooleanFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const
{
	return s_kIntegerFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const
{
	return s_kNumberFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const
{
	return s_kStringFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const
{
	return s_kLocalizationFieldUpdaterSettings[field];
}

const SStaticFieldUpdaterSettings& CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const
{
	return s_kColorFieldUpdaterSettings[field];
}

const bool CBuildingBlocks_SceneNode::GetField(EBuildingBlocksBooleanField::Enum field) const
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 83u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
		return false;
	}

	if (const CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* pFieldUpdater = GetFieldUpdater(field))
	{
		return pFieldUpdater->GetValue();
	}

	const SStaticFieldUpdaterSettings& updaterSettings = GetFieldUpdaterSettings(field);
	CRY_ASSERT(
		updaterSettings.IsValid(),
		"[BuildingBlocks] %s : Field updater params for %s are invalid, on %s",
		"CBuildingBlocks_SceneNode::GetField",
		EBuildingBlocksBooleanField::FromEnum(field, "UNDEFINED"),
		m_rDef->m_name.c_str());

	if (updaterSettings.m_policyType == static_cast<uint32>(-1))
	{
		return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + updaterSettings.m_memberOffset);
	}

	if (const IBuildingBlocksPolicyBase* pPolicy = QueryPolicy(updaterSettings.m_policyType))
	{
		return pPolicy->GetBooleanField(field);
	}

	return false;
}

const int64 CBuildingBlocks_SceneNode::GetField(EBuildingBlocksIntegerField::Enum field) const
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 65u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
		return 0;
	}

	if (const CBuildingBlocksIntegerFieldUpdater* pFieldUpdater = GetFieldUpdater(field))
	{
		return pFieldUpdater->GetValue();
	}

	const SStaticFieldUpdaterSettings& updaterSettings = GetFieldUpdaterSettings(field);
	CRY_ASSERT(
		updaterSettings.IsValid(),
		"[BuildingBlocks] %s : Field updater params for %s are invalid, on %s",
		"CBuildingBlocks_SceneNode::GetField",
		EBuildingBlocksIntegerField::FromEnum(field, "UNDEFINED"),
		m_rDef->m_name.c_str());

	if (updaterSettings.m_policyType == static_cast<uint32>(-1))
	{
		return *reinterpret_cast<const int64*>(reinterpret_cast<const char*>(this) + updaterSettings.m_memberOffset);
	}

	if (const IBuildingBlocksPolicyBase* pPolicy = QueryPolicy(updaterSettings.m_policyType))
	{
		return pPolicy->GetIntegerField(field);
	}

	return 0;
}

const float CBuildingBlocks_SceneNode::GetField(EBuildingBlocksNumberField::Enum field) const
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 146u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
		return 0.0f;
	}

	if (const CBuildingBlocksNumberFieldUpdater* pFieldUpdater = GetFieldUpdater(field))
	{
		return pFieldUpdater->GetValue();
	}

	const SStaticFieldUpdaterSettings& updaterSettings = GetFieldUpdaterSettings(field);
	CRY_ASSERT(
		updaterSettings.IsValid(),
		"[BuildingBlocks] %s : Field updater params for %s are invalid, on %s",
		"CBuildingBlocks_SceneNode::GetField",
		EBuildingBlocksNumberField::FromEnum(field, "UNDEFINED"),
		m_rDef->m_name.c_str());

	if (updaterSettings.m_policyType == static_cast<uint32>(-1))
	{
		return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + updaterSettings.m_memberOffset);
	}

	if (const IBuildingBlocksPolicyBase* pPolicy = QueryPolicy(updaterSettings.m_policyType))
	{
		return pPolicy->GetNumberField(field);
	}

	return 0.0f;
}

const CryStringT<char>& CBuildingBlocks_SceneNode::GetField(EBuildingBlocksStringField::Enum field) const
{
	switch (field)
	{
	case EBuildingBlocksStringField::PrimaryStateTag:
		return m_primaryStateTagGUID;
	case EBuildingBlocksStringField::SecondaryStateTag:
		return m_secondaryStateTagGUID;
	case EBuildingBlocksStringField::TertiaryStateTag:
		return m_tertiaryStateTagGUID;
	case EBuildingBlocksStringField::QuarternaryStateTag:
		return m_quarternaryStateTagGUID;
	case EBuildingBlocksStringField::QuinaryStateTag:
		return m_quinaryStateTagGUID;
	case EBuildingBlocksStringField::SenaryStateTag:
		return m_senaryStateTagGUID;
	default:
		break;
	}

	if (const CBuildingBlocksStringFieldUpdater* pFieldUpdater = GetFieldUpdater(field))
	{
		return pFieldUpdater->GetValue();
	}

	const SStaticFieldUpdaterSettings& updaterSettings = GetFieldUpdaterSettings(field);
	CRY_ASSERT(
		updaterSettings.IsValid(),
		"[BuildingBlocks] %s : Field updater params for %s are invalid, on %s",
		"CBuildingBlocks_SceneNode::GetField",
		EBuildingBlocksStringField::FromEnum(field, "UNDEFINED"),
		m_rDef->m_name.c_str());

	if (updaterSettings.m_policyType == static_cast<uint32>(-1))
	{
		return *reinterpret_cast<const CryStringT<char>*>(reinterpret_cast<const char*>(this) + updaterSettings.m_memberOffset);
	}

	if (const IBuildingBlocksPolicyBase* pPolicy = QueryPolicy(updaterSettings.m_policyType))
	{
		return pPolicy->GetStringField(field);
	}

	return Bindings_GetInvalidString();
}

const CLocString& CBuildingBlocks_SceneNode::GetField(EBuildingBlocksLocalizationField::Enum field) const
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 11u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
		return Bindings_GetInvalidLocalization();
	}

	if (const CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* pFieldUpdater = GetFieldUpdater(field))
	{
		return pFieldUpdater->GetValue();
	}

	const SStaticFieldUpdaterSettings& updaterSettings = GetFieldUpdaterSettings(field);
	CRY_ASSERT(
		updaterSettings.IsValid(),
		"[BuildingBlocks] %s : Field updater params for %s are invalid, on %s",
		"CBuildingBlocks_SceneNode::GetField",
		EBuildingBlocksLocalizationField::FromEnum(field, "UNDEFINED"),
		m_rDef->m_name.c_str());

	if (updaterSettings.m_policyType == static_cast<uint32>(-1))
	{
		return *reinterpret_cast<const CLocString*>(reinterpret_cast<const char*>(this) + updaterSettings.m_memberOffset);
	}

	if (const IBuildingBlocksPolicyBase* pPolicy = QueryPolicy(updaterSettings.m_policyType))
	{
		return pPolicy->GetLocalizationField(field);
	}

	return Bindings_GetInvalidLocalization();
}

const ColorB& CBuildingBlocks_SceneNode::GetField(EBuildingBlocksColorField::Enum field) const
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 26u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
		return Bindings_GetInvalidColor();
	}

	if (const CBuildingBlocksColorFieldUpdater* pFieldUpdater = GetFieldUpdater(field))
	{
		return pFieldUpdater->GetValue();
	}

	const SStaticFieldUpdaterSettings& updaterSettings = GetFieldUpdaterSettings(field);
	CRY_ASSERT(
		updaterSettings.IsValid(),
		"[BuildingBlocks] %s : Field updater params for %s are invalid, on %s",
		"CBuildingBlocks_SceneNode::GetField",
		EBuildingBlocksColorField::FromEnum(field, "UNDEFINED"),
		m_rDef->m_name.c_str());

	if (updaterSettings.m_policyType == static_cast<uint32>(-1))
	{
		return *reinterpret_cast<const ColorB*>(reinterpret_cast<const char*>(this) + updaterSettings.m_memberOffset);
	}

	if (const IBuildingBlocksPolicyBase* pPolicy = QueryPolicy(updaterSettings.m_policyType))
	{
		return pPolicy->GetColorField(field);
	}

	return Bindings_GetInvalidColor();
}

void CBuildingBlocks_SceneNode::DebugGUI_ApplyFieldModificationReason(uint16 fieldIndex, EFieldModifyReason::Enum reason)
{
	m_debugGUI.m_fieldModifyReasonMap[fieldIndex] = reason;
}

void CBuildingBlocks_SceneNode::UpdateBooleanField(EBuildingBlocksBooleanField::Enum field, bool value)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 83u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	switch (s_kBooleanFieldUpdaterSettings[field].m_policyType)
	{
	case 0x46474553u:
		QueryOrCreatePolicy<CBuildingBlocks_SegmentedFillPolicy>();
		break;
	case 0x464C4F53u:
		QueryOrCreatePolicy<CBuildingBlocks_SolidFillPolicy>();
		break;
	case 0x47565343u:
		QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>();
		break;
	case 0x49505244u:
		QueryOrCreatePolicy<CBuildingBlocks_DropTargetItemPolicy>();
		break;
	case 0x4C524353u:
		QueryOrCreatePolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>();
		break;
	case 0x50544E49u:
		QueryOrCreatePolicy<CBuildingBlocks_InteractionPolicy>();
		break;
	case 0x52445242u:
		QueryOrCreatePolicy<CBuildingBlocks_BorderPolicy>();
		break;
	case 0x54444152u:
		QueryOrCreatePolicy<CBuildingBlocks_RadialTransformPolicy>();
		break;
	case 0x574C464Fu:
		QueryOrCreatePolicy<CBuildingBlocks_OverflowPolicy>();
		break;
	default:
		break;
	}

	if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* pFieldUpdater = GetFieldUpdater(field, true))
	{
		pFieldUpdater->UpdateValue(value);
	}
}

void CBuildingBlocks_SceneNode::UpdateIntegerField(EBuildingBlocksIntegerField::Enum field, int64 value)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 65u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	switch (s_kIntegerFieldUpdaterSettings[field].m_policyType)
	{
	case 0x46474553u:
		QueryOrCreatePolicy<CBuildingBlocks_SegmentedFillPolicy>();
		break;
	case 0x47565343u:
		QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>();
		break;
	case 0x4B415453u:
		QueryOrCreatePolicy<CBuildingBlocks_StackContainerPolicy>();
		break;
	case 0x4B504447u:
		QueryOrCreatePolicy<CBuildingBlocks_GridPackContainerPolicy>();
		break;
	case 0x4C524353u:
		QueryOrCreatePolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>();
		break;
	case 0x4E52544Cu:
		QueryOrCreatePolicy<CBuildingBlocks_LayoutItemCommonPolicy>();
		break;
	case 0x52445242u:
		QueryOrCreatePolicy<CBuildingBlocks_BorderPolicy>();
		break;
	case 0x54444152u:
		QueryOrCreatePolicy<CBuildingBlocks_RadialTransformPolicy>();
		break;
	case 0x58454C46u:
		QueryOrCreatePolicy<CBuildingBlocks_FlexContainerPolicy>();
		break;
	default:
		break;
	}

	if (CBuildingBlocksIntegerFieldUpdater* pFieldUpdater = GetFieldUpdater(field, true))
	{
		pFieldUpdater->UpdateValue(value);
	}
}

void CBuildingBlocks_SceneNode::UpdateNumberField(EBuildingBlocksNumberField::Enum field, float value)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 146u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	GetComponentFromNumberField(field, true);
	if (CBuildingBlocksNumberFieldUpdater* pFieldUpdater = GetFieldUpdater(field, true))
	{
		pFieldUpdater->UpdateValue(value);
	}
}

void CBuildingBlocks_SceneNode::UpdateStringField(EBuildingBlocksStringField::Enum field, const CryStringT<char>& rValue)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 56u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (s_kStringFieldUpdaterSettings[field].m_policyType == 0x47565343u)
	{
		QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>();
	}

	switch (field)
	{
	case EBuildingBlocksStringField::PrimaryStateTag:
		ChangeTagState(m_primaryStateTagGUID, rValue);
		m_primaryStateTagGUID = rValue;
		break;
	case EBuildingBlocksStringField::SecondaryStateTag:
		ChangeTagState(m_secondaryStateTagGUID, rValue);
		m_secondaryStateTagGUID = rValue;
		break;
	case EBuildingBlocksStringField::TertiaryStateTag:
		ChangeTagState(m_tertiaryStateTagGUID, rValue);
		m_tertiaryStateTagGUID = rValue;
		break;
	case EBuildingBlocksStringField::QuarternaryStateTag:
		ChangeTagState(m_quarternaryStateTagGUID, rValue);
		m_quarternaryStateTagGUID = rValue;
		break;
	case EBuildingBlocksStringField::QuinaryStateTag:
		ChangeTagState(m_quinaryStateTagGUID, rValue);
		m_quinaryStateTagGUID = rValue;
		break;
	case EBuildingBlocksStringField::SenaryStateTag:
		ChangeTagState(m_senaryStateTagGUID, rValue);
		m_senaryStateTagGUID = rValue;
		break;
	default:
		if (CBuildingBlocksStringFieldUpdater* pFieldUpdater = GetFieldUpdater(field, true))
		{
			pFieldUpdater->UpdateValue(rValue);
		}
		break;
	}
}

void CBuildingBlocks_SceneNode::UpdateLocalizationField(EBuildingBlocksLocalizationField::Enum field, const CLocString& rValue)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 11u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* pFieldUpdater = GetFieldUpdater(field, true))
	{
		pFieldUpdater->UpdateValue(rValue);
	}
}

void CBuildingBlocks_SceneNode::UpdateColorField(EBuildingBlocksColorField::Enum field, const ColorB& rValue)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 26u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	switch (s_kColorFieldUpdaterSettings[field].m_policyType)
	{
	case 0x46474553u:
		QueryOrCreatePolicy<CBuildingBlocks_SegmentedFillPolicy>();
		break;
	case 0x464C4F53u:
		QueryOrCreatePolicy<CBuildingBlocks_SolidFillPolicy>();
		break;
	case 0x47565343u:
		QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>();
		break;
	case 0x52445242u:
		QueryOrCreatePolicy<CBuildingBlocks_BorderPolicy>();
		break;
	default:
		break;
	}

	if (CBuildingBlocksColorFieldUpdater* pFieldUpdater = GetFieldUpdater(field, true))
	{
		pFieldUpdater->UpdateValue(rValue);
	}
}

void CBuildingBlocks_SceneNode::TriggerAudioEvent(const DataCoreRecordRef<SDCTag>& rSoundTag)
{
	if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
	{
		if (const SDCTag* pTag = rSoundTag.GetRootStruct())
		{
			pAudioService->TriggerEvent(pTag->tag);
		}
	}
}

void CBuildingBlocks_SceneNode::SetAudioParameter(const DataCoreRecordRef<SDCTag>& rAudioParameterTag, float fValue)
{
	if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
	{
		if (const SDCTag* pTag = rAudioParameterTag.GetRootStruct())
		{
			pAudioService->SetParameter(pTag->tag, fValue);
		}
	}
}

void CBuildingBlocks_SceneNode::RequestMovementStartAudio()
{
	if (m_timeToStopMovementAudio.GetValue() != 0)
	{
		return;
	}

	if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
	{
		const DataCoreRecordRef<SDCTag> movementStartSoundTag = m_rDef->m_interactions.m_movementStartSoundTag.GetRootStruct() != nullptr
			? m_rDef->m_interactions.m_movementStartSoundTag
			: (m_pEnvironment->GetCanvasDef().m_defaultMovementStartSoundTag.GetRootStruct() != nullptr
				? m_pEnvironment->GetCanvasDef().m_defaultMovementStartSoundTag
				: DataCoreRecordRef<SDCTag>());
		if (const SDCTag* pTag = movementStartSoundTag.GetRootStruct())
		{
			pAudioService->TriggerEvent(pTag->tag);
			const CTimeValue timeNow = *gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
			const CTimeValue stopDelay(m_rDef->m_interactions.m_movementStopDelayMs / 1000.0f);
			m_timeToStopMovementAudio = timeNow + stopDelay;
			m_processPrepareFlags |= 0x10u;
			if ((m_updatePhaseEnabledFlags & 1u) == 0)
			{
				m_updatePhaseEnabledFlags |= 1u;
				m_pEnvironment->RegisterForProcess(EBuildingBlocks_ProcessPhase::Prepare, this);
			}
		}
	}
}

void CBuildingBlocks_SceneNode::TriggerMovementStopAudio()
{
	if (IUIAudioComponent* pAudioService = m_pEnvironment->GetAudioService())
	{
		const DataCoreRecordRef<SDCTag> movementStopSoundTag = m_rDef->m_interactions.m_movementStopSoundTag.GetRootStruct() != nullptr
			? m_rDef->m_interactions.m_movementStopSoundTag
			: (m_pEnvironment->GetCanvasDef().m_defaultMovementStopSoundTag.GetRootStruct() != nullptr
				? m_pEnvironment->GetCanvasDef().m_defaultMovementStopSoundTag
				: DataCoreRecordRef<SDCTag>());
		if (const SDCTag* pTag = movementStopSoundTag.GetRootStruct())
		{
			pAudioService->TriggerEvent(pTag->tag);
		}
	}
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksBooleanField::Enum field, bool value, EFieldModifyReason::Enum reason)
{
	UpdateBooleanField(field, value);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(field), reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksIntegerField::Enum field, int64 value, EFieldModifyReason::Enum reason)
{
	UpdateIntegerField(field, value);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(field) + 84u, reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksNumberField::Enum field, float value, EFieldModifyReason::Enum reason)
{
	UpdateNumberField(field, value);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(field) + 150u, reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksStringField::Enum field, CryStringT<char> value, EFieldModifyReason::Enum reason)
{
	UpdateStringField(field, value);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(field) + 297u, reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksLocalizationField::Enum field, const CLocString& rValue, EFieldModifyReason::Enum reason)
{
	UpdateLocalizationField(field, rValue);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(field) + 354u, reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksColorField::Enum field, const ColorB& rValue, EFieldModifyReason::Enum reason)
{
	UpdateColorField(field, rValue);
	DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(field) + 366u, reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksVectorField::Enum field, const Vec3& rValue, EFieldModifyReason::Enum reason)
{
	EBuildingBlocksNumberField::Enum fieldX = EBuildingBlocksNumberField::PosX;
	EBuildingBlocksNumberField::Enum fieldY = EBuildingBlocksNumberField::PosY;
	EBuildingBlocksNumberField::Enum fieldZ = EBuildingBlocksNumberField::PosZ;

	switch (field)
	{
	case EBuildingBlocksVectorField::Position:
		fieldX = EBuildingBlocksNumberField::PosX;
		fieldY = EBuildingBlocksNumberField::PosY;
		fieldZ = EBuildingBlocksNumberField::PosZ;
		break;
	case EBuildingBlocksVectorField::PositionOffset:
		fieldX = EBuildingBlocksNumberField::PosXOffset;
		fieldY = EBuildingBlocksNumberField::PosYOffset;
		fieldZ = EBuildingBlocksNumberField::PosZOffset;
		break;
	case EBuildingBlocksVectorField::Orientation:
		fieldX = EBuildingBlocksNumberField::OrientationX;
		fieldY = EBuildingBlocksNumberField::OrientationY;
		fieldZ = EBuildingBlocksNumberField::OrientationZ;
		break;
	case EBuildingBlocksVectorField::OrientationOffset:
		fieldX = EBuildingBlocksNumberField::OrientationXOffset;
		fieldY = EBuildingBlocksNumberField::OrientationYOffset;
		fieldZ = EBuildingBlocksNumberField::OrientationZOffset;
		break;
	case EBuildingBlocksVectorField::Scale:
		fieldX = EBuildingBlocksNumberField::ScaleX;
		fieldY = EBuildingBlocksNumberField::ScaleY;
		fieldZ = EBuildingBlocksNumberField::ScaleZ;
		break;
	case EBuildingBlocksVectorField::Size:
		fieldX = EBuildingBlocksNumberField::SizeX;
		fieldY = EBuildingBlocksNumberField::SizeY;
		fieldZ = EBuildingBlocksNumberField::SizeZ;
		break;
	case EBuildingBlocksVectorField::Pivot:
		fieldX = EBuildingBlocksNumberField::PivotX;
		fieldY = EBuildingBlocksNumberField::PivotY;
		fieldZ = EBuildingBlocksNumberField::PivotZ;
		break;
	case EBuildingBlocksVectorField::Anchor:
		fieldX = EBuildingBlocksNumberField::AnchorX;
		fieldY = EBuildingBlocksNumberField::AnchorY;
		fieldZ = EBuildingBlocksNumberField::AnchorZ;
		break;
	default:
		CRY_ASSERT(false, "SetField : Vector field %d is invalid", static_cast<int>(field));
		return;
	}

	SetField(fieldX, rValue.x, reason);
	SetField(fieldY, rValue.y, reason);
	SetField(fieldZ, rValue.z, reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksRotationField::Enum field, const Quat& rValue, EFieldModifyReason::Enum reason)
{
	EBuildingBlocksNumberField::Enum fieldX = EBuildingBlocksNumberField::OrientationX;
	EBuildingBlocksNumberField::Enum fieldY = EBuildingBlocksNumberField::OrientationY;
	EBuildingBlocksNumberField::Enum fieldZ = EBuildingBlocksNumberField::OrientationZ;

	switch (field)
	{
	case EBuildingBlocksRotationField::Orientation:
		fieldX = EBuildingBlocksNumberField::OrientationX;
		fieldY = EBuildingBlocksNumberField::OrientationY;
		fieldZ = EBuildingBlocksNumberField::OrientationZ;
		break;
	case EBuildingBlocksRotationField::OrientationOffset:
		fieldX = EBuildingBlocksNumberField::OrientationXOffset;
		fieldY = EBuildingBlocksNumberField::OrientationYOffset;
		fieldZ = EBuildingBlocksNumberField::OrientationZOffset;
		break;
	default:
		CRY_ASSERT(false, "GetField : Rotation field %d is invalid", static_cast<int>(field));
		return;
	}

	const Ang3 eulerAngles(rValue);
	SetField(fieldX, RAD2DEG(eulerAngles.x), reason);
	SetField(fieldY, RAD2DEG(eulerAngles.y), reason);
	SetField(fieldZ, RAD2DEG(eulerAngles.z), reason);
}

void CBuildingBlocks_SceneNode::SetField(EBuildingBlocksTransformField::Enum field, const QuatT& rValue, EFieldModifyReason::Enum reason)
{
	switch (field)
	{
	case EBuildingBlocksTransformField::PositionOrientation:
		SetField(EBuildingBlocksRotationField::Orientation, rValue.q, reason);
		SetField(EBuildingBlocksVectorField::Position, rValue.t, reason);
		break;
	case EBuildingBlocksTransformField::PositionOrientationOffset:
		SetField(EBuildingBlocksRotationField::OrientationOffset, rValue.q, reason);
		SetField(EBuildingBlocksVectorField::PositionOffset, rValue.t, reason);
		break;
	default:
		CRY_ASSERT(false, "GetField : Transform field %d is invalid", static_cast<int>(field));
		break;
	}
}

void CBuildingBlocks_SceneNode::ResetField(EBuildingBlocksBooleanField::Enum field)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 83u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pFieldUpdater = GetFieldUpdater(field, false))
	{
		pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
	}
}

void CBuildingBlocks_SceneNode::ResetField(EBuildingBlocksIntegerField::Enum field)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 65u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksIntegerFieldUpdater* const pFieldUpdater = GetFieldUpdater(field, false))
	{
		pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
	}
}

void CBuildingBlocks_SceneNode::ResetField(EBuildingBlocksNumberField::Enum field)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 146u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksNumberFieldUpdater* const pFieldUpdater = GetFieldUpdater(field, false))
	{
		pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
	}
}

void CBuildingBlocks_SceneNode::ResetField(EBuildingBlocksStringField::Enum field)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 56u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksStringFieldUpdater* const pFieldUpdater = GetFieldUpdater(field, false))
	{
		pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
	}
}

void CBuildingBlocks_SceneNode::ResetField(EBuildingBlocksLocalizationField::Enum field)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 11u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* const pFieldUpdater = GetFieldUpdater(field, false))
	{
		pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
	}
}

void CBuildingBlocks_SceneNode::ResetField(EBuildingBlocksColorField::Enum field)
{
	const bool bbFieldIsValid = static_cast<uint32>(field) <= 26u;
	if (!bbFieldIsValid)
	{
		CRY_ASSERT(bbFieldIsValid, "EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	if (CBuildingBlocksColorFieldUpdater* const pFieldUpdater = GetFieldUpdater(field, false))
	{
		pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
	}
}

void CBuildingBlocks_SceneNode::ResetAllFields()
{
	for (uint32 fieldIndex = 0u; fieldIndex <= 83u; ++fieldIndex)
	{
		if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pFieldUpdater = GetFieldUpdater(static_cast<EBuildingBlocksBooleanField::Enum>(fieldIndex), false))
		{
			pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
		}
	}

	for (uint32 fieldIndex = 0u; fieldIndex <= 146u; ++fieldIndex)
	{
		if (CBuildingBlocksNumberFieldUpdater* const pFieldUpdater = GetFieldUpdater(static_cast<EBuildingBlocksNumberField::Enum>(fieldIndex), false))
		{
			pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
		}
	}

	for (uint32 fieldIndex = 0u; fieldIndex <= 65u; ++fieldIndex)
	{
		if (CBuildingBlocksIntegerFieldUpdater* const pFieldUpdater = GetFieldUpdater(static_cast<EBuildingBlocksIntegerField::Enum>(fieldIndex), false))
		{
			pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
		}
	}

	for (uint32 fieldIndex = 0u; fieldIndex <= 56u; ++fieldIndex)
	{
		if (CBuildingBlocksStringFieldUpdater* const pFieldUpdater = GetFieldUpdater(static_cast<EBuildingBlocksStringField::Enum>(fieldIndex), false))
		{
			pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
		}
	}

	for (uint32 fieldIndex = 0u; fieldIndex <= 11u; ++fieldIndex)
	{
		if (CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* const pFieldUpdater = GetFieldUpdater(static_cast<EBuildingBlocksLocalizationField::Enum>(fieldIndex), false))
		{
			pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
		}
	}

	for (uint32 fieldIndex = 0u; fieldIndex <= 26u; ++fieldIndex)
	{
		if (CBuildingBlocksColorFieldUpdater* const pFieldUpdater = GetFieldUpdater(static_cast<EBuildingBlocksColorField::Enum>(fieldIndex), false))
		{
			pFieldUpdater->UpdateValue(pFieldUpdater->m_defaultValue);
		}
	}

	if (const SBuildingBlocks_LayoutPolicyBase* const pLayoutDef = m_rDef->m_layoutPolicy.get())
	{
		UpdateIntegerField(EBuildingBlocksIntegerField::LayoutPolicy, static_cast<int64>(pLayoutDef->GetType()));
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(0x70u), static_cast<EFieldModifyReason::Enum>(1));
	}

	if (const SBuildingBlocks_DropTarget* const pDropTargetDef = m_rDef->m_dropTargetPolicy.get())
	{
		UpdateIntegerField(EBuildingBlocksIntegerField::DropTargetPolicy, static_cast<int64>(pDropTargetDef->GetType()));
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(0x5Fu), static_cast<EFieldModifyReason::Enum>(1));
	}

	if (const SBuildingBlocks_DraggablePolicyBase* const pDraggableDef = m_rDef->m_draggablePolicy.get())
	{
		UpdateIntegerField(EBuildingBlocksIntegerField::DraggablePolicy, static_cast<int64>(pDraggableDef->GetType()));
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(0x5Eu), static_cast<EFieldModifyReason::Enum>(1));
	}

	if (const SBuildingBlocks_ScrollPolicyBase* const pScrollDef = m_rDef->m_scrollPolicy.get())
	{
		UpdateIntegerField(EBuildingBlocksIntegerField::ScrollPolicy, static_cast<int64>(pScrollDef->GetType()));
		DebugGUI_ApplyFieldModificationReason(static_cast<uint16>(0x7Bu), static_cast<EFieldModifyReason::Enum>(1));
	}
}

CBuildingBlocks_PolicyBase* CBuildingBlocks_SceneNode::GetComponentFromNumberField(EBuildingBlocksNumberField::Enum field, bool bCreateIfNotFound)
{
	switch (s_kNumberFieldUpdaterSettings[field].m_policyType)
	{
	case 0x46474553u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_SegmentedFillPolicy>() : QueryPolicy<CBuildingBlocks_SegmentedFillPolicy>();
	case 0x47565343u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>() : QueryPolicy<CBuildingBlocks_SvgFillPolicy>();
	case 0x49584C46u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_FlexItemPolicy>() : QueryPolicy<CBuildingBlocks_FlexItemPolicy>();
	case 0x4B415453u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_StackContainerPolicy>() : QueryPolicy<CBuildingBlocks_StackContainerPolicy>();
	case 0x4B504447u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_GridPackContainerPolicy>() : QueryPolicy<CBuildingBlocks_GridPackContainerPolicy>();
	case 0x4C524353u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>() : QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	case 0x4D495250u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_PrimitivePolicy>() : QueryPolicy<CBuildingBlocks_PrimitivePolicy>();
	case 0x4E52544Cu:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_LayoutItemCommonPolicy>() : QueryPolicy<CBuildingBlocks_LayoutItemCommonPolicy>();
	case 0x50544E49u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_InteractionPolicy>() : QueryPolicy<CBuildingBlocks_InteractionPolicy>();
	case 0x52445242u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_BorderPolicy>() : QueryPolicy<CBuildingBlocks_BorderPolicy>();
	case 0x54444152u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_RadialTransformPolicy>() : QueryPolicy<CBuildingBlocks_RadialTransformPolicy>();
	case 0x574C464Fu:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_OverflowPolicy>() : QueryPolicy<CBuildingBlocks_OverflowPolicy>();
	case 0x58454C46u:
		return bCreateIfNotFound ? QueryOrCreatePolicy<CBuildingBlocks_FlexContainerPolicy>() : QueryPolicy<CBuildingBlocks_FlexContainerPolicy>();
	default:
		return nullptr;
	}
}

IBuildingBlocksLayoutPolicy* CBuildingBlocks_SceneNode::GetLayoutPolicy() const
{
	switch (GetField(EBuildingBlocksIntegerField::LayoutPolicy))
	{
	case 1:
		return QueryPolicy<CBuildingBlocks_FlexContainerPolicy>();
	case 2:
		return QueryPolicy<CBuildingBlocks_GridPackContainerPolicy>();
	case 3:
		return QueryPolicy<CBuildingBlocks_SpacerContainerPolicy>();
	case 4:
		return QueryPolicy<CBuildingBlocks_StackContainerPolicy>();
	default:
		return nullptr;
	}
}

IBuildingBlocksScrollPolicy* CBuildingBlocks_SceneNode::GetScrollPolicy() const
{
	if (GetField(EBuildingBlocksIntegerField::ScrollPolicy) == 1)
	{
		return QueryPolicy<CBuildingBlocks_UnidirectionalScrollerPolicy>();
	}
	return nullptr;
}

IBuildingBlocksDropTargetPolicy* CBuildingBlocks_SceneNode::GetDropTargetPolicy() const
{
	if (GetField(EBuildingBlocksIntegerField::DropTargetPolicy) == 1)
	{
		return QueryPolicy<CBuildingBlocks_DropTargetPolicy>();
	}
	return nullptr;
}

IBuildingBlocksDraggablePolicy* CBuildingBlocks_SceneNode::GetDraggablePolicy() const
{
	if (GetField(EBuildingBlocksIntegerField::DraggablePolicy) == 1)
	{
		return QueryPolicy<CBuildingBlocks_DropTargetItemPolicy>();
	}
	return nullptr;
}

IBuildingBlocksGrabControlsPolicy* CBuildingBlocks_SceneNode::GetGrabControlsPolicy() const
{
	return QueryPolicy<CBuildingBlocks_GrabControlsPolicy>();
}

uint16 CBuildingBlocks_SceneNode::GetDependencyID() const
{
	return m_dependencyID;
}

void CBuildingBlocks_SceneNode::SetDependencyID(uint16 id)
{
	m_dependencyID = id;
}

Matrix34 CBuildingBlocks_SceneNode::CreateTransform() const
{
	return Matrix34(m_cachedScale, m_cachedRotation, m_cachedTranslation);
}

Matrix34d CBuildingBlocks_SceneNode::CreateWorldTransform() const
{
	return Matrix34d(Vec3d(m_cachedScale), Quatd(m_cachedRotation), Vec3d(m_cachedTranslation));
}

void CBuildingBlocks_SceneNode::FakeLeftClick(IEntityPtr userPtr, bool bRecursive)
{
	if (!HasBoolFlag(eCalculatedIsActive))
	{
		return;
	}

	if (HasBoolFlag(ePerformCursorOver))
	{
		SetBoolFlag(eCursorOver, true);
		m_buttonDown |= 1 << kButtonIdLeft;
		OnButtonUp(kButtonIdLeft, Vec3(ZERO), userPtr);
		m_buttonDown &= ~(1 << kButtonIdLeft);
		PerformButtonAction(kButtonIdLeft, userPtr, static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0));
	}

	if (bRecursive)
	{
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->FakeLeftClick(userPtr, true);
		}
	}
	else
	{
		SInputEvent fakeKeyEvent;
		fakeKeyEvent.keyId = eKI_Enter;
		OnKeyUp(fakeKeyEvent, userPtr);
	}
}

void CBuildingBlocks_SceneNode::PropagateInteractionState(ESceneNodeInteractionState state, CBuildingBlocks_SceneNode* pSpecificChild)
{
	static const char* const kInteractionStateTagGUIDs[4] =
	{
		"b567faeb-8da9-4d5f-a220-369531071389",
		"30ee7cce-03df-4f72-b25d-8365d12900eb",
		"797684dc-56d9-452f-9496-e0b7a2ae8dac",
		"84d84dfd-4fd2-4e02-8824-ff0821dfb36a"
	};

	static const EBuildingBlocksBooleanField::Enum kInheritStateFields[4] =
	{
		EBuildingBlocksBooleanField::InheritHoverState,
		EBuildingBlocksBooleanField::InheritDownState,
		EBuildingBlocksBooleanField::InheritSelectedState,
		EBuildingBlocksBooleanField::InheritDisabledState
	};

	if (!GetField(EBuildingBlocksBooleanField::PropagateInteractionStates) || static_cast<uint32>(state) > static_cast<uint32>(ESceneNodeInteractionState::Disabled))
	{
		return;
	}

	const STag stateTag = gEnv->pTagDatabase->GetTagFromGUID(kInteractionStateTagGUIDs[static_cast<size_t>(state)]);
	if (!stateTag.IsValid())
	{
		return;
	}

	const bool hasEffectiveTag = HasBoolFlag(eTagsChanged)
		? (!m_removedTags.HasTag(stateTag) && (m_addedTags.HasTag(stateTag) || m_styleTagList.HasTag(stateTag)))
		: m_styleTagList.HasTag(stateTag);

	const EBuildingBlocksBooleanField::Enum inheritField = kInheritStateFields[static_cast<size_t>(state)];

	for (CBuildingBlocks_SceneNode* pChildNode = (pSpecificChild != nullptr) ? pSpecificChild : m_childNode;
		pChildNode != nullptr;
		pChildNode = (pSpecificChild != nullptr) ? nullptr : pChildNode->m_siblingNode)
	{
		if (!pChildNode->GetField(inheritField))
		{
			continue;
		}

		const bool childHasEffectiveTag = pChildNode->HasBoolFlag(eTagsChanged)
			? (!pChildNode->m_removedTags.HasTag(stateTag) && (pChildNode->m_addedTags.HasTag(stateTag) || pChildNode->m_styleTagList.HasTag(stateTag)))
			: pChildNode->m_styleTagList.HasTag(stateTag);

		if (hasEffectiveTag)
		{
			if (!childHasEffectiveTag)
			{
				pChildNode->AddTag(stateTag);
			}
		}
		else if (childHasEffectiveTag)
		{
			bool keepOwnState = false;
			switch (state)
			{
			case ESceneNodeInteractionState::Hover:
				keepOwnState = pChildNode->HasBoolFlag(eCursorOver);
				break;
			case ESceneNodeInteractionState::Down:
				keepOwnState = false;
				break;
			case ESceneNodeInteractionState::Selected:
				keepOwnState = pChildNode->GetField(EBuildingBlocksBooleanField::Selected);
				break;
			case ESceneNodeInteractionState::Disabled:
				keepOwnState = pChildNode->GetField(EBuildingBlocksBooleanField::Disabled);
				break;
			default:
				break;
			}
			if (!keepOwnState)
			{
				pChildNode->RemoveTag(stateTag);
			}
		}

		pChildNode->PropagateInteractionState(state, nullptr);
	}
}

void CBuildingBlocks_SceneNode::PropagateInteractionStateByTag(const STag& rTag)
{
	if (!GetField(EBuildingBlocksBooleanField::PropagateInteractionStates))
	{
		return;
	}

	if (rTag == gEnv->pTagDatabase->GetTagFromGUID("b567faeb-8da9-4d5f-a220-369531071389"))
	{
		PropagateInteractionState(ESceneNodeInteractionState::Hover, nullptr);
	}
	else if (rTag == gEnv->pTagDatabase->GetTagFromGUID("30ee7cce-03df-4f72-b25d-8365d12900eb"))
	{
		PropagateInteractionState(ESceneNodeInteractionState::Down, nullptr);
	}
	else if (rTag == gEnv->pTagDatabase->GetTagFromGUID("797684dc-56d9-452f-9496-e0b7a2ae8dac"))
	{
		PropagateInteractionState(ESceneNodeInteractionState::Selected, nullptr);
	}
	else if (rTag == gEnv->pTagDatabase->GetTagFromGUID("84d84dfd-4fd2-4e02-8824-ff0821dfb36a"))
	{
		PropagateInteractionState(ESceneNodeInteractionState::Disabled, nullptr);
	}
}

void CBuildingBlocks_SceneNode::PropagateAllInteractionStates(CBuildingBlocks_SceneNode* pSpecificChild)
{
	PropagateInteractionState(ESceneNodeInteractionState::Hover, pSpecificChild);
	PropagateInteractionState(ESceneNodeInteractionState::Down, pSpecificChild);
	PropagateInteractionState(ESceneNodeInteractionState::Selected, pSpecificChild);
	PropagateInteractionState(ESceneNodeInteractionState::Disabled, pSpecificChild);
}

void CBuildingBlocks_SceneNode::ResetAllInteractionStates()
{
	if (GetField(EBuildingBlocksBooleanField::InheritHoverState))
	{
		ResetInteractionInheritance(ESceneNodeInteractionState::Hover);
	}
	if (GetField(EBuildingBlocksBooleanField::InheritDownState))
	{
		ResetInteractionInheritance(ESceneNodeInteractionState::Down);
	}
	if (GetField(EBuildingBlocksBooleanField::InheritSelectedState))
	{
		ResetInteractionInheritance(ESceneNodeInteractionState::Selected);
	}
	if (GetField(EBuildingBlocksBooleanField::InheritDisabledState))
	{
		ResetInteractionInheritance(ESceneNodeInteractionState::Disabled);
	}
}

IPickableObject* CBuildingBlocks_SceneNode::GetPickableObject() const
{
	return m_pPickableObject.get();
}

void CBuildingBlocks_SceneNode::PerformButtonAction(int buttonId, IEntityPtr userPtr, EBuildingBlocks_ActivationButtonAction::Enum buttonAction)
{
	if (!GetField(static_cast<EBuildingBlocksBooleanField::Enum>(47)))
	{
		return;
	}

	const bool isDoubleClick = (buttonAction == EBuildingBlocks_ActivationButtonAction::DoubleClick);
	if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_Interactions)
	{
		if (isDoubleClick)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[BuildingBlocks] '%s' : Double click", m_rDef->m_name.c_str());
		}
		else
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "[BuildingBlocks] '%s' : Button up", m_rDef->m_name.c_str());
		}
	}

	if (buttonId == kButtonIdLeft)
	{
		const DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>* pTriggers = nullptr;
		const char* pParamURL = nullptr;

		if (isDoubleClick)
		{
			if (IUIAudioComponent* const pAudioService = m_pEnvironment->GetAudioService())
			{
				DataCoreRecordRef<SDCTag> soundTag;
				if (m_rDef->m_interactions.m_leftDoubleClickSoundTag.GetRootStruct() != nullptr)
				{
					soundTag = m_rDef->m_interactions.m_leftDoubleClickSoundTag;
				}
				else if (const SBuildingBlocks_CanvasDef* const pCanvasDef = m_pEnvironment->GetCanvasDef())
				{
					if (pCanvasDef->m_defaultLeftDoubleClickSoundTag.GetRootStruct() != nullptr)
					{
						soundTag = pCanvasDef->m_defaultLeftDoubleClickSoundTag;
					}
				}
				if (const SDCTag* const pSoundTagStruct = soundTag.GetRootStruct())
				{
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
					{
						const CryStringT<char> fullName = gEnv->pTagDatabase->GetTagFullName(pSoundTagStruct->tag);
						const char* const pUserName = userPtr->GetName();
						const uint32 frameId = gEnv->pRenderer->GetFrameID(false);
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - LeftDoubleclickSound [%s]",
							frameId,
							pUserName,
							m_rDef->m_name.c_str(),
							fullName.c_str());
					}
					pAudioService->TriggerEvent(pSoundTagStruct->tag);
				}
			}
			pTriggers = &m_rDef->m_interactions.m_onLeftDoubleClick;
		}
		else if (buttonAction == static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0))
		{
			if (IUIAudioComponent* const pAudioService = m_pEnvironment->GetAudioService())
			{
				DataCoreRecordRef<SDCTag> soundTag;
				if (m_rDef->m_interactions.m_leftClickSoundTag.GetRootStruct() != nullptr)
				{
					soundTag = m_rDef->m_interactions.m_leftClickSoundTag;
				}
				else if (const SBuildingBlocks_CanvasDef* const pCanvasDef = m_pEnvironment->GetCanvasDef())
				{
					if (pCanvasDef->m_defaultLeftClickSoundTag.GetRootStruct() != nullptr)
					{
						soundTag = pCanvasDef->m_defaultLeftClickSoundTag;
					}
				}
				if (const SDCTag* const pSoundTagStruct = soundTag.GetRootStruct())
				{
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
					{
						const CryStringT<char> fullName = gEnv->pTagDatabase->GetTagFullName(pSoundTagStruct->tag);
						const char* const pUserName = userPtr->GetName();
						const uint32 frameId = gEnv->pRenderer->GetFrameID(false);
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - LeftClickSound [%s]",
							frameId,
							pUserName,
							m_rDef->m_name.c_str(),
							fullName.c_str());
					}
					pAudioService->TriggerEvent(pSoundTagStruct->tag);
				}
			}
			pTriggers = &m_rDef->m_interactions.m_onLeftClick;
			pParamURL = GetField(EBuildingBlocksStringField::InteractionsOnLeftClickTriggerURL0).c_str();
		}
		else
		{
			pTriggers = &m_rDef->m_interactions.m_onLeftDown;
		}

		PerformTriggers(*pTriggers, userPtr, pParamURL);

		if (m_selectionActivationEvent == buttonAction
			&& m_elementIndex != 0xFFFF
			&& m_selectedIndexURL.IsValid())
		{
			if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
			{
				pVariableService->RequestModifyVariable(m_selectedIndexURL, userPtr, static_cast<int64>(m_elementIndex), true);
			}
		}
		return;
	}

	if (buttonId != kButtonIdRight)
	{
		return;
	}

	if (const SBuildingBlocks_ContextMenuPolicyDef* const pContextMenuDef = m_rDef->m_contextMenuPolicy.get())
	{
		if (m_rDef->m_interactions.m_onRightClick.m_Count != 0)
		{
			CIG_TRACE(
				eSeverity_Warning,
				CIG_TRACE_TAGS(eTT_UI),
				"BuildingBlocks Trigger Ignored",
				"[BuildingBlocks] %s : Context Menu Policy is set, EMouseButtonID::Right interactions will be ignored",
				m_rDef->m_name.c_str());
		}

		if (pContextMenuDef->m_isLocal)
		{
			IBuildingBlocksContextMenuEnvironment* const pContextMenuEnv = m_pEnvironment->GetContextMenuEnvironment();
			pContextMenuEnv->QueueContextMenu(*pContextMenuDef, m_namespaceURL, nullptr, nullptr, Vec3d(0.0, 0.0, 0.0));
			return;
		}

		Vec3d mouseWorldIntersect = m_pEnvironment->GetHostPtr()->GetPos();
		IPickableObject* pPickable = nullptr;
		bool hasValidPickableSource = true;
		if (QueryRendererPolicy<SBuildingBlocks_FlashRendererPolicyDef>() != nullptr)
		{
			if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
			{
				pPickable = pFlashService->GetPickableObject();
			}
			else
			{
				hasValidPickableSource = false;
			}
		}
		else
		{
			pPickable = m_pPickableObject.get();
		}

		if (hasValidPickableSource)
		{
			while (pPickable != nullptr)
			{
				if (pPickable->Is3D())
				{
					if (IPickableObject* const pParentPickable = pPickable->GetParent())
					{
						if (pParentPickable == g_pCIGUI->GetInputFocusManager().GetRootPickableObject())
						{
							mouseWorldIntersect = pPickable->GetLastIntersect();
							break;
						}
					}
				}
				pPickable = pPickable->GetParent();
			}
		}

		IBuildingBlocksContextMenuEnvironment* const pContextMenuEnv = m_pEnvironment->GetContextMenuEnvironment();
		g_pCIGUI->RequestOpenExternalContextMenu(
			*pContextMenuDef,
			m_namespaceURL,
			m_pEnvironment->GetHostPtr(),
			mouseWorldIntersect,
			pContextMenuEnv->GetBindingsConsumerPtr());
		return;
	}

	CRY_ASSERT_MESSAGE(
		buttonAction != EBuildingBlocks_ActivationButtonAction::DoubleClick,
		"[BuildingBlocks] %s : Received a double Right-Click, not currently supported!",
		m_rDef->m_name.c_str());

	if (IUIAudioComponent* const pAudioService = m_pEnvironment->GetAudioService())
	{
		DataCoreRecordRef<SDCTag> soundTag;
		if (m_rDef->m_interactions.m_rightClickSoundTag.GetRootStruct() != nullptr)
		{
			soundTag = m_rDef->m_interactions.m_rightClickSoundTag;
		}
		else if (const SBuildingBlocks_CanvasDef* const pCanvasDef = m_pEnvironment->GetCanvasDef())
		{
			if (pCanvasDef->m_defaultRightClickSoundTag.GetRootStruct() != nullptr)
			{
				soundTag = pCanvasDef->m_defaultRightClickSoundTag;
			}
		}
		if (const SDCTag* const pSoundTagStruct = soundTag.GetRootStruct())
		{
			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
			{
				const CryStringT<char> fullName = gEnv->pTagDatabase->GetTagFullName(pSoundTagStruct->tag);
				const char* const pUserName = userPtr->GetName();
				const uint32 frameId = gEnv->pRenderer->GetFrameID(false);
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - RightClickSound [%s]",
					frameId,
					pUserName,
					m_rDef->m_name.c_str(),
					fullName.c_str());
			}
			pAudioService->TriggerEvent(pSoundTagStruct->tag);
		}
	}

	if (m_elementIndex != 0xFFFF && m_selectedIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_selectedIndexURL, userPtr, static_cast<int64>(m_elementIndex), true);
		}
	}

	PerformTriggers(m_rDef->m_interactions.m_onRightClick, userPtr, nullptr);
}

float CBuildingBlocks_SceneNode::CalculateOverflowAlpha(const Vec3& rLocalPos, const Quat& rLocalRot) const
{
	float overflowAlpha = m_overflowFadeMultiplier;
	Vec3 relativePos = rLocalPos;
	Quat relativeRot = rLocalRot;

	float xFade = 1.0f;
	float yFade = 1.0f;
	float zFade = 1.0f;

	const CBuildingBlocks_SceneNode* pCurrent = this;
	const CBuildingBlocks_SceneNode* pAncestor = m_parentNode;
	while (pAncestor != nullptr && pCurrent->HasBoolFlag(eInheritAlpha))
	{
		if (const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = pAncestor->QueryPolicy<CBuildingBlocks_OverflowPolicy>())
		{
			const int overflowBehavior = static_cast<int>(pOverflowPolicy->GetOverflowBehavior());
			if (overflowBehavior != 0)
			{
				const AABB localBBox = GetRelativeBoundingBox(relativePos, relativeRot);
				const Vec3 boxSize = (localBBox.min.x <= localBBox.max.x)
					? (localBBox.max - localBBox.min)
					: Vec3(ZERO);

				const Vec3 ancestorFullSize = pAncestor->m_calculatedSize;
				const Vec3 ancestorContentSize = pAncestor->m_contentSize;
				const SBuildingBlocks_BoxData ancestorPadding = pAncestor->GetPaddingValues();
				const CBuildingBlocks_BorderPolicy* const pAncestorBorder = pAncestor->QueryPolicy<CBuildingBlocks_BorderPolicy>();
				const Vec4 ancestorBorders = (pAncestorBorder != nullptr) ? pAncestorBorder->GetBorderWidths() : Vec4(ZERO);

				const bool bOverflowX = (localBBox.min.x > ancestorFullSize.x) || (localBBox.max.x < 0.0f);
				const bool bOverflowY = (localBBox.min.y > ancestorFullSize.y) || (localBBox.max.y < 0.0f);
				const bool bOverflowZ = (ancestorFullSize.z > 0.0f) && ((localBBox.min.z > ancestorFullSize.z) || (localBBox.max.z < 0.0f));

				const bool bFadeBehavior = (overflowBehavior == 1) || (overflowBehavior == 3);
				if (bOverflowX || bOverflowY || bOverflowZ)
				{
					if (!bFadeBehavior)
					{
						xFade = 0.0f;
						yFade = 0.0f;
						zFade = 0.0f;
					}
					else
					{
						if (pAncestor->GetField(EBuildingBlocksBooleanField::FadeXAxis) && bOverflowX)
						{
							xFade = 0.0f;
						}
						if (pAncestor->GetField(EBuildingBlocksBooleanField::FadeYAxis) && bOverflowY)
						{
							yFade = 0.0f;
						}
						if (pAncestor->GetField(EBuildingBlocksBooleanField::FadeZAxis) && bOverflowZ)
						{
							zFade = 0.0f;
						}
					}
				}
				else if (bFadeBehavior)
				{
					const float distLeftX = localBBox.min.x - (ancestorBorders.w + ancestorPadding.m_left);
					const float distTopY = localBBox.min.y - (ancestorBorders.x + ancestorPadding.m_top);
					const float distFrontZ = localBBox.min.z - ancestorPadding.m_front;

					const float threshX = fabsf(pAncestor->GetField(EBuildingBlocksNumberField::OverflowWidthFadeThreshold) * ancestorContentSize.x * 0.5f);
					const float threshY = fabsf(pAncestor->GetField(EBuildingBlocksNumberField::OverflowHeightFadeThreshold) * ancestorContentSize.y * 0.5f);
					const float threshZ = fabsf(pAncestor->GetField(EBuildingBlocksNumberField::OverflowDepthFadeThreshold) * ancestorContentSize.z * 0.5f);

					if (pAncestor->GetField(EBuildingBlocksBooleanField::FadeXAxis) && boxSize.x > FLT_EPSILON && distLeftX < threshX)
					{
						const float ratioX = (boxSize.x + distLeftX) / (boxSize.x + threshX);
						xFade *= std::max(0.0f, ratioX);
					}
					if (pAncestor->GetField(EBuildingBlocksBooleanField::FadeYAxis) && boxSize.y > FLT_EPSILON && distTopY < threshY)
					{
						const float ratioY = (boxSize.y + distTopY) / (boxSize.y + threshY);
						yFade *= std::max(0.0f, ratioY);
					}
					if (pAncestor->GetField(EBuildingBlocksBooleanField::FadeZAxis) && ancestorFullSize.z > 0.0f && boxSize.z > FLT_EPSILON && threshZ > FLT_EPSILON && distFrontZ < threshZ)
					{
						const float ratioZ = distFrontZ / threshZ;
						zFade *= std::max(0.0f, ratioZ);
					}
				}

				overflowAlpha = std::min(zFade, std::min(xFade, yFade));
				break;
			}
		}

		relativeRot = pAncestor->GetRotation(static_cast<ESceneNodeCoordinateSpace>(1)) * relativeRot;
		relativePos += pAncestor->m_calculatedPosition;
		pCurrent = pAncestor;
		pAncestor = pAncestor->m_parentNode;
	}

	return overflowAlpha;
}

CBuildingBlocks_SceneNode* CBuildingBlocks_SceneNode::GetTargetNodeFromDef(const SBuildingBlocks_WidgetBaseDef* pTargetDef) const
{
	if (pTargetDef == nullptr)
	{
		return nullptr;
	}

	if (m_namespaceURL.IsValid() && m_parentNode != nullptr)
	{
		CBuildingBlocks_SceneNode* pNamespaceRoot = const_cast<CBuildingBlocks_SceneNode*>(this);
		for (CBuildingBlocks_SceneNode* pParent = m_parentNode;
			pParent != nullptr && pParent->m_namespaceURL == m_namespaceURL;
			pParent = pParent->m_parentNode)
		{
			pNamespaceRoot = pParent;
		}

		if (pNamespaceRoot->m_rDef == pTargetDef)
		{
			return pNamespaceRoot;
		}

		CBuildingBlocks_SceneNode* pFoundInNamespace = nullptr;
		pNamespaceRoot->ForEachChild(
			[pTargetDef, &pFoundInNamespace](CBuildingBlocks_SceneNode* pNode) -> bool
			{
				if (pNode->m_rDef == pTargetDef)
				{
					pFoundInNamespace = pNode;
					return false;
				}
				return true;
			},
			true);

		if (pFoundInNamespace != nullptr)
		{
			return pFoundInNamespace;
		}
	}

	CBuildingBlocks_SceneNode* const pRootNode = m_pEnvironment->GetRootNode();
	if (pRootNode == nullptr)
	{
		return nullptr;
	}

	CBuildingBlocks_SceneNode* pFoundNode = nullptr;
	pRootNode->ForEachChild(
		[pTargetDef, &pFoundNode](CBuildingBlocks_SceneNode* pNode) -> bool
		{
			if (pNode->m_rDef == pTargetDef)
			{
				pFoundNode = pNode;
				return false;
			}
			return true;
		},
		true);

	return pFoundNode;
}

uint8 CBuildingBlocks_SceneNode::RendererBit(EBuildingBlocks_RendererType::Enum rendererType)
{
	return static_cast<uint8>(1u << static_cast<uint8>(rendererType));
}

void CBuildingBlocks_SceneNode::SetAspectRatio(float aspectRatio)
{
	const SBuildingBlocks_CanvasDef& rCanvasDef = m_pEnvironment->GetCanvasDef();
	float canvasWidth = rCanvasDef.m_size.m_x;
	float canvasHeight = rCanvasDef.m_size.m_y;
	int adjustMethod = static_cast<int>(rCanvasDef.m_coordinateMethod);

	if (adjustMethod == 3)
	{
		adjustMethod = (1.0f > aspectRatio) ? 2 : 1;
	}
	else if (adjustMethod == 4)
	{
		adjustMethod = (canvasHeight > canvasWidth) ? 2 : 1;
	}

	if (adjustMethod == 1)
	{
		canvasWidth = aspectRatio * canvasHeight;
		UpdateNumberField(EBuildingBlocksNumberField::SizeX, canvasWidth);
		DebugGUI_ApplyFieldModificationReason(255u, static_cast<EFieldModifyReason::Enum>(1));
	}
	else if (adjustMethod == 2)
	{
		canvasHeight = canvasWidth / aspectRatio;
		UpdateNumberField(EBuildingBlocksNumberField::SizeY, canvasHeight);
		DebugGUI_ApplyFieldModificationReason(256u, static_cast<EFieldModifyReason::Enum>(1));
	}

	if (const IBuildingBlocksFlashService* const pFlashService = GetProxyEnvironment()->GetFlashService())
	{
		const SBuildingBlocks_ViewMetrics& rMetrics = pFlashService->GetViewMetrics();
		float assetWidth = rMetrics.m_assetWidth;
		float assetHeight = rMetrics.m_assetHeight;
		const float scaleMultiplier = rMetrics.m_screenScale / 100.0f;
		if (scaleMultiplier > FLT_EPSILON)
		{
			assetWidth /= scaleMultiplier;
			assetHeight /= scaleMultiplier;
		}

		float assetAspect = 16.0f / 9.0f;
		if (assetWidth > 1.0f && assetHeight > 1.0f)
		{
			assetAspect = assetWidth / assetHeight;
		}

		float flashScale = assetHeight / canvasHeight;
		if (aspectRatio > assetAspect)
		{
			flashScale *= (assetAspect / aspectRatio);
		}

		if (flashScale != 1.0f)
		{
			UpdateNumberField(EBuildingBlocksNumberField::ScaleX, flashScale);
			DebugGUI_ApplyFieldModificationReason(252u, static_cast<EFieldModifyReason::Enum>(1));
			UpdateNumberField(EBuildingBlocksNumberField::ScaleY, flashScale);
			DebugGUI_ApplyFieldModificationReason(253u, static_cast<EFieldModifyReason::Enum>(1));
			UpdateNumberField(EBuildingBlocksNumberField::ScaleZ, flashScale);
			DebugGUI_ApplyFieldModificationReason(254u, static_cast<EFieldModifyReason::Enum>(1));
		}

		if (adjustMethod == 0)
		{
			const float posX = ((canvasHeight * aspectRatio) - canvasWidth) * (flashScale * 0.5f);
			UpdateNumberField(EBuildingBlocksNumberField::PosX, posX);
			DebugGUI_ApplyFieldModificationReason(244u, static_cast<EFieldModifyReason::Enum>(1));
		}

		if (GetProxyEnvironment()->GetPaintService() != nullptr)
		{
			UpdateNumberField(EBuildingBlocksNumberField::SizeX, canvasWidth);
			DebugGUI_ApplyFieldModificationReason(255u, static_cast<EFieldModifyReason::Enum>(1));
			UpdateNumberField(EBuildingBlocksNumberField::SizeY, canvasHeight);
			DebugGUI_ApplyFieldModificationReason(256u, static_cast<EFieldModifyReason::Enum>(1));
		}
	}
}

uint16 CBuildingBlocks_SceneNode::GetInitialElementIndex(uint16 elementIndex) const
{
	if (m_parentNode != nullptr)
	{
		return m_parentNode->GetInitialElementIndex(elementIndex);
	}
	return elementIndex;
}

void CBuildingBlocks_SceneNode::CullChildrenNodes()
{
	OnPreCullChildrenNodes();

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodesToDestroy;
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		nodesToDestroy.push_back(pChild);
	}

	for (CBuildingBlocks_SceneNode* pNode : nodesToDestroy)
	{
		m_pEnvironment->DestroyNode(pNode);
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		pFlashService->FlushDestroyList();
	}
}

void CBuildingBlocks_SceneNode::UncullChildrenNodes()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> widgetStorage;

	for (const SBuildingBlocks_WidgetBaseDef* pChildDef = m_rDef->m_childNode;
		pChildDef != nullptr;
		pChildDef = pChildDef->m_siblingNode)
	{
		if (CBuildingBlocks_SceneNode* const pChildNode = pChildDef->InstantiateRecursive(*m_pEnvironment, this, m_namespaceURL, widgetStorage))
		{
			for (CBuildingBlocks_SceneNode* pNode : widgetStorage)
			{
				pNode->PostInitialize();
			}

			pChildNode->SetBoolFlag(eHierarchyChanged, true);
			pChildNode->RequestProcessPreparePhase(0x40u);

			for (CBuildingBlocks_SceneNode* pNode : widgetStorage)
			{
				if (pNode->m_dirtyFlags != 0)
				{
					pNode->SetDirty(pNode->m_dirtyFlags, false);
				}
			}

			pChildNode->CalculateIsActive();
		}
	}

	SBuildingBlocks_WidgetBaseDef::CreateBindingsOperations(*m_pEnvironment, m_namespaceURL, widgetStorage, *this);

	for (CBuildingBlocks_SceneNode* pNode : widgetStorage)
	{
		pNode->PostCreateBindingsOperations();
	}

	OnUncullChildrenNodes();
}

ECursor CBuildingBlocks_SceneNode::OnGetHeldCursor() const
{
	return static_cast<ECursor>(117);
}

ECursor CBuildingBlocks_SceneNode::OnGetHoverCursor() const
{
	return static_cast<ECursor>(117);
}

const CBindingsURL& CBuildingBlocks_SceneNode::GetReferenceURL() const
{
	CRY_ASSERT(HasBoolFlag(eExclusivelySelected));
	return m_selectedIndexURL;
}

ECursor CBuildingBlocks_SceneNode::GetCursor() const
{
	const bool isHeld = ((m_buttonDown & (1 << kButtonIdLeft)) != 0) && m_rDef->m_enableHeldCursor;
	const ECursor configuredCursor = isHeld
		? static_cast<ECursor>(m_rDef->m_heldCursor)
		: static_cast<ECursor>(m_rDef->m_hoverCursor);

	if (configuredCursor != ECursor::Auto)
	{
		return configuredCursor;
	}

	const ECursor fallbackCursor = isHeld ? OnGetHeldCursor() : OnGetHoverCursor();
	if (fallbackCursor != ECursor::Auto)
	{
		return fallbackCursor;
	}

	if (HasBoolFlag(ePerformCursorOver) && GetField(EBuildingBlocksBooleanField::Disabled))
	{
		return ECursor::DisabledPointer;
	}

	return ECursor::StandardPointer;
}

void CBuildingBlocks_SceneNode::CreateSubLayerList(std::vector<uint32, TempAllocator<uint32>>& rOUT_layers) const
{
	rOUT_layers.clear();
	for (const IBuildingBlocksCanvasEnvironment* pEnvironment = m_pEnvironment;
		pEnvironment != nullptr;
		pEnvironment = const_cast<IBuildingBlocksCanvasEnvironment*>(pEnvironment)->GetParentEnvironment())
	{
		const int overrideLayer = pEnvironment->GetOverrideParentLayer();
		if (overrideLayer >= 0)
		{
			rOUT_layers.push_back(static_cast<uint32>(overrideLayer));
		}
	}
}

void CBuildingBlocks_SceneNode::ApplyStyleDef_V1(bool bSkipResetTransitions, bool bSkipResetAnimations)
{
	for (const SBuildingBlocks_StyleEntryDef* const pEntry : m_appliedStyleEntries)
	{
		bool conditionsApply = true;
		for (uint32 i = 0u; i < pEntry->m_conditionsList.m_Count; ++i)
		{
			if (!pEntry->m_conditionsList[i].ShouldApply(*this))
			{
				conditionsApply = false;
				break;
			}
		}

		if (conditionsApply)
		{
			for (uint32 i = 0u; i < pEntry->m_modifiers.m_Count; ++i)
			{
				if (const SBuildingBlocks_FieldModifierBaseDef* const pModifier = pEntry->m_modifiers[i].get())
				{
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 5)
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							"ResetModifier %016llu on '%s'",
							reinterpret_cast<unsigned long long>(pModifier),
							m_rDef->m_name.c_str());
					}
					pModifier->ResetModifier(*this);
				}
			}
		}
	}

	const uint8 interests = m_styleConditionInterests;
	m_appliedStyleEntries.erase(
		std::remove_if(
			m_appliedStyleEntries.begin(),
			m_appliedStyleEntries.end(),
			[interests](const SBuildingBlocks_StyleEntryDef* pEntry) -> bool
			{
				return (pEntry->GetConditionInterests() & interests) != 0;
			}),
		m_appliedStyleEntries.end());

	if (bSkipResetTransitions)
	{
		if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 5)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "AddAnimation on '%s'", m_rDef->m_name.c_str());
		}
		AddAnimation(m_rDef->m_animation);
	}
	if (!bSkipResetAnimations)
	{
		if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 5)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "ClearTransitions on '%s'", m_rDef->m_name.c_str());
		}
		ClearTransitions();
	}

	const int optimizedStyles = g_pCIGUICVars->ui_buildingBlocks.optimizedStyles;
	if (optimizedStyles == 1)
	{
		SBuildingBlocks_StyleDef::ApplyStyles_V1(*this);
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->ApplyStyleDef_V1(bSkipResetTransitions, bSkipResetAnimations);
		}
	}
	else if (optimizedStyles > 1)
	{
		SBuildingBlocks_StyleDef::ApplyStyles_V2(*this);
	}
}

void CBuildingBlocks_SceneNode::RemoveWatchedVariables()
{
	if (m_watchedURLs.empty())
	{
		return;
	}

	IBuildingBlocksCanvasEnvironment* const pEnvironment = (m_pProxyEnvironment != nullptr) ? m_pProxyEnvironment : m_pEnvironment;
	if (IEntityComponentUIBindingsConsumer* const pConsumer = pEnvironment->GetBindingsConsumer())
	{
		for (const CBindingsURL& rWatchedURL : m_watchedURLs)
		{
			pConsumer->RemoveVisualizedVariable(rWatchedURL);
		}

		const CBuildingBlocks_SceneNode* pContainerNode = this;
		while (!pContainerNode->m_containerURL.IsValid())
		{
			pContainerNode = pContainerNode->m_parentNode;
			if (pContainerNode == nullptr || pContainerNode->m_namespaceURL != m_namespaceURL)
			{
				pContainerNode = nullptr;
				break;
			}
		}

		if (pContainerNode != nullptr)
		{
			pConsumer->RemoveVisualizedIndex(pContainerNode->m_containerURL, pContainerNode->m_elementIndex);
		}
	}

	m_watchedURLs.clear();
}

void CBuildingBlocks_SceneNode::EnableCallout(bool bEnable)
{
	IBuildingBlocksHighlightEnvironment* const pHighlightEnvironment = m_pEnvironment->GetHighlightEnvironment();
	if (pHighlightEnvironment == nullptr || bEnable == HasBoolFlag(eIsCalledOut))
	{
		return;
	}

	if (bEnable)
	{
		const char* szDefName = "";
		if (const SBuildingBlocks_CalloutSettingsDef* const pCalloutSettings = m_rDef->m_calloutSettings.get())
		{
			const CryStringT<char>& rCanvasName = pCalloutSettings->m_canvas.GetName();
			if (rCanvasName.length() >= 22u)
			{
				szDefName = rCanvasName.c_str() + 22;
			}
		}
		pHighlightEnvironment->SetupHighlightDef(szDefName);
	}

	if (IBuildingBlocksHighlightEnvironment* const pHighlightEnv = m_pEnvironment->GetHighlightEnvironment())
	{
		if (CBuildingBlocks_SceneNode* const pHighlightNode = pHighlightEnv->GetHighlightNode(GetRendererType()))
		{
			const CBuildingBlocks_SceneNode* pAncestor = this;
			while (pAncestor != pHighlightNode)
			{
				pAncestor = pAncestor->m_parentNode;
				if (pAncestor == nullptr)
				{
					if (bEnable)
					{
						pHighlightNode->SetParent(this);
						if (pHighlightNode->HasBoolFlag(eCalculatedIsActive))
						{
							pHighlightNode->EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(1));
							pHighlightNode->EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(0));
						}
						pHighlightNode->m_dirtyFlags = static_cast<uint64>(-1LL);
						SetBoolFlag(eIsCalledOut, true);
						return;
					}
					else
					{
						pHighlightNode->SetParent(nullptr);
						SetBoolFlag(eIsCalledOut, false);
						return;
					}
				}
			}
		}
		else
		{
			pHighlightEnv->SetInitialCalloutNode(this);
		}
	}

	SetBoolFlag(eIsCalledOut, bEnable);
}

EBuildingBlocks_RendererType::Enum CBuildingBlocks_SceneNode::GetRendererType() const
{
	const IEntityComponentUIPaintRenderNode* const pPaintService = m_pEnvironment->GetPaintService();
	if (m_rDef->m_rendererType == static_cast<EBuildingBlocks_RendererType::Enum>(0)
		&& pPaintService != nullptr
		&& pPaintService->ShouldOverrideFlash())
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(2);
	}
	return m_rDef->m_rendererType;
}

void CBuildingBlocks_SceneNode::OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	if (m_calloutHighlightActivationVariableURL.IsValid()
		&& rVariable.GetAddress() == m_calloutHighlightActivationVariableURL.GetAddress())
	{
		EnableCallout(Bindings_ConvertVariableToBool(rVariable));
	}
	else if (m_buttonDown == 0 && m_pPicker != nullptr && m_pPicker->m_pMarkerSceneNode != nullptr)
	{
		bool bUpdatedPicker = false;
		Vec2 anchor(ZERO);
		if (rVariable.GetURL().m_variableID == m_pPicker->m_outputVariableX.m_variableID)
		{
			anchor.x = static_cast<float>(rVariable.AsNumber());
			anchor.y = m_pPicker->m_pMarkerSceneNode->GetField(EBuildingBlocksNumberField::AnchorY);
			bUpdatedPicker = true;
		}
		else if (rVariable.GetURL().m_variableID == m_pPicker->m_outputVariableY.m_variableID)
		{
			anchor.x = m_pPicker->m_pMarkerSceneNode->GetField(EBuildingBlocksNumberField::AnchorX);
			anchor.y = static_cast<float>(rVariable.AsNumber());
			bUpdatedPicker = true;
		}

		if (bUpdatedPicker)
		{
			if (const SBuildingBlocks_ShapeBase* const pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
			{
				pShape->RestrictCursor(anchor, Development_GetAssetName());
			}
			m_pPicker->m_pMarkerSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorX, anchor.x);
			m_pPicker->m_pMarkerSceneNode->DebugGUI_ApplyFieldModificationReason(0x97u, static_cast<EFieldModifyReason::Enum>(1));
			m_pPicker->m_pMarkerSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorY, anchor.y);
			m_pPicker->m_pMarkerSceneNode->DebugGUI_ApplyFieldModificationReason(0x98u, static_cast<EFieldModifyReason::Enum>(1));
		}
	}
	else
	{
		for (const SDynamicStartTimeListener& rListener : m_dynamicStartTimeListeners)
		{
			if (rListener.m_dynamicStartTimeURL.IsValid()
				&& rListener.m_dynamicStartTimeURL.GetAddress() == rVariable.GetAddress())
			{
				for (IBuildingBlocksAnimationUpdater* const pUpdater : rListener.m_fieldUpdaters)
				{
					pUpdater->SetAnimationStartTime(CTimeValue(rVariable.AsInteger()));
				}
			}
		}
	}

	OnVariableUpdatedImpl(rVariable, rStaticURL);
}

CBindingsURL CBuildingBlocks_SceneNode::ProcessDynamicURL(const CryStringT<char>& rPathName, CBindingsDynamicURL* pOUT_dynamicURL) const
{
	if (rPathName.empty())
	{
		return CBindingsURL();
	}

	if (pOUT_dynamicURL != nullptr)
	{
		pOUT_dynamicURL->Initialize(m_namespaceURL, rPathName.c_str());
		return pOUT_dynamicURL->GetStaticURL();
	}

	const CBindingsDynamicURL tempDynamicURL(m_namespaceURL, rPathName.c_str());
	return tempDynamicURL.GetStaticURL();
}

bool CBuildingBlocks_SceneNode::AddAsListener(const CryStringT<char>& rPathName, CBindingsURL& rOUT_staticURL)
{
	return AddAsListener(rPathName, rOUT_staticURL, m_pEnvironment->GetVariableService());
}

bool CBuildingBlocks_SceneNode::AddAsListener(const CryStringT<char>& rPathName, CBindingsURL& rOUT_staticURL, IBindingsVariableService* pVariableService)
{
	if (rPathName.empty() || pVariableService == nullptr)
	{
		return false;
	}

	CBindingsDynamicURL dynamicURL;
	dynamicURL.Initialize(m_namespaceURL, rPathName.c_str());
	rOUT_staticURL = dynamicURL.GetStaticURL();
	if (rOUT_staticURL.IsValid())
	{
		pVariableService->AddVariableListener(dynamicURL, this);
		return true;
	}

	return false;
}


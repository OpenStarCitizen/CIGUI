#pragma once

#include "BindingsNodeBase.h"
#include "BindingsOperationsNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PickableObjects/PickableObjectRoot.h"
#include "PickableObjects/PickableObjectBase.h"
#include <Bindings/BindingsURL.h>
#include <Bindings/BindingsVariantVariable.h>
#include <CryAction/IActionMapManager.h>
#include <CryCore/Containers/CigBitSet.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Vector4.h>
#include <CryCore/Memory/TempAllocator.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryInput/IHardwareMouse.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/TimeValue.h>
#include <eastl/vector_map.h>
#include <ICIGUI/IBuildingBlocksPolicyBase.h>
#include <ICIGUI/IBuildingBlocksRenderer.h>
#include <ICIGUI/IDebugGUI_BuildingBlocksSceneNode.h>
#include <ICIGUI/IInputEventObject.h>
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

class CBindingsDynamicURL;
class CBuildingBlocksColorFieldUpdater;
class CBuildingBlocksIntegerFieldUpdater;
class CBuildingBlocksNumberFieldUpdater;
class CBuildingBlocksStringFieldUpdater;
template <typename T> class CBuildingBlocksUninterpolatedFieldReferenceUpdater;
template <typename T> class CBuildingBlocksUninterpolatedFieldValueUpdater;
class CBuildingBlocks_BorderPolicy;
class CBuildingBlocks_ContextMenuPolicy;
class CBuildingBlocks_DropTargetItemPolicy;
class CBuildingBlocks_DropTargetPolicy;
class CBuildingBlocks_FlexContainerPolicy;
class CBuildingBlocks_FlexItemPolicy;
class CBuildingBlocks_GrabControlsPolicy;
class CBuildingBlocks_GridPackContainerPolicy;
class CBuildingBlocks_InteractionPolicy;
class CBuildingBlocks_LayoutItemCommonPolicy;
class CBuildingBlocks_OverflowPolicy;
class CBuildingBlocks_PolicyBase;
class CBuildingBlocks_PrimitivePolicy;
class CBuildingBlocks_RadialTransformPolicy;
class CBuildingBlocks_SceneNode;
class CBuildingBlocks_SegmentedFillPolicy;
class CBuildingBlocks_SolidFillPolicy;
class CBuildingBlocks_SpacerContainerPolicy;
class CBuildingBlocks_StackContainerPolicy;
class CBuildingBlocks_SvgFillPolicy;
class CBuildingBlocks_TooltipPolicy;
class CBuildingBlocks_UnidirectionalScrollerPolicy;
class CInputEventObjectBuildingBlocksSceneNode;
class CLocString;
struct IBindingsVariable;
struct IBindingsVariableService;
struct IBuildingBlocksAnimationUpdater;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksDraggablePolicy;
struct IBuildingBlocksDropTargetPolicy;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksGrabControlsPolicy;
struct IBuildingBlocksLayoutPolicy;
struct IBuildingBlocksPreviewScene;
struct IBuildingBlocksScrollPolicy;
struct IBuildingBlocks_PreviewSceneBaseDef;
struct IBuildingBlocks_SceneOrderingProfile;
struct IDebugGUI;
struct IEntityComponentUIEntityService;
struct IEntityComponentUIPaintRenderNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct SBuildingBlocks_Animation;
struct SBuildingBlocks_FieldModifierBaseDef;
struct SBuildingBlocks_NodeDef;
struct SBuildingBlocks_StyleConditionListDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_StyleSelectorConditionBaseDef;
struct SBuildingBlocks_TimingFunctionBaseDef;
struct SBuildingBlocks_WidgetBaseDef;
struct SDCTag;
struct SInputEvent;
struct SNavigableElement;

class CBindingsFieldModifierNode : public CBindingsNodeBase
{
public:
	CBindingsFieldModifierNode() = default;
	virtual ~CBindingsFieldModifierNode() override = default;

	void Init(CBuildingBlocks_SceneNode& rSceneNode, const SBuildingBlocks_NodeDef& rNode);

protected:
	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override;

private:
	const SBuildingBlocks_NodeDef* m_pFieldNode = nullptr;
	CBuildingBlocks_SceneNode* m_pSceneNode = nullptr;
	SBindingsVariantVariable m_value;
};

struct SBuildingBlocks_SceneNodeWrapper
{
	CBuildingBlocks_SceneNode* m_rValue = nullptr;
};

class CBuildingBlocks_SceneNode
	: public CBindingsNodeBase
	, public IDebugGUI_BuildingBlocksSceneNode
	, public INavigableNode
{
public:
	enum EBoolFlag : uint32
	{
		eCursorOver = 1 << 0,
		eCalculatedIsActive = 1 << 1,
		ePerformCursorOver = 1 << 2,
		eSizePrecalculated = 1 << 3,
		eMovieCheckListIndex = 1 << 4,
		eScroll = 1 << 5,
		eInheritScale = 1 << 6,
		eInheritRotation = 1 << 7,
		eInheritTranslation = 1 << 8,
		eFocused = 1 << 9,
		eInheritAlpha = 1 << 10,
		eImageTagCreation = 1 << 11,
		eTagsChanged = 1 << 12,
		eFlashTransformFrom3D = 1 << 13,
		eHierarchyChanged = 1 << 14,
		eAllowCulling = 1 << 15,
		eRendererRegistered = 1 << 16,
		eRendererActivated = 1 << 17,
		eTagsAdded = 1 << 18,
		eTagsRemoved = 1 << 19,
		eFlushTags = 1 << 20,
		ePerformedInitialUpdate = 1 << 21,
		eFlashRenderThreadUpdate = 1 << 22,
		eExclusivelySelected = 1 << 23,
		eIsCalledOut = 1 << 24,
		eIgnoreParentTransform = 1 << 25,
		eCalloutSettingsValid = 1 << 26,
		ePreCulled = 1 << 27,
		eHasBeenNodeCulled = 1 << 28
	};

	enum EMouseButtonID
	{
		Left = 0,
		Right = 1
	};

	enum EPostUpdateCommandFlags : uint16
	{
		eDirtyTransformRecursiveIfWidthAuto = 1 << 0,
		eDirtyTransformRecursiveIfHeightAuto = 1 << 1,
		eDirtyTransformRecursiveIfWidthNotAuto = 1 << 2,
		eDirtyTransformRecursiveIfHeightNotAuto = 1 << 3,
		eLayoutParent = 1 << 4,
		eAutosizeParent = 1 << 5,
		eForceReflowParent = 1 << 6,
		eReflowParentIfWidthAuto = 1 << 7,
		eReflowParentIfHeightAuto = 1 << 8,
		eReflowParentIfParentWidthAuto = 1 << 9,
		eReflowParentIfParentHeightAuto = 1 << 10,
		eReflowParentIfWidthNotAuto = 1 << 11,
		eReflowParentIfHeightNotAuto = 1 << 12,
		eReflowSelfIfWidthNotAuto = 1 << 13,
		eReflowSelfIfHeightNotAuto = 1 << 14
	};

	enum ESceneNodeInteractionState
	{
		Hover = 0,
		Down = 1,
		Selected = 2,
		Disabled = 3
	};

	enum EValueTransformerFlags : uint8
	{
		eDegToRad = 1 << 0,
		eSlashPrepend = 1 << 1,
		eZeroMinimum = 1 << 2,
		eOneMinimum = 1 << 3
	};

	struct SPicker
	{
		CBindingsURL m_outputVariableX;
		CBindingsURL m_outputVariableY;
		CBuildingBlocks_SceneNode* m_pMarkerSceneNode = nullptr;
	};

	struct SDynamicStartTimeListener
	{
		CBindingsURL m_dynamicStartTimeURL;
		std::vector<IBuildingBlocksAnimationUpdater*> m_fieldUpdaters;
	};

	static constexpr size_t s_kMaximumRules = 256;
	static const Vec2 s_kInvalidNodePos;
	static const ColorB s_kDefaultColor;

	CBuildingBlocks_SceneNode(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_SceneNode() override;

	static void StaticInitialize();
	static void DeleteNode(CBuildingBlocks_SceneNode*& rpSceneNode);
	static void SortSceneNodesByLayers(std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rSceneNodes);
	static uint8 RendererBit(EBuildingBlocks_RendererType::Enum rendererType);
	static void RecursiveChildrenAssignStyleInterest(CBuildingBlocks_SceneNode* pSceneNode, uint32 boolFlags, int depth);

	void Initialize();
	void PostInitialize();
	void SetEnvironment(IBuildingBlocksCanvasEnvironment* pEnvironment);
	void CalculateIsActive();
	void AddPolicy(IBuildingBlocksPolicyBase* pPolicy);
	void DestroyOperations();
	void SetLocalPosition(const Vec3& rPosition);
	void DeleteResources();
	void RegisterRenderer();
	void UnregisterRenderer();
	void ActivateRenderer();
	void DeactivateRenderer();
	void Kill();
	void Revive();
	void SetNamespace(const CBindingsURL& rNamespaceURL, bool bIncludeChildren);
	void ClearNamespace(bool bIncludeChildren);
	void ChangeNamespace(const CBindingsURL& rNamespaceURL);
	void PrepareUpdate(bool bIncludeChildren);
	void Update(bool bIncludeChildren);
	void UpdateImpl();
	void SetParent(CBuildingBlocks_SceneNode* pParent);
	void ForEachChild(const CigFunction<bool(CBuildingBlocks_SceneNode*)>& rCallback, bool bRecursive = false);
	void GetFlaggedNodes(
		uint32 flags,
		std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rOUT_sceneNodes,
		bool bActiveOnly = false,
		bool bSortByLayer = false) const;
	void GetTaggedNodes(
		const STag& rTag,
		std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rOUT_sceneNodes) const;
	void ReflowParent(bool bReflowLayout = true, bool bForce = false);
	void ReflowSelf();
	std::weak_ptr<SBuildingBlocks_SceneNodeWrapper> GetHandlePtr();
	bool DoesSortViaPivot() const;
	void UnregisterChildRenderers();
	void CalculateTransformTree();
	void CalculateSize();
	void UpdateAlphaState();
	void UpdateActiveState();
	CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* GetFieldUpdater(EBuildingBlocksBooleanField::Enum field, bool bCreateIfNotFound = false);
	CBuildingBlocksIntegerFieldUpdater* GetFieldUpdater(EBuildingBlocksIntegerField::Enum field, bool bCreateIfNotFound = false);
	CBuildingBlocksNumberFieldUpdater* GetFieldUpdater(EBuildingBlocksNumberField::Enum field, bool bCreateIfNotFound = false);
	CBuildingBlocksStringFieldUpdater* GetFieldUpdater(EBuildingBlocksStringField::Enum field, bool bCreateIfNotFound = false);
	CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* GetFieldUpdater(EBuildingBlocksLocalizationField::Enum field, bool bCreateIfNotFound = false);
	CBuildingBlocksColorFieldUpdater* GetFieldUpdater(EBuildingBlocksColorField::Enum field, bool bCreateIfNotFound = false);
	bool ShouldBeCulled() const;
	void SetCulled(bool bCulled);
	void PreDelete();
	void ProcessLayoutPolicy(uint8 autoSizeComputePass);
	CInputEventObjectBuildingBlocksSceneNode* ObtainInputEventObject();
	void PerformTriggers(
		const DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>& rTriggers,
		IEntityPtr userPtr,
		const char* szParam = nullptr);
	void LinearToRadial(Vec3& rOUT_pos, bool bFlipDirection, float radiusOffset = 0.0f) const;
	bool IsDirty(uint64 flags) const;
	void SetDirty(uint64 flags, bool bIncludeChildren = false);
	void SetChildrenDirty(uint64 flags, bool bRecursive = false);
	void CleanDirty(uint64 flags);
	uint64 GetDirtyFlags() const;
	bool HasBoolFlag(uint32 flag) const;
	bool HasAllBoolFlags(uint32 flags) const;
	void SetBoolFlag(uint32 flag, bool bEnable);
	void RequestProcessPreparePhase(uint16 flags);
	bool HasProcessPreparePhase(uint16 flags) const;
	bool DoesBlockCursorOver() const;
	void SetElementIndex(uint16 index, const CBindingsURL& rSelectedIndexURL, const CBindingsURL& rContainerURL);
	CBuildingBlocks_SceneNode* GetChildByElementIndex(uint16 index) const;
	void AddPullBinding(const CBindingsURL& rVariable);
	void RestartAllAnimations();
	bool ShouldRenderDebug() const;
	bool HasSubObjectOrdering() const;
	IBuildingBlocksCanvasEnvironment* GetEnvironment() const;
	IBuildingBlocksCanvasEnvironment* GetProxyEnvironment() const;
	EBuildingBlocks_SizeBehavior::Enum GetWidthBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetHeightBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetDepthBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetMinWidthBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetMinHeightBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetMaxWidthBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetMaxHeightBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetBorderTopLeftRadiusBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetBorderTopRightRadiusBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetBorderBottomRightRadiusBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetBorderBottomLeftRadiusBehaviorAsEnum() const;
	EBuildingBlocks_LayoutPolicyType::Enum GetLayoutPolicyAsEnum() const;
	EBuildingBlocks_ScrollPolicyType::Enum GetScrollPolicyAsEnum() const;
	EBuildingBlocks_DropTargetPolicyType::Enum GetDropTargetPolicyAsEnum() const;
	EBuildingBlocks_DraggablePolicyType::Enum GetDraggablePolicyAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetSegmentSizeBehaviorAsEnum() const;
	EBuildingBlocks_SizeBehavior::Enum GetSegmentSpacingBehaviorAsEnum() const;
	EBuildingBlocks_CurvatureAxis::Enum GetCurvatureAxisAsEnum() const;
	EBuildingBlocks_CurvatureAxis::Enum GetRootCurvatureAxisAsEnum() const;
	EBuildingBlocks_StrokeAlignment::Enum GetStrokeAlignmentAsEnum() const;
	EBuildingBlocks_SegmentProgressBehavior::Enum GetSegmentProgressBehaviorAsEnum() const;
	EBuildingBlocks_SVGScalingBehavior::Enum GetScalingBehaviorAsEnum() const;
	EBuildingBlocks_DustParticleMovementRestriction::Enum GetMovementRestrictionAsEnum() const;
	EBuildingBlocks_CaseModifierType::Enum GetCaseModifierAsEnum() const;
	EBuildingBlocks_ImageScalingMethod::Enum GetImageScalingMethodAsEnum() const;
	const char* GetName() const;
	const CTagList& GetStyleTags() const;
	void UpdateStyles();
	void AddTag(const STag& rTag);
	void RemoveTag(const STag& rTag);
	void FlushPendingSyleTags();
	void ApplyStyleDef(bool bSkipResetTransitions, bool bRecursive);
	void ResetStyleDefByTag(const CTagList& rTags, bool bRecursive);
	void ChangeTagState(const CryStringT<char>& rOldGUID, const CryStringT<char>& rNewGUID);
	void IncrementAnimation(bool bClearOnComplete);
	SBuildingBlocks_BoxData GetPaddingValues() const;
	SBuildingBlocks_BoxData GetMarginValues() const;
	Vec4 GetLocalBorderWidths() const;
	Vec4 GetBorderWidths() const;
	Vec3 GetCalculatedPosition() const;
	Vec4 GetSizeConstraints() const;
	Vec3 GetLocalSize() const;
	Vec3 GetSize() const;
	Vec3 GetContentSize() const;
	Vec3 GetPivot() const;
	Vec3 GetAnchor() const;
	Vec3 GetScale(ESceneNodeCoordinateSpace space) const;
	Quat GetRotation(ESceneNodeCoordinateSpace space) const;
	Vec3 GetTranslation(ESceneNodeCoordinateSpace space) const;
	IBuildingBlocksPreviewScene* GetPreviewScene() const;
	IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile(bool bCheckSelf = true) const;
	Vec2 GetNormalisedCursorPos() const;
	bool GetCanvasToLocalCoordinates(const Vec3& rCanvasPos, Vec3& rOUT_localPos) const;
	bool GetLocalIsActive() const;
	void ApplySizingBehavior(Vec3& rOUT_size) const;
	void EnableUpdatePhase(ESceneNodeProcessPhaseId phaseID);
	void DisableUpdatePhase(ESceneNodeProcessPhaseId phaseID);
	bool IsUpdatePhaseEnabled(ESceneNodeProcessPhaseId phaseID) const;
	uint16 GetProcessPhaseIndex(ESceneNodeProcessPhaseId phaseID) const;
	void SetProcessPhaseIndex(ESceneNodeProcessPhaseId phaseID, size_t index);
	void ClearProcessPhaseIndex(ESceneNodeProcessPhaseId phaseID);
	SBuildingBlocksPreviewSceneID GetTargetPreviewSceneUID() const;
	float GetAlpha() const;
	const CBindingsURL& GetNamespace() const;
	uint16 GetElementIndex() const;
	CBuildingBlocks_SceneNode* GetChildSceneNodeFromDef(const SBuildingBlocks_WidgetBaseDef* pDef) const;
	bool GetIsLeftClicked() const;
	bool GetIsRightClicked() const;
	bool GetIsVirtualCursorHoverStateEnabled() const;
	bool GetIsHoverFrictionEnabled() const;
	Vec3 GetHoverFrictionSize() const;
	void SetDisabled(bool bDisabled);
	void EvaluatePerformCursorOver(bool bSkipClearCursor = false);
	void SetFocused(bool bFocused);
	void SetSelected(bool bSelected);
	void SendUIAction(EGameActions::Enum actionId, int activationMode, float value);
	CBindingsURL ResolveAndRegisterDynamicURL(const CryStringT<char>& rOriginalStringURL, CBindingsURL& rOUT_staticURL);
	void ClearCursor(IEntityPtr userPtr);
	bool CursorMove(const Vec2& rCursorPos, bool bRecursive, IEntityPtr userPtr);
	bool CursorPointOver(const Vec2& rCursorPos);
	void SetCursorOver(bool bNewCursorOver, IEntityPtr userPtr);
	bool CalculatePointOver(const Vec3& rPos, Vec2* pOUT_NormalisedCursorPos = nullptr) const;
	bool CalculateRadialPointOver(const Vec3& rObjectLoc, Vec2* pOUT_NormalisedCursorPos = nullptr) const;
	AABB GetRelativeBoundingBox(const Vec3& rRelativePosition, const Quat& rRelativeRotation) const;
	const char* Development_GetAssetName() const;
	bool ButtonDown(int buttonId, const Vec3& rCursorPos, IEntityPtr userPtr, bool bIsDoubleClick);
	void ButtonUp(int buttonId, const Vec3& rCursorPos, IEntityPtr userPtr);
	bool MouseWheel(float wheelDelta, IEntityPtr userPtr);
	void KeyDown(const SInputEvent& rKeyEvent, IEntityPtr userPtr);
	void KeyHeld(const SInputEvent& rKeyEvent, IEntityPtr userPtr);
	void KeyUp(const SInputEvent& rKeyEvent, IEntityPtr userPtr);
	void AnalogChange(const SInputEvent& rKeyEvent, IEntityPtr userPtr);
	Vec3 GetLayoutSize() const;
	Vec3 GetLayoutPosition() const;
	void SetLayoutSize(const Vec3& rValue);
	void SetLayoutPosition(const Vec3& rValue);
	void SetAdjacentSpacing(const Vec4& rValue);
	float GetRootConicSlantFactor() const;
	Vec3 GetPostTransformOffset() const;
	bool GetIsRadialRoot() const;
	bool GetIsContentClipped() const;
	uint16 GetFocusIndex() const;
	bool GetLocalAffectsLayout() const;
	uint8 GetStyleConditionInterests() const;
	const std::vector<const DataCoreArray<SBuildingBlocks_StyleEntryDef>*>& GetInlineStyles() const;
	bool GetDependentStyleRulesApplies(size_t index) const;
	void SetDependentStyleRulesApplies(size_t index, bool bValue);
	const bool GetField(EBuildingBlocksBooleanField::Enum field) const;
	const int64 GetField(EBuildingBlocksIntegerField::Enum field) const;
	const float GetField(EBuildingBlocksNumberField::Enum field) const;
	const CryStringT<char>& GetField(EBuildingBlocksStringField::Enum field) const;
	const CLocString& GetField(EBuildingBlocksLocalizationField::Enum field) const;
	const ColorB& GetField(EBuildingBlocksColorField::Enum field) const;
	void SetField(EBuildingBlocksBooleanField::Enum field, bool value, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksIntegerField::Enum field, int64 value, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksNumberField::Enum field, float value, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksStringField::Enum field, CryStringT<char> value, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksLocalizationField::Enum field, const CLocString& rValue, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksColorField::Enum field, const ColorB& rValue, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksVectorField::Enum field, const Vec3& rValue, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksRotationField::Enum field, const Quat& rValue, EFieldModifyReason::Enum reason);
	void SetField(EBuildingBlocksTransformField::Enum field, const QuatT& rValue, EFieldModifyReason::Enum reason);
	void ResetField(EBuildingBlocksBooleanField::Enum field);
	void ResetField(EBuildingBlocksIntegerField::Enum field);
	void ResetField(EBuildingBlocksNumberField::Enum field);
	void ResetField(EBuildingBlocksStringField::Enum field);
	void ResetField(EBuildingBlocksLocalizationField::Enum field);
	void ResetField(EBuildingBlocksColorField::Enum field);
	void ResetAllFields();
	CBuildingBlocks_PolicyBase* GetComponentFromNumberField(EBuildingBlocksNumberField::Enum field, bool bCreateIfNotFound);
	IBuildingBlocksLayoutPolicy* GetLayoutPolicy() const;
	IBuildingBlocksScrollPolicy* GetScrollPolicy() const;
	IBuildingBlocksDropTargetPolicy* GetDropTargetPolicy() const;
	IBuildingBlocksDraggablePolicy* GetDraggablePolicy() const;
	IBuildingBlocksGrabControlsPolicy* GetGrabControlsPolicy() const;
	uint16 GetDependencyID() const;
	void SetDependencyID(uint16 dependencyID);
	Matrix34 CreateTransform() const;
	Matrix34d CreateWorldTransform() const;
	void FakeLeftClick(IEntityPtr userPtr, bool bRecursive = false);
	void PropagateInteractionState(ESceneNodeInteractionState state, CBuildingBlocks_SceneNode* pSpecificChild = nullptr);
	void PropagateInteractionStateByTag(const STag& rTag);
	void PropagateAllInteractionStates(CBuildingBlocks_SceneNode* pSpecificChild = nullptr);
	void ResetAllInteractionStates();
	IPickableObject* GetPickableObject() const;
	void PerformButtonAction(int buttonId, IEntityPtr userPtr, EBuildingBlocks_ActivationButtonAction::Enum buttonAction);
	float CalculateOverflowAlpha(const Vec3& rLocalPos, const Quat& rLocalRot) const;
	CBuildingBlocks_SceneNode* GetTargetNodeFromDef(const SBuildingBlocks_WidgetBaseDef* pTargetDef) const;
	void SetAspectRatio(float aspectRatio);
	void CullChildrenNodes();
	void UncullChildrenNodes();
	ECursor GetCursor() const;
	void CreateSubLayerList(std::vector<uint32, TempAllocator<uint32>>& rOUT_layers) const;
	void ApplyStyleDef_V1(bool bSkipResetTransitions, bool bSkipResetAnimations);
	void RemoveWatchedVariables();
	EBuildingBlocks_RendererType::Enum GetRendererType() const;
	CBindingsURL ProcessDynamicURL(const CryStringT<char>& rPathName, CBindingsDynamicURL* pOUT_dynamicURL = nullptr) const;
	bool AddAsListener(const CryStringT<char>& rPathName, CBindingsURL& rOUT_staticURL);
	bool AddAsListener(const CryStringT<char>& rPathName, CBindingsURL& rOUT_staticURL, IBindingsVariableService* pVariableService);

	template <typename T>
	T* QueryRenderer() const
	{
		if (m_pRenderer != nullptr && HasBoolFlag(eRendererActivated) && m_pRenderer->GetType() == T::GetTypeStatic())
		{
			return static_cast<T*>(m_pRenderer);
		}
		return nullptr;
	}

	template <typename T>
	const T* QueryRendererPolicy() const
	{
		if (m_rDef->m_rendererPolicy)
		{
			if (T::TypeNameHash() == m_rDef->m_rendererPolicy->GetTypeNameHash())
			{
				return static_cast<const T*>(m_rDef->m_rendererPolicy.get());
			}
			if (gEnv != nullptr && gEnv->pSystem != nullptr && gEnv->pSystem->GetIDataCore() != nullptr)
			{
				if (gEnv->pSystem->GetIDataCore()->InheritsFrom(m_rDef->m_rendererPolicy->GetTypeName(), T::TypeName()))
				{
					return static_cast<const T*>(m_rDef->m_rendererPolicy.get());
				}
			}
		}
		return nullptr;
	}

	IBuildingBlocksPolicyBase* QueryPolicy(uint32 type) const
	{
		const eastl::vector_map<uint32, IBuildingBlocksPolicyBase*, cig::less<uint32>>::const_iterator it = m_policies.find(type);
		return (it != m_policies.end()) ? it->second : nullptr;
	}

	template <typename T>
	T* QueryPolicy() const
	{
		return static_cast<T*>(QueryPolicy(GetPolicyType<T>()));
	}

	template <typename T>
	T* QueryOrCreatePolicy()
	{
		if (T* pPolicy = QueryPolicy<T>())
		{
			return pPolicy;
		}
		T* pNewPolicy = new T(*this, *m_pEnvironment);
		AddPolicy(pNewPolicy);
		return pNewPolicy;
	}

	virtual Vec2 GetUVSize() const;
	virtual Vec3 CalculateSizeDimensions();
	virtual void ClearProxyEnvironment();
	virtual void SetProxyEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment);
	virtual const IBuildingBlocks_PreviewSceneBaseDef& GetTargetPreviewSceneDef() const;
	virtual const IBuildingBlocks_PreviewSceneBaseDef& GetHostPreviewSceneDef() const;
	virtual SBuildingBlocksPreviewSceneID GetHostPreviewSceneUID() const;
	virtual int GetRTTOID() const;
	virtual bool IsPreviewSceneHost() const
	{
		return false;
	}
	virtual void AddNumberTransition(
		EBuildingBlocksNumberField::Enum field,
		float duration,
		float delay,
		bool timescaleIndependent,
		const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction);
	virtual void AddColorTransition(
		EBuildingBlocksColorField::Enum field,
		float duration,
		float delay,
		bool timescaleIndependent,
		const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction);
	virtual void InitializeNumberTransition(EBuildingBlocksNumberField::Enum field);
	virtual void InitializeColorTransition(EBuildingBlocksColorField::Enum field);
	virtual void ClearTransitions();
	virtual void AddAnimation(const SBuildingBlocks_Animation& rAnimation);
	virtual void ClearAnimation(const SBuildingBlocks_Animation& rAnimation);
	virtual size_t GetVirtualChildCount() const
	{
		return 0;
	}
	virtual bool GetIsNavigable() const;
	virtual bool GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements);
	virtual void PostCreateBindingsOperations()
	{
	}
	virtual Vec3 GetInitialAutosizeCalculation()
	{
		return Vec3(0.0f, 0.0f, 0.0f);
	}
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const;
	virtual const CBindingsURL& GetReferenceURL() const;
	virtual bool CanBeHeld() const
	{
		return false;
	}
	virtual size_t GetDependencyCount() const
	{
		return 0;
	}
	virtual CBuildingBlocks_SceneNode* GetDependency(size_t index) const
	{
		return nullptr;
	}

	virtual IDebugGUI_BuildingBlocksSceneNode* DebugGUI_GetParentNode() override;
	virtual IDebugGUI_BuildingBlocksSceneNode* DebugGUI_GetNextSiblingNode() override;
	virtual IDebugGUI_BuildingBlocksSceneNode* DebugGUI_GetPrevSiblingNode() override;
	virtual IDebugGUI_BuildingBlocksSceneNode* DebugGUI_GetFirstChildNode() override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_SceneNodeInfo& rResult) const override;
	virtual bool DebugGUI_HasStyleTag(const STag& rTag) const override;
	virtual void DebugGUI_ForEachChildNode(const CigFunction<void(IDebugGUI_BuildingBlocksSceneNode*)>& rCallback, bool bRecursive) override;
	virtual void DebugGUI_ForEachServiceVariable(const CigFunction<void(const IBindingsVariable*)>& rCallback, bool bIncludeNamespace, bool bIncludeWatched) const override;
	virtual void DebugGUI_ForEachBooleanUpdater(const CigFunction<void(const char*, bool, bool, EFieldModifyReason::Enum)>& rCallback) const override;
	virtual void DebugGUI_ForEachIntegerUpdater(const CigFunction<void(const char*, int64, int64, EFieldModifyReason::Enum)>& rCallback) const override;
	virtual void DebugGUI_ForEachNumberUpdater(const CigFunction<void(const char*, float, float, EFieldModifyReason::Enum)>& rCallback) const override;
	virtual void DebugGUI_ForEachStringUpdater(const CigFunction<void(const char*, const CryStringT<char>&, const CryStringT<char>&, EFieldModifyReason::Enum)>& rCallback) const override;
	virtual void DebugGUI_ForEachLocalizationUpdater(const CigFunction<void(const char*, const CLocString&, const CLocString&, EFieldModifyReason::Enum)>& rCallback) const override;
	virtual void DebugGUI_ForEachColorUpdater(const CigFunction<void(const char*, const ColorB&, const ColorB&, EFieldModifyReason::Enum)>& rCallback) const override;
	virtual void DebugGUI_ForEachStyle(const CigFunction<void(const char*, const DataCoreArray<SBuildingBlocks_StyleEntryDef>&)>& rCallback) const override;
	virtual void DebugGUI_ForEachStyleEntry(
		const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEntries,
		const CigFunction<void(const char*, const DataCoreArray<SBuildingBlocks_StyleConditionListDef>&, const DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>&)>& rCallback) const override;
	virtual void DebugGUI_ForEachStyleConditionList(
		const DataCoreArray<SBuildingBlocks_StyleConditionListDef>& rConditionLists,
		const CigFunction<void(const char*, const SBuildingBlocks_StyleConditionListDef&)>& rCallback) const override;
	virtual void DebugGUI_ForEachStyleCondition(
		const SBuildingBlocks_StyleConditionListDef& rConditionList,
		const CigFunction<void(const char*, const DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>&)>& rCallback) const override;
	virtual void DebugGUI_ForEachStyleModifier(
		const DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>& rModifiers,
		const CigFunction<void(const char*, const ColorB&)>& rCallback) const override;
	virtual bool DebugGUI_CompliesWithStyleCondition(const DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>& rCondition) const override;
	virtual void DebugGUI_AddParams(IDebugGUI& rDebugGUI, DebugGuiUser::SBuildingBlocks_AddParamsOptions& rOptions) const override;
	virtual void DebugGUI_ClearCounters() override;

	virtual const bool DebugGUI_GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override
	{
		return GetField(field);
	}
	virtual void DebugGUI_UpdateBooleanField(EBuildingBlocksBooleanField::Enum field, bool value) override
	{
		SetField(field, value, static_cast<EFieldModifyReason::Enum>(5));
	}
	virtual void DebugGUI_ResetBooleanField(EBuildingBlocksBooleanField::Enum field) override
	{
		ResetField(field);
	}
	virtual bool DebugGUI_HasBooleanField(EBuildingBlocksBooleanField::Enum field) const override
	{
		return GetFieldUpdaterSettings(field).IsValid();
	}

	virtual const int64 DebugGUI_GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override
	{
		return GetField(field);
	}
	virtual void DebugGUI_UpdateIntegerField(EBuildingBlocksIntegerField::Enum field, int64 value) override
	{
		SetField(field, value, static_cast<EFieldModifyReason::Enum>(5));
	}
	virtual void DebugGUI_ResetIntegerField(EBuildingBlocksIntegerField::Enum field) override
	{
		ResetField(field);
	}
	virtual bool DebugGUI_HasIntegerField(EBuildingBlocksIntegerField::Enum field) const override
	{
		return GetFieldUpdaterSettings(field).IsValid();
	}

	virtual const float DebugGUI_GetNumberField(EBuildingBlocksNumberField::Enum field) const override
	{
		return GetField(field);
	}
	virtual void DebugGUI_UpdateNumberField(EBuildingBlocksNumberField::Enum field, float value) override
	{
		SetField(field, value, static_cast<EFieldModifyReason::Enum>(5));
	}
	virtual void DebugGUI_ResetNumberField(EBuildingBlocksNumberField::Enum field) override
	{
		ResetField(field);
	}
	virtual bool DebugGUI_HasNumberField(EBuildingBlocksNumberField::Enum field) const override
	{
		return GetFieldUpdaterSettings(field).IsValid();
	}

	virtual const CryStringT<char>& DebugGUI_GetStringField(EBuildingBlocksStringField::Enum field) const override
	{
		return GetField(field);
	}
	virtual void DebugGUI_UpdateStringField(EBuildingBlocksStringField::Enum field, const CryStringT<char>& value) override
	{
		SetField(field, CryStringT<char>(value), static_cast<EFieldModifyReason::Enum>(5));
	}
	virtual void DebugGUI_ResetStringField(EBuildingBlocksStringField::Enum field) override
	{
		ResetField(field);
	}
	virtual bool DebugGUI_HasStringField(EBuildingBlocksStringField::Enum field) const override
	{
		return GetFieldUpdaterSettings(field).IsValid();
	}

	virtual const CLocString& DebugGUI_GetLocalizationField(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return GetField(field);
	}
	virtual void DebugGUI_UpdateLocalizationField(EBuildingBlocksLocalizationField::Enum field, const CLocString& value) override
	{
		SetField(field, value, static_cast<EFieldModifyReason::Enum>(5));
	}
	virtual void DebugGUI_ResetLocalizationField(EBuildingBlocksLocalizationField::Enum field) override
	{
		ResetField(field);
	}
	virtual bool DebugGUI_HasLocalizationField(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return GetFieldUpdaterSettings(field).IsValid();
	}

	virtual const ColorB& DebugGUI_GetColorField(EBuildingBlocksColorField::Enum field) const override
	{
		return GetField(field);
	}
	virtual void DebugGUI_UpdateColorField(EBuildingBlocksColorField::Enum field, const ColorB& value) override
	{
		SetField(field, value, static_cast<EFieldModifyReason::Enum>(5));
	}
	virtual void DebugGUI_ResetColorField(EBuildingBlocksColorField::Enum field) override
	{
		ResetField(field);
	}
	virtual bool DebugGUI_HasColorField(EBuildingBlocksColorField::Enum field) const override
	{
		return GetFieldUpdaterSettings(field).IsValid();
	}

	virtual void NavigableClearFocus() override;
	virtual void NavigableSetFocus() override;
	virtual const char* NavigableGetName() override;

protected:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override;

	virtual uint16 GetInitialElementIndex(uint16 elementIndex) const;
	virtual void OnPreDelete()
	{
	}
	virtual void OnCallFunction(uint8 functionID);
	virtual void OnSizeChange(const Vec3& rPreviousSize)
	{
	}
	virtual void OnPostInitialize()
	{
	}
	virtual void OnPrepareUpdatePreStyle()
	{
	}
	virtual void OnPrepareUpdatePostStyle(bool bForce)
	{
	}
	virtual void OnPreUpdate()
	{
	}
	virtual void OnPostUpdate()
	{
	}
	virtual void OnCursorMove(const Vec3& rPos, IEntityPtr userPtr)
	{
	}
	virtual void OnCursorClear()
	{
	}
	virtual void OnButtonDown(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
	{
	}
	virtual void OnDoubleClick(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
	{
	}
	virtual void OnButtonUp(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
	{
	}
	virtual void OnKeyDown(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
	{
	}
	virtual void OnKeyUp(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
	{
	}
	virtual void OnKeyHeld(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
	{
	}
	virtual void OnAnalogChange(const SInputEvent& rKeyEvent, IEntityPtr userPtr)
	{
	}
	virtual void OnMouseWheel(float wheelDelta, IEntityPtr userPtr)
	{
	}
	virtual void OnClearNamespace()
	{
	}
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL)
	{
	}
	virtual void OnSetSelected(bool bSelected)
	{
	}
	virtual void OnSetFocused(bool bFocused)
	{
	}
	virtual void OnRendererActivated()
	{
	}
	virtual void OnRendererDeactivated()
	{
	}
	virtual void OnKilled()
	{
	}
	virtual void OnRevived()
	{
	}
	virtual void DebugGUI_OnDrawDirtyFlags(IDebugGUI& rDebugGUI) const
	{
	}
	virtual void DebugGUI_OnDrawFields(IDebugGUI& rDebugGUI) const
	{
	}
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
	{
	}
	virtual void OnPreCullChildrenNodes()
	{
	}
	virtual void OnUncullChildrenNodes()
	{
	}
	virtual void OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
	{
	}
	virtual Vec3 CalculateAutosizeDimensions();
	virtual uint64 GetInitialNonDirtyFlags() const;
	virtual uint64 GetDirtyFlagsWhenActivated() const;
	virtual uint16 GetInitialClearedProcessPreparePhaseFlags() const
	{
		return 0;
	}
	virtual uint16 GetProcessPreparePhaseFlagsWhenActivated() const
	{
		return 0;
	}
	virtual bool DoesSupportCursor() const;
	virtual bool GetRequiresPickable() const;
	virtual bool OnShouldBeCulled() const
	{
		return false;
	}
	virtual bool ShouldCreate2DRenderer() const;
	virtual IPickableObject* CreatePickable();
	virtual IBuildingBlocksRenderer* CreateRenderer();
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService);
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rRenderNode);
	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService)
	{
		return nullptr;
	}
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode);
	virtual uint8 GetSupportedRenderers() const;
	virtual ECursor OnGetHeldCursor() const;
	virtual ECursor OnGetHoverCursor() const;
	virtual bool IsWithinShapeBounds(const Vec2& rNormalisedCursorPos) const;
	virtual void UpdateBooleanField(EBuildingBlocksBooleanField::Enum field, bool value);
	virtual void UpdateIntegerField(EBuildingBlocksIntegerField::Enum field, int64 value);
	virtual void UpdateNumberField(EBuildingBlocksNumberField::Enum field, float value);
	virtual void UpdateStringField(EBuildingBlocksStringField::Enum field, const CryStringT<char>& rValue);
	virtual void UpdateLocalizationField(EBuildingBlocksLocalizationField::Enum field, const CLocString& rValue);
	virtual void UpdateColorField(EBuildingBlocksColorField::Enum field, const ColorB& rValue);
	virtual Vec2 CalcScreenPosition() const;

	void TriggerAudioEvent(const DataCoreRecordRef<SDCTag>& rSoundTag);
	void SetAudioParameter(const DataCoreRecordRef<SDCTag>& rAudioParameterTag, float fValue);
	void RequestMovementStartAudio();
	void TriggerMovementStopAudio();

private:
	template <typename T>
	static uint32 GetPolicyType()
	{
		return T::GetTypeStatic();
	}

	void DebugGUI_ApplyFieldModificationReason(uint16 fieldIndex, EFieldModifyReason::Enum reason);
	void UpdateVariablePicker();
	void EnableCallout(bool bEnable);

public:
	const int kButtonIdLeft = 0;
	const int kButtonIdRight = 1;
	const SBuildingBlocks_WidgetBaseDef* m_rDef = nullptr;
	CBuildingBlocks_SceneNode* m_parentNode = nullptr;
	CBuildingBlocks_SceneNode* m_childNode = nullptr;
	CBuildingBlocks_SceneNode* m_lastChildNode = nullptr;
	CBuildingBlocks_SceneNode* m_siblingNode = nullptr;
	CBuildingBlocks_SceneNode* m_prevSiblingNode = nullptr;
	CBuildingBlocks_SceneNode* m_operationsNode = nullptr;
	std::vector<const SBuildingBlocks_StyleEntryDef*> m_appliedStyleEntries;
	std::vector<CBindingsURL> m_watchedURLs;
	eastl::vector_map<uint32, IBuildingBlocksPolicyBase*, cig::less<uint32>> m_policies;
	std::vector<CBindingsURL> m_pulledVariables;
	std::vector<CBindingsFieldModifierNode> m_fieldModifiers;
	std::vector<CBindingsOperations_StandardNode> m_operations;

protected:
	IBuildingBlocksCanvasEnvironment* m_pEnvironment = nullptr;
	IBuildingBlocksCanvasEnvironment* m_pProxyEnvironment = nullptr;
	IBuildingBlocksRenderer* m_pRenderer = nullptr;
	int m_buttonDown = 0;
	int m_doubleDown = 0;
	CTagList m_styleTagList;
	STag m_aspectRatioTag;
	Vec3 m_calculatedPosition;
	Vec3 m_cachedScale;
	Vec3 m_cachedTranslation;
	Quat m_cachedRotation;
	Vec3 m_calculatedSize;
	Vec3 m_prevCalculatedSize;
	Vec3 m_contentSize;
	Vec3 m_contentBoxOffset;
	Vec2 m_normalisedCursorPos;
	CTimeValue m_timeToStopMovementAudio;
	CryStringT<char> m_localInteractionsOnLeftClickTriggerURL0;
	CryStringT<char> m_localInteractionsOnLeftClickTriggerURL1;
	CryStringT<char> m_localPrimitiveMaterialPath;
	float m_localPositionX = 0.0f;
	float m_localPositionY = 0.0f;
	float m_localPositionZ = 0.0f;
	float m_localPositionOffsetX = 0.0f;
	float m_localPositionOffsetY = 0.0f;
	float m_localPositionOffsetZ = 0.0f;
	float m_localOrientationX = 0.0f;
	float m_localOrientationY = 0.0f;
	float m_localOrientationZ = 0.0f;
	float m_localOrientationOffsetX = 0.0f;
	float m_localOrientationOffsetY = 0.0f;
	float m_localOrientationOffsetZ = 0.0f;
	float m_localScaleX = 1.0f;
	float m_localScaleY = 1.0f;
	float m_localScaleZ = 1.0f;
	float m_localPivotX = 0.0f;
	float m_localPivotY = 0.0f;
	float m_localPivotZ = 0.0f;
	float m_localAnchorX = 0.0f;
	float m_localAnchorY = 0.0f;
	float m_localAnchorZ = 0.0f;
	float m_localWidth = 0.0f;
	float m_localHeight = 0.0f;
	float m_localDepth = 0.0f;
	float m_localMinWidth = 0.0f;
	float m_localMinHeight = 0.0f;
	float m_localMaxWidth = 0.0f;
	float m_localMaxHeight = 0.0f;
	float m_localAlpha = 1.0f;
	int64 m_localWidthBehavior = 0;
	int64 m_localHeightBehavior = 0;
	int64 m_localDepthBehavior = 0;
	int64 m_localMinWidthBehavior = 0;
	int64 m_localMinHeightBehavior = 0;
	int64 m_localMaxWidthBehavior = 0;
	int64 m_localMaxHeightBehavior = 0;
	int64 m_localLayoutPolicy = 0;
	int64 m_localScrollPolicy = 0;
	int64 m_localDropTargetPolicy = 0;
	int64 m_localDraggablePolicy = 0;
	bool m_localEnableMinWidth = false;
	bool m_localEnableMinHeight = false;
	bool m_localEnableMaxWidth = false;
	bool m_localEnableMaxHeight = false;
	bool m_localRadialTransformChildInheritRotation = false;
	bool m_localRadialTransformChildInheritShapeWarp = false;
	bool m_localRadialTransformChildMaintainGapLength = false;
	bool m_localIsActive = true;
	bool m_localAffectsLayout = true;
	bool m_localAffectsAutosize = true;
	bool m_localPrimitiveIsGrouped = false;
	bool m_localIncludeInGroundingEffects = false;
	std::unique_ptr<SPicker> m_pPicker;
	std::vector<SDynamicStartTimeListener> m_dynamicStartTimeListeners;
	std::unordered_map<EBuildingBlocksBooleanField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldValueUpdater<bool>>> m_booleanFieldUpdaters;
	std::unordered_map<EBuildingBlocksIntegerField::Enum, std::unique_ptr<CBuildingBlocksIntegerFieldUpdater>> m_integerFieldUpdaters;
	std::unordered_map<EBuildingBlocksNumberField::Enum, std::unique_ptr<CBuildingBlocksNumberFieldUpdater>> m_numberFieldUpdaters;
	std::unordered_map<EBuildingBlocksStringField::Enum, std::unique_ptr<CBuildingBlocksStringFieldUpdater>> m_stringFieldUpdaters;
	std::unordered_map<EBuildingBlocksLocalizationField::Enum, std::unique_ptr<CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>>> m_localizationFieldUpdaters;
	std::unordered_map<EBuildingBlocksColorField::Enum, std::unique_ptr<CBuildingBlocksColorFieldUpdater>> m_colorFieldUpdaters;
	std::unique_ptr<IPickableObject> m_pPickableObject;
	std::shared_ptr<SBuildingBlocks_SceneNodeWrapper> m_handlePtr;
	std::unique_ptr<IInputEventObject> m_inputEventObject;
	CTagList m_addedTags;
	CTagList m_removedTags;
	std::vector<const DataCoreArray<SBuildingBlocks_StyleEntryDef>*> m_inlineStyles;
	CCigBitSet<256> m_dependentStyleRulesApplies;
	CBindingsURL m_namespaceURL;
	CBindingsURL m_containerURL;
	CBindingsURL m_selectedIndexURL;
	CBindingsURL m_calloutHighlightActivationVariableURL;
	CryStringT<char> m_primaryStateTagGUID;
	CryStringT<char> m_secondaryStateTagGUID;
	CryStringT<char> m_tertiaryStateTagGUID;
	CryStringT<char> m_quarternaryStateTagGUID;
	CryStringT<char> m_quinaryStateTagGUID;
	CryStringT<char> m_senaryStateTagGUID;
	Vec4 m_adjacentSpacing;
	Vec3 m_postTransformSizeOffset;
	Vec3 m_layoutSize;
	Vec3 m_layoutPosition;
	uint64 m_dirtyFlags = 0;
	uint64 m_reactivateDirtyFlags = 0;
	uint32 m_boolFlags = 0;
	uint16 m_processPrepareFlags = 0;
	uint16 m_dependencyID = 0;
	uint16 m_focusIndex = 0;
	uint8 m_styleConditionInterests = 0;
	float m_appliedRadialPositionalAngle = 0.0f;
	float m_appliedRadialTransform = 0.0f;
	float m_appliedRadialTransformRatio = 0.0f;
	float m_appliedInnerRadius = 0.0f;
	float m_appliedRadialRotation = 0.0f;
	float m_appliedRadialPositionOffset = 0.0f;
	float m_calculatedAlpha = 1.0f;
	float m_overflowFadeMultiplier = 1.0f;
	uint16 m_processPhaseIndex_Prepare = 0xFFFF;
	uint16 m_processPhaseIndex_Conclude = 0xFFFF;
	uint16 m_elementIndex = 0xFFFF;
	EBuildingBlocks_ActivationButtonAction::Enum m_selectionActivationEvent = static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0);
	uint8 m_updatePhaseEnabledFlags = 0;

	struct
	{
		uint64 m_dirtyFlags = 0;
		uint32 m_prepareFrameID = 0;
		uint32 m_updateFrameID = 0;
		uint32 m_concludeFrameID = 0;
		uint64 m_preparePhaseTicks = 0;
		uint64 m_updatePhaseTicks = 0;
		uint64 m_concludePhaseTicks = 0;
		std::map<uint16, EFieldModifyReason::Enum> m_fieldModifyReasonMap;
	} m_debugGUI;
};

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_BorderPolicy>()
{
	return 0x52445242u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_ContextMenuPolicy>()
{
	return 0x4D585443u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_DropTargetItemPolicy>()
{
	return 0x49505244u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_DropTargetPolicy>()
{
	return 0x54505244u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_FlexContainerPolicy>()
{
	return 0x58454C46u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_FlexItemPolicy>()
{
	return 0x49584C46u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_GrabControlsPolicy>()
{
	return 0x42415247u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_GridPackContainerPolicy>()
{
	return 0x4B504447u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_InteractionPolicy>()
{
	return 0x50544E49u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_LayoutItemCommonPolicy>()
{
	return 0x4E52544Cu;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_OverflowPolicy>()
{
	return 0x574C464Fu;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_PrimitivePolicy>()
{
	return 0x4D495250u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_RadialTransformPolicy>()
{
	return 0x54444152u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_SegmentedFillPolicy>()
{
	return 0x46474553u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_SolidFillPolicy>()
{
	return 0x464C4F53u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_SpacerContainerPolicy>()
{
	return 0x52435053u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_StackContainerPolicy>()
{
	return 0x4B415453u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_SvgFillPolicy>()
{
	return 0x47565343u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_TooltipPolicy>()
{
	return 0x50544C54u;
}

template <>
inline uint32 CBuildingBlocks_SceneNode::GetPolicyType<CBuildingBlocks_UnidirectionalScrollerPolicy>()
{
	return 0x4C524353u;
}

#pragma once

#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/CigListenerSet.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryCore/Math/Cry_Quat.h>
#include <CryCore/Math/Cry_Vector2.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/Math/Cry_Vector4.h>
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/TimeValue.h>
#include <CryString/CryFixedString.h>
#include <CryString/CryString.h>
#include <cstddef>
#include <memory>
#include <vector>

class CBuildingBlocks_EditBoxSceneNode;
class CBuildingBlocks_SceneNode;
class CCamera;
class IBindingsListener;
class IBindingsVariable;
class IBindingsVariableService;
class IVirtualKeyboardEvents;
struct IBuildingBlocksCardManager;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksJobManager;
struct IBuildingBlocksPolicyBase;
struct IBuildingBlocksPreviewSceneService;
struct IBuildingBlocks_PaintCommand;
struct IBuildingBlocks_SceneOrderingProfile;
struct IDebugGUI;
struct IDebugGUI_BuildingBlocksSceneNode;
struct IEntityComponentUIBindingsConsumer;
struct IEntityComponentUIEntityService;
struct IEntityComponentUIPaintRenderNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct IEntityComponentUIRenderToTexture;
struct IMaterial;
struct IPaintRenderObject;
struct IPickableObject;
struct IPickableStorageNotifier;
struct IRenderNode;
struct IRenderToTextureObject;
struct IUIAudioComponent;
struct SBuildingBlocks_Animation;
struct SBuildingBlocks_BrandStylesDef;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_ContextMenuPolicyDef;
struct SBuildingBlocks_DefaultStylesDef;
struct SBuildingBlocks_FieldModifierBaseDef;
struct SBuildingBlocks_FieldTransitionBaseDef;
struct SBuildingBlocks_LineListElement;
struct SBuildingBlocks_LineListIndex;
struct SBuildingBlocks_SceneOrderingProfileKey;
struct SBuildingBlocks_StyleDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_TimingFunctionBaseDef;
struct SBuildingBlocks_WidgetBaseDef;
struct SDCTag;
struct SDrawCommand_Batch;
struct SNavigableElement;
struct SPaintSVGDrawCommandInput;
struct SPaintSVGElementDataBase;
struct SQueuedExternalContextMenu;
struct SQueuedExternalTooltip;

using IBuildingBlocks_PaintCommandPtr = std::unique_ptr<IBuildingBlocks_PaintCommand>;

enum EBuildingBlocksWidgetColorType : uint8;
enum EBuildingBlocks_WidgetType : int;
enum EBuildingBlocks_StyleCountType : int;
enum ECanvasInstantiationMode : uint8;
enum EEntityProfilingHandle : int;
enum ERenderLayer : int;
enum ERootRenderToTextureOwnerID : int;

enum ESceneNodeCoordinateSpace : int
{
	Local = 0,
	Canvas = 1,
	World = 2
};

enum ESceneNodeProcessPhaseId : int
{
	Prepare = 0,
	Update = 1,
	Conclude = 2
};

enum EBuildingBlocksLog : int
{
	eBBL_None = 0,
	eBBL_Interactions = 1,
	eBBL_WatchedVariables = 2,
	eBBL_WatchedContainers = 3,
	eBBL_StyleUpdatesImportant = 4,
	eBBL_StyleUpdatesAll = 5,
	eBBL_UIAudioCalls = 6,
	eBBL_ConstructDestruct = 7
};

namespace EBuildingBlocksAudioEvent
{
	enum Enum : int
	{
		Change = 0,
		ChangeToTrue = 1,
		ChangeToFalse = 2
	};
}

namespace EBuildingBlocksBooleanField
{
	enum Enum : int
	{
		AffectsAutosize = 0,
		AffectsLayout = 1,
		AutoFontSize = 2,
		AutoScroll = 3,
		CenterDragProxyOnCursor = 4,
		Chamfer = 5,
		CustomPivot = 6,
		DoFill = 8,
		DoStroke = 9,
		Editable = 10,
		EditBoxSingleLine = 11,
		EditBoxAllowSpaces = 12,
		EditBoxBindingsAuthoritative = 13,
		EditBoxConfirmDeselect = 14,
		EditBoxHiddenText = 15,
		EnableBackground = 16,
		EnableBottomRightBorderChamfer = 17,
		EnableBottomLeftBorderChamfer = 18,
		EnableColorOverlay = 19,
		EnableMinWidth = 20,
		EnableMinHeight = 21,
		EnableMaxWidth = 22,
		EnableMaxHeight = 23,
		EnableNineSliceRect = 24,
		EnableDrawInGeneralPass = 25,
		EnableSegmentedBarFill = 26,
		EnableSegmentedFill = 27,
		EnableSilhouette = 28,
		EnableTopLeftBorderChamfer = 29,
		EnableTopRightBorderChamfer = 30,
		FadeXAxis = 31,
		FadeYAxis = 32,
		FadeZAxis = 33,
		GeomEntityAnimationNormalizeTime = 34,
		GeomEntityAnimationWrapTime = 35,
		GhostPrimRearOffset = 36,
		ImageFlipHorizontal = 37,
		ImageFlipVertical = 38,
		IncludeInGroundingEffects = 39,
		InheritDisabledState = 40,
		InheritDownState = 41,
		InheritHoverState = 42,
		InheritRadialRotation = 43,
		InheritRadialShapeWarp = 44,
		InheritSelectedState = 45,
		Instantiated = 46,
		IsActive = 48,
		FillStroke = 49,
		Flip = 50,
		MaintainGapLength = 51,
		MouseTestRadialShape = 52,
		MoviePlaying = 53,
		ParallelGaps = 54,
		PrimitiveFlipHorizontal = 55,
		PrimitiveFlipVertical = 56,
		PrimitiveHasPerspective = 57,
		PrimitiveIsFacingCamera = 58,
		PropagateInteractionStates = 59,
		RenderAsHTML = 60,
		RenderShape = 61,
		RotateProgressAngleWidget = 62,
		RotateStartAngleWidget = 63,
		PivotStartAngleWidget = 64,
		PivotProgressAngleWidget = 65,
		PrimitiveIsGrouped = 66,
		SvgFlipHorizontal = 68,
		SvgFlipVertical = 69,
		TextBold = 70,
		TextItalic = 71,
		TextKerning = 72,
		TextUnderline = 73,
		WordWrap = 74
	};
}

namespace EBuildingBlocksColorField
{
	enum Enum : int
	{
		BackgroundColor = 0,
		BackgroundColorTopLeft = 1,
		BackgroundColorBottomLeft = 2,
		BackgroundColorTopRight = 3,
		BackgroundColorBottomRight = 4,
		BorderColorLeft = 5,
		BorderColorRight = 6,
		BorderColorTop = 7,
		BorderColorBottom = 8,
		FillColor = 9,
		GlowColor = 10,
		LightColor = 11,
		SegmentColor = 12,
		StrokeColor = 13,
		StripStartColor = 14,
		StripEndColor = 15,
		SilhouetteColor = 16,
		TintColor = 17
	};
}

namespace EBuildingBlocksFlattenBehavior
{
	enum Enum : uint8
	{
		FlattenAs3D = 1,
		FlattenAs2D = 2
	};
}

namespace EBuildingBlocksIntegerField
{
	enum Enum : int
	{
		AutoScrollBehavior = 0,
		BorderBottomLeftRadiusBehavior = 1,
		BorderBottomRightRadiusBehavior = 2,
		BorderTopLeftRadiusBehavior = 3,
		BorderTopRightRadiusBehavior = 4,
		CanvasWidgetSizingMethod = 5,
		CaretIndex = 6,
		CaseModifier = 7,
		CurvatureAxis = 8,
		DepthBehavior = 9,
		DraggablePolicy = 10,
		DropTargetPolicy = 11,
		DustParticleCount = 12,
		DustParticleMovementRestriction = 13,
		ImageScalingBehavior = 14,
		EditBoxCharLimit = 15,
		EntityImageSource = 16,
		FlexItemAlignment = 17,
		FlexAxisJustification = 18,
		FlexCrossAxisJustification = 19,
		FlexDirection = 20,
		FlexWrap = 21,
		FocusIndex = 22,
		GhostPrimCount = 23,
		GridPackDirection = 24,
		HeightBehavior = 25,
		HorizontalAlignment = 26,
		LayoutDisplayOrder = 27,
		LayoutPolicy = 28,
		MaxWidthBehavior = 29,
		MaxHeightBehavior = 30,
		MinWidthBehavior = 31,
		MinHeightBehavior = 32,
		MovieStartTimeMs = 33,
		RadialPolyResolution = 34,
		RuntimeImageSource = 35,
		ScrollBehavior = 36,
		ScrollDirection = 37,
		ScrollEasingType = 38,
		ScrollPolicy = 39,
		SegmentSizeBehavior = 40,
		SegmentSpacingSizeBehavior = 41,
		StackDirection = 42,
		StrokeAlignment = 43,
		StrokeCapStyle = 44,
		StrokeJointStyle = 45,
		SegmentEasing = 46,
		SegmentProgressBehavior = 47,
		SvgScalingBehavior = 48,
		SliderMode = 49,
		TextureGroup = 50,
		TickBoxMode = 51,
		Sides = 53,
		SquashAxis = 54,
		VerticalAlignment = 55,
		WidthBehavior = 56
	};
}

namespace EBuildingBlocksLocalizationField
{
	enum Enum : int
	{
		EditBoxHelperString = 0,
		Text = 1,
		TooltipText = 2
	};
}

namespace EBuildingBlocksNumberField
{
	enum Enum : int
	{
		Alpha = 0,
		AnchorX = 1,
		AnchorY = 2,
		AnchorZ = 3,
		AutoScrollSpeed = 4,
		AutoScrollStartPause = 5,
		AutoScrollEndPause = 6,
		AutoScrollFadeSpeed = 7,
		BorderTopWidth = 8,
		BorderRightWidth = 9,
		BorderBottomWidth = 10,
		BorderLeftWidth = 11,
		BorderTopLeftRadius = 12,
		BorderTopRightRadius = 13,
		BorderBottomRightRadius = 14,
		BorderBottomLeftRadius = 15,
		CharsPerSecond = 16,
		ConicSlantFactor = 17,
		CornerRatio = 18,
		DissolveOpacity = 19,
		DustParticleDiameter = 20,
		DustParticleOffsetX = 21,
		DustParticleOffsetY = 22,
		DustParticleOffsetZ = 23,
		DustZoomFactor = 24,
		EntityContentOrientationX = 25,
		EntityContentOrientationY = 26,
		EntityContentOrientationZ = 27,
		EntityContentScaleLimitMin = 28,
		EntityContentScaleLimitMax = 29,
		EntityDirt = 30,
		EntityWear = 31,
		InterferenceAmount = 32,
		FillStrokeWidth = 33,
		FlexColumnSpacing = 34,
		FlexGrowProportion = 35,
		FlexRowSpacing = 36,
		FlexShrinkProportion = 37,
		FontSize = 38,
		GapAngle = 39,
		GeomEntityAnimationTime = 40,
		GhostPrimAlphaClamp = 41,
		GhostPrimAlphaFactor = 42,
		GhostPrimScaleFactor = 43,
		GlowAmount = 44,
		GridPackGutter = 45,
		HitDetectionOffset = 46,
		ImageColorPickerStepSizeX = 47,
		ImageColorPickerStepSizeY = 48,
		LayoutTransitionDelay = 49,
		LayoutTransitionDuration = 50,
		LetterSpacing = 51,
		LightBulbRadius = 52,
		LightIntensity = 53,
		LightFrustumAngle = 54,
		LightRadius = 55,
		LinearSliderMinValue = 56,
		LinearSliderMaxValue = 57,
		LineSpacing = 58,
		LocalCoordinateSpace = 59,
		MarginTop = 60,
		MarginRight = 61,
		MarginBottom = 62,
		MarginLeft = 63,
		MarginFront = 64,
		MarginBack = 65,
		MaxMeterClamp = 66,
		MaxProgressClamp = 67,
		MaxSizeX = 68,
		MaxSizeY = 69,
		MinMeterClamp = 70,
		MinProgressClamp = 71,
		MinSizeX = 72,
		MinSizeY = 73,
		NineSliceTop = 74,
		NineSliceRight = 75,
		NineSliceBottom = 76,
		NineSliceLeft = 77,
		NineSliceScale = 78,
		OrientationX = 79,
		OrientationY = 80,
		OrientationZ = 81,
		OrientationXOffset = 82,
		OrientationYOffset = 83,
		OrientationZOffset = 84,
		OverflowWidthFadeThreshold = 85,
		OverflowHeightFadeThreshold = 86,
		OverflowDepthFadeThreshold = 87,
		PaddingTop = 88,
		PaddingRight = 89,
		PaddingBottom = 90,
		PaddingLeft = 91,
		PaddingFront = 92,
		PaddingBack = 93,
		PosX = 94,
		PosY = 95,
		PosZ = 96,
		PosXOffset = 97,
		PosYOffset = 98,
		PosZOffset = 99,
		PrimitiveConstantScale = 100,
		PrimitiveInterferenceEffect = 101,
		ScaleX = 102,
		ScaleY = 103,
		ScaleZ = 104,
		SizeX = 105,
		SizeY = 106,
		SizeZ = 107,
		SliderStepSize = 108,
		TintStrength = 109,
		PivotX = 110,
		PivotY = 111,
		PivotZ = 112,
		RadialTransformMultiplier = 114,
		ScrollEasingTime = 115,
		ScrollPixelIncrement = 116,
		SegmentAngle = 117,
		SegmentSize = 118,
		SegmentSpacingSize = 119,
		SegmentXOffset = 120,
		SilhouetteWidth = 121,
		StackSpacing = 122,
		StartAngle = 123,
		StartDelayTime = 124,
		UStart = 125,
		VStart = 126,
		USize = 127,
		VSize = 128,
		StepAngle = 129,
		StepMidPoint = 130,
		StripWidth = 131,
		StrokeExtent = 132,
		StrokeWidth = 133,
		SvgContainPositionX = 134,
		SvgContainPositionY = 135,
		SvgPlayhead = 136,
		WindowCameraFOV = 137
	};
}

namespace EBuildingBlocksRotationField
{
	enum Enum : int
	{
		Orientation = 0,
		OrientationOffset = 1
	};
}

namespace EBuildingBlocksStringField
{
	enum Enum : int
	{
		ActorEntityDNAString = 0,
		ActorEntityIdleName = 1,
		ActorEntityFacialName = 2,
		CanvasReferenceRecord = 3,
		EditBoxConfirmTrigger = 4,
		EditBoxVariablePath = 5,
		EntityGeometryTag = 6,
		EntityLoadoutName0 = 7,
		EntityLoadoutName1 = 8,
		EntityLoadoutName2 = 9,
		EntityLoadoutName3 = 10,
		EntityMaterialPath = 11,
		EntityTintPalettePath = 12,
		FontStyleRecord = 13,
		GeneralEntityClassName = 14,
		GeomEntityAnimationPath = 15,
		GeomEntityGeometryPath = 16,
		ImageColorPickerAnchorXURL0 = 17,
		ImageColorPickerAnchorYURL0 = 18,
		ImageColorPickerOutputColorURL0 = 19,
		ImagePath = 20,
		InteractionsOnLeftClickTriggerURL0 = 21,
		InteractionsOnLeftClickTriggerURL1 = 22,
		LightImagePath = 23,
		MovieListContainerURL = 24,
		MovieListVariableURL = 25,
		MoviePath = 26,
		StyleReferenceRecord = 27,
		SvgPath = 28,
		ParticleEffectName = 29,
		PrimaryStateTag = 30,
		SecondaryStateTag = 31,
		TertiaryStateTag = 32,
		TextMaterial = 33,
		QuarternaryStateTag = 34,
		QuinaryStateTag = 35,
		SenaryStateTag = 36,
		StripMaterialPath = 37,
		URLOptional = 38,
		URLPostfix = 39,
		VehicleEntityClassName = 40,
		VehicleEntityLoadoutName = 41,
		PrimitiveMaterialPath = 42,
		ParamInput0 = 43,
		ParamInput1 = 44,
		ParamInput2 = 45,
		ParamInput3 = 46,
		ParamInput4 = 47,
		ParamInput5 = 48,
		ParamInput6 = 49,
		ParamInput7 = 50,
		ParamInput8 = 51,
		VariableInput0 = 52,
		VariableInput1 = 53,
		VariableInput2 = 54,
		VariableInput3 = 55,
		VariableInput4 = 56
	};
}

namespace EBuildingBlocksTransformField
{
	enum Enum : int
	{
		PositionOrientation = 0,
		PositionOrientationOffset = 1
	};
}

namespace EBuildingBlocksVectorField
{
	enum Enum : int
	{
		PositionOffset = 1,
		Anchor = 7
	};
}

namespace EBuildingBlocks_ActivationButtonAction
{
	enum Enum : int
	{
		Release = 0,
		Press = 1,
		DoubleClick = 2
	};
}

namespace EBuildingBlocks_AnimationDirection
{
	enum Enum : int
	{
		Normal = 0,
		Reverse = 1,
		Alternate = 2,
		AlternateReverse = 3
	};
}

namespace EBuildingBlocks_AnimationFillMode
{
	enum Enum : int
	{
		None = 0,
		Forwards = 1,
		Backwards = 2
	};
}

namespace EBuildingBlocks_AutoScalingMethod
{
	enum Enum : int
	{
		Stretch = 0,
		Contain = 1,
		Cover = 2
	};
}

namespace EBuildingBlocks_Axis
{
	enum Enum : uint32
	{
		None = 0,
		X = 1,
		Y = 2,
		Both = 3,
		UNDEFINED = 4
	};
}

namespace EBuildingBlocks_BooleanWriteMode
{
	enum Enum : int
	{
		Invert = 0,
		Set = 1,
		Clear = 2,
		COUNT = 3,
		UNDEFINED = 3
	};
}

namespace EBuildingBlocks_CanvasWidgetSizingMethod
{
	enum Enum : int
	{
		Size = 0
	};
}

namespace EBuildingBlocks_CaseModifierType
{
	enum Enum : int;
}

namespace EBuildingBlocks_CullingLevel
{
	enum Enum : int
	{
		None = 0,
		Content = 1,
		Node = 2
	};
}

namespace EBuildingBlocks_CurvatureAxis
{
	enum Enum : int
	{
		None = 0,
		X = 1,
		Y = 2
	};
}

namespace EBuildingBlocks_DraggablePolicyType
{
	enum Enum : int
	{
		None = 0,
		DropTargetItem = 1
	};
}

namespace EBuildingBlocks_DropTargetPolicyType
{
	enum Enum : int
	{
		None = 0,
		DropTarget = 1
	};
}

namespace EBuildingBlocks_DustParticleMovementRestriction
{
	enum Enum : int
	{
		None = 0,
		ZoomExclusive = 1,
		TranslationExclusive = 2
	};
}

namespace EBuildingBlocks_FlexAxisJustification
{
	enum Enum : int
	{
		Start = 0,
		End = 1,
		Center = 2,
		SpaceBetween = 3,
		SpaceAround = 4,
		SpaceEvenly = 5
	};
}

namespace EBuildingBlocks_FlexDirection
{
	enum Enum : int
	{
		Row = 0,
		RowReverse = 1,
		Column = 2,
		ColumnReverse = 3
	};
}

namespace EBuildingBlocks_FlexItemAlignment
{
	enum Enum : int
	{
		Start = 0,
		End = 1,
		Center = 2,
		Stretch = 3
	};
}

namespace EBuildingBlocks_FlexWrap
{
	enum Enum : int
	{
		Wrap = 0,
		WrapReverse = 1,
		NoWrap = 2,
		NoWrapInfinite = 3
	};
}

namespace EBuildingBlocks_GridPackDirection
{
	enum Enum : int
	{
		DeriveFromLayout = 0,
		Horizontal = 1,
		Vertical = 2,
		Depth = 3
	};
}

namespace EBuildingBlocks_ImageScalingMethod
{
	enum Enum : uint32
	{
		Stretch = 0,
		Contain = 1,
		Cover = 2,
		UNDEFINED = 3
	};
}

namespace EBuildingBlocks_JumpTerm
{
	enum Enum : int
	{
		JumpStart = 0,
		JumpEnd = 1,
		JumpNone = 2,
		JumpBoth = 3,
		Start = 4,
		End = 5
	};
}

namespace EBuildingBlocks_LayoutPolicyType
{
	enum Enum : int
	{
		None = 0,
		Flex = 1,
		GridPack = 2,
		Spacer = 3,
		Stack = 4
	};
}

namespace EBuildingBlocks_LineScaleStyle
{
	enum Enum : int
	{
		Uniform = 0,
		VeryEasy = 1,
		Easy = 2,
		Medium = 3,
		Hard = 4,
		VeryHard = 5
	};
}

namespace EBuildingBlocks_ListNavigationType
{
	enum Enum : int
	{
		None = 0,
		PrimaryTab = 1,
		SecondaryTab = 2
	};
}

namespace EBuildingBlocks_NavigationType
{
	enum Enum : int
	{
		None = 0,
		Create = 1,
		CreateAll = 2,
		Open = 3,
		Close = 4,
		Queue = 5,
		Relinquish = 6,
		Destroy = 7,
		ClearAll = 8,
		RetrieveData = 9,
		UpdateFlags = 10
	};
}

namespace EBuildingBlocks_OverflowBehavior
{
	enum Enum : int
	{
		None = 0,
		Fade = 1,
		Clip = 2,
		ClipFade = 3
	};
}

namespace EBuildingBlocks_PaintDrawCommands
{
	enum Enum : uint8;
}

namespace EBuildingBlocks_PaintLineSettings
{
	enum ELineCap : uint8
	{
		LineCap_Round = 0,
		LineCap_None = 1,
		LineCap_Square = 2,
		LineCap_Triangle = 3
	};

	enum ELineJoins : uint8
	{
		LineJoin_Round = 0,
		LineJoin_Bevel = 1,
		LineJoin_Miter = 2
	};
}

namespace EBuildingBlocks_PaintObjectSubordering
{
	enum Enum : int
	{
		Ahead = 0,
		Beside = 1,
		Behind = 2
	};
}

namespace EBuildingBlocks_RendererType
{
	enum Enum : int
	{
		None = 0,
		Flash = 1,
		Entity = 2,
		Paint = 3,
		Primitive = 4,
		ForceFlash = 5
	};
}

namespace EBuildingBlocks_SVGScalingBehavior
{
	enum Enum : int
	{
		StretchX = 2,
		StretchY = 3,
		StretchXY = 4
	};
}

namespace EBuildingBlocks_ScrollBehavior
{
	enum Enum : uint8
	{
		None = 0,
		Scroll = 1
	};
}

namespace EBuildingBlocks_ScrollPolicyType
{
	enum Enum : int
	{
		None = 0,
		UnidirectionalScroller = 1
	};
}

namespace EBuildingBlocks_SegmentProgressBehavior
{
	enum Enum : int
	{
		Visibility = 2,
		ThicknessIn = 3,
		ThicknessInAlpha = 4,
		ThicknessOut = 5,
		ThicknessOutAlpha = 6
	};
}

namespace EBuildingBlocks_SizeBehavior
{
	enum Enum : int
	{
		Fixed = 0,
		Auto = 1,
		PercentOfX = 2,
		PercentOfY = 3,
		PercentOfZ = 4
	};
}

namespace EBuildingBlocks_SliderMode
{
	enum Enum : int
	{
		HorizontalBar = 0,
		VerticalBar = 1,
		HorizontalMarker = 2,
		VerticalMarker = 3,
		COUNT = 4
	};
}

namespace EBuildingBlocks_StackDirection
{
	enum Enum : int
	{
		DeriveFromLayout = 0,
		Horizontal = 1,
		Vertical = 2,
		Depth = 3
	};
}

namespace EBuildingBlocks_StrokeAlignment
{
	enum Enum : int
	{
		Center = 0,
		Inside = 1,
		Outside = 2
	};
}

namespace EBuildingBlocks_StrokeCapStyle
{
	enum Enum : int
	{
		Butt = 0,
		Round = 1,
		Square = 2
	};
}

namespace EBuildingBlocks_StrokeJointStyle
{
	enum Enum : int
	{
		Round = 0,
		Bevel = 1,
		Miter = 2
	};
}

namespace EBuildingBlocks_TextAlignment
{
	enum Enum : uint32
	{
		Left = 0,
		Center = 1,
		Right = 2,
		Justify = 3,
		UNDEFINED = 4
	};
}

namespace EBuildingBlocks_TextFieldWidgetStylePreset
{
	enum Enum : int
	{
		Title1 = 0,
		Title2 = 1,
		Title3 = 2,
		Title4 = 3,
		Title5 = 4,
		Heading1 = 5,
		Heading2 = 6,
		Heading3 = 7,
		Heading4 = 8,
		Heading5 = 9,
		Heading6 = 10
	};
}

namespace EBuildingBlocks_UnidirectionalAutoScrollBehavior
{
	enum Enum : int
	{
		LeftToRight_Always = 0,
		LeftToRight_IfLong = 1,
		RightToLeft_Always = 2,
		RightToLeft_IfLong = 3,
		Bounce = 4,
		COUNT = 5,
		UNDEFINED = 5
	};
}

namespace EBuildingBlocks_UnidirectionalScrollDirection
{
	enum Enum : int
	{
		DeriveFromLayout = 0,
		Horizontal = 1,
		Vertical = 2,
		Depth = 3
	};
}

namespace EBuildingBlocks_VerticalTextAlignment
{
	enum Enum : uint8
	{
		Top = 0,
		Center = 1,
		Bottom = 2,
		UNDEFINED = 3
	};
}

namespace DebugGuiUser
{
	struct IBuildingBlocksHostMonitor
	{
		virtual bool Register() = 0;
		virtual bool Update() = 0;
		virtual void AddHost(IEntityPtr hostPtr) = 0;
		virtual void RemoveHost(IEntityPtr hostPtr) = 0;
		virtual void SceneNodeRemoved(IEntityPtr hostPtr, IDebugGUI_BuildingBlocksSceneNode* pSceneNode) = 0;
	};

	struct SBuildingBlocks_AddParamsOptions
	{
		bool m_useLocalSpace = false;
	};

	struct SBuildingBlocks_BindingsListenerInfo
	{
		CryStackStringT<char, 512> m_title;
		CryStackStringT<char, 512> m_valueName;
		CryStackStringT<char, 512> m_tooltip;
		Color_tpl<float> m_col;
		IDebugGUI_BuildingBlocksSceneNode* m_pSceneNode = nullptr;
		bool m_hasListeners = false;
	};

	struct SBuildingBlocks_FieldModifierInfo
	{
		CryStringT<char> m_data;
		Color_tpl<uint8> m_color;
	};

	struct SInputEventObject_Info
	{
		CryStackStringT<char, 512> m_type;
		CryStackStringT<char, 512> m_name;
		bool m_hasChildren = false;
	};

	struct SPaint_Info
	{
		CryStackStringT<char, 512> m_type;
		CryStackStringT<char, 512> m_description;
	};

	struct SPickableObject_Info
	{
		CryStackStringT<char, 512> m_type;
		CryStackStringT<char, 512> m_name;
		bool m_isOver = false;
		bool m_is3D = false;
		bool m_hasChildren3D = false;
		bool m_hasChildren2D = false;
	};
}

struct IBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~IBuildingBlocks_PreviewSceneBaseDef() = default;
	virtual ERootRenderToTextureOwnerID GetRootRenderToTextureOwnerID() const = 0;
	virtual struct IBuildingBlocksPreviewScene* CreatePreviewScene(uint32 id, struct IBuildingBlocksRenderToTextureOwner* pRttOwner) const = 0;
	virtual bool UsesMeters() const = 0;
};

struct SBuildingBlocksPreviewSceneID
{
	const IBuildingBlocks_PreviewSceneBaseDef* m_rPreviewSceneDef = nullptr;
	struct IBuildingBlocksRenderToTextureOwner* const m_pRttOwner = nullptr;
};

struct SBuildingBlocks_BoxData
{
	float m_top = 0.0f;
	float m_right = 0.0f;
	float m_bottom = 0.0f;
	float m_left = 0.0f;
	float m_front = 0.0f;
	float m_back = 0.0f;
};

struct SBuildingBlocks_CalculatedBorderData
{
	float m_TlOuterRadiusX = 0.0f;
	float m_TlOuterRadiusY = 0.0f;
	float m_TrOuterRadiusX = 0.0f;
	float m_TrOuterRadiusY = 0.0f;
	float m_BrOuterRadiusX = 0.0f;
	float m_BrOuterRadiusY = 0.0f;
	float m_BlOuterRadiusX = 0.0f;
	float m_BlOuterRadiusY = 0.0f;
	float m_TW = 0.0f;
	float m_RW = 0.0f;
	float m_BW = 0.0f;
	float m_LW = 0.0f;
};

struct SBuildingBlocks_FieldStyleData
{
	const SBuildingBlocks_FieldTransitionBaseDef* m_pTransition = nullptr;
	const SBuildingBlocks_FieldModifierBaseDef* m_pModifier = nullptr;
	uint16 m_transitionPriority = 0;
	uint16 m_modifierPriority = 0;
};

struct SBuildingBlocks_StyleEntryElement
{
	const SBuildingBlocks_StyleEntryDef* m_pEntryDef = nullptr;
	uint16 m_conditionPriority = 0;
	bool m_hasDependencies = false;
};

struct SBuildingBlocks_ViewMetrics
{
	float m_assetWidth = 0.0f;
	float m_assetHeight = 0.0f;
	float m_screenScale = 1.0f;
};

struct SBuildingBlocks_VirtualScrollPosition
{
	uint64 m_index = 0;
	float m_offset = 0.0f;
};

struct SStaticFieldUpdaterSettings
{
	SStaticFieldUpdaterSettings() = default;
	SStaticFieldUpdaterSettings(
		int memberOffset,
		uint64 recursiveDirtyFlags,
		uint64 localDirtyFlags,
		uint16 processPreparePhaseFlags,
		uint8 postUpdateFuncId,
		uint16 postUpdateCommandFlags,
		uint8 preTransformFlags,
		int policyType = -1)
		: m_memberOffset(memberOffset)
		, m_recursiveDirtyFlags(recursiveDirtyFlags)
		, m_localDirtyFlags(localDirtyFlags)
		, m_processPreparePhaseFlags(processPreparePhaseFlags)
		, m_postUpdateFuncId(postUpdateFuncId)
		, m_postUpdateCommandFlags(postUpdateCommandFlags)
		, m_preTransformFlags(preTransformFlags)
		, m_policyType(policyType)
	{
	}

	SStaticFieldUpdaterSettings(const SStaticFieldUpdaterSettings&) = default;
	SStaticFieldUpdaterSettings& operator=(const SStaticFieldUpdaterSettings&) = default;
	SStaticFieldUpdaterSettings& operator=(SStaticFieldUpdaterSettings&& rOther)
	{
		CRY_ASSERT_MESSAGE(!IsValid(), "[BuildingBlocks] %s : Field updater setting already assigned", "SStaticFieldUpdaterSettings::operator =");
		m_memberOffset = rOther.m_memberOffset;
		m_recursiveDirtyFlags = rOther.m_recursiveDirtyFlags;
		m_localDirtyFlags = rOther.m_localDirtyFlags;
		m_processPreparePhaseFlags = rOther.m_processPreparePhaseFlags;
		m_postUpdateFuncId = rOther.m_postUpdateFuncId;
		m_postUpdateCommandFlags = rOther.m_postUpdateCommandFlags;
		m_preTransformFlags = rOther.m_preTransformFlags;
		m_policyType = rOther.m_policyType;
		return *this;
	}

	bool IsValid() const
	{
		return m_memberOffset != -1 || m_policyType != -1;
	}

	int m_memberOffset = -1;
	uint64 m_recursiveDirtyFlags = 0;
	uint64 m_localDirtyFlags = 0;
	uint16 m_processPreparePhaseFlags = 0;
	uint8 m_postUpdateFuncId = 0;
	uint16 m_postUpdateCommandFlags = 0;
	uint8 m_preTransformFlags = 0;
	int m_policyType = -1;
};

struct SPaintObjectCreationParams
{
	SPaintObjectCreationParams() = default;
	SPaintObjectCreationParams(
		const char* objectName,
		const SBuildingBlocks_SceneOrderingProfileKey* rSceneOrderKey,
		const struct IBuildingBlocksPreviewScene* rScene,
		float sortValue,
		bool sortViaPivot,
		bool isUnique,
		uint8 subSorting,
		uint32 groupId)
		: m_objectName(objectName)
		, m_rSceneOrderKey(rSceneOrderKey)
		, m_rScene(rScene)
		, m_sortValue(sortValue)
		, m_sortViaPivot(sortViaPivot)
		, m_isUnique(isUnique)
		, m_subSorting(subSorting)
		, m_groupId(groupId)
	{
	}

	const char* m_objectName = nullptr;
	const SBuildingBlocks_SceneOrderingProfileKey* m_rSceneOrderKey = nullptr;
	const struct IBuildingBlocksPreviewScene* m_rScene = nullptr;
	float m_sortValue = 0.0f;
	bool m_sortViaPivot = false;
	bool m_isUnique = false;
	uint8 m_subSorting = 0;
	uint32 m_groupId = 0;
};

struct IBuildingBlocksAnimationUpdater
{
	virtual ~IBuildingBlocksAnimationUpdater() = default;
	virtual void SetTransition(
		float duration,
		float delay,
		bool timescaleIndependent,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) = 0;
	virtual void ResetAnimation() = 0;
	virtual void ResetAnimation(const CTimeValue& rStartTime) = 0;
	virtual void ResetAnimationImpl(const CTimeValue& rStartTime) = 0;
	virtual void InitializeTransition() = 0;
	virtual void ClearTransition() = 0;
	virtual void ClearAnimation() = 0;
	virtual bool IncrementValue() = 0;
	virtual bool HasAnimationUID(uint32 uid) const = 0;
	virtual CTimeValue GetAnimationStartTime() const = 0;
	virtual void SetAnimationStartTime(const CTimeValue& rStartTime) = 0;
	virtual void RestoreAnimationFillValue() = 0;
};

struct IBuildingBlocksAudioService : public IComponent
{
};

struct IBuildingBlocksTooltipEnvironment
{
	virtual const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& GetTooltipDefaultCanvas() const = 0;
	virtual void UpdateTooltipLabel(const CLocString& rLabel) = 0;
	virtual void UpdateTooltipPos(Vec2_tpl<float>& rPos) = 0;
	virtual void InstantiateTooltip(
		const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& rCanvasDef,
		const CLocString& rLabel,
		bool isExternal,
		const CBindingsURL& rNamespaceURL) = 0;
	virtual void TerminateTooltip() = 0;
	virtual int GetTooltipCount() const = 0;
	virtual void QueueExternalTooltip(SQueuedExternalTooltip* pTooltip) = 0;
	virtual void RequestCloseExternalTooltip() = 0;
};

struct IBuildingBlocksContextMenuEnvironment
{
	virtual void TerminateContextMenu() = 0;
	virtual bool IsContextMenuOpen() const = 0;
	virtual void OpenQueuedContextMenu(const Vec2_tpl<float>& rPos) = 0;
	virtual void QueueContextMenu(
		const SBuildingBlocks_ContextMenuPolicyDef& rDef,
		const CBindingsURL& rNamespaceURL,
		TComponentPtr<IEntityComponentUIBindingsConsumer> pBindingsConsumer,
		IEntityPtr userPtr,
		Vec3_tpl<double> worldPos) = 0;
	virtual void QueueCloseContextMenu() = 0;
	virtual void QueueExternalContextMenu(SQueuedExternalContextMenu* pMenu) = 0;
	virtual void SetCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox) = 0;
	virtual void ClearCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox) = 0;
	virtual bool ShouldClickCloseContextMenu() const = 0;
	virtual void UpdateContextMenuPos() = 0;
	virtual TComponentPtr<IEntityComponentUIBindingsConsumer> GetBindingsConsumerPtr() const = 0;
};

struct IBuildingBlocksHighlightEnvironment
{
	virtual CBuildingBlocks_SceneNode* GetHighlightNode(EBuildingBlocks_RendererType::Enum rendererType) = 0;
	virtual void SetupHighlightDef(const char* szDef) = 0;
	virtual void SetInitialCalloutNode(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void ResetInitialCalloutNode(CBuildingBlocks_SceneNode* pNode) = 0;
};

struct IBuildingBlocksVirtualKeyboardEnvironment
{
	virtual bool DisplayVirtualKeyboard(
		uint32 flags,
		const wchar_t* szTitle,
		const wchar_t* szInitialText,
		int maxCharacters,
		IVirtualKeyboardEvents* pListener) = 0;
	virtual bool IsVirtualKeyboardRunning() const = 0;
	virtual bool CancelVirtualKeyboard(IVirtualKeyboardEvents* pListener) = 0;
};

struct IBuildingBlocksCanvasEnvironment
{
	enum EDeferredInstantationFeatures : int
	{
		Enabled = 0,
		EnabledOnVehicles = 2,
		EnabledOnTag = 3,
		EnabledOnAllVehicles = 4
	};

	enum EStatus : int
	{
		Constructing = 0,
		Reloading = 2,
		Destructing = 3
	};

	virtual ~IBuildingBlocksCanvasEnvironment() = default;
	virtual IEntityComponentUIBindingsConsumer* GetBindingsConsumer() const = 0;
	virtual IUIAudioComponent* GetAudioService() const = 0;
	virtual IEntityComponentUIEntityService* GetEntityService() const = 0;
	virtual IBuildingBlocksFlashService* GetFlashService() const = 0;
	virtual IBuildingBlocksPreviewSceneService* GetPreviewSceneService() const = 0;
	virtual IEntityComponentUIPrimitiveRenderNode* GetPrimitiveService() const = 0;
	virtual IEntityComponentUIPaintRenderNode* GetPaintService() const = 0;
	virtual IEntityComponentUIRenderToTexture* GetRenderToTextureService() const = 0;
	virtual struct IBuildingBlocksRenderToTextureOwner* GetRootRenderToTextureOwner(ERootRenderToTextureOwnerID ownerId) const = 0;
	virtual IBindingsVariableService* GetVariableService() const = 0;
	virtual IBuildingBlocksJobManager* GetJobManager() const = 0;
	virtual IBuildingBlocksCardManager* GetCardManager() const = 0;
	virtual const SBuildingBlocks_CanvasDef* GetCanvasDef() const = 0;
	virtual const SBuildingBlocks_StyleDef* GetStyleDef() const = 0;
	virtual const CryGUID GetStyleDefGUID() const = 0;
	virtual EStatus GetCanvasStatus() const = 0;
	virtual IBuildingBlocksCanvasEnvironment* GetRootEnvironment() const = 0;
	virtual IBuildingBlocksCanvasEnvironment* GetParentEnvironment() const = 0;
	virtual IBuildingBlocksTooltipEnvironment* GetTooltipEnvironment() const = 0;
	virtual IBuildingBlocksContextMenuEnvironment* GetContextMenuEnvironment() const = 0;
	virtual IBuildingBlocksHighlightEnvironment* GetHighlightEnvironment() const = 0;
	virtual IBuildingBlocksVirtualKeyboardEnvironment* GetVirtualKeyboardEnvironment() const = 0;
	virtual IPickableStorageNotifier* GetPickableStorageNotifier() const = 0;
	virtual const std::vector<SBuildingBlocks_StyleEntryElement>& GetStyleEntryElements() const = 0;
	virtual const DataCoreArray<SBuildingBlocks_StyleEntryDef>* GetEmbeddedStyles() const = 0;
	virtual const SBuildingBlocks_DefaultStylesDef* GetDefaultStyles() const = 0;
	virtual const DataCoreArray<SBuildingBlocks_BrandStylesDef>* GetBrandStyles() const = 0;
	virtual CBuildingBlocks_SceneNode* GetRootNode() const = 0;
	virtual CBuildingBlocks_SceneNode* GetOverlayNode() const = 0;
	virtual IBindingsVariableService* ObtainVariableService() = 0;
	virtual CBuildingBlocks_SceneNode* CreateNode(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		CBuildingBlocks_SceneNode* pParentNode,
		const CBindingsURL& rNamespaceURL,
		EDeferredInstantationFeatures deferredFeatures) = 0;
	virtual void DestroyNode(CBuildingBlocks_SceneNode*& rpNode) = 0;
	virtual void AddRecordObserver(const CryStringT<char>& rRecordName) = 0;
	virtual void RemoveRecordObserver(const CryStringT<char>& rRecordName) = 0;
	virtual void AddNodeToFocusChain(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void RemoveNodeFromFocusChain(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual bool IsNodeCachingEnabled() const = 0;
	virtual bool AddNodeToCache(CBuildingBlocks_SceneNode*& rpNode) = 0;
	virtual bool RemoveNodeFromCache(
		const SBuildingBlocks_WidgetBaseDef* pDef,
		IBuildingBlocksCanvasEnvironment* pEnvironment,
		CBuildingBlocks_SceneNode* pParentNode,
		const CBindingsURL& rNamespaceURL,
		CBuildingBlocks_SceneNode*& rpOUT_node) = 0;
	virtual bool IsSceneNodeRegistered(CBuildingBlocks_SceneNode* pNode) const = 0;
	virtual void RegisterSceneNode(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void UnregisterSceneNode(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void RegisterStyleTagUpdate(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void RegisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void UnregisterForProcess(ESceneNodeProcessPhaseId phaseId, CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void IncrementFocus(bool bForward) = 0;
	virtual void SetFocus(CBuildingBlocks_SceneNode* pNode) = 0;
	virtual void ProcessVariableTokens(CryStackStringT<char, 512>& rString) const = 0;
	virtual void RequestCursorUpdate() = 0;
	virtual const Vec2_tpl<float>& GetCachedCursorPos() const = 0;
	virtual float GetHostAspectRatio() const = 0;
	virtual int GetOverrideParentLayer() const = 0;
	virtual int GetDefaultRTTOID() const = 0;
	virtual IEntityPtr GetHostPtr() const = 0;
	virtual IEntityPtr GetUserPtr() const = 0;
	virtual EEntityProfilingHandle GetHostProfileHandle() const = 0;
	virtual const CBindingsURL& GetExclusiveSelectionURL() const = 0;
	virtual ECanvasInstantiationMode GetCanvasInstantiationMode() const = 0;
	virtual void DebugGUI_RendererActivated() = 0;
	virtual void DebugGUI_RendererDeactivated() = 0;
};

struct IBuildingBlocksDraggablePolicy
{
	virtual Vec3_tpl<float> GetDragPosition() const = 0;
	virtual bool GetIsDragging() const = 0;
	virtual void HandleButtonDown(const Vec3_tpl<float>& rPos, IEntityPtr userPtr) = 0;
	virtual void HandleCursorMove(const Vec3_tpl<float>& rPos, IEntityPtr userPtr) = 0;
	virtual void HandleButtonUp(const Vec3_tpl<float>& rPos, IEntityPtr userPtr) = 0;
	virtual void HandleClearCursor(IEntityPtr userPtr) = 0;
};

struct IBuildingBlocksEntityService : public IComponent
{
};

struct IBuildingBlocksLayoutPolicy
{
	virtual void ProcessLayout(uint8 autoSizeComputePass) = 0;
	virtual void SetRequiresSort(bool bRequiresSort) = 0;
	virtual AABB_tpl<float> GetTotalBounds() const = 0;
	virtual EBuildingBlocks_UnidirectionalScrollDirection::Enum GetImpliedScrollDirection() const = 0;
	virtual uint16 GetStampOrderIndex() const = 0;
	virtual void CreateDragStamp(const SBuildingBlocks_WidgetBaseDef* pDef, const CBindingsURL& rNamespaceURL) = 0;
	virtual void MoveDragStamp(const Vec3_tpl<float>& rPos) = 0;
	virtual void RemoveDragStamp() = 0;
	virtual SBuildingBlocks_VirtualScrollPosition CalculateVirtualScrollPosition(const Vec3_tpl<float>& rPos) const = 0;
	virtual uint64 CalculateVisualElementCount() const = 0;
};

struct IBuildingBlocksMoviePlayer
{
	virtual void OnPlayerActivate() = 0;
	virtual void OnPlayerDeactivate() = 0;
	virtual void UpdatePath() = 0;
	virtual void UpdatePlaying() = 0;
	virtual void UpdateTime() = 0;
	virtual void StartVideo(float startTime) = 0;
	virtual void PauseVideo() = 0;
	virtual void ResumeVideo() = 0;
	virtual void StopVideo() = 0;
	virtual void ResizeVideo(int width, int height) = 0;
};

struct IBuildingBlocksPaintService : public IComponent
{
};

struct IBuildingBlocksRenderToTextureOwner
{
	virtual ~IBuildingBlocksRenderToTextureOwner() = default;
	virtual void AddRenderNode(IRenderNode* pRenderNode, const _smart_ptr<IMaterial>& pMaterial, bool bPrimary) = 0;
	virtual void RemoveRenderNode(IRenderNode* pRenderNode, bool bPrimary) = 0;
	virtual void UpdateMaterial(IRenderNode* pRenderNode, const _smart_ptr<IMaterial>& pMaterial) = 0;
	virtual const CCamera* GetRenderCamera() const = 0;
	virtual float GetRenderAspectRatio() const = 0;
	virtual bool IsHolographic() const = 0;
	virtual bool InheritHostTransform() const = 0;
	virtual void AddLight(IRenderToTextureObject* pLight) = 0;
	virtual void RemoveLight(IRenderToTextureObject* pLight) = 0;
	virtual IPickableObject* QueryOrCreatePickableObject() = 0;
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const = 0;
	virtual const char* DebugGUI_GetRTTOName() const = 0;
};

struct IBuildingBlocksPreviewScene
{
	enum EAttachType : int
	{
		Parent = 1,
		Root = 2,
		FullHierarchy = 4
	};

	enum ERootEffect : int
	{
		Scale = 0,
		Absolute = 1,
		AbsoluteNoScalable = 2
	};

	virtual ~IBuildingBlocksPreviewScene() = default;
	virtual void SetSceneTransform(QuatTS_tpl<double> transform) = 0;
	virtual uint32 GetSlotId() const = 0;
	virtual IBuildingBlocksRenderToTextureOwner* GetRenderToTextureOwner() const = 0;
	virtual IPickableObject* GetPickableObject() const = 0;
	virtual QuatTS_tpl<double> GetSceneTransform() const = 0;
	virtual ERootEffect GetRootEffectType() const = 0;
	virtual ERenderLayer GetRenderLayer() const = 0;
	virtual bool IsAttachedToParent() const = 0;
	virtual bool IsRenderToTexture() const = 0;
	virtual bool UsesMeters() const = 0;
};

struct IBuildingBlocksPrimitiveService : public IComponent
{
};

struct IBuildingBlocksRenderToTextureService : public IComponent
{
	ILegacyEventSystem m_legacyEventSystem;
};

struct IBuildingBlocksRenderer
{
	enum EDebugFlags : uint8
	{
		eBounds = 1,
		ePivot = 2,
		eAnchor = 4,
		e9Slice = 8,
		eLightOrientation = 16,
		eLightRadius = 32,
		eLightBulb = 64
	};

	virtual ~IBuildingBlocksRenderer() = default;
	virtual void Register() = 0;
	virtual void Unregister() = 0;
	virtual void Activate(IBuildingBlocksPreviewScene* pScene) = 0;
	virtual void Deactivate() = 0;
	virtual void PrepareUpdate() = 0;
	virtual void Update() = 0;
	virtual bool OptimizedBaseResize(const Vec3_tpl<float>& rPrevSize, const Vec3_tpl<float>& rNewSize) = 0;
	virtual const char* DebugGUI_GetName() const = 0;
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) const = 0;
	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const = 0;
	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() const = 0;
	virtual uint32 GetType() const = 0;
};

struct IBuildingBlocksSVGUpdateListener : public SCIGListener<IBuildingBlocksSVGUpdateListener>
{
	virtual ~IBuildingBlocksSVGUpdateListener() override = default;
	virtual void OnSVGUpdateEvent() = 0;
};

struct IBuildingBlocksScrollBarComponent
{
	virtual void RegisterScrollBarListener(struct IBuildingBlocksScrollBarListener* pListener) = 0;
	virtual void UnregisterScrollBarListener(struct IBuildingBlocksScrollBarListener* pListener) = 0;
	virtual void UpdateWindowSize(float windowSize) = 0;
	virtual void UpdateWindowPosition(float windowPosition) = 0;
	virtual void NotifyScrollChange(IEntityPtr userPtr, float delta) = 0;
};

struct IBuildingBlocksScrollBarListener
{
	virtual void UnregisterScrollBar(IBuildingBlocksScrollBarComponent* pScrollBar) = 0;
	virtual void SetScrollPosition(float scrollPosition) = 0;
	virtual void IncrementScrollPosition(int increment) = 0;
	virtual void UpdateSize() = 0;
};

struct IBuildingBlocksScrollPolicy
{
	virtual void OnLayoutUpdated() = 0;
	virtual void ScrollToElementIndex(uint16 index) = 0;
	virtual void ScrollByIncrement(Vec3_tpl<int> increment, bool bWrap) = 0;
	virtual void UpdateScrollIndex() = 0;
	virtual void HandleMouseWheel(float wheelDelta, IEntityPtr userPtr) = 0;
	virtual void RegisterScrollBar(IBuildingBlocksScrollBarComponent* pScrollBar) = 0;
	virtual uint64 GetVirtualIndex() const = 0;
	virtual Vec3_tpl<float> GetAbsoluteOffsets() const = 0;
	virtual Vec3_tpl<float> GetOffsets() const = 0;
	virtual float GetAlphaOverride() const = 0;
	virtual bool GetMouseWheelSelection() const = 0;
	virtual bool IsThrottled() const = 0;
	virtual void SetThrottleTime() = 0;
};

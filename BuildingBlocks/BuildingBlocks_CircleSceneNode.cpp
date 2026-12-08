#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CircleSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_CircleFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_CirclePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_CirclePrimitiveRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_CircleSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CircleSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CircleSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CircleSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_CircleSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CircleSceneNode::s_kColorFieldUpdaterSettings[27];

class _CBuildingBlocks_CircleSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CircleSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();

		static SDataCoreEnumValue segmentProgressBehaviorValues[] =
		{
			{ "Clip", EBuildingBlocks_SegmentProgressBehavior::Clip },
			{ "Alpha", EBuildingBlocks_SegmentProgressBehavior::Alpha },
			{ "Visibility", EBuildingBlocks_SegmentProgressBehavior::Visibility },
			{ "ThicknessIn", EBuildingBlocks_SegmentProgressBehavior::ThicknessIn },
			{ "ThicknessInAlpha", EBuildingBlocks_SegmentProgressBehavior::ThicknessInAlpha },
			{ "ThicknessOut", EBuildingBlocks_SegmentProgressBehavior::ThicknessOut },
			{ "ThicknessOutAlpha", EBuildingBlocks_SegmentProgressBehavior::ThicknessOutAlpha },
			{ "UNDEFINED", EBuildingBlocks_SegmentProgressBehavior::COUNT }
		};
		pDC->RegisterEnum("BB_SegmentProgressBehavior", segmentProgressBehaviorValues, 8u);

		static SRecordCreator<SBuildingBlocks_WidgetCircleDef> circleCreator;
		static SDataCoreFieldDesc circleDefs[] =
		{
			SDataCoreFieldDesc::Create<uint8>("segments", offsetof(SBuildingBlocks_WidgetCircleDef, m_segments)),
			SDataCoreFieldDesc::Create<float>("gapAngle", offsetof(SBuildingBlocks_WidgetCircleDef, m_gapAngle)),
			SDataCoreFieldDesc::Create<bool>("parallelGaps", offsetof(SBuildingBlocks_WidgetCircleDef, m_parallelGaps)),
			SDataCoreFieldDesc::Create<float>("startAngle", offsetof(SBuildingBlocks_WidgetCircleDef, m_startAngle)),
			SDataCoreFieldDesc::Create<float>("progress", offsetof(SBuildingBlocks_WidgetCircleDef, m_progress)),
			SDataCoreFieldDesc::Create<float>("minProgressClamp", offsetof(SBuildingBlocks_WidgetCircleDef, m_minProgressClamp)),
			SDataCoreFieldDesc::Create<float>("maxProgressClamp", offsetof(SBuildingBlocks_WidgetCircleDef, m_maxProgressClamp)),
			SDataCoreFieldDesc::Create<float>("minMeterClamp", offsetof(SBuildingBlocks_WidgetCircleDef, m_minMeterClamp)),
			SDataCoreFieldDesc::Create<float>("maxMeterClamp", offsetof(SBuildingBlocks_WidgetCircleDef, m_maxMeterClamp)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_SegmentProgressBehavior::Enum>("segmentProgressBehavior", offsetof(SBuildingBlocks_WidgetCircleDef, m_segmentProgressBehavior)),
			SDataCoreFieldDesc::Create<UIAnimation::EEaseType>("segmentEasing", offsetof(SBuildingBlocks_WidgetCircleDef, m_segmentEasing)),
			SDataCoreFieldDesc::Create<bool>("flip", offsetof(SBuildingBlocks_WidgetCircleDef, m_flip)),
			SDataCoreFieldDesc::Create<bool>("fillStroke", offsetof(SBuildingBlocks_WidgetCircleDef, m_fillStroke)),
			SDataCoreFieldDesc::Create<float>("fillStrokeWidth", offsetof(SBuildingBlocks_WidgetCircleDef, m_fillStrokeWidth)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("startAngleWidget", offsetof(SBuildingBlocks_WidgetCircleDef, m_startAngleWidget)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("progressAngleWidget", offsetof(SBuildingBlocks_WidgetCircleDef, m_progressAngleWidget)),
			SDataCoreFieldDesc::Create<bool>("rotateStartAngleWidget", offsetof(SBuildingBlocks_WidgetCircleDef, m_rotateStartAngleWidget)),
			SDataCoreFieldDesc::Create<bool>("pivotStartAngleWidget", offsetof(SBuildingBlocks_WidgetCircleDef, m_pivotStartAngleWidget)),
			SDataCoreFieldDesc::Create<bool>("radialUV", offsetof(SBuildingBlocks_WidgetCircleDef, m_radialUV)),
			SDataCoreFieldDesc::Create<bool>("rotateProgressAngleWidget", offsetof(SBuildingBlocks_WidgetCircleDef, m_rotateProgressAngleWidget)),
			SDataCoreFieldDesc::Create<bool>("pivotProgressAngleWidget", offsetof(SBuildingBlocks_WidgetCircleDef, m_pivotProgressAngleWidget)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetCircleDef::TypeName(),
			&circleCreator,
			circleDefs,
			21u,
			SBuildingBlocks_WidgetShapeDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetCircleDef));
	}
};

static _CBuildingBlocks_CircleSceneNode_AutoRegister s___CBuildingBlocks_CircleSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetCircleDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CircleSceneNode(*this, rEnvironment, rNamespaceURL);
}

void SBuildingBlocks_WidgetCircleDef::ClearCloneTarget()
{
	SBuildingBlocks_WidgetShapeDef::ClearCloneTarget();
	if (m_startAngleWidget)
	{
		m_startAngleWidget->ClearCloneTarget();
	}
	if (m_progressAngleWidget)
	{
		m_progressAngleWidget->ClearCloneTarget();
	}
}

void SBuildingBlocks_WidgetCircleDef::GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const
{
	SBuildingBlocks_WidgetShapeDef::GetClonedTargets(rTargets);
	if (m_startAngleWidget)
	{
		rTargets.push_back(m_startAngleWidget.get());
	}
	if (m_progressAngleWidget)
	{
		rTargets.push_back(m_progressAngleWidget.get());
	}
}

void CBuildingBlocks_CircleSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::ParallelGaps] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localParallelGaps), 0x80uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::Flip] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localFlip), 0x80uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::FillStroke] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localFillStroke), 0x80uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::RotateStartAngleWidget] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localRotateStartAngleWidget), 0x80uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::PivotStartAngleWidget] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localPivotStartAngleWidget), 0x80uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::RotateProgressAngleWidget] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localRotateProgressAngleWidget), 0x80uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::PivotProgressAngleWidget] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localPivotProgressAngleWidget), 0x80uLL, 0, 0, 0, 0, 0);

	s_kIntegerFieldUpdaterSettings[static_cast<EBuildingBlocksIntegerField::Enum>(52)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localSegments), 0x80uLL, 8, 0, 0, 0, 0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SegmentProgressBehavior] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localSegmentProgressBehavior), 0x80uLL, 0, 0, 0, 0, 0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SegmentEasing] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localSegmentEasing), 0x80uLL, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StartAngle] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localStartAngle), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GapAngle] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localGapAngle), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[static_cast<EBuildingBlocksNumberField::Enum>(113)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localProgress), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MinProgressClamp] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localMinProgressClamp), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MaxProgressClamp] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localMaxProgressClamp), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MinMeterClamp] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localMinMeterClamp), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::MaxMeterClamp] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localMaxMeterClamp), 0x80uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::FillStrokeWidth] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CircleSceneNode, m_localFillStrokeWidth), 0x80uLL, 0, 0, 0, 0, 0);
}

CBuildingBlocks_CircleSceneNode::CBuildingBlocks_CircleSceneNode(
	const SBuildingBlocks_WidgetCircleDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_ShapeSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rCircleDef(&rDef)
	, m_localGapAngle(rDef.m_gapAngle)
	, m_localProgress(rDef.m_progress)
	, m_localMinProgressClamp(rDef.m_minProgressClamp)
	, m_localMaxProgressClamp(rDef.m_maxProgressClamp)
	, m_localMinMeterClamp(rDef.m_minMeterClamp)
	, m_localMaxMeterClamp(rDef.m_maxMeterClamp)
	, m_localFillStrokeWidth(rDef.m_fillStrokeWidth)
	, m_localStartAngle(rDef.m_startAngle)
	, m_localSegments(rDef.m_segments)
	, m_localSegmentProgressBehavior(rDef.m_segmentProgressBehavior)
	, m_localSegmentEasing(rDef.m_segmentEasing)
	, m_localParallelGaps(rDef.m_parallelGaps)
	, m_localFlip(rDef.m_flip)
	, m_localFillStroke(rDef.m_fillStroke)
	, m_localRotateStartAngleWidget(rDef.m_rotateStartAngleWidget)
	, m_localPivotStartAngleWidget(rDef.m_pivotStartAngleWidget)
	, m_localRotateProgressAngleWidget(rDef.m_rotateProgressAngleWidget)
	, m_localPivotProgressAngleWidget(rDef.m_pivotProgressAngleWidget)
	, m_pStartAngleWidget(nullptr)
	, m_pProgressAngleWidget(nullptr)
{
}

void CBuildingBlocks_CircleSceneNode::OnSizeChange()
{
	SetDirty(0x80uLL, false);
}

void CBuildingBlocks_CircleSceneNode::OnPostInitialize()
{
	CreateNodes();
}

void CBuildingBlocks_CircleSceneNode::OnPostUpdate()
{
	if (m_pRenderer == nullptr)
	{
		return;
	}

	Vec2 startAnglePos(0.0f, 0.0f);
	Vec2 startAnglePivot(0.0f, 0.0f);
	Vec2 progressAnglePos(0.0f, 0.0f);
	Vec2 progressAnglePivot(0.0f, 0.0f);
	float startAngleRotation = 0.0f;
	float progressAngleRotation = 0.0f;
	bool hasAngleData = false;

	const uint32 rendererType = m_pRenderer->GetType();
	if (rendererType == CBuildingBlocks_CircleFlashRenderer::GetTypeStatic())
	{
		const CBuildingBlocks_CircleFlashRenderer* const pFlashRenderer =
			static_cast<const CBuildingBlocks_CircleFlashRenderer*>(m_pRenderer);
		startAnglePos = pFlashRenderer->GetStartAnglePos();
		startAnglePivot = pFlashRenderer->GetStartAnglePivot();
		progressAnglePos = pFlashRenderer->GetProgressAnglePos();
		progressAnglePivot = pFlashRenderer->GetProgressAnglePivot();
		startAngleRotation = pFlashRenderer->GetStartAngleRotation();
		progressAngleRotation = pFlashRenderer->GetProgressAngleRotation();
		hasAngleData = true;
	}
	else if (rendererType == CBuildingBlocks_CirclePaintRenderer::GetTypeStatic())
	{
		const CBuildingBlocks_CirclePaintRenderer* const pPaintRenderer =
			static_cast<const CBuildingBlocks_CirclePaintRenderer*>(m_pRenderer);
		startAnglePos = pPaintRenderer->GetStartAnglePos();
		startAnglePivot = pPaintRenderer->GetStartAnglePivot();
		progressAnglePos = pPaintRenderer->GetProgressAnglePos();
		progressAnglePivot = pPaintRenderer->GetProgressAnglePivot();
		startAngleRotation = pPaintRenderer->GetStartAngleRotation();
		progressAngleRotation = pPaintRenderer->GetProgressAngleRotation();
		hasAngleData = true;
	}

	if (!hasAngleData)
	{
		return;
	}

	if (m_pStartAngleWidget != nullptr)
	{
		m_pStartAngleWidget->SetField(
			EBuildingBlocksNumberField::PosX,
			startAnglePos.x,
			static_cast<EFieldModifyReason::Enum>(1));
		m_pStartAngleWidget->SetField(
			EBuildingBlocksNumberField::PosY,
			startAnglePos.y,
			static_cast<EFieldModifyReason::Enum>(1));

		if (GetField(EBuildingBlocksBooleanField::RotateStartAngleWidget))
		{
			m_pStartAngleWidget->SetField(
				EBuildingBlocksNumberField::OrientationZ,
				startAngleRotation,
				static_cast<EFieldModifyReason::Enum>(1));
		}
		if (GetField(EBuildingBlocksBooleanField::PivotStartAngleWidget))
		{
			m_pStartAngleWidget->SetField(
				EBuildingBlocksNumberField::PivotX,
				startAnglePivot.x,
				static_cast<EFieldModifyReason::Enum>(1));
			m_pStartAngleWidget->SetField(
				EBuildingBlocksNumberField::PivotY,
				startAnglePivot.y,
				static_cast<EFieldModifyReason::Enum>(1));
		}
	}

	if (m_pProgressAngleWidget != nullptr)
	{
		m_pProgressAngleWidget->SetField(
			EBuildingBlocksNumberField::PosX,
			progressAnglePos.x,
			static_cast<EFieldModifyReason::Enum>(1));
		m_pProgressAngleWidget->SetField(
			EBuildingBlocksNumberField::PosY,
			progressAnglePos.y,
			static_cast<EFieldModifyReason::Enum>(1));

		if (GetField(EBuildingBlocksBooleanField::RotateProgressAngleWidget))
		{
			m_pProgressAngleWidget->SetField(
				EBuildingBlocksNumberField::OrientationZ,
				progressAngleRotation,
				static_cast<EFieldModifyReason::Enum>(1));
		}
		if (GetField(EBuildingBlocksBooleanField::PivotProgressAngleWidget))
		{
			m_pProgressAngleWidget->SetField(
				EBuildingBlocksNumberField::PivotX,
				progressAnglePivot.x,
				static_cast<EFieldModifyReason::Enum>(1));
			m_pProgressAngleWidget->SetField(
				EBuildingBlocksNumberField::PivotY,
				progressAnglePivot.y,
				static_cast<EFieldModifyReason::Enum>(1));
		}
	}
}

void CBuildingBlocks_CircleSceneNode::OnPreCullChildrenNodes()
{
	m_pStartAngleWidget = nullptr;
	m_pProgressAngleWidget = nullptr;
}

void CBuildingBlocks_CircleSceneNode::OnUncullChildrenNodes()
{
	CreateNodes();
}

IBuildingBlocksRenderer* CBuildingBlocks_CircleSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return new CBuildingBlocks_CircleFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_CircleSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return new CBuildingBlocks_CirclePaintRenderer(*this, rRenderNode);
}

IBuildingBlocksRenderer* CBuildingBlocks_CircleSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rRenderNode)
{
	const bool radialUV = (m_rCircleDef != nullptr) ? m_rCircleDef->m_radialUV : false;
	return new CBuildingBlocks_CirclePrimitiveRenderer(*this, rRenderNode, radialUV);
}

void CBuildingBlocks_CircleSceneNode::CreateNodes()
{
	if (m_rCircleDef == nullptr || m_pEnvironment == nullptr)
	{
		return;
	}

	if (m_rCircleDef->m_startAngleWidget.get() != nullptr)
	{
		if (m_pStartAngleWidget != nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pStartAngleWidget == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CircleSceneNode.cpp:101;");
		}
		m_pStartAngleWidget = m_pEnvironment->CreateNode(m_rCircleDef->m_startAngleWidget.get(), this, m_namespaceURL, true);
	}
	if (m_rCircleDef->m_progressAngleWidget.get() != nullptr)
	{
		if (m_pProgressAngleWidget != nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pProgressAngleWidget == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CircleSceneNode.cpp:106;");
		}
		m_pProgressAngleWidget = m_pEnvironment->CreateNode(m_rCircleDef->m_progressAngleWidget.get(), this, m_namespaceURL, true);
	}
}

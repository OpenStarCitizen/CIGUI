#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CustomShapeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SVGParser.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SVGFillPolicy.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PaintSVGParser.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_CustomShapeSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomShapeSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomShapeSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomShapeSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomShapeSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CustomShapeSceneNode::s_kColorFieldUpdaterSettings[27];

class _CBuildingBlocks_CustomShapeSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CustomShapeSceneNode::StaticInitialize();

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

		static SDataCoreEnumValue scalingBehaviorValues[] =
		{
			{ "Contain", EBuildingBlocks_SVGScalingBehavior::Contain },
			{ "Center", EBuildingBlocks_SVGScalingBehavior::Center },
			{ "StretchX", EBuildingBlocks_SVGScalingBehavior::StretchX },
			{ "StretchY", EBuildingBlocks_SVGScalingBehavior::StretchY },
			{ "StretchXY", EBuildingBlocks_SVGScalingBehavior::StretchXY },
			{ "UNDEFINED", EBuildingBlocks_SVGScalingBehavior::COUNT }
		};
		pDC->RegisterEnum("BB_SVGScalingBehavior", scalingBehaviorValues, 6u);

		static SRecordCreator<SBuildingBlocks_WidgetCustomShapeDef> customShapeCreator;
		static SDataCoreFieldDesc customShapeDefs[] =
		{
			SDataCoreFieldDesc::Create<bool>("renderShape", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_renderShape)),
			SDataCoreFieldDesc::Create<bool>("flipHorizontal", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_flipHorizontal)),
			SDataCoreFieldDesc::Create<bool>("flipVertical", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_flipVertical)),
			SDataCoreFieldDesc::Create<DCString>("svgPath", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_svgPath)),
			SDataCoreFieldDesc::Create<bool>("enableColorOverlay", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_enableColorOverlay)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_color)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_SVGScalingBehavior::Enum>("scalingBehavior", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_scalingBehavior)),
			SDataCoreFieldDesc::Create<float>("containPositionX", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_containPositionX)),
			SDataCoreFieldDesc::Create<float>("containPositionY", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_containPositionY)),
			SDataCoreFieldDesc::Create<bool>("enableNineSliceRect", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_enableNineSliceRect)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_TRBL>("nineSliceRect", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_nineSliceRect)),
			SDataCoreFieldDesc::Create<float>("nineSliceScale", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_nineSliceScale)),
			SDataCoreFieldDesc::Create<float>("strokeExtent", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_strokeExtent)),
			SDataCoreFieldDesc::Create<float>("playhead", offsetof(SBuildingBlocks_WidgetCustomShapeDef, m_playhead)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetCustomShapeDef::TypeName(),
			&customShapeCreator,
			customShapeDefs,
			14u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetCustomShapeDef));
	}
};

static _CBuildingBlocks_CustomShapeSceneNode_AutoRegister s___CBuildingBlocks_CustomShapeSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetCustomShapeDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CustomShapeSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_CustomShapeSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::RenderShape] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localRenderShape), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::SvgFlipHorizontal] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localFlipHorizontal), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::SvgFlipVertical] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localFlipVertical), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableColorOverlay] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localEnableColorOverlay), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableNineSliceRect] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localEnableNineSliceRect), 0x80000uLL, 0, 0, 0, 0, 0);

	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SvgScalingBehavior] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localScalingBehavior), 0x80000uLL, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgContainPositionX] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localContainPositionX), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgContainPositionY] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localContainPositionY), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceTop] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localNineSliceTop), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceRight] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localNineSliceRight), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceBottom] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localNineSliceBottom), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceLeft] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localNineSliceLeft), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::NineSliceScale] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localNineSliceScale), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StrokeExtent] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localStrokeExtent), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgPlayhead] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localPlayhead), 0x80000uLL, 0, 0, 0, 0, 0);

	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::SvgPath] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localSVGPath), 0x80000uLL, 0, 0, 0, 0, 0);

	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::FillColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localColor), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CustomShapeSceneNode, m_localColor), 0x80000uLL, 0, 0, 0, 0, 0);
}

CBuildingBlocks_CustomShapeSceneNode::CBuildingBlocks_CustomShapeSceneNode(
	const SBuildingBlocks_WidgetCustomShapeDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localColor(BuildingBlocks_GetColorFromDef(rDef.m_color, rEnvironment))
	, m_localSVGPath(rDef.m_svgPath.c_str())
	, m_localContainPositionX(rDef.m_containPositionX)
	, m_localContainPositionY(rDef.m_containPositionY)
	, m_localNineSliceTop(rDef.m_nineSliceRect.m_top)
	, m_localNineSliceRight(rDef.m_nineSliceRect.m_right)
	, m_localNineSliceBottom(rDef.m_nineSliceRect.m_bottom)
	, m_localNineSliceLeft(rDef.m_nineSliceRect.m_left)
	, m_localNineSliceScale(rDef.m_nineSliceScale)
	, m_localStrokeExtent(rDef.m_strokeExtent)
	, m_localPlayhead(rDef.m_playhead)
	, m_localScalingBehavior(rDef.m_scalingBehavior)
	, m_localRenderShape(rDef.m_renderShape)
	, m_localFlipHorizontal(rDef.m_flipHorizontal)
	, m_localFlipVertical(rDef.m_flipVertical)
	, m_localEnableColorOverlay(rDef.m_enableColorOverlay)
	, m_localEnableNineSliceRect(rDef.m_enableNineSliceRect)
{
	if (CBuildingBlocks_SvgFillPolicy* const pPolicy = QueryOrCreatePolicy<CBuildingBlocks_SvgFillPolicy>())
	{
		pPolicy->SetCustomShapeNode(this);
	}

	if (CBuildingBlocks_SVGParser::s_svgParserInstance != nullptr)
	{
		CBuildingBlocks_SVGParser::s_svgParserInstance->AddSVGUpdateListener(this);
	}
	if (CPaintSVGParser* const pPaintParser = CPaintSVGParser::GetInstance())
	{
		pPaintParser->AddSVGUpdateListener(this);
	}
}

CBuildingBlocks_CustomShapeSceneNode::~CBuildingBlocks_CustomShapeSceneNode()
{
	if (CBuildingBlocks_SvgFillPolicy* const pPolicy = QueryPolicy<CBuildingBlocks_SvgFillPolicy>())
	{
		pPolicy->SetCustomShapeNode(nullptr);
	}
	if (CBuildingBlocks_SVGParser::s_svgParserInstance != nullptr)
	{
		CBuildingBlocks_SVGParser::s_svgParserInstance->RemoveSVGUpdateListener(this);
	}
	if (CPaintSVGParser* const pPaintParser = CPaintSVGParser::GetInstance())
	{
		pPaintParser->RemoveSVGUpdateListener(this);
	}
}

bool CBuildingBlocks_CustomShapeSceneNode::GetBooleanField_deprecated(EBuildingBlocksBooleanField::Enum field) const
{
	return GetField(field);
}

int64 CBuildingBlocks_CustomShapeSceneNode::GetIntegerField_deprecated(EBuildingBlocksIntegerField::Enum field) const
{
	return GetField(field);
}

float CBuildingBlocks_CustomShapeSceneNode::GetNumberField_deprecated(EBuildingBlocksNumberField::Enum field) const
{
	return GetField(field);
}

const CryStringT<char>& CBuildingBlocks_CustomShapeSceneNode::GetStringField_deprecated(EBuildingBlocksStringField::Enum field) const
{
	return GetField(field);
}

const Color_tpl<uint8>& CBuildingBlocks_CustomShapeSceneNode::GetColorField_deprecated(EBuildingBlocksColorField::Enum field) const
{
	return GetField(field);
}

void CBuildingBlocks_CustomShapeSceneNode::OnSVGUpdateEvent()
{
	SetDirty(0x80000uLL, false);
}

void CBuildingBlocks_CustomShapeSceneNode::OnKilled()
{
	if (CBuildingBlocks_SVGParser::s_svgParserInstance != nullptr)
	{
		CBuildingBlocks_SVGParser::s_svgParserInstance->RemoveSVGUpdateListener(this);
	}
	if (CPaintSVGParser* const pPaintParser = CPaintSVGParser::GetInstance())
	{
		pPaintParser->RemoveSVGUpdateListener(this);
	}
}

void CBuildingBlocks_CustomShapeSceneNode::OnRevived()
{
	if (CBuildingBlocks_SVGParser::s_svgParserInstance != nullptr)
	{
		CBuildingBlocks_SVGParser::s_svgParserInstance->AddSVGUpdateListener(this);
	}
	if (CPaintSVGParser* const pPaintParser = CPaintSVGParser::GetInstance())
	{
		pPaintParser->AddSVGUpdateListener(this);
	}
}

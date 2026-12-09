#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LineSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LineFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_LinePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_LinePrimitiveRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Math.h>
#include <CrySystem/ISystem.h>
#include <cmath>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_LineSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_LineSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_LineSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_LineSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_LineSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_LineSceneNode::s_kStringFieldUpdaterSettings[57];

class _SBuildingBlocks_SteppedLine_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_SteppedLine> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<float>("angle", offsetof(SBuildingBlocks_SteppedLine, m_angle)),
			SDataCoreFieldDesc::Create<float>("midPoint", offsetof(SBuildingBlocks_SteppedLine, m_midPoint)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_SteppedLine::TypeName(),
			&creator,
			defs,
			2u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_SteppedLine));
	}
};

static _SBuildingBlocks_SteppedLine_AutoRegister s_steppedLineAutoRegister;

class _CBuildingBlocks_LineSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_LineSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetLineDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<float>("strokeWidth", offsetof(SBuildingBlocks_WidgetLineDef, m_strokeWidth)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("strokeColor", offsetof(SBuildingBlocks_WidgetLineDef, m_strokeColor)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("targetWidget", offsetof(SBuildingBlocks_WidgetLineDef, m_targetWidget)),
			SDataCoreFieldDesc::Create<bool>("primitiveFacesCamera", offsetof(SBuildingBlocks_WidgetLineDef, m_primitiveFacesCamera)),
			SDataCoreFieldDesc::Create<bool>("primitiveFixedWidth", offsetof(SBuildingBlocks_WidgetLineDef, m_primitiveFixedWidth)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_SteppedLine>>("steppedLine", offsetof(SBuildingBlocks_WidgetLineDef, m_steppedLine)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetLineDef::TypeName(),
			&creator,
			defs,
			6u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetLineDef));
	}
};

static _CBuildingBlocks_LineSceneNode_AutoRegister s___CBuildingBlocks_LineSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetLineDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LineSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_LineSceneNode::StaticInitialize()
{
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LineSceneNode, m_localStrokeColor), 0x80uLL, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StrokeWidth] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LineSceneNode, m_localStrokeWidth), 0x80uLL, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[static_cast<EBuildingBlocksNumberField::Enum>(129)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LineSceneNode, m_localStepAngle), 0x80uLL, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[static_cast<EBuildingBlocksNumberField::Enum>(130)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LineSceneNode, m_localStepMidPoint), 0x80uLL, 0, 0, 0, 0, 0);
}

CBuildingBlocks_LineSceneNode::CBuildingBlocks_LineSceneNode(
	const SBuildingBlocks_WidgetLineDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rLineDef(&rDef)
	, m_localStrokeColor(BuildingBlocks_GetColorFromDef(rDef.m_strokeColor, rEnvironment))
	, m_localStrokeWidth(rDef.m_strokeWidth)
	, m_localStepAngle(rDef.m_steppedLine.IsSet() ? rDef.m_steppedLine.GetValue().m_angle : 45.0f)
	, m_localStepMidPoint(rDef.m_steppedLine.IsSet() ? rDef.m_steppedLine.GetValue().m_midPoint : 0.5f)
	, m_pTargetWidget(nullptr)
{
}

Vec2 CBuildingBlocks_LineSceneNode::GetUVSize() const
{
	const float endLength = m_calculatedSize.GetLength();
	const float vScale = m_rDef->m_primitiveSettings.m_isVValuePerPixel
		? GetField(EBuildingBlocksNumberField::StrokeWidth)
		: 1.0f;
	const float uScale = m_rDef->m_primitiveSettings.m_isUValuePerPixel ? endLength : 1.0f;
	if (QueryPolicy<CBuildingBlocks_PrimitivePolicy>() != nullptr)
	{
		return Vec2(
			GetField(EBuildingBlocksNumberField::USize) * uScale,
			GetField(EBuildingBlocksNumberField::VSize) * vScale);
	}
	return Vec2(uScale, vScale);
}

size_t CBuildingBlocks_LineSceneNode::GetDependencyCount() const
{
	return m_rLineDef->m_targetWidget != nullptr ? 1uLL : 0uLL;
}

CBuildingBlocks_SceneNode* CBuildingBlocks_LineSceneNode::GetDependency(size_t index) const
{
	if (m_pTargetWidget == nullptr)
	{
		CBuildingBlocks_LineSceneNode* const pMutableThis = const_cast<CBuildingBlocks_LineSceneNode*>(this);
		pMutableThis->m_pTargetWidget = GetTargetNodeFromDef(m_rLineDef->m_targetWidget.Get());
		pMutableThis->SetField(EBuildingBlocksNumberField::PivotX, m_parentNode->GetField(EBuildingBlocksNumberField::PivotX), static_cast<EFieldModifyReason::Enum>(1));
		pMutableThis->SetField(EBuildingBlocksNumberField::PivotY, m_parentNode->GetField(EBuildingBlocksNumberField::PivotY), static_cast<EFieldModifyReason::Enum>(1));
		pMutableThis->SetField(EBuildingBlocksNumberField::PivotZ, m_parentNode->GetField(EBuildingBlocksNumberField::PivotZ), static_cast<EFieldModifyReason::Enum>(1));
		if (m_pTargetWidget != nullptr)
		{
			pMutableThis->RequestProcessPreparePhase(1u);
		}
	}
	return m_pTargetWidget;
}

void CBuildingBlocks_LineSceneNode::OnPrepareUpdatePreStyle()
{
	if (m_pTargetWidget != nullptr && m_pTargetWidget->IsDirty(4uLL))
	{
		SetDirty(0x80uLL);
	}
}

void CBuildingBlocks_LineSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnPreCullChildrenNodes();
	m_pTargetWidget = nullptr;
}

void CBuildingBlocks_LineSceneNode::OnPreUpdate()
{
	if (const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rLineDef->m_targetWidget.Get())
	{
		if (m_pTargetWidget == nullptr)
		{
			m_pTargetWidget = GetTargetNodeFromDef(pTargetDef);
			SetField(EBuildingBlocksNumberField::PivotX, m_parentNode->GetField(EBuildingBlocksNumberField::PivotX), static_cast<EFieldModifyReason::Enum>(1));
			SetField(EBuildingBlocksNumberField::PivotY, m_parentNode->GetField(EBuildingBlocksNumberField::PivotY), static_cast<EFieldModifyReason::Enum>(1));
			SetField(EBuildingBlocksNumberField::PivotZ, m_parentNode->GetField(EBuildingBlocksNumberField::PivotZ), static_cast<EFieldModifyReason::Enum>(1));
		}
		SetDirty(0x80uLL);
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_LineSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return new CBuildingBlocks_LineFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_LineSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
{
	return new CBuildingBlocks_LinePrimitiveRenderer(*this, rPrimitiveService);
}

IBuildingBlocksRenderer* CBuildingBlocks_LineSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return new CBuildingBlocks_LinePaintRenderer(*this, rRenderNode);
}

uint8 CBuildingBlocks_LineSceneNode::GetSupportedRenderers() const
{
	return 14u;
}

Vec3 CBuildingBlocks_LineSceneNode::GetStartStepPos() const
{
	Vec3 startPos = (m_pTargetWidget != nullptr) ? Vec3(ZERO) : m_contentBoxOffset;
	const Vec3 endPos = GetEndPos();
	if (!m_rLineDef->m_steppedLine)
	{
		return startPos;
	}

	float dx = endPos.x - startPos.x;
	float dy = endPos.y - startPos.y;
	bool flipX = false;
	bool flipY = false;
	if (dx * dy < 0.0f)
	{
		if (dx < 0.0f)
		{
			dx = -dx;
			flipX = true;
		}
		else
		{
			dy = -dy;
			flipY = true;
		}
	}

	const float diagAngle = (std::abs(dx) > FLT_EPSILON) ? RAD2DEG(std::atan(dy / dx)) : 90.0f;
	const float stepAngle = GetField(EBuildingBlocksNumberField::StepAngle);
	const float stepMidPoint = GetField(EBuildingBlocksNumberField::StepMidPoint);
	if (diagAngle > stepAngle)
	{
		startPos.y += (dy * stepMidPoint) - (std::tan(DEG2RAD(stepAngle)) * stepMidPoint * dx);
	}
	else if (stepAngle > diagAngle)
	{
		startPos.x += (dx * stepMidPoint) - (std::tan(DEG2RAD(90.0f - stepAngle)) * stepMidPoint * dy);
	}

	if (flipX || flipY)
	{
		return Vec3(flipX ? -startPos.x : startPos.x, flipY ? -startPos.y : startPos.y, 0.0f);
	}
	return startPos;
}

Vec3 CBuildingBlocks_LineSceneNode::GetEndStepPos() const
{
	const Vec3 startPos = (m_pTargetWidget != nullptr) ? Vec3(ZERO) : m_contentBoxOffset;
	Vec3 endPos = GetEndPos();
	if (!m_rLineDef->m_steppedLine)
	{
		return endPos;
	}

	float dx = endPos.x - startPos.x;
	float dy = endPos.y - startPos.y;
	bool flipX = false;
	bool flipY = false;
	if (dx * dy < 0.0f)
	{
		if (dx < 0.0f)
		{
			dx = -dx;
			flipX = true;
		}
		else
		{
			dy = -dy;
			flipY = true;
		}
	}

	const float diagAngle = (std::abs(dx) > FLT_EPSILON) ? RAD2DEG(std::atan(dy / dx)) : 90.0f;
	const float stepAngle = GetField(EBuildingBlocksNumberField::StepAngle);
	const float stepMidPoint = GetField(EBuildingBlocksNumberField::StepMidPoint);
	Vec3 result(startPos.x, startPos.y, startPos.z);
	if (diagAngle > stepAngle)
	{
		result.x = startPos.x;
		result.y = (std::tan(DEG2RAD(stepAngle)) * (1.0f - stepMidPoint) * dx) + (dy * stepMidPoint) + startPos.y;
	}
	else if (stepAngle > diagAngle)
	{
		result.x = (std::tan(DEG2RAD(90.0f - stepAngle)) * (1.0f - stepMidPoint) * dy) + (dx * stepMidPoint) + startPos.x;
		result.y = startPos.y + dy;
	}
	else
	{
		return Vec3(endPos.x, endPos.y, startPos.z);
	}

	if (flipX || flipY)
	{
		return Vec3(flipX ? -result.x : result.x, flipY ? -result.y : result.y, 0.0f);
	}
	return result;
}

Vec3 CBuildingBlocks_LineSceneNode::GetEndPos() const
{
	if (m_pTargetWidget != nullptr)
	{
		if (m_pTargetWidget->IsDirty(4uLL) && m_pTargetWidget->GetDependencyID() >= m_dependencyID)
		{
			m_pTargetWidget->CalculateTransformTree();
		}

		const Vec3 targetPivot(
			m_pTargetWidget->GetField(EBuildingBlocksNumberField::PivotX),
			m_pTargetWidget->GetField(EBuildingBlocksNumberField::PivotY),
			m_pTargetWidget->GetField(EBuildingBlocksNumberField::PivotZ));
		const Vec3 targetSize = m_pTargetWidget->GetSize();
		const Vec3 targetScale = m_pTargetWidget->GetScale(static_cast<ESceneNodeCoordinateSpace>(0));
		const Vec3 targetTranslation = m_pTargetWidget->GetTranslation(static_cast<ESceneNodeCoordinateSpace>(0));

		const float numX = (targetPivot.x * targetSize.x * targetScale.x) + (targetTranslation.x - m_cachedTranslation.x);
		const float numY = (targetPivot.y * targetSize.y * targetScale.y) + (targetTranslation.y - m_cachedTranslation.y);
		const float numZ = (targetPivot.z * targetSize.z * targetScale.z) + (targetTranslation.z - m_cachedTranslation.z);
		return Vec3(
			(m_cachedScale.x > FLT_EPSILON) ? (numX / m_cachedScale.x) : 0.0f,
			(m_cachedScale.y > FLT_EPSILON) ? (numY / m_cachedScale.y) : 0.0f,
			(m_cachedScale.z > FLT_EPSILON) ? (numZ / m_cachedScale.z) : 0.0f);
	}

	return m_contentBoxOffset + m_contentSize;
}

uint16 CBuildingBlocks_LineSceneNode::GetVertexCount() const
{
	if (!m_rLineDef->m_steppedLine)
	{
		return 2u;
	}
	const float stepMidPoint = GetField(EBuildingBlocksNumberField::StepMidPoint);
	return (stepMidPoint == 0.0f || stepMidPoint == 1.0f) ? 3u : 4u;
}

Vec3 CBuildingBlocks_LineSceneNode::GetVertex(uint16 index) const
{
	switch (index)
	{
	case 0:
		return (m_pTargetWidget != nullptr) ? Vec3(ZERO) : m_contentBoxOffset;
	case 1:
		if (!m_rLineDef->m_steppedLine)
		{
			return GetEndPos();
		}
		if (GetField(EBuildingBlocksNumberField::StepMidPoint) <= 0.0f)
		{
			return GetEndStepPos();
		}
		return GetStartStepPos();
	case 2:
		CRY_ASSERT_MESSAGE(m_rLineDef->m_steppedLine, "[BuildingBlocks] %s : Requesting vertex index [2] for a non-stepped line - invalid!", "CBuildingBlocks_LineSceneNode::GetVertex");
		if (!m_rLineDef->m_steppedLine)
		{
			return Vec3(ZERO);
		}
		{
			const float stepMidPoint = GetField(EBuildingBlocksNumberField::StepMidPoint);
			if (stepMidPoint == 0.0f || stepMidPoint == 1.0f)
			{
				return GetEndPos();
			}
		}
		return GetEndStepPos();
	case 3:
		CRY_ASSERT_MESSAGE(m_rLineDef->m_steppedLine, "[BuildingBlocks] %s : Requesting vertex index [3] for a non-stepped line - invalid!", "CBuildingBlocks_LineSceneNode::GetVertex");
		if (!m_rLineDef->m_steppedLine)
		{
			return Vec3(ZERO);
		}
		{
			const float stepMidPoint = GetField(EBuildingBlocksNumberField::StepMidPoint);
			CRY_ASSERT_MESSAGE(stepMidPoint > 0.0f && stepMidPoint < 1.0f, "[BuildingBlocks] %s : Requesting vertex index [3] for a stepped line which only has 3 vertices - invalid!", "CBuildingBlocks_LineSceneNode::GetVertex");
		}
		return GetEndPos();
	default:
		return Vec3(ZERO);
	}
}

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
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:17;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:18;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:54;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:55;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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
	return Vec2(
		GetField(EBuildingBlocksNumberField::USize),
		GetField(EBuildingBlocksNumberField::VSize));
}

size_t CBuildingBlocks_LineSceneNode::GetDependencyCount() const
{
	return (m_pTargetWidget != nullptr) ? 1uLL : 0uLL;
}

CBuildingBlocks_SceneNode* CBuildingBlocks_LineSceneNode::GetDependency(size_t index) const
{
	if (index == 0)
	{
		return m_pTargetWidget;
	}
	return nullptr;
}

void CBuildingBlocks_LineSceneNode::OnPrepareUpdatePreStyle()
{
	CBuildingBlocks_SceneNode::OnPrepareUpdatePreStyle();

	if (m_pTargetWidget == nullptr && m_rLineDef->m_targetWidget.Get() != nullptr)
	{
		m_pTargetWidget = GetTargetNodeFromDef(m_rLineDef->m_targetWidget.Get());
	}
}

void CBuildingBlocks_LineSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnPreCullChildrenNodes();
	m_pTargetWidget = nullptr;
}

void CBuildingBlocks_LineSceneNode::OnPreUpdate()
{
	CBuildingBlocks_SceneNode::OnPreUpdate();

	if (m_pTargetWidget == nullptr && m_rLineDef->m_targetWidget.Get() != nullptr)
	{
		m_pTargetWidget = GetTargetNodeFromDef(m_rLineDef->m_targetWidget.Get());
	}

	if (m_pTargetWidget != nullptr && m_pTargetWidget->IsDirty(4uLL))
	{
		SetDirty(4uLL | 0x80uLL);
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

Vec2 CBuildingBlocks_LineSceneNode::GetStartStepPos() const
{
	const Vec3 endPos = GetEndPos();
	const float midX = endPos.x * m_localStepMidPoint;
	const float tanVal = std::tan(DEG2RAD(m_localStepAngle));
	const float run = (std::abs(tanVal) > 0.0001f) ? (std::abs(endPos.y) / tanVal) : 0.0f;
	const float signedHalfRun = (endPos.x >= 0.0f ? 0.5f : -0.5f) * run;
	return Vec2(midX - signedHalfRun, 0.0f);
}

Vec2 CBuildingBlocks_LineSceneNode::GetEndStepPos() const
{
	const Vec3 endPos = GetEndPos();
	const float midX = endPos.x * m_localStepMidPoint;
	const float tanVal = std::tan(DEG2RAD(m_localStepAngle));
	const float run = (std::abs(tanVal) > 0.0001f) ? (std::abs(endPos.y) / tanVal) : 0.0f;
	const float signedHalfRun = (endPos.x >= 0.0f ? 0.5f : -0.5f) * run;
	return Vec2(midX + signedHalfRun, endPos.y);
}

Vec3 CBuildingBlocks_LineSceneNode::GetEndPos() const
{
	if (m_pTargetWidget != nullptr)
	{
		const Vec3 targetWorldPos = m_pTargetWidget->GetTranslation(ESceneNodeCoordinateSpace::World);
		Vec3 localTargetPos(0.0f, 0.0f, 0.0f);
		if (GetCanvasToLocalCoordinates(targetWorldPos, localTargetPos))
		{
			return localTargetPos;
		}
	}

	const Vec3 size = GetSize();
	return Vec3(size.x, size.y, 0.0f);
}

uint16 CBuildingBlocks_LineSceneNode::GetVertexCount() const
{
	return m_rLineDef->m_steppedLine.IsSet() ? 4u : 2u;
}

Vec2 CBuildingBlocks_LineSceneNode::GetVertex(uint16 index) const
{
	if (index >= GetVertexCount())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_rLineDef.m_steppedLine;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:374;[BuildingBlocks] %s : Requesting vertex index [2] for a non-stepped line - invalid!",
			"CBuildingBlocks_LineSceneNode::GetVertex");
	}

	if (m_rLineDef->m_steppedLine.IsSet())
	{
		switch (index)
		{
		case 0:
			return Vec2(0.0f, 0.0f);
		case 1:
			return GetStartStepPos();
		case 2:
			return GetEndStepPos();
		case 3:
		{
			const Vec3 endPos = GetEndPos();
			return Vec2(endPos.x, endPos.y);
		}
		default:
			cigHandleCodeAssertStaticMessage(
				"m_rLineDef.m_steppedLine;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:390;[BuildingBlocks] %s : Requesting vertex index [3] for a non-stepped line - invalid!");
			break;
		}
	}
	else
	{
		switch (index)
		{
		case 0:
			return Vec2(0.0f, 0.0f);
		case 1:
		{
			const Vec3 endPos = GetEndPos();
			return Vec2(endPos.x, endPos.y);
		}
		default:
			cigHandleCodeAssertDynamicMessageImpl(
				"stepMidPoint > 0.f && stepMidPoint < 1.f;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineSceneNode.cpp:395;[BuildingBlocks] %s : Requesting vertex index [3] for a stepped line which only has 3 vertices - invalid!",
				"CBuildingBlocks_LineSceneNode::GetVertex");
			break;
		}
	}

	return Vec2(0.0f, 0.0f);
}

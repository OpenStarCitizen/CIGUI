#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ShapeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "Defs/BuildingBlocksWidgetShape_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_ShapeSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_ShapeSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_ShapeSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_ShapeSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_ShapeSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_ShapeSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_ShapeSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_ShapeSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_WidgetShapeDef::Register("BuildingBlocks_ShapeWidget", pDC, false);
	}
};

static _CBuildingBlocks_ShapeSceneNode_AutoRegister s___CBuildingBlocks_ShapeSceneNode_AutoRegister;

CBuildingBlocks_ShapeSceneNode::CBuildingBlocks_ShapeSceneNode(
	const SBuildingBlocks_WidgetShapeDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localFillColor(BuildingBlocks_GetColorFromDef(rDef.m_fillColor, rEnvironment))
	, m_localStrokeColor(BuildingBlocks_GetColorFromDef(rDef.m_strokeColor, rEnvironment))
	, m_localStrokeWidth(rDef.m_strokeWidth)
	, m_localStrokeCapStyle(rDef.m_strokeCapStyle)
	, m_localStrokeJointStyle(rDef.m_strokeJointStyle)
	, m_localStrokeAlignment(rDef.m_strokeAlignment)
	, m_localDoFill(rDef.m_doFill)
	, m_localDoStroke(rDef.m_doStroke)
{
}

void CBuildingBlocks_ShapeSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::DoFill] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localDoFill), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::DoStroke] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localDoStroke), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::StrokeCapStyle] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localStrokeCapStyle), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::StrokeJointStyle] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localStrokeJointStyle), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::StrokeAlignment] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localStrokeAlignment), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StrokeWidth] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localStrokeWidth), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localStrokeColor), 0x80uLL, 0u, 0u, 0u, 0u, -1);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::FillColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ShapeSceneNode, m_localFillColor), 0x80uLL, 0u, 0u, 0u, 0u, -1);
}

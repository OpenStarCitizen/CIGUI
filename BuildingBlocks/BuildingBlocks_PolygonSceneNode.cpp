#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_PolygonSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_PolygonFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_PolygonPaintRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_PolygonSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_PolygonSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_PolygonSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_PolygonSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_PolygonSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_PolygonSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_PolygonSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_PolygonSceneNode::StaticInitialize();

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
		static SRecordCreator<SBuildingBlocks_WidgetPolygonDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<float>("startAngle", offsetof(SBuildingBlocks_WidgetPolygonDef, m_startAngle)),
			SDataCoreFieldDesc::Create<uint8>("sides", offsetof(SBuildingBlocks_WidgetPolygonDef, m_sides)),
			SDataCoreFieldDesc::Create<float>("cornerRatio", offsetof(SBuildingBlocks_WidgetPolygonDef, m_cornerRatio)),
			SDataCoreFieldDesc::Create<bool>("chamfer", offsetof(SBuildingBlocks_WidgetPolygonDef, m_chamfer)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetPolygonDef::TypeName(),
			&creator,
			defs,
			4u,
			"BuildingBlocks_ShapeWidget",
			false,
			sizeof(SBuildingBlocks_WidgetPolygonDef));
	}
};

static _CBuildingBlocks_PolygonSceneNode_AutoRegister s___CBuildingBlocks_PolygonSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetPolygonDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_PolygonSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_PolygonSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[5] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_PolygonSceneNode, m_localChamfer), 0x80uLL, 0u, 0u, 0u, 0u, 0u);
	s_kIntegerFieldUpdaterSettings[53] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_PolygonSceneNode, m_localSides), 0x80uLL, 0u, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[123] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_PolygonSceneNode, m_localStartAngle), 0x80uLL, 0u, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[18] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_PolygonSceneNode, m_localCornerRatio), 0x80uLL, 0u, 0u, 0u, 0u, 0u);
}

CBuildingBlocks_PolygonSceneNode::CBuildingBlocks_PolygonSceneNode(
	const SBuildingBlocks_WidgetPolygonDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_ShapeSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localCornerRatio(rDef.m_cornerRatio)
	, m_localStartAngle(rDef.m_startAngle)
	, m_localSides(rDef.m_sides)
	, m_localChamfer(rDef.m_chamfer)
{
}

void CBuildingBlocks_PolygonSceneNode::OnSizeChange(const Vec3& rPreviousSize)
{
	CBuildingBlocks_ShapeSceneNode::OnSizeChange(rPreviousSize);
	SetDirty(0x80uLL);
}

IBuildingBlocksRenderer* CBuildingBlocks_PolygonSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return new CBuildingBlocks_PolygonFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_PolygonSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return new CBuildingBlocks_PolygonPaintRenderer(*this, rRenderNode);
}

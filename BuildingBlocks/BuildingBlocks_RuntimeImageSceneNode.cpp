#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeImageSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_RuntimeImageRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryTag.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeImageSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeImageSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeImageSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeImageSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeImageSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeImageSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_RuntimeImageSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_RuntimeImageSceneNode::StaticInitialize();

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
		static SRecordCreator<SBuildingBlocks_RuntimeImageWidgetDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("pickableTag", offsetof(SBuildingBlocks_RuntimeImageWidgetDef, m_refPickableTag)),
			SDataCoreFieldDesc::Create<RuntimeImageSource::Enum>("imageSource", offsetof(SBuildingBlocks_RuntimeImageWidgetDef, m_imageSource)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_RuntimeImageWidgetDef::TypeName(),
			&creator,
			defs,
			2u,
			"BuildingBlocks_DisplayWidget",
			false,
			sizeof(SBuildingBlocks_RuntimeImageWidgetDef));
		RegisterDataCoreEnum<RuntimeImageSource::Enum>();
	}
};

static _CBuildingBlocks_RuntimeImageSceneNode_AutoRegister s___CBuildingBlocks_RuntimeImageSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_RuntimeImageWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_RuntimeImageSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_RuntimeImageSceneNode::StaticInitialize()
{
	s_kIntegerFieldUpdaterSettings[35] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_RuntimeImageSceneNode, m_localSource), 0x80000uLL, 0u, 0u, 0u, 0u, 0u);
}

CBuildingBlocks_RuntimeImageSceneNode::CBuildingBlocks_RuntimeImageSceneNode(
	const SBuildingBlocks_RuntimeImageWidgetDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rRuntimeImageDef(&rDef)
	, m_localSource(static_cast<int64>(rDef.m_imageSource))
{
	if (const SDCTag* const pTag = rDef.m_refPickableTag.GetRootStruct())
	{
		m_pickableTag = pTag->m_tag;
	}
}

uint8 CBuildingBlocks_RuntimeImageSceneNode::GetSupportedRenderers() const
{
	return 16u;
}

IBuildingBlocksRenderer* CBuildingBlocks_RuntimeImageSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rRenderNode)
{
	return new CBuildingBlocks_RuntimeImageRenderer(*this, rRenderNode);
}

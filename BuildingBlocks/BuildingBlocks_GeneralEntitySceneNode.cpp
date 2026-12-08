#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_GeneralEntitySceneNode.h"

#include "BuildingBlocks/BuildingBlocks_GeneralEntityRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_GeneralEntitySceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralEntitySceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralEntitySceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralEntitySceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralEntitySceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_GeneralEntitySceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_GeneralEntitySceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_GeneralEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::GeneralEntityClassName] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_GeneralEntitySceneNode, m_localClassName), 0u, 0x81000uLL, 0u, 0u, 0u, 0u);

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
		static SRecordCreator<SBuildingBlocks_GeneralEntityDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SCEntityClass>>("class", offsetof(SBuildingBlocks_GeneralEntityDef, m_class)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SItemPreview_Config>>("previewConfig", offsetof(SBuildingBlocks_GeneralEntityDef, m_previewConfig)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_GeneralEntityDef::TypeName(),
			&creator,
			defs,
			2u,
			SBuildingBlocks_WidgetBaseEntityDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_GeneralEntityDef));
	}
};

static _CBuildingBlocks_GeneralEntitySceneNode_AutoRegister s___CBuildingBlocks_GeneralEntitySceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_GeneralEntityDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	CBuildingBlocks_GeneralEntitySceneNode* const pNode = new CBuildingBlocks_GeneralEntitySceneNode(*this, rEnvironment, rNamespaceURL);
	if (pNode != nullptr && m_class.GetRootStruct() != nullptr)
	{
		const CryStringT<char>& rName = m_class.GetName();
		const char* const szClassName = (rName.length() <= 21) ? "" : (rName.c_str() + 22);
		pNode->m_localClassName = szClassName;
	}
	return pNode;
}

const char* SBuildingBlocks_GeneralEntityDef::DebugGUI_GetTypeName() const
{
	return "Element - General Entity";
}

const char* SBuildingBlocks_GeneralEntityDef::GetTypeName() const
{
	return "BuildingBlocks_GeneralEntityWidget";
}

const CStringHash SBuildingBlocks_GeneralEntityDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

IBuildingBlocksRenderer* CBuildingBlocks_GeneralEntitySceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rService)
{
	return new CBuildingBlocks_GeneralEntityRenderer(
		*this,
		rService,
		m_rGeneralEntityDef->m_previewConfig,
		m_rGeneralEntityDef->m_spawnerType.c_str());
}

Vec3_tpl<float> CBuildingBlocks_GeneralEntitySceneNode::GetInitialAutosizeCalculation()
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_GeneralEntityRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_GeneralEntityRenderer* const pGeneralRenderer = static_cast<const CBuildingBlocks_GeneralEntityRenderer*>(m_pRenderer))
		{
			const AABB_tpl<float>& rBounds = pGeneralRenderer->GetBounds();
			if (!rBounds.IsReset())
			{
				return Vec3_tpl<float>(ZERO);
			}
		}
	}

	return Vec3_tpl<float>(ZERO);
}

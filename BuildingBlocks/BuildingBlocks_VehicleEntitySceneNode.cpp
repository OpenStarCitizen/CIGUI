#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_VehicleEntitySceneNode.h"

#include "BuildingBlocks/BuildingBlocks_VehicleEntityRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_VehicleEntitySceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_VehicleEntitySceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_VehicleEntitySceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_VehicleEntitySceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_VehicleEntitySceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_VehicleEntitySceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_VehicleEntitySceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_VehicleEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VehicleEntityClassName] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_VehicleEntitySceneNode, m_localClassName), 0u, 0x81000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_VehicleEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VehicleEntityLoadoutName] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_VehicleEntitySceneNode, m_localLoadoutName), 0u, 0x81000uLL, 0u, 0u, 0u, 0u);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VehicleEntitySceneNode.cpp:38;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_VehicleEntitySceneNode.cpp:38;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_VehicleEntityDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SCEntityClass>>("class", offsetof(SBuildingBlocks_VehicleEntityDef, m_class)),
			SDataCoreFieldDesc::Create<DCString>("loadoutName", offsetof(SBuildingBlocks_VehicleEntityDef, m_loadoutName)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_VehicleEntityDef::TypeName(),
			&creator,
			defs,
			2u,
			SBuildingBlocks_WidgetBaseEntityDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_VehicleEntityDef));
	}
};

static _CBuildingBlocks_VehicleEntitySceneNode_AutoRegister s___CBuildingBlocks_VehicleEntitySceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_VehicleEntityDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	CBuildingBlocks_VehicleEntitySceneNode* const pNode = new CBuildingBlocks_VehicleEntitySceneNode(*this, rEnvironment, rNamespaceURL);
	if (pNode != nullptr && m_class.GetRootStruct() != nullptr)
	{
		const CryStringT<char>& rName = m_class.GetName();
		const char* const szClassName = (rName.length() <= 21) ? "" : (rName.c_str() + 22);
		pNode->m_localClassName = szClassName;
		pNode->m_localLoadoutName = m_loadoutName.c_str();
	}
	return pNode;
}

const char* SBuildingBlocks_VehicleEntityDef::DebugGUI_GetTypeName() const
{
	return "Element - Vehicle Entity";
}

const char* SBuildingBlocks_VehicleEntityDef::GetTypeName() const
{
	return "BuildingBlocks_VehicleEntityWidget";
}

const CStringHash SBuildingBlocks_VehicleEntityDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

IBuildingBlocksRenderer* CBuildingBlocks_VehicleEntitySceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rService)
{
	return new CBuildingBlocks_VehicleEntityRenderer(*this, rService);
}

Vec3_tpl<float> CBuildingBlocks_VehicleEntitySceneNode::GetInitialAutosizeCalculation()
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_VehicleEntityRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_VehicleEntityRenderer* const pVehicleRenderer = static_cast<const CBuildingBlocks_VehicleEntityRenderer*>(m_pRenderer))
		{
			const AABB& rBounds = pVehicleRenderer->GetBounds();
			if (!rBounds.IsReset())
			{
				return Vec3_tpl<float>(ZERO);
			}
		}
	}

	return Vec3_tpl<float>(ZERO);
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_GeometryEntitySceneNode.h"

#include "BuildingBlocks/BuildingBlocks_GeometryEntityRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_GeometryEntitySceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_GeometryEntitySceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_GeometryEntitySceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_GeometryEntitySceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_GeometryEntitySceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_GeometryEntitySceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_GeometryEntitySceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_GeometryEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::GeomEntityAnimationPath] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_GeometryEntitySceneNode, m_localAnimationName), 0u, 0x81000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_GeometryEntitySceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::GeomEntityGeometryPath] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_GeometryEntitySceneNode, m_localGeometryPath), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_GeometryEntitySceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GeomEntityAnimationTime] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_GeometryEntitySceneNode, m_localAnimationTime), 0u, 0x82000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_GeometryEntitySceneNode::s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::GeomEntityAnimationWrapTime] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_GeometryEntitySceneNode, m_localAnimationShouldWrapTime), 0u, 0x82000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_GeometryEntitySceneNode::s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::GeomEntityAnimationNormalizeTime] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_GeometryEntitySceneNode, m_localAnimationShouldNormalizeTime), 0u, 0x82000uLL, 0u, 0u, 0u, 0u);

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

		{
			static SRecordCreator<SBuildingBlocks_GeometryEntityDef> creator;
			static SDataCoreFieldDesc defs[] =
			{
				SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_GeometryEntityAnimationDef>>("animationParams", offsetof(SBuildingBlocks_GeometryEntityDef, m_animationParams)),
				SDataCoreFieldDesc::Create<DCString>("geometryPath", offsetof(SBuildingBlocks_GeometryEntityDef, m_geomtryPath)),
				SDataCoreFieldDesc::Create<int64>("viewDistRatio", offsetof(SBuildingBlocks_GeometryEntityDef, m_viewDistRatio)),
				SDataCoreFieldDesc::Create<int64>("lodCullDistMultiplier", offsetof(SBuildingBlocks_GeometryEntityDef, m_lodCullDistMultiplier)),
				SDataCoreFieldDesc()
			};
			pDC->RegisterStruct(
				SBuildingBlocks_GeometryEntityDef::TypeName(),
				&creator,
				defs,
				4u,
				SBuildingBlocks_WidgetBaseEntityDef::TypeName(),
				false,
				sizeof(SBuildingBlocks_GeometryEntityDef));
		}

		{
			static SRecordCreator<SBuildingBlocks_GeomEntityEffectDef> creator;
			static SDataCoreFieldDesc defs[] =
			{
				SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_GeomEntityEffectDef, m_color)),
				SDataCoreFieldDesc::Create<float>("amount", offsetof(SBuildingBlocks_GeomEntityEffectDef, m_amount)),
				SDataCoreFieldDesc()
			};
			pDC->RegisterStruct(
				SBuildingBlocks_GeomEntityEffectDef::TypeName(),
				&creator,
				defs,
				2u,
				nullptr,
				false,
				sizeof(SBuildingBlocks_GeomEntityEffectDef));
		}

		{
			static SRecordCreator<SBuildingBlocks_GeometryEntityAnimationDef> creator;
			static SDataCoreFieldDesc defs[] =
			{
				SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_GeometryEntityAnimationDef, m_name)),
				SDataCoreFieldDesc::Create<float>("time", offsetof(SBuildingBlocks_GeometryEntityAnimationDef, m_time)),
				SDataCoreFieldDesc::Create<bool>("wrapTime", offsetof(SBuildingBlocks_GeometryEntityAnimationDef, m_shouldWrapTime)),
				SDataCoreFieldDesc::Create<bool>("normalizeTime", offsetof(SBuildingBlocks_GeometryEntityAnimationDef, m_shouldNormalizeTime)),
				SDataCoreFieldDesc()
			};
			pDC->RegisterStruct(
				SBuildingBlocks_GeometryEntityAnimationDef::TypeName(),
				&creator,
				defs,
				4u,
				nullptr,
				false,
				sizeof(SBuildingBlocks_GeometryEntityAnimationDef));
		}
	}
};

static _CBuildingBlocks_GeometryEntitySceneNode_AutoRegister s___CBuildingBlocks_GeometryEntitySceneNode_AutoRegister;

const char* SBuildingBlocks_GeomEntityEffectDef::GetTypeName() const
{
	return "BuildingBlocks_GeomEntityEffect";
}

const CStringHash SBuildingBlocks_GeomEntityEffectDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_GeometryEntityAnimationDef::GetTypeName() const
{
	return "BuildingBlocks_GeomEntityAnimationParams";
}

const CStringHash SBuildingBlocks_GeometryEntityAnimationDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_GeometryEntityDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	CBuildingBlocks_GeometryEntitySceneNode* const pNode = new CBuildingBlocks_GeometryEntitySceneNode(*this, rEnvironment, rNamespaceURL);
	if (pNode != nullptr)
	{
		if (pNode->GetWidthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto
			|| pNode->GetHeightBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto
			|| pNode->GetDepthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto)
		{
			pNode->SetField(EBuildingBlocksIntegerField::WidthBehavior, 5LL, EFieldModifyReason::None);
			pNode->SetField(EBuildingBlocksIntegerField::HeightBehavior, 5LL, EFieldModifyReason::None);
			pNode->SetField(EBuildingBlocksIntegerField::DepthBehavior, 5LL, EFieldModifyReason::None);
		}

		pNode->m_localGeometryPath = m_geomtryPath.c_str();

		if (const SBuildingBlocks_GeometryEntityAnimationDef* const pAnim = m_animationParams.Get())
		{
			pNode->m_localAnimationName = pAnim->m_name.c_str();
			pNode->m_localAnimationTime = pAnim->m_time;
			pNode->m_localAnimationShouldWrapTime = pAnim->m_shouldWrapTime;
			pNode->m_localAnimationShouldNormalizeTime = pAnim->m_shouldNormalizeTime;
		}
		else
		{
			pNode->m_localAnimationTime = 0.0f;
			pNode->m_localAnimationShouldWrapTime = true;
			pNode->m_localAnimationShouldNormalizeTime = true;
		}
	}
	return pNode;
}

const char* SBuildingBlocks_GeometryEntityDef::DebugGUI_GetTypeName() const
{
	return "Element - Geometry Entity";
}

const char* SBuildingBlocks_GeometryEntityDef::GetTypeName() const
{
	return "BuildingBlocks_GeometryEntityWidget";
}

const CStringHash SBuildingBlocks_GeometryEntityDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

IBuildingBlocksRenderer* CBuildingBlocks_GeometryEntitySceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rService)
{
	CBuildingBlocks_GeometryEntityRenderer* const pRenderer = new CBuildingBlocks_GeometryEntityRenderer(*this, rService);
	if (pRenderer != nullptr)
	{
		pRenderer->m_geometryPath = GetField(EBuildingBlocksStringField::GeomEntityGeometryPath);
		pRenderer->m_cacheFlags |= 0x81080uLL;
	}
	return pRenderer;
}

Vec3_tpl<float> CBuildingBlocks_GeometryEntitySceneNode::GetInitialAutosizeCalculation()
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_GeometryEntityRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_GeometryEntityRenderer* const pGeometryRenderer = static_cast<const CBuildingBlocks_GeometryEntityRenderer*>(m_pRenderer))
		{
			const AABB_tpl<float>& rBounds = pGeometryRenderer->GetBounds();
			if (!rBounds.IsReset())
			{
				return Vec3_tpl<float>(ZERO);
			}
		}
	}

	return Vec3_tpl<float>(ZERO);
}

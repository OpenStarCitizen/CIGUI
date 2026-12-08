#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LightSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LightRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cmath>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_LightSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_LightSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_LightSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_LightSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_LightSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_LightSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_LightSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_LightSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LightSceneNode.cpp:52;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LightSceneNode.cpp:53;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();

		static SRecordCreator<SBuildingBlocks_TransformerBaseDef> transformerBaseCreator;
		static SDataCoreFieldDesc transformerBaseDefs[] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_TransformerBaseDef::TypeName(),
			&transformerBaseCreator,
			transformerBaseDefs,
			0u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_TransformerBaseDef));

		static SRecordCreator<SBuildingBlocks_LookAtTransformerDef> lookAtCreator;
		static SDataCoreFieldDesc lookAtDefs[] =
		{
			SDataCoreFieldDesc::Create<SVec3Def>("position", offsetof(SBuildingBlocks_LookAtTransformerDef, m_position)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_LookAtTransformerDef::TypeName(),
			&lookAtCreator,
			lookAtDefs,
			1u,
			SBuildingBlocks_TransformerBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_LookAtTransformerDef));

		static SRecordCreator<SBuildingBlocks_OrbitTransformerDef> orbitCreator;
		static SDataCoreFieldDesc orbitDefs[] =
		{
			SDataCoreFieldDesc::Create<float>("distance", offsetof(SBuildingBlocks_OrbitTransformerDef, m_distance)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_OrbitTransformerDef::TypeName(),
			&orbitCreator,
			orbitDefs,
			1u,
			SBuildingBlocks_TransformerBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_OrbitTransformerDef));

		static SRecordCreator<SBuildingBlocks_LightParamsDef> lightParamsCreator;
		static SDataCoreFieldDesc lightParamsDefs[] =
		{
			SDataCoreFieldDesc::Create<float>("radius", offsetof(SBuildingBlocks_LightParamsDef, m_radius)),
			SDataCoreFieldDesc::Create<float>("bulbRadius", offsetof(SBuildingBlocks_LightParamsDef, m_bulbRadius)),
			SDataCoreFieldDesc::Create<float>("FOV", offsetof(SBuildingBlocks_LightParamsDef, m_frustumAngle)),
			SDataCoreFieldDesc::Create<float>("intensity", offsetof(SBuildingBlocks_LightParamsDef, m_intensity)),
			SDataCoreFieldDesc::Create<bool>("visibleShadows", offsetof(SBuildingBlocks_LightParamsDef, m_shadowCast)),
			SDataCoreFieldDesc::Create<bool>("useLegacyRotations", offsetof(SBuildingBlocks_LightParamsDef, m_useLegacyRotations)),
			SDataCoreFieldDesc::Create<EDatacoreLightImportance::Enum>("importance", offsetof(SBuildingBlocks_LightParamsDef, m_importance)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_LightParamsDef, m_color)),
			SDataCoreFieldDesc::Create<DCString>("image", offsetof(SBuildingBlocks_LightParamsDef, m_imagePath)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_LightParamsDef::TypeName(),
			&lightParamsCreator,
			lightParamsDefs,
			9u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_LightParamsDef));

		static SRecordCreator<SBuildingBlocks_LightDef> lightDefCreator;
		static SDataCoreFieldDesc lightDefDefs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_LightParamsDef>("light", offsetof(SBuildingBlocks_LightDef, m_light)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_TransformerBaseDef>>("transformer", offsetof(SBuildingBlocks_LightDef, m_transformer)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_LightDef::TypeName(),
			&lightDefCreator,
			lightDefDefs,
			2u,
			SBuildingBlocks_WidgetBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_LightDef));
	}
};

static _CBuildingBlocks_LightSceneNode_AutoRegister s___CBuildingBlocks_LightSceneNode_AutoRegister;

void SBuildingBlocks_LookAtTransformerDef::Apply(CBuildingBlocks_SceneNode& rSceneNode) const
{
	const Vec3 currentPos = rSceneNode.GetTranslation(eST_Local);
	const Vec3 targetPos(m_position.x, m_position.y, m_position.z);
	const Vec3 direction = (targetPos - currentPos).GetNormalizedSafe(Vec3(0.0f, 1.0f, 0.0f));
	const Quat lookAtRot = Quat::CreateRotationVDir(direction, 0.0f);
	const Ang3 euler(lookAtRot);
	rSceneNode.UpdateNumberField(EBuildingBlocksNumberField::OrientationX, RAD2DEG(euler.x));
	rSceneNode.UpdateNumberField(EBuildingBlocksNumberField::OrientationY, RAD2DEG(euler.y));
	rSceneNode.UpdateNumberField(EBuildingBlocksNumberField::OrientationZ, RAD2DEG(euler.z));
}

void SBuildingBlocks_OrbitTransformerDef::Apply(CBuildingBlocks_SceneNode& rSceneNode) const
{
	const Vec3 forward = rSceneNode.GetRotation(eST_Local).GetColumn1();
	const Vec3 orbitPos = -forward * m_distance;
	rSceneNode.UpdateNumberField(EBuildingBlocksNumberField::PosX, orbitPos.x);
	rSceneNode.UpdateNumberField(EBuildingBlocksNumberField::PosY, orbitPos.y);
	rSceneNode.UpdateNumberField(EBuildingBlocksNumberField::PosZ, orbitPos.z);
}

CBuildingBlocks_SceneNode* SBuildingBlocks_LightDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LightSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_LightSceneNode::StaticInitialize()
{
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LightBulbRadius] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LightSceneNode, m_localBulbRadius), 0x200000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LightIntensity] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LightSceneNode, m_localIntensity), 0x200000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LightFrustumAngle] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LightSceneNode, m_localFrustumAngle), 0x200000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LightRadius] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LightSceneNode, m_localRadius), 0x200000uLL, 0, 0, 0, 0, 0);

	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::LightImagePath] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LightSceneNode, m_localImagePath), 0x100000uLL, 0, 0, 0, 0, 0);

	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::LightColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LightSceneNode, m_localColor), 0x200000uLL, 0, 0, 0, 0, 0);
}

CBuildingBlocks_LightSceneNode::CBuildingBlocks_LightSceneNode(
	const SBuildingBlocks_LightDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rLightDef(&rDef)
	, m_localIntensity(rDef.m_light.m_intensity)
	, m_localRadius(rDef.m_light.m_radius)
	, m_localBulbRadius(rDef.m_light.m_bulbRadius)
	, m_localFrustumAngle(rDef.m_light.m_frustumAngle)
	, m_localImagePath(rDef.m_light.m_imagePath.c_str())
	, m_localColor(BuildingBlocks_GetColorFromDef(rDef.m_light.m_color, rEnvironment))
{
}

void CBuildingBlocks_LightSceneNode::OnPreUpdate()
{
	CBuildingBlocks_SceneNode::OnPreUpdate();

	if (IsDirty(4uLL))
	{
		CalculateTransformTree();
		if (m_rLightDef->m_transformer)
		{
			m_rLightDef->m_transformer->Apply(*this);
		}
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_LightSceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService)
{
	return new CBuildingBlocks_LightRenderer(*this, rEntityService);
}

uint8 CBuildingBlocks_LightSceneNode::GetSupportedRenderers() const
{
	return 1u;
}

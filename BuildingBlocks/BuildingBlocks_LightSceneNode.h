#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Cry3DEngine/I3DEngine.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIEntityService;

struct SBuildingBlocks_TransformerBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_TransformerBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TransformerBase";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override
	{
	}

	virtual void Apply(CBuildingBlocks_SceneNode& rSceneNode) const
	{
	}
};

struct SBuildingBlocks_LookAtTransformerDef : public SBuildingBlocks_TransformerBaseDef
{
	SVec3Def m_position;

	virtual ~SBuildingBlocks_LookAtTransformerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LookAtTransformer";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TransformerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TransformerBaseDef::TypeNameHash();
	}

	virtual void Apply(CBuildingBlocks_SceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_OrbitTransformerDef : public SBuildingBlocks_TransformerBaseDef
{
	float m_distance = 1.0f;

	virtual ~SBuildingBlocks_OrbitTransformerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_OrbitTransformer";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TransformerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TransformerBaseDef::TypeNameHash();
	}

	virtual void Apply(CBuildingBlocks_SceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_LightParamsDef : public IDataCoreStructure
{
	float m_radius = 5.0f;
	float m_bulbRadius = 0.1f;
	float m_frustumAngle = 45.0f;
	float m_intensity = 1.0f;
	bool m_shadowCast = false;
	bool m_useLegacyRotations = false;
	EDatacoreLightImportance::Enum m_importance = static_cast<EDatacoreLightImportance::Enum>(0);
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	DCString m_imagePath;

	virtual ~SBuildingBlocks_LightParamsDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LightParams";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override
	{
	}
};

struct SBuildingBlocks_LightDef : public SBuildingBlocks_WidgetBaseDef
{
	SBuildingBlocks_LightParamsDef m_light;
	DataCoreStructPtr<SBuildingBlocks_TransformerBaseDef> m_transformer;

	virtual ~SBuildingBlocks_LightDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLight";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Light;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Light";
	}
};

class CBuildingBlocks_LightSceneNode : public CBuildingBlocks_SceneNode
{
	friend class CBuildingBlocks_LightRenderer;

public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_LightSceneNode(
		const SBuildingBlocks_LightDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_LightSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field];
	}

protected:
	virtual void OnPreUpdate() override;
	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService) override;
	virtual uint8 GetSupportedRenderers() const override;

private:
	const SBuildingBlocks_LightDef* m_rLightDef;
	float m_localIntensity = 1.0f;
	float m_localRadius = 5.0f;
	float m_localBulbRadius = 0.1f;
	float m_localFrustumAngle = 45.0f;
	CryStringT<char> m_localImagePath;
	ColorB m_localColor;
};

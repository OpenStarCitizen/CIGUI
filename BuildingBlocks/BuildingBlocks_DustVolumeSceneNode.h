#pragma once

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Vector3.h>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;

struct SBuildingBlocks_WidgetDustVolumeDef : public SBuildingBlocks_WidgetBaseDef
{
	uint16 m_particleCount = 100;
	float m_particleDiameter = 1.0f;
	float m_alphaFadeOffMultiplier = 0.0f;
	float m_zoomFactor = 0.0f;
	SVec3Def m_translationOffset;
	EBuildingBlocks_DustParticleMovementRestriction::Enum m_movementRestriction = EBuildingBlocks_DustParticleMovementRestriction::None;

	virtual ~SBuildingBlocks_WidgetDustVolumeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetDustVolume";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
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

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Dust Volume";
	}

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_DustVolume;
	}
};

class CBuildingBlocks_DustVolumeSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_DustVolumeSceneNode(
		const SBuildingBlocks_WidgetDustVolumeDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_DustVolumeSceneNode() override = default;

protected:
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override;
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override;
	virtual IBuildingBlocksRenderer* CreateRenderer() override;

private:
	friend class CBuildingBlocks_DustVolumeRenderer;
	friend class _CBuildingBlocks_DustVolumeSceneNode_AutoRegister;

	const SBuildingBlocks_WidgetDustVolumeDef* m_rDustVolumeDef = nullptr;
	int64 m_localParticleCount = 0;
	int64 m_localMovementRestriction = 0;
	float m_localParticleDiameter = 0.0f;
	float m_localZoomFactor = 0.0f;
	float m_localTranslationOffsetX = 0.0f;
	float m_localTranslationOffsetY = 0.0f;
	float m_localTranslationOffsetZ = 0.0f;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "PickableObjects/PickableObjectBase.h"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Vector2.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <ICIGUI/RuntimeImageTypes.h>

struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIEntityService;
struct SDCTag;

struct SBuildingBlocks_RuntimeVolumeWidgetDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	RuntimeImageSource::Enum m_imageSource = static_cast<RuntimeImageSource::Enum>(0);
	EHolographicVolumeType::Enum m_volumeType = static_cast<EHolographicVolumeType::Enum>(0);
	DataCoreRecordRef<SDCTag> m_refPickableTag;
	float m_objectFadeDist = 0.0f;

	virtual ~SBuildingBlocks_RuntimeVolumeWidgetDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetRuntimeVolume";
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
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return static_cast<EBuildingBlocks_WidgetType>(23);
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - RuntimeVolume";
	}
};

class CBuildingBlocks_RuntimeVolumeSceneNode
	: public CBuildingBlocks_SceneNode
	, public IPickable_CursorInteractor
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_RuntimeVolumeSceneNode(
		const SBuildingBlocks_RuntimeVolumeWidgetDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_RuntimeVolumeSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual bool GetRequiresPickable() const override
	{
		return false;
	}

	virtual uint8 GetSupportedRenderers() const override
	{
		return 1u;
	}

	virtual bool ShouldPerformInteractions() const override;
	virtual void OnCursorEnter() override;
	virtual void OnCursorLeave() override;
	virtual void OnCursorDown(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr, bool doubleClick) override;
	virtual void OnCursorUp(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr) override;
	virtual void OnCursorWheel(float wheelDelta, IEntityPtr userPtr) override;

	AABB_tpl<float> GetVolumeLocalBounds() const;

	const SBuildingBlocks_RuntimeVolumeWidgetDef& GetVolumeDef() const
	{
		return *m_rRuntimeVolumeDef;
	}

	const STag& GetPickableTag() const
	{
		return m_pickableTag;
	}

protected:
	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService) override;
	virtual void OnRevived() override;

private:
	const SBuildingBlocks_RuntimeVolumeWidgetDef* m_rRuntimeVolumeDef = nullptr;
	STag m_pickableTag;
	int64 m_localSource = 0;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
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
#include <CryRenderer/IRenderToTexture.h>

struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIEntityService;
struct SDCTag;

struct SBuildingBlocks_HoloVolumeWidgetDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	SBuildingBlocks_PreviewSceneHoloVolumeDef m_previewScene;
	DataCoreRecordRef<SDCTag> m_refPickableTag;
	IRenderToTextureObject::ERenderType m_renderType = IRenderToTextureObject::eForward;
	EHolographicVolumeType::Enum m_volumeType = static_cast<EHolographicVolumeType::Enum>(0);
	float m_objectFadeDist = 0.0f;
	float m_coordinateSpace = 0.0f;
	bool m_enableSSDO = true;
	bool m_enableSubsurfaceScattering = false;
	bool m_enableTAA = true;

	virtual ~SBuildingBlocks_HoloVolumeWidgetDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetHoloVolume";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return static_cast<EBuildingBlocks_WidgetType>(12);
	}

	virtual const char* DebugGUI_GetTypeName() const override;
};

class CBuildingBlocks_HoloVolumeSceneNode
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

	CBuildingBlocks_HoloVolumeSceneNode(
		const SBuildingBlocks_HoloVolumeWidgetDef& rHoloVolumeDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_SceneNode(rHoloVolumeDef, rEnvironment, rNamespaceURL)
		, m_rHoloVolumeDef(&rHoloVolumeDef)
		, m_localCoordinateSpace(rHoloVolumeDef.m_coordinateSpace)
	{
	}

	virtual ~CBuildingBlocks_HoloVolumeSceneNode() override = default;

	virtual const IBuildingBlocks_PreviewSceneBaseDef& GetHostPreviewSceneDef() const override;
	virtual SBuildingBlocksPreviewSceneID GetHostPreviewSceneUID() const override;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kBooleanFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kColorFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kIntegerFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kLocalizationFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kNumberFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kStringFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual bool DoesSupportCursor() const override
	{
		return false;
	}

	virtual bool GetRequiresPickable() const override
	{
		return false;
	}

	virtual uint8 GetSupportedRenderers() const override
	{
		return RendererBit(static_cast<EBuildingBlocks_RendererType::Enum>(1));
	}

	virtual bool ShouldPerformInteractions() const override;
	virtual void OnCursorEnter() override;
	virtual void OnCursorLeave() override;
	virtual void OnCursorDown(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr, bool doubleClick) override;
	virtual void OnCursorUp(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr) override;
	virtual void OnCursorWheel(float wheelDelta, IEntityPtr userPtr) override;

	AABB_tpl<float> GetVolumeLocalBounds() const;

	const SBuildingBlocks_HoloVolumeWidgetDef& GetVolumeDef() const
	{
		return *m_rHoloVolumeDef;
	}

	const STag& GetPickableTag() const
	{
		return m_pickableTag;
	}

protected:
	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService) override;
	virtual void OnRevived() override;

public:
	const SBuildingBlocks_HoloVolumeWidgetDef* m_rHoloVolumeDef = nullptr;
	float m_localCoordinateSpace = 0.0f;
	STag m_pickableTag;
};

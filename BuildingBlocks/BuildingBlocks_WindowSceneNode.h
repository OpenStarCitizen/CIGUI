#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryRenderer/IRenderToTexture.h>

struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPrimitiveRenderNode;
struct SGrabCameraControlParams;
struct SDCTag;

struct SBuildingBlocks_WindowCameraDef : public IDataCoreStructure
{
	float m_fov = 0.0f;

	virtual ~SBuildingBlocks_WindowCameraDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WindowCamera";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}
};

struct SBuildingBlocks_WindowWidgetDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	SBuildingBlocks_PreviewSceneRttWindowDef m_previewScene;
	DataCoreRecordRef<SDCTag> m_refPickableTag;
	SBuildingBlocks_WindowCameraDef m_camera;
	IRenderToTextureObject::ERenderType m_renderType = IRenderToTextureObject::eForward;
	float m_fadeTime = 0.0f;
	float m_loadDelay = 0.0f;
	float m_coordinateSpace = 0.0f;
	bool m_isStatic = false;
	DataCoreRecordRef<SGrabCameraControlParams> m_grabCameraControlParams;

	virtual ~SBuildingBlocks_WindowWidgetDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetWindow";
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

	virtual const char* DebugGUI_GetTypeName() const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Window;
	}
};

class CBuildingBlocks_WindowSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_WindowSceneNode(
		const SBuildingBlocks_WindowWidgetDef& rWindowDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_SceneNode(rWindowDef, rEnvironment, rNamespaceURL)
		, m_rWindowDef(&rWindowDef)
		, m_localCameraFOV(rWindowDef.m_camera.m_fov)
		, m_localCoordinateSpace(rWindowDef.m_coordinateSpace)
	{
	}

	virtual ~CBuildingBlocks_WindowSceneNode() override = default;

	virtual const IBuildingBlocks_PreviewSceneBaseDef& GetHostPreviewSceneDef() const override;
	virtual SBuildingBlocksPreviewSceneID GetHostPreviewSceneUID() const override;
	virtual int GetRTTOID() const override;

protected:
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kColorFieldUpdaterSettings[field];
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

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kStringFieldUpdaterSettings[field];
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

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kIntegerFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			return CBuildingBlocks_SceneNode::s_kBooleanFieldUpdaterSettings[field];
		}
		return rSettings;
	}

	virtual bool DoesSupportCursor() const override { return false; }
	virtual bool ShouldCreate2DRenderer() const override { return false; }
	virtual void OnRevived() override;
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService) override;

public:
	const SBuildingBlocks_WindowWidgetDef* m_rWindowDef = nullptr;
	STag m_pickableTag;
	float m_localCameraFOV = 0.0f;
	float m_localCoordinateSpace = 0.0f;
};

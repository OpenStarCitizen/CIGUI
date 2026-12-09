#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/Math/Cry_Vector2.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <memory>
#include <vector>

class CBuildingBlocks_CardManager;
class CBuildingBlocks_CardRenderer;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPrimitiveRenderNode;
struct IPickableObject;
struct SNavigableElement;

struct SBuildingBlocks_CardTextureWidgetDef : public SBuildingBlocks_WidgetBaseDef
{
	virtual ~SBuildingBlocks_CardTextureWidgetDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetCardTexture";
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

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual const char* GetTypeName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const char* GetInheritsFromName() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override;
	virtual EBuildingBlocks_WidgetType::Enum GetWidgetType() const override;
};

struct SBuildingBlocks_CardWidgetDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	SBuildingBlocks_GhostPrimitiveSettingsDef m_ghostPrimitiveSettings;
	float m_constantScale = 1.0f;
	int8 m_textureGroup = 0;
	bool m_flipHorizontal = false;
	bool m_flipVertical = false;
	bool m_isFacingCamera = false;
	bool m_hasPerspective = false;

	virtual ~SBuildingBlocks_CardWidgetDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetCard";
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

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual const char* GetTypeName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual EBuildingBlocks_WidgetType::Enum GetWidgetType() const override;
	virtual void Development_DoValidation() const override;
};

class CBuildingBlocks_CardTextureElementSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_CardTextureElementSceneNode(
		const SBuildingBlocks_CardTextureWidgetDef& rCardTextureDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CardTextureElementSceneNode() override = default;

	static void StaticInitialize();

	virtual SBuildingBlocksPreviewSceneID GetHostPreviewSceneUID() const override;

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

	const SBuildingBlocks_CardTextureWidgetDef* m_rCardTextureDef = nullptr;
};

class CBuildingBlocks_CardSceneNode : public CBuildingBlocks_SceneNode
{
	friend class CBuildingBlocks_CardManager;
	friend class CBuildingBlocks_CardRenderer;

public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_CardSceneNode(
		const SBuildingBlocks_CardWidgetDef& rCardDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CardSceneNode() override;

	static void StaticInitialize();

	virtual int GetRTTOID() const override;
	virtual bool GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) override;
	virtual Vec3 GetNavigablePosition() const override;

	CBuildingBlocks_CardTextureElementSceneNode* GetTextureElement() const
	{
		return m_pTextureElement;
	}

	uint32 GetPrimSlot() const;
	int8 GetTextureGroup() const;
	Vec2_tpl<float> GetTextureSize(bool currentSize) const;
	float GetContentScalar() const;
	void UpdateTextureElement(
		const Vec2_tpl<float>& pos,
		const Vec2_tpl<float>& uvStart,
		const Vec2_tpl<float>& uvSize,
		const Vec2_tpl<float>& scalars);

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

	virtual void OnPostInitialize() override;
	virtual void OnPreDelete() override;
	virtual void OnCallFunction(uint8 functionID) override;
	virtual void OnPostUpdate() override;
	virtual void OnSizeChange(const Vec3& rPreviousSize) override;
	virtual void OnRendererActivated() override;
	virtual void OnRendererDeactivated() override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;
	virtual void OnRevived() override;
	virtual void UpdateSizeBehavior() override;
	virtual Vec3 CalculateAutosizeDimensions() override;
	virtual uint64 GetInitialNonDirtyFlags() const override;
	virtual bool OnShouldBeCulled() const override;
	virtual IPickableObject* CreatePickable() override;
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService) override;
	virtual uint8 GetSupportedRenderers() const override;
	virtual bool DoesSupportCursor() const override { return false; }
	virtual bool ShouldCreate2DRenderer() const override { return false; }
	virtual Vec2 CalcScreenPosition() const override;

	float m_localConstantScale = 1.0f;
	float m_localGhostPrimAlphaFactor = 1.0f;
	float m_localGhostPrimAlphaClamp = 0.0f;
	float m_localGhostPrimScaleFactor = 1.0f;
	int8 m_localTextureGroup = 0;
	int m_localGhostPrimCount = 0;
	float m_localGhostPrimRearOffset = 0.0f;
	bool m_localFlipHorizontal = false;
	bool m_localFlipVertical = false;
	bool m_localIsFacingCamera = false;
	bool m_localHasPerspective = false;
	const SBuildingBlocks_CardWidgetDef* m_rCardDef = nullptr;
	std::unique_ptr<SBuildingBlocks_CardTextureWidgetDef> m_pTextureElementDef;
	CBuildingBlocks_CardTextureElementSceneNode* m_pTextureElement = nullptr;
	Vec3_tpl<float> m_uvCenter = Vec3_tpl<float>(0.0f, 0.0f, 0.0f);
	int m_RTTOID = -1;
	uint32 m_currentTextureGroup = 0u;
	float m_pxPerMeter = 1.0f;
	bool m_useRTTCamera : 1;
};

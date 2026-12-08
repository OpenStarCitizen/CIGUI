#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <vector>

class IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPaintRenderNode;
struct SNavigableElement;

struct SBuildingBlocks_ColorPicker : public IDataCoreStructure
{
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_markerNodeDef;
	DCString m_anchorXVariableURL;
	DCString m_anchorYVariableURL;
	DCString m_outputColorVariableURL;

	virtual ~SBuildingBlocks_ColorPicker() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorPicker";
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

struct SBuildingBlocks_WidgetImageDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_imagePath;
	DataCoreArray<SBuildingBlocks_ColorPicker> m_colorPickers;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_colorTransform;
	DCString m_colorPickerHandleIndexURL;
	EBuildingBlocks_ImageScalingMethod::Enum m_imageScalingMethod = EBuildingBlocks_ImageScalingMethod::Stretch;
	uint32 m_colorSearchStepX = 4u;
	uint32 m_colorSearchStepY = 4u;
	float m_containPositionX = 0.5f;
	float m_containPositionY = 0.5f;
	bool m_flipHorizontal = false;
	bool m_flipVertical = false;
	float m_colorPickerStepSizeX = 0.0f;
	float m_colorPickerStepSizeY = 0.0f;
	CryStringT<char> m_validImagePath;

	virtual ~SBuildingBlocks_WidgetImageDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetImage";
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

	virtual void PostLoad() override;
	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Image;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Image";
	}

	virtual void ClearCloneTarget() override;
	virtual void GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const override;
};

class CBuildingBlocks_ImageSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_ImageSceneNode(
		const SBuildingBlocks_WidgetImageDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_ImageSceneNode() override = default;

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

	virtual bool CanMultiSelect() const override;
	virtual bool GetIsNavigable() const override;
	virtual bool GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) override;
	virtual bool CanBeHeld() const override;

protected:
	virtual void OnSizeChange(const Vec3& rPreviousSize) override;
	virtual void OnPostInitialize() override;
	virtual void OnPreUpdate() override;
	virtual void OnCursorMove(const Vec3& rPos, IEntityPtr userPtr) override;
	virtual void OnButtonDown(int buttonId, const Vec3& rPos, IEntityPtr userPtr) override;
	virtual void OnButtonUp(int buttonId, const Vec3& rPos, IEntityPtr userPtr) override;
	virtual void OnClearNamespace() override;
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	virtual void OnSetFocused(bool bFocused) override;
	virtual void OnKilled() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;
	virtual void OnUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual uint64 GetInitialNonDirtyFlags() const override;
	virtual uint64 GetDirtyFlagsWhenActivated() const override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;
	virtual uint8 GetSupportedRenderers() const override;
	virtual bool IsWithinShapeBounds(const Vec2& rNormalisedCursorPos) const override;
	virtual Vec2 CalcScreenPosition() const override;

private:
	struct SColorPick
	{
		struct SHandle
		{
			CBuildingBlocks_SceneNode* m_pSceneNode = nullptr;
			CBindingsURL m_colorVariableURL;
			CBindingsURL m_anchorXURL;
			CBindingsURL m_anchorYURL;
		};

		std::vector<SHandle> m_handles;
		CBindingsURL m_selectedHandleIndexURL;
		int64 m_selectedHandleIndex = -1;
	};

	void Activate(bool activate);
	void UpdateColor();
	Color_tpl<float> GetColorUnderCursor(const Vec2& rPos) const;
	Vec2 GetCursorPosFromColor(const ColorB& rTargetColor) const;

	const SBuildingBlocks_WidgetImageDef* m_rImageDef = nullptr;
	ColorB m_localColor;
	CryStringT<char> m_localImagePath;
	CryStringT<char> m_localAnchorXURL0;
	CryStringT<char> m_localAnchorYURL0;
	CryStringT<char> m_localColorVariableURL0;
	float m_localContainPositionX = 0.5f;
	float m_localContainPositionY = 0.5f;
	float m_localColorPickerStepSizeX = 0.0f;
	float m_localColorPickerStepSizeY = 0.0f;
	int64 m_localImageScalingMethod = EBuildingBlocks_ImageScalingMethod::Stretch;
	bool m_localFlipHorizontal = false;
	bool m_localFlipVertical = false;
	SColorPick m_colorPick;
	bool m_isActivated = false;
};

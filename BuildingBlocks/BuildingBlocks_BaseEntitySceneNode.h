#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/CryString.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Geo.h>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct IDebugGUI;

class CBuildingBlocks_BaseEntitySceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_BaseEntitySceneNode(
		const SBuildingBlocks_WidgetBaseEntityDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_BaseEntitySceneNode() override = default;

	static void StaticInitialize();

protected:
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		return rSettings.IsValid() ? rSettings : CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		return rSettings.IsValid() ? rSettings : CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		return rSettings.IsValid() ? rSettings : CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		return rSettings.IsValid() ? rSettings : CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		return rSettings.IsValid() ? rSettings : CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		return rSettings.IsValid() ? rSettings : CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual uint64 GetInitialNonDirtyFlags() const override;
	virtual void DebugGUI_OnDrawDirtyFlags(IDebugGUI& rDebugGUI) const override;
	virtual uint8 GetSupportedRenderers() const override;

protected:
	Ang3_tpl<float> m_localContentOrientation;
	ColorB m_glowColor;
	ColorB m_tintColor;
	ColorB m_silhouetteColor;
	CryStringT<char> m_localGeometryTag;
	CryStringT<char> m_localMaterialPath;
	CryStringT<char> m_localLoadoutNames[4];
	CryStringT<char> m_localTintPalettePath;
	float m_glowAmount;
	float m_interferenceAmount;
	float m_silhouetteWidth;
	float m_tintStrength;
	float m_localWear;
	float m_localDirt;
	float m_localContentScaleLimitMin;
	float m_localContentScaleLimitMax;
	float m_localDissolveOpacity;
	int64 m_localImageSource;
	bool m_silhouetteEnabled;
	bool m_silhouetteEnableDrawInGeneralPass;
	bool m_localUseCustomPivot;
	const int s_kMaxLoadoutElements;
};

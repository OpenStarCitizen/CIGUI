#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKitWidgets_def.inl"

class CBuildingBlocks_TextureBaseSceneNode : public CBuildingBlocks_CanvasSceneNode
{
	friend class _CBuildingBlocks_TextureBaseSceneNode_AutoRegister;

public:
	CBuildingBlocks_TextureBaseSceneNode(
		const SBuildingBlocks_TextureBaseDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_TextureBaseSceneNode() override = default;

protected:
	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kColorFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kLocalizationFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kStringFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kNumberFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kIntegerFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kBooleanFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual void OnCallFunction(uint8 funcId) override;
	virtual void OnRevived() override;

private:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_TextureBaseDef* m_rComponentDef;
	int64 m_textureBehaviorWidth = 1;
	int64 m_textureBehaviorHeight = 1;
	float m_textureWidth = 1.0f;
	float m_textureHeight = 1.0f;
	float m_textureRotation = 0.0f;
	int64 m_localTextureOrientation = 0;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/IDataCore.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetLightSettingDef : public IDataCoreStructure
{
	bool m_enabled = false;
	float m_pitchAngle = 0.0f;
	float m_yawAngle = 0.0f;
	float m_lightRadius = 0.0f;
	float m_bulbRadius = 0.0f;
	float m_fov = 0.0f;
	float m_intensity = 0.0f;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;

	virtual ~SBuildingBlocks_WidgetLightSettingDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLightSetting";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);
};

struct SBuildingBlocks_WidgetLightingDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_WidgetLightSettingDef m_primarySettings;
	SBuildingBlocks_WidgetLightSettingDef m_secondarySettings;
	SBuildingBlocks_WidgetLightSettingDef m_tertiarySettings;

	virtual ~SBuildingBlocks_WidgetLightingDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLighting";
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
		return SBuildingBlocks_WidgetCanvasDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Widget - Lighting";
	}
};

class CBuildingBlocks_LightingSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_LightingSceneNode(
		const SBuildingBlocks_WidgetLightingDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_LightingSceneNode() override = default;

	virtual void PostCreateBindingsOperations() override;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	void SetFields(
		CBuildingBlocks_SceneNode* pNode,
		const SBuildingBlocks_WidgetLightSettingDef& rSettingsDef,
		const Color_tpl<uint8>& defaultColor);

	const SBuildingBlocks_WidgetLightingDef* m_rComponentDef;
};

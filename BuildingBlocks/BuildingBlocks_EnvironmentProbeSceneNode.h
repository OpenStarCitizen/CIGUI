#pragma once

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryString/CryString.h>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIEntityService;

struct SBuildingBlocks_EnvironmentProbeDef : public SBuildingBlocks_WidgetBaseDef
{
	float m_probeRadius = 0.0f;
	float m_probeIntensity = 1.0f;
	DCString m_specularImagePath;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_probeColor;

	virtual ~SBuildingBlocks_EnvironmentProbeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetEnvironmentProbe";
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
		return "Element - Environment Probe";
	}

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_EnvironmentProbe;
	}
};

class CBuildingBlocks_EnvironmentProbeSceneNode : public CBuildingBlocks_SceneNode
{
public:
	CBuildingBlocks_EnvironmentProbeSceneNode(
		const SBuildingBlocks_EnvironmentProbeDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_EnvironmentProbeSceneNode() override = default;

	virtual void OnRevived() override;
	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService) override;

private:
	friend class CBuildingBlocks_EnvironmentProbeRenderer;

	const SBuildingBlocks_EnvironmentProbeDef* m_rDef = nullptr;
	CryStringT<char> m_diffuseImagePath;
};

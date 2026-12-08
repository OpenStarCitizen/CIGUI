#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TextureBaseSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetBodyBackgroundDef : public SBuildingBlocks_TextureBaseDef
{
	EBuildingBlocks_BackgroundType::Enum m_backgroundType = EBuildingBlocks_BackgroundType::None;

	virtual ~SBuildingBlocks_WidgetBodyBackgroundDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetBodyBackground";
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
		return SBuildingBlocks_TextureBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TextureBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Widget - Background";
	}
};

class CBuildingBlocks_BodyBackgroundWidgetSceneNode : public CBuildingBlocks_TextureBaseSceneNode
{
public:
	CBuildingBlocks_BodyBackgroundWidgetSceneNode(
		const SBuildingBlocks_WidgetBodyBackgroundDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_BodyBackgroundWidgetSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetBodyBackgroundDef* m_rComponentDef;
};

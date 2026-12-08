#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TextureBaseSceneNode.h"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetForegroundOverlayDef : public SBuildingBlocks_TextureBaseDef
{
	virtual ~SBuildingBlocks_WidgetForegroundOverlayDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetForegroundOverlay";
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
		return "Widget - ForegroundOverlay";
	}
};

class CBuildingBlocks_ForegroundOverlayWidgetSceneNode : public CBuildingBlocks_TextureBaseSceneNode
{
public:
	CBuildingBlocks_ForegroundOverlayWidgetSceneNode(
		const SBuildingBlocks_WidgetForegroundOverlayDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_ForegroundOverlayWidgetSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetForegroundOverlayDef* m_rComponentDef;
};

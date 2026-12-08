#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetSeparatorDef : public SBuildingBlocks_WidgetCanvasDef
{
	EBuildingBlocks_AxisDirection::Enum m_direction = EBuildingBlocks_AxisDirection::Horizontal;
	EBuildingBlocks_SeparatorStyle::Enum m_style = EBuildingBlocks_SeparatorStyle::Primary;
	EBuildingBlocks_FlipDirection::Enum m_flip = EBuildingBlocks_FlipDirection::None;

	virtual ~SBuildingBlocks_WidgetSeparatorDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetSeparator";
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
		return "Widget - Separator";
	}
};

class CBuildingBlocks_SeparatorWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_SeparatorWidgetSceneNode(
		const SBuildingBlocks_WidgetSeparatorDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetSeparatorDef* m_rComponentDef;
};

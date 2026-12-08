#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_ComponentCustomButtonSecondaryDef : public SBuildingBlocks_WidgetCanvasDef
{
	EBuildingBlocks_FillStyle::Enum m_fillStyle = EBuildingBlocks_FillStyle::Primary;

	virtual ~SBuildingBlocks_ComponentCustomButtonSecondaryDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentCustomButtonSecondary";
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
		return "Component - Custom Button Secondary";
	}
};

class CBuildingBlocks_CustomButtonSecondaryComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_CustomButtonSecondaryComponentSceneNode(
		const SBuildingBlocks_ComponentCustomButtonSecondaryDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CustomButtonSecondaryComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_ComponentCustomButtonSecondaryDef* m_rComponentDef;
};

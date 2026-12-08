#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TogglerBaseSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_ComponentToggleButtonDef : public SBuildingBlocks_TogglerBaseDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentCaptionPropertiesDef m_captionProperties;
	EBuildingBlocks_TextAlignment::Enum m_alignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);

	virtual ~SBuildingBlocks_ComponentToggleButtonDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentToggleButton";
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
		return SBuildingBlocks_TogglerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TogglerBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Component - Toggle Button";
	}
};

class CBuildingBlocks_ToggleButtonComponentSceneNode : public CBuildingBlocks_TogglerBaseSceneNode
{
public:
	CBuildingBlocks_ToggleButtonComponentSceneNode(
		const SBuildingBlocks_ComponentToggleButtonDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_ToggleButtonComponentSceneNode() override = default;

private:
	const SBuildingBlocks_ComponentToggleButtonDef* m_rComponentDef;
};

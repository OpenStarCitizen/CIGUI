#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TogglerBaseSceneNode.h"
#include "Defs/BuildingBlocksModularKitWidgets_def.inl"
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetToggleControlDef : public SBuildingBlocks_TogglerBaseDef
{
	virtual ~SBuildingBlocks_WidgetToggleControlDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetToggleControl";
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
		return "Widget - Toggle Control";
	}
};

class CBuildingBlocks_ToggleControlWidgetSceneNode : public CBuildingBlocks_TogglerBaseSceneNode
{
public:
	CBuildingBlocks_ToggleControlWidgetSceneNode(
		const SBuildingBlocks_WidgetToggleControlDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("1ddc8eeb-772e-44d9-a48b-a26df692753c"));
		SetField(
			EBuildingBlocksStringField::CanvasReferenceRecord,
			CryStringT<char>("6b398e23-e94f-4975-b73c-19484c00b06a"),
			static_cast<EFieldModifyReason::Enum>(1));
	}

private:
	const SBuildingBlocks_WidgetToggleControlDef* m_rComponentDef;
};

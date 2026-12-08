#pragma once

#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetLoadingIndicatorDef : public SBuildingBlocks_WidgetCanvasDef
{
	virtual ~SBuildingBlocks_WidgetLoadingIndicatorDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLoadingIndicator";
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
		return "Widget - Loading Indicator";
	}
};

class CBuildingBlocks_LoadingIndicatorWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_LoadingIndicatorWidgetSceneNode(
		const SBuildingBlocks_WidgetLoadingIndicatorDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("3079cc12-2784-40e9-98b1-ed548f7e1901"));
		SetField(
			EBuildingBlocksStringField::CanvasReferenceRecord,
			CryStringT<char>("75d5c741-bbf5-47db-8016-f0f8738d140a"),
			static_cast<EFieldModifyReason::Enum>(1));
	}
};

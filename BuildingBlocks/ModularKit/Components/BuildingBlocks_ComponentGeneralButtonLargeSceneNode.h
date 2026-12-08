#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_ComponentGeneralButtonLargeDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentIconPropertiesDef m_iconProperties;
	EBuildingBlocks_LayoutPolicyType::Enum m_layoutPolicy = static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0);

	virtual ~SBuildingBlocks_ComponentGeneralButtonLargeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentGeneralButtonLarge";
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
		return "Component - General Button Large";
	}
};

class CBuildingBlocks_GeneralButtonLargeComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_GeneralButtonLargeComponentSceneNode(
		const SBuildingBlocks_ComponentGeneralButtonLargeDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_GeneralButtonLargeComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_ComponentGeneralButtonLargeDef* m_rComponentDef;
};

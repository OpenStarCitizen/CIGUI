#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TogglerBaseSceneNode.h"
#include "Defs/BuildingBlocksModularKitWidgets_def.inl"
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetRadioControlDef : public SBuildingBlocks_TogglerBaseDef
{
	virtual ~SBuildingBlocks_WidgetRadioControlDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetRadioControl";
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
		return "Widget - Radio Control";
	}
};

class CBuildingBlocks_RadioControlWidgetSceneNode : public CBuildingBlocks_TogglerBaseSceneNode
{
public:
	CBuildingBlocks_RadioControlWidgetSceneNode(
		const SBuildingBlocks_WidgetRadioControlDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("e31d8510-1c3d-42f4-b1aa-d10169486dc3"));
		SetField(
			EBuildingBlocksStringField::CanvasReferenceRecord,
			CryStringT<char>("97af668b-50e1-4cd3-93d0-7f90449e9eb4"),
			static_cast<EFieldModifyReason::Enum>(1));
	}

private:
	const SBuildingBlocks_WidgetRadioControlDef* m_rComponentDef;
};

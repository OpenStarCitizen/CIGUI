#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetLinearProgressMeterDef : public SBuildingBlocks_WidgetCanvasDef
{
	EBuildingBlocks_AxisDirection::Enum m_direction = EBuildingBlocks_AxisDirection::Horizontal;
	EBuildingBlocks_ProgressMeterState::Enum m_meterState = EBuildingBlocks_ProgressMeterState::Static;
	float m_progress = 0.0f;
	bool m_reverseDirection = false;

	virtual ~SBuildingBlocks_WidgetLinearProgressMeterDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLinearProgressMeter";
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
		return "Widget - Linear Progress Meter";
	}
};

class CBuildingBlocks_LinearProgressMeterWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_LinearProgressMeterWidgetSceneNode(
		const SBuildingBlocks_WidgetLinearProgressMeterDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_LinearProgressMeterWidgetSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetLinearProgressMeterDef* m_rComponentDef;
};

#pragma once

#include "Bindings/BindingsURL.h"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Memory/TempAllocator.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <vector>

class CBindingsDynamicURL;
class CBuildingBlocks_CanvasSceneNode;
class CBuildingBlocks_SceneNode;
struct IBindingsNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_WidgetBaseDef;

struct SBuildingBlocks_NodeDef : public IDataCoreStructure
{
	CBindingsURL m_nodeURL;

	virtual ~SBuildingBlocks_NodeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Node";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_Node").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_Node";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	virtual IBindingsNode* CreateOperation(const CBindingsURL& rUrl, IBuildingBlocksCanvasEnvironment& rEnvironment) const
	{
		return nullptr;
	}

	virtual size_t GetOperationTargetCount() const
	{
		return 0;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const
	{
		return nullptr;
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const
	{
		return nullptr;
	}

	virtual uint16 GetFieldTargetModifierIndex() const
	{
		return 0;
	}

	virtual bool HasOperationTargets() const
	{
		return false;
	}

	virtual bool HasCyclicTarget(std::vector<const SBuildingBlocks_NodeDef*, TempAllocator<const SBuildingBlocks_NodeDef*>>& rVisited) const
	{
		return false;
	}

	virtual void ClearTargets() const {}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const
	{
		rResult = "?";
	}

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rOutDynamicUrl, const CBindingsURL& rBaseUrl) const
	{
		return false;
	}

	virtual const char* BindingGetName() const
	{
		return "";
	}

	virtual bool BindingIsTimeStamp() const
	{
		return false;
	}

	virtual bool BindingIsPulled() const
	{
		return false;
	}

	virtual bool BindingIsWatched() const
	{
		return false;
	}

	virtual bool BindingInheritsNamespace() const
	{
		return false;
	}

	virtual bool IsParameterNode() const
	{
		return false;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasSceneNode) const {}
	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const {}

	virtual Color_tpl<float> GetDebugColor() const
	{
		return Color_tpl<float>(0.50199997f, 0.50199997f, 0.50199997f, 1.0f);
	}
};

#pragma once

#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/CryFixedString.h>
#include <CryCore/StringHash.h>
#include <vector>

class CBindingsURL;
struct IBindingsNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_NodeDef;

struct SBindingsOperations_BaseDef : public SBuildingBlocks_NodeDef
{
	SBindingsOperations_BaseDef()
		: m_createdAtRuntime(true)
	{
	}

	virtual ~SBindingsOperations_BaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_Node";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_NodeDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_Node", bDoPostLoad, sizeof(SBindingsOperations_BaseDef));
	}

	virtual IBindingsNode* CreateOperation(const CBindingsURL& rNamespace, IBuildingBlocksCanvasEnvironment* pEnvironment) const override;
	virtual size_t GetOperationTargetCount() const override;
	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const override;
	virtual bool HasCyclicTarget(std::vector<const SBuildingBlocks_NodeDef*, TempAllocator<const SBuildingBlocks_NodeDef*>>& comparisonVector) const override;
	virtual void ClearTargets() override;

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const
	{
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const
	{
	}

	virtual void OnPostLoad()
	{
	}

	virtual void DebugGUI_FetchOperationText(
		const std::vector<SBindingsVariantVariable>& rArgs,
		const SBindingsVariantVariable& rOutput,
		CryStackStringT<char, 512>& rNameResult,
		CryStackStringT<char, 512>& rTooltipResult) const;

	std::vector<const SBuildingBlocks_NodeDef*> m_opTargets;
	bool m_createdAtRuntime;
};

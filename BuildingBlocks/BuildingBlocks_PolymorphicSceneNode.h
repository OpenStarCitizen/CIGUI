#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/DataCore/DataCoreStructPtr.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>

class IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_IntegerWidgetPairDef : public IDataCoreStructure
{
	int64 m_first = 0;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_second;

	virtual ~SBuildingBlocks_IntegerWidgetPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_IntegerWidgetPairDef";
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
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		CStringHash result;
		result.m_hash = 0;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}
};

struct SBuildingBlocks_WidgetPolymorphicDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_variableName;
	DataCoreArray<SBuildingBlocks_IntegerWidgetPairDef> m_targetList;

	virtual ~SBuildingBlocks_WidgetPolymorphicDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetPolymorphic";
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
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Polymorphic;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Polymorphic";
	}

	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_PolymorphicSceneNode : public CBuildingBlocks_SceneNode
{
public:
	CBuildingBlocks_PolymorphicSceneNode(
		const SBuildingBlocks_WidgetPolymorphicDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rPolymorphicDef(&rDef)
	{
	}

	virtual ~CBuildingBlocks_PolymorphicSceneNode() override = default;

protected:
	virtual void OnPostInitialize() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnClearNamespace() override;
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;

private:
	const SBuildingBlocks_WidgetPolymorphicDef* m_rPolymorphicDef = nullptr;
	CBuildingBlocks_SceneNode* m_pClonedTargetNode = nullptr;
	CBindingsURL m_variableURL;
	bool m_bInstantiatingTarget = false;
};

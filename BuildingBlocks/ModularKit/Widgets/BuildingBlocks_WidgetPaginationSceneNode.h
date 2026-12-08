#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetPaginationDef : public SBuildingBlocks_WidgetCanvasDef
{
	bool m_showFirstPageButton = false;
	bool m_showPreviousPageButton = false;
	bool m_showNextPageButton = false;
	bool m_showLastPageButton = false;
	DCString m_pageNumberURL;
	DCString m_numPagesURL;

	virtual ~SBuildingBlocks_WidgetPaginationDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetPagination";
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
		return "Widget - Pagination Controls";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_WidgetPaginationDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<bool>("showFirstPageButton", offsetof(SBuildingBlocks_WidgetPaginationDef, m_showFirstPageButton)),
			SDataCoreFieldDesc::Create<bool>("showPreviousPageButton", offsetof(SBuildingBlocks_WidgetPaginationDef, m_showPreviousPageButton)),
			SDataCoreFieldDesc::Create<bool>("showNextPageButton", offsetof(SBuildingBlocks_WidgetPaginationDef, m_showNextPageButton)),
			SDataCoreFieldDesc::Create<bool>("showLastPageButton", offsetof(SBuildingBlocks_WidgetPaginationDef, m_showLastPageButton)),
			SDataCoreFieldDesc::Create<DCString>("pageNumberURL", offsetof(SBuildingBlocks_WidgetPaginationDef, m_pageNumberURL)),
			SDataCoreFieldDesc::Create<DCString>("numPagesURL", offsetof(SBuildingBlocks_WidgetPaginationDef, m_numPagesURL)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			6u,
			"BuildingBlocks_WidgetCanvas",
			bDoPostLoad,
			sizeof(SBuildingBlocks_WidgetPaginationDef));
	}
};

class CBuildingBlocks_PaginationWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_PaginationWidgetSceneNode(
		const SBuildingBlocks_WidgetPaginationDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		SetField(
			EBuildingBlocksStringField::CanvasReferenceRecord,
			CryStringT<char>("b8393c45-e2a6-4bd6-9f43-a2f5f3badc36"),
			static_cast<EFieldModifyReason::Enum>(1));
	}

protected:
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetPaginationDef* m_rComponentDef;
};

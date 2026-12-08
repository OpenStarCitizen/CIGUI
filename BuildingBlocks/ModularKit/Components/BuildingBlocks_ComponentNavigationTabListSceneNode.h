#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TabListBaseSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntitySystem.h>

struct SBuildingBlocks_ComponentNavigationTabListDef : public SBuildingBlocks_TabListBaseDef
{
	SBuildingBlocks_ComponentNavigationTabListDef() = default;
	virtual ~SBuildingBlocks_ComponentNavigationTabListDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentNavigationTabList";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentNavigationTabList").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override;

	virtual CBuildingBlocks_TabListBaseSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ComponentNavigationTabListDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_TabListBase", bDoPostLoad, sizeof(SBuildingBlocks_ComponentNavigationTabListDef));
	}
};

class CBuildingBlocks_NavigationTabListComponentSceneNode : public CBuildingBlocks_TabListBaseSceneNode
{
public:
	CBuildingBlocks_NavigationTabListComponentSceneNode(const SBuildingBlocks_ComponentNavigationTabListDef& rDef, IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_TabListBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("ddad500b-ec0a-4ee7-a2c3-79bf05f9f9fe"));
		if (rDef.m_direction == EBuildingBlocks_AxisDirection::Vertical)
		{
			SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("89bd1bd7-14b2-4897-903f-c80c284eebbb"), static_cast<EFieldModifyReason::Enum>(1));
		}
		else
		{
			SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("b7210f47-5561-4fa8-9431-028c72cd66ae"), static_cast<EFieldModifyReason::Enum>(1));
		}
	}

	virtual ~CBuildingBlocks_NavigationTabListComponentSceneNode() override = default;

protected:
	const SBuildingBlocks_ComponentNavigationTabListDef* m_rComponentDef = nullptr;
};

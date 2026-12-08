#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TabListBaseSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntitySystem.h>

struct SBuildingBlocks_ComponentOptionTabListDef : public SBuildingBlocks_TabListBaseDef
{
	SBuildingBlocks_ComponentOptionTabListDef() = default;
	virtual ~SBuildingBlocks_ComponentOptionTabListDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentOptionTabList";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentOptionTabList").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TabListBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TabListBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_TabListBaseSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ComponentOptionTabListDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_TabListBase", bDoPostLoad, sizeof(SBuildingBlocks_ComponentOptionTabListDef));
	}
};

class CBuildingBlocks_OptionTabListComponentSceneNode : public CBuildingBlocks_TabListBaseSceneNode
{
public:
	CBuildingBlocks_OptionTabListComponentSceneNode(const SBuildingBlocks_ComponentOptionTabListDef& rDef, IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_TabListBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("26cb3471-984a-4bb3-b08c-8c2de53f4265"));
		if (rDef.m_direction == EBuildingBlocks_AxisDirection::Vertical)
		{
			SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("a7a2e618-3dcd-44cd-bef0-8741aa0830ea"), static_cast<EFieldModifyReason::Enum>(1));
		}
		else
		{
			SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("6af27ef9-a440-4cfd-9eac-ef948d3aa578"), static_cast<EFieldModifyReason::Enum>(1));
		}
	}

	virtual ~CBuildingBlocks_OptionTabListComponentSceneNode() override = default;

protected:
	const SBuildingBlocks_ComponentOptionTabListDef* m_rComponentDef = nullptr;
};

#pragma once

#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TogglerBaseSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <cstddef>

struct SBuildingBlocks_ComponentRadioListItemDef : public SBuildingBlocks_TogglerBaseDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentCaptionPropertiesDef m_captionProperties;
	SBuildingBlocks_ComponentIconPropertiesDef m_iconProperties;
	EBuildingBlocks_TextAlignment::Enum m_alignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);

	SBuildingBlocks_ComponentRadioListItemDef() = default;
	virtual ~SBuildingBlocks_ComponentRadioListItemDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentRadioListItem";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentRadioListItem").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TogglerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TogglerBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_TogglerBaseSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ComponentRadioListItemDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentRadioListItemDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentRadioListItemDef, m_captionProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentIconPropertiesDef>("iconProperties", offsetof(SBuildingBlocks_ComponentRadioListItemDef, m_iconProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("alignment", offsetof(SBuildingBlocks_ComponentRadioListItemDef, m_alignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_TogglerBase", bDoPostLoad, sizeof(SBuildingBlocks_ComponentRadioListItemDef));
	}
};

class CBuildingBlocks_RadioListItemComponentSceneNode : public CBuildingBlocks_TogglerBaseSceneNode
{
public:
	CBuildingBlocks_RadioListItemComponentSceneNode(const SBuildingBlocks_ComponentRadioListItemDef& rDef, IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("42c8b6ba-d19b-474f-9eb6-2f596a397d89"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("b4df256d-9fa1-4001-98c9-51c76c260c28"), static_cast<EFieldModifyReason::Enum>(1));
	}

	virtual ~CBuildingBlocks_RadioListItemComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

	const SBuildingBlocks_ComponentRadioListItemDef* m_rComponentDef = nullptr;
};

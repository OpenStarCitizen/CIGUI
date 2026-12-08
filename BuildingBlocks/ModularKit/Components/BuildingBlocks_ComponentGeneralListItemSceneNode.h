#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <cstddef>

struct SBuildingBlocks_ComponentGeneralListItemDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentCaptionPropertiesDef m_captionProperties;
	SBuildingBlocks_ComponentIconPropertiesDef m_iconProperties;
	EBuildingBlocks_TextAlignment::Enum m_alignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);

	SBuildingBlocks_ComponentGeneralListItemDef() = default;
	virtual ~SBuildingBlocks_ComponentGeneralListItemDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentGeneralListItem";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentGeneralListItem").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_WidgetCanvas";
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual CBuildingBlocks_CanvasSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ComponentGeneralListItemDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentGeneralListItemDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentGeneralListItemDef, m_captionProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentIconPropertiesDef>("iconProperties", offsetof(SBuildingBlocks_ComponentGeneralListItemDef, m_iconProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("alignment", offsetof(SBuildingBlocks_ComponentGeneralListItemDef, m_alignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentGeneralListItemDef));
	}
};

class CBuildingBlocks_GeneralListItemComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_GeneralListItemComponentSceneNode(const SBuildingBlocks_ComponentGeneralListItemDef* pDef, IBuildingBlocksCanvasEnvironment* pEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(pDef, pEnvironment, rNamespaceURL)
		, m_rComponentDef(pDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("c07d1261-4d12-46e8-b874-850e94865969"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("2e03d4fe-ab8b-4313-a078-4afa89d78974"), static_cast<EFieldModifyReason::Enum>(1));
	}

	virtual ~CBuildingBlocks_GeneralListItemComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

	const SBuildingBlocks_ComponentGeneralListItemDef* m_rComponentDef = nullptr;
};

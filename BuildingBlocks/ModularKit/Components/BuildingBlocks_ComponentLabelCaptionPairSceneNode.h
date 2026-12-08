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

struct SBuildingBlocks_ComponentLabelCaptionPairDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentCaptionPropertiesDef m_captionProperties;
	EBuildingBlocks_TextAlignment::Enum m_alignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);

	SBuildingBlocks_ComponentLabelCaptionPairDef() = default;
	virtual ~SBuildingBlocks_ComponentLabelCaptionPairDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentLabelCaptionPair";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentLabelCaptionPair").GetHash();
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
		static SRecordCreator<SBuildingBlocks_ComponentLabelCaptionPairDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentLabelCaptionPairDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentLabelCaptionPairDef, m_captionProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("alignment", offsetof(SBuildingBlocks_ComponentLabelCaptionPairDef, m_alignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentLabelCaptionPairDef));
	}
};

class CBuildingBlocks_LabelCaptionPairComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_LabelCaptionPairComponentSceneNode(const SBuildingBlocks_ComponentLabelCaptionPairDef* pDef, IBuildingBlocksCanvasEnvironment* pEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(pDef, pEnvironment, rNamespaceURL)
		, m_rComponentDef(pDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("6739af4c-78c2-4676-b4a9-68704cf7d561"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("08f7bde7-4860-4cbc-adbc-3a24cb24e450"), static_cast<EFieldModifyReason::Enum>(1));
	}

	virtual ~CBuildingBlocks_LabelCaptionPairComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

	const SBuildingBlocks_ComponentLabelCaptionPairDef* m_rComponentDef = nullptr;
};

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

struct SBuildingBlocks_ComponentRadioButtonDef : public SBuildingBlocks_TogglerBaseDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentCaptionPropertiesDef m_captionProperties;
	EBuildingBlocks_TextAlignment::Enum m_alignment = static_cast<EBuildingBlocks_TextAlignment::Enum>(0);

	SBuildingBlocks_ComponentRadioButtonDef() = default;
	virtual ~SBuildingBlocks_ComponentRadioButtonDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentRadioButton";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentRadioButton").GetHash();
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
		static SRecordCreator<SBuildingBlocks_ComponentRadioButtonDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentRadioButtonDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentRadioButtonDef, m_captionProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("alignment", offsetof(SBuildingBlocks_ComponentRadioButtonDef, m_alignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_TogglerBase", bDoPostLoad, sizeof(SBuildingBlocks_ComponentRadioButtonDef));
	}
};

class CBuildingBlocks_RadioButtonComponentSceneNode : public CBuildingBlocks_TogglerBaseSceneNode
{
public:
	CBuildingBlocks_RadioButtonComponentSceneNode(const SBuildingBlocks_ComponentRadioButtonDef& rDef, IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_TogglerBaseSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("912c9463-215a-4206-a61e-86e708d05db0"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("08a5f6e5-6007-46a9-bfda-6b1b58f76dc6"), static_cast<EFieldModifyReason::Enum>(1));
	}

	virtual ~CBuildingBlocks_RadioButtonComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

	const SBuildingBlocks_ComponentRadioButtonDef* m_rComponentDef = nullptr;
};

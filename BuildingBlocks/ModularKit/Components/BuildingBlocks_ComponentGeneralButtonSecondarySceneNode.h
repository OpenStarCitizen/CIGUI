#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreString.h>
#include <CryCore/StringHash.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <cstddef>

struct SBuildingBlocks_ComponentGeneralButtonSecondaryDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentIconPropertiesDef m_iconProperties;
	EBuildingBlocks_LayoutPolicyType::Enum m_layoutPolicy = static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0);
	EBuildingBlocks_FillStyle::Enum m_fillStyle = EBuildingBlocks_FillStyle::Primary;
	EBuildingBlocks_ContentBoxPosition::Enum m_iconPosition = EBuildingBlocks_ContentBoxPosition::Top;
	DCString m_imagePath;

	SBuildingBlocks_ComponentGeneralButtonSecondaryDef() = default;
	virtual ~SBuildingBlocks_ComponentGeneralButtonSecondaryDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentGeneralButtonSecondary";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentGeneralButtonSecondary").GetHash();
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
		static SRecordCreator<SBuildingBlocks_ComponentGeneralButtonSecondaryDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentIconPropertiesDef>("iconProperties", offsetof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef, m_iconProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_LayoutPolicyType::Enum>("layoutPolicy", offsetof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef, m_layoutPolicy)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_FillStyle::Enum>("fillStyle", offsetof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef, m_fillStyle)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ContentBoxPosition::Enum>("iconPosition", offsetof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef, m_iconPosition)),
			SDataCoreFieldDesc::Create<DCString>("imagePath", offsetof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef, m_imagePath)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentGeneralButtonSecondaryDef));
	}
};

class CBuildingBlocks_GeneralButtonSecondaryComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_GeneralButtonSecondaryComponentSceneNode(const SBuildingBlocks_ComponentGeneralButtonSecondaryDef* pDef, IBuildingBlocksCanvasEnvironment* pEnvironment, const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(pDef, pEnvironment, rNamespaceURL)
		, m_rComponentDef(pDef)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("cf236683-1f17-41ee-a0d2-0e23c5f1c552"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("f2ee3d05-c74d-492f-bd43-6b23f9822f1a"), static_cast<EFieldModifyReason::Enum>(1));
	}

	virtual ~CBuildingBlocks_GeneralButtonSecondaryComponentSceneNode() override = default;

protected:
	const SBuildingBlocks_ComponentGeneralButtonSecondaryDef* m_rComponentDef = nullptr;
};

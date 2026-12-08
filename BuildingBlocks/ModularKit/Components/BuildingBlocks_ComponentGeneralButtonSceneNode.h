#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_ComponentGeneralButtonDef : public SBuildingBlocks_WidgetCanvasDef
{
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentIconPropertiesDef m_iconProperties;
	EBuildingBlocks_LayoutPolicyType::Enum m_layoutPolicy = static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0);
	EBuildingBlocks_FillStyle::Enum m_fillStyle = EBuildingBlocks_FillStyle::Primary;
	EBuildingBlocks_ContentBoxPosition::Enum m_iconPosition = static_cast<EBuildingBlocks_ContentBoxPosition::Enum>(0);
	DCString m_imagePath;

	virtual ~SBuildingBlocks_ComponentGeneralButtonDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentGeneralButton";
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
		return "Component - General Button";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ComponentGeneralButtonDef> creator;
		static SDataCoreFieldDesc defs[7] =
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentGeneralButtonDef, m_labelProperties)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentIconPropertiesDef>("iconProperties", offsetof(SBuildingBlocks_ComponentGeneralButtonDef, m_iconProperties)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_LayoutPolicyType::Enum>("rootLayoutPolicy", offsetof(SBuildingBlocks_ComponentGeneralButtonDef, m_layoutPolicy)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_FillStyle::Enum>("fillStyle", offsetof(SBuildingBlocks_ComponentGeneralButtonDef, m_fillStyle)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ContentBoxPosition::Enum>("iconPosition", offsetof(SBuildingBlocks_ComponentGeneralButtonDef, m_iconPosition)),
			SDataCoreFieldDesc::Create<DCString>("imagePath", offsetof(SBuildingBlocks_ComponentGeneralButtonDef, m_imagePath)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			6u,
			"BuildingBlocks_WidgetCanvas",
			bDoPostLoad,
			sizeof(SBuildingBlocks_ComponentGeneralButtonDef));
	}
};

class CBuildingBlocks_GeneralButtonComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_GeneralButtonComponentSceneNode(
		const SBuildingBlocks_ComponentGeneralButtonDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_GeneralButtonComponentSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_ComponentGeneralButtonDef* m_rComponentDef;
};

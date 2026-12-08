#pragma once

#include "Defs/BuildingBlocksWidgets_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "Defs/BuildingBlocksWidgets_edef.inl"
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>

struct SBuildingBlocks_WidgetShapeDef : public SBuildingBlocks_WidgetDisplayDef
{
	virtual ~SBuildingBlocks_WidgetShapeDef() override = default;

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_ShapeWidget";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_DisplayWidget";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayDef::TypeNameHash();
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("BuildingBlocks_ShapeWidget");
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_WidgetShapeDef> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			SDataCoreFieldDesc::Create<bool>("doFill", offsetof(SBuildingBlocks_WidgetShapeDef, m_doFill)),
			SDataCoreFieldDesc::Create<bool>("doStroke", offsetof(SBuildingBlocks_WidgetShapeDef, m_doStroke)),
			SDataCoreFieldDesc::Create<float>("strokeWidth", offsetof(SBuildingBlocks_WidgetShapeDef, m_strokeWidth)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_WidgetColor>("fillColor", offsetof(SBuildingBlocks_WidgetShapeDef, m_fillColor)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_WidgetColor>("strokeColor", offsetof(SBuildingBlocks_WidgetShapeDef, m_strokeColor)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_StrokeCapStyle::Enum>("strokeCapStyle", offsetof(SBuildingBlocks_WidgetShapeDef, m_strokeCapStyle)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_StrokeJointStyle::Enum>("strokeJointStyle", offsetof(SBuildingBlocks_WidgetShapeDef, m_strokeJointStyle)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_StrokeAlignment::Enum>("strokeAlignment", offsetof(SBuildingBlocks_WidgetShapeDef, m_strokeAlignment)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			8u,
			"BuildingBlocks_DisplayWidget",
			bDoPostLoad,
			sizeof(SBuildingBlocks_WidgetShapeDef));
	}

	bool m_doFill = true;
	bool m_doStroke = false;
	float m_strokeWidth = 1.0f;
	SBuildingBlocks_WidgetColor m_fillColor;
	SBuildingBlocks_WidgetColor m_strokeColor;
	EBuildingBlocks_StrokeCapStyle::Enum m_strokeCapStyle = static_cast<EBuildingBlocks_StrokeCapStyle::Enum>(0);
	EBuildingBlocks_StrokeJointStyle::Enum m_strokeJointStyle = static_cast<EBuildingBlocks_StrokeJointStyle::Enum>(0);
	EBuildingBlocks_StrokeAlignment::Enum m_strokeAlignment = static_cast<EBuildingBlocks_StrokeAlignment::Enum>(0);
};

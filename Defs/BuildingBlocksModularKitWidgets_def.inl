#pragma once

#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>

struct SBuildingBlocks_TogglerBaseDef : public SBuildingBlocks_WidgetCanvasDef
{
	virtual ~SBuildingBlocks_TogglerBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TogglerBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_TogglerBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_TogglerBase";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_WidgetCanvas";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	SBuildingBlocks_ComponentTexturePropertiesDef m_textureProperties;
};

struct SBuildingBlocks_TabListBaseDef : public SBuildingBlocks_WidgetCanvasDef
{
	DCString m_arrayVariable;
	DCString m_selectedVariable;
	DCString m_hoverVariable;
	DCString m_gamepadNavVariable;
	DCString m_nameVariable;
	DCString m_disabledVariable;
	EBuildingBlocks_AxisDirection::Enum m_direction = EBuildingBlocks_AxisDirection::Horizontal;

	virtual ~SBuildingBlocks_TabListBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TabListBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_TabListBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_TabListBase";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_WidgetCanvas";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual const char* Development_GetURLDescriptor(uint64 index) const override
	{
		switch (index)
		{
		case 0:
			return m_arrayVariable.c_str();
		case 1:
			return m_selectedVariable.c_str();
		case 2:
			return m_hoverVariable.c_str();
		case 3:
			return m_gamepadNavVariable.c_str();
		case 4:
			return m_nameVariable.c_str();
		case 5:
			return m_disabledVariable.c_str();
		default:
			return nullptr;
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TabListBaseDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("arrayVariable", offsetof(SBuildingBlocks_TabListBaseDef, m_arrayVariable)),
			SDataCoreFieldDesc::Create<DCString>("selectedVariable", offsetof(SBuildingBlocks_TabListBaseDef, m_selectedVariable)),
			SDataCoreFieldDesc::Create<DCString>("hoverVariable", offsetof(SBuildingBlocks_TabListBaseDef, m_hoverVariable)),
			SDataCoreFieldDesc::Create<DCString>("gamepadNavVariable", offsetof(SBuildingBlocks_TabListBaseDef, m_gamepadNavVariable)),
			SDataCoreFieldDesc::Create<DCString>("nameVariable", offsetof(SBuildingBlocks_TabListBaseDef, m_nameVariable)),
			SDataCoreFieldDesc::Create<DCString>("disabledVariable", offsetof(SBuildingBlocks_TabListBaseDef, m_disabledVariable)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_AxisDirection::Enum>("direction", offsetof(SBuildingBlocks_TabListBaseDef, m_direction)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 7u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_TabListBaseDef));
	}
};

struct SBuildingBlocks_TextureBaseDef : public SBuildingBlocks_WidgetCanvasDef
{
	virtual ~SBuildingBlocks_TextureBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TextureBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_TextureBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_TextureBase";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_WidgetCanvas";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	SBuildingBlocks_ComponentTexturePropertiesDef m_textureProperties;
};

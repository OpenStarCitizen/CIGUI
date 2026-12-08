#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_ComponentParameterInputBaseDef;
struct SBuildingBlocks_StyleDef;

struct SBuildingBlocks_WidgetCanvasDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	bool m_instantiated = false;
	DCString m_urlOptional;
	DCString m_urlPostfix;
	DataCoreRecordRef<SBuildingBlocks_StyleDef> m_pStylesheetOverride;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_pCanvas;
	EBuildingBlocks_CanvasWidgetSizingMethod::Enum m_sizingMethod = static_cast<EBuildingBlocks_CanvasWidgetSizingMethod::Enum>(0);
	DataCoreArray<DataCoreOptional<SBuildingBlocks_ComponentParameterInputBaseDef>> m_paramInputValues;

	virtual ~SBuildingBlocks_WidgetCanvasDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetCanvas";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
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
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override
	{
		return new CBuildingBlocks_CanvasSceneNode(*this, rEnvironment, rNamespaceURL);
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Canvas";
	}

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Canvas;
	}

	virtual const char* Development_GetURLDescriptor(size_t index) const override
	{
		const DCString* const urlFields[2] =
		{
			&m_urlOptional,
			&m_urlPostfix
		};
		if (index >= 2)
		{
			return nullptr;
		}
		return urlFields[index]->c_str();
	}

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_WidgetCanvasDef> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			SDataCoreFieldDesc::Create<bool>("instantiated", offsetof(SBuildingBlocks_WidgetCanvasDef, m_instantiated)),
			SDataCoreFieldDesc::Create<DCString>("urlOptional", offsetof(SBuildingBlocks_WidgetCanvasDef, m_urlOptional)),
			SDataCoreFieldDesc::Create<DCString>("urlPostfix", offsetof(SBuildingBlocks_WidgetCanvasDef, m_urlPostfix)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_StyleDef>>("stylesheetOverride", offsetof(SBuildingBlocks_WidgetCanvasDef, m_pStylesheetOverride)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_CanvasDef>>("canvas", offsetof(SBuildingBlocks_WidgetCanvasDef, m_pCanvas)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_CanvasWidgetSizingMethod::Enum>("sizingMethod", offsetof(SBuildingBlocks_WidgetCanvasDef, m_sizingMethod)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_ComponentParameterInputBaseDef>>>("paramInputValues", offsetof(SBuildingBlocks_WidgetCanvasDef, m_paramInputValues)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			7u,
			"BuildingBlocks_DisplayWidget",
			doPostLoad,
			sizeof(SBuildingBlocks_WidgetCanvasDef));
	}
};

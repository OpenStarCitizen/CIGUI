#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <cstddef>
#include <map>
#include <optional>
#include <vector>

class IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPaintRenderNode;

namespace EBuildingBlocks_LineListELementType
{
	enum Enum : uint16
	{
		XPOS = 0,
		YPOS = 1,
		XCURVE = 2,
		YCURVE = 3
	};
}

struct SBuildingBlocks_LineListElement
{
	Vec2_tpl<float> m_pos;
	std::optional<Vec2_tpl<float>> m_curve;
};

struct SBuildingBlocks_LineListIndex
{
	uint16 m_index = 0;
	EBuildingBlocks_LineListELementType::Enum m_type = EBuildingBlocks_LineListELementType::XPOS;
};

struct SBuildingBlocks_WidgetLineListDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_urlContainer;
	DCString m_urlPosX;
	DCString m_urlPosY;
	DCString m_urlCurveX;
	DCString m_urlCurveY;
	float m_strokeWidth = 1.0f;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_strokeColor;

	virtual ~SBuildingBlocks_WidgetLineListDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLineList";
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
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_LineList;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - LineList";
	}

	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_LineListSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_LineListSceneNode(
		const SBuildingBlocks_WidgetLineListDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_LineListSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field];
	}

	uint16 GetVertexCount() const
	{
		return static_cast<uint16>(m_data.size());
	}

	const Vec2& GetVertex(uint16 index) const;
	const Vec2& GetCurveVertex(uint16 index) const;
	bool HasCurves() const;

protected:
	virtual void OnPostInitialize() override;
	virtual void OnSizeChange(const Vec3& rPreviousSize) override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;
	virtual uint8 GetSupportedRenderers() const override;

private:
	void RebuildElementListeners(size_t elementCount);
	void UpdateElementDataFromVariable(uint16 index, EBuildingBlocks_LineListELementType::Enum type, const IBindingsVariable& rVariable);

	const SBuildingBlocks_WidgetLineListDef* m_rLineListDef;
	CBindingsURL m_containerURL;
	std::map<CBindingsURL, SBuildingBlocks_LineListIndex> m_dataRef;
	std::vector<SBuildingBlocks_LineListElement> m_data;
	ColorB m_localStrokeColor;
	float m_localStrokeWidth = 1.0f;
	uint16 m_prevElementCount = 0;
};

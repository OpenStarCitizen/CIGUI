#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_ShapeSceneNode.h"
#include "Defs/BuildingBlocksWidgetShape_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Vector3.h>

struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPaintRenderNode;

struct SBuildingBlocks_WidgetPolygonDef : public SBuildingBlocks_WidgetShapeDef
{
	float m_startAngle = 0.0f;
	uint8 m_sides = 6;
	float m_cornerRatio = 0.0f;
	bool m_chamfer = false;

	virtual ~SBuildingBlocks_WidgetPolygonDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetPolygon";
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
		return "BuildingBlocks_ShapeWidget";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetShapeDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Polygon;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Polygon";
	}
};

class CBuildingBlocks_PolygonSceneNode : public CBuildingBlocks_ShapeSceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_PolygonSceneNode(
		const SBuildingBlocks_WidgetPolygonDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_PolygonSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_ShapeSceneNode::GetFieldUpdaterSettings(field);
	}

protected:
	virtual void OnSizeChange(const Vec3& rPreviousSize) override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;

private:
	float m_localCornerRatio = 0.0f;
	float m_localStartAngle = 0.0f;
	int64 m_localSides = 6;
	bool m_localChamfer = false;
};

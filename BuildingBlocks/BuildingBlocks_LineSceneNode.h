#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector3.h>
#include <cstddef>

class CBuildingBlocks_LinePrimitiveRenderer;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPaintRenderNode;
struct IEntityComponentUIPrimitiveRenderNode;

struct SBuildingBlocks_SteppedLine : public IDataCoreStructure
{
	float m_angle = 45.0f;
	float m_midPoint = 0.5f;

	virtual ~SBuildingBlocks_SteppedLine() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_SteppedLine";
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

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}
};

struct SBuildingBlocks_WidgetLineDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	float m_strokeWidth = 1.0f;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_strokeColor;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_targetWidget;
	bool m_primitiveFacesCamera = false;
	bool m_primitiveFixedWidth = false;
	DataCoreOptional<SBuildingBlocks_SteppedLine> m_steppedLine;

	virtual ~SBuildingBlocks_WidgetLineDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetLine";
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
		return eWT_Line;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Line";
	}
};

class CBuildingBlocks_LineSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_LineSceneNode(
		const SBuildingBlocks_WidgetLineDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_LineSceneNode() override = default;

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

	virtual size_t GetDependencyCount() const override;
	virtual CBuildingBlocks_SceneNode* GetDependency(size_t index) const override;

	Vec2 GetUVSize() const;
	Vec3 GetStartStepPos() const;
	Vec3 GetEndStepPos() const;
	Vec3 GetEndPos() const;
	uint16 GetVertexCount() const;
	Vec3 GetVertex(uint16 index) const;

	CBuildingBlocks_SceneNode* GetTargetWidget() const
	{
		return m_pTargetWidget;
	}

protected:
	virtual void OnPrepareUpdatePreStyle() override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnPreUpdate() override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rPrimitiveService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;
	virtual uint8 GetSupportedRenderers() const override;

private:
	friend class CBuildingBlocks_LinePrimitiveRenderer;

	const SBuildingBlocks_WidgetLineDef* m_rLineDef;
	ColorB m_localStrokeColor;
	float m_localStrokeWidth = 1.0f;
	float m_localStepAngle = 45.0f;
	float m_localStepMidPoint = 0.5f;
	CBuildingBlocks_SceneNode* m_pTargetWidget = nullptr;
};

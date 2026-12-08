#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCorePrimitives.h>
#include <CryCore/DataCore/DataCoreStructPtr.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>

class CBindingsURL;
class CBuildingBlocks_SliceSceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPrimitiveRenderNode;
struct IPickableObject;

class CSlicerBase
{
public:
	virtual ~CSlicerBase() = default;
	virtual ECanvasCoordinateMethod GetCoordinateMethod() const { return static_cast<ECanvasCoordinateMethod>(0); }
	virtual size_t GetDependencyCount() const { return 0; }
	virtual CBuildingBlocks_SceneNode* GetDependency(size_t index) { return nullptr; }
	virtual void OnPrepareUpdate() {}
	virtual Vec3 GetCalculatedSize() const = 0;
	virtual bool GetSlicerQuad(Vec2& rStart, Vec2& rSize) const = 0;
};

struct SBuildingBlocks_SlicerBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_SlicerBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_SlicerBase";
	}

	static const CStringHash TypeNameHash();

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	virtual bool DoesTarget() const
	{
		return false;
	}

	virtual CSlicerBase* CreateSlicer(CBuildingBlocks_SliceSceneNode& rSceneNode) const
	{
		return nullptr;
	}
};

struct SBuildingBlocks_RawSlicerDef : public SBuildingBlocks_SlicerBaseDef
{
	SVec2Def m_start;
	SVec2Def m_size;

	virtual ~SBuildingBlocks_RawSlicerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_RawSlicer";
	}

	static const CStringHash TypeNameHash();
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override;
	virtual CSlicerBase* CreateSlicer(CBuildingBlocks_SliceSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_TargetSlicerDef : public SBuildingBlocks_SlicerBaseDef
{
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_target;
	ECanvasCoordinateMethod m_coordinateMethod = static_cast<ECanvasCoordinateMethod>(0);

	virtual ~SBuildingBlocks_TargetSlicerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TargetSlicer";
	}

	static const CStringHash TypeNameHash();
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override;
	virtual bool DoesTarget() const override { return false; }
	virtual CSlicerBase* CreateSlicer(CBuildingBlocks_SliceSceneNode& rSceneNode) const override;
};

struct SBuildingBlocks_SliceWidgetDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DataCoreOptional<SBuildingBlocks_SlicerBaseDef> m_slicer;
	DCString m_materialName;
	float m_constantScale = 0.0f;
	bool m_flipHorizontal = false;
	bool m_flipVertical = false;
	bool m_isFacingCamera = false;
	bool m_hasPerspective = false;

	virtual ~SBuildingBlocks_SliceWidgetDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetSlice";
	}

	static const CStringHash TypeNameHash();
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}
	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual EBuildingBlocks_WidgetType GetWidgetType() const override { return eWT_Slice; }
};

class CBuildingBlocks_SliceSceneNode : public CBuildingBlocks_SceneNode
{
public:
	CBuildingBlocks_SliceSceneNode(
		const SBuildingBlocks_SliceWidgetDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	~CBuildingBlocks_SliceSceneNode() override;

	const CSlicerBase* GetSlicer() const { return m_pSlicer; }
	const SBuildingBlocks_SliceWidgetDef* GetSliceDef() const { return m_rSliceDef; }

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

protected:
	size_t GetDependencyCount() const override;
	CBuildingBlocks_SceneNode* GetDependency(size_t index) override;
	void OnPrepareUpdatePreStyle() override;
	IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService) override;
	Vec3 GetInitialAutosizeCalculation() override;
	IPickableObject* CreatePickable() override;
	uint64 GetDirtyFlagsWhenActivated() const override;
	uint8 GetSupportedRenderers() const override;
	void OnRevived() override;

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

private:
	friend class _CBuildingBlocks_SliceSceneNode_AutoRegister;
	friend class CBuildingBlocks_SlicePrimitiveRenderer;

	void ApplyCoordinateMethodSizing();

	const SBuildingBlocks_SliceWidgetDef* m_rSliceDef;
	CSlicerBase* m_pSlicer;
	float m_localConstantScale;
	bool m_localFlipHorizontal;
	bool m_localFlipVertical;
	bool m_localIsFacingCamera;
	bool m_localHasPerspective;
};

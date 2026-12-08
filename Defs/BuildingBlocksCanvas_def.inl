#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include <CryCore/Containers/CigBitSet.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <cstddef>
#include <vector>

class CBuildingBlocks_CanvasSceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksPreviewSceneService;
struct SBuildingBlocks_BrandStylesDef;
struct SBuildingBlocks_NodeDef;
struct SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef;
struct SBuildingBlocks_PreviewSceneBaseDef;
struct SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef;
struct SBuildingBlocks_PreviewSceneEntitySpaceDef;
struct SBuildingBlocks_StaticVariableBaseDef;
struct SBuildingBlocks_StyleDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_WidgetBaseDef;
struct SDCTag;

struct SBuildingBlocks_CanvasDef : public IDataCoreStructure
{
	struct SFieldTarget
	{
		std::vector<const SBuildingBlocks_NodeDef*> m_pDefs;
		CCigBitSet<256> m_operationBits;
		CCigBitSet<256> m_variableBits;
	};

	SVec3Def m_size;
	DataCoreRecordRef<SBuildingBlocks_StyleDef> m_style;
	EPickableCollision m_collisionType = EPickableCollision::None;
	uint16 m_rootCacheAmount = 0;
	DataCoreOptional<SBuildingBlocks_PreviewSceneEntitySpaceDef> m_entitySpacePreviewScene;
	DataCoreOptional<SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef> m_augmentedRealityRootRenderToTextureOwnerPreviewScene;
	DataCoreOptional<SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef> m_entityComponentRootRenderToTextureOwnerPreviewScene;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_PreviewSceneBaseDef>> m_previewScenes;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_StaticVariableBaseDef>> m_staticVariables;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_WidgetBaseDef>> m_canvasNodes;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_WidgetBaseDef>> m_libraryNodes;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_NodeDef>> m_operationNodes;
	DataCoreRecordRef<SDCTag> m_defaultButtonDownSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultRightButtonDownSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultLeftClickSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultRightClickSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultLeftDoubleClickSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultRollOverSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultRollOffSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultMovementStartSoundTag;
	DataCoreRecordRef<SDCTag> m_defaultMovementStopSoundTag;
	ECanvasCoordinateMethod m_coordinateMethod = static_cast<ECanvasCoordinateMethod>(0);
	DataCoreArray<SBuildingBlocks_StyleEntryDef> m_embeddedStyles;
	SBuildingBlocks_DefaultStylesDef m_defaultStyles;
	DataCoreArray<SBuildingBlocks_BrandStylesDef> m_brandStyles;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_proxyRootNode;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_overrideDefaultTooltipCanvas;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_overrideDefaultCalloutCanvas;
	std::vector<SFieldTarget> m_fieldTargets;
	std::vector<const SBuildingBlocks_NodeDef*> m_paramNodes;
	SBuildingBlocks_WidgetBaseDef* m_pRootWidgetDef = nullptr;
	uint16 m_staticVariableCount = 0;
	uint16 m_staticArrayCount = 0;

	SBuildingBlocks_CanvasDef() = default;
	virtual ~SBuildingBlocks_CanvasDef() override;

	static const char* TypeName()
	{
		return "BuildingBlocks_Canvas";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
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

	virtual void PostLoad() override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_CanvasDef> creator;
		static SDataCoreFieldDesc defs[29] =
		{
			{ "size", offsetof(SBuildingBlocks_CanvasDef, m_size), sizeof(SVec3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "style", offsetof(SBuildingBlocks_CanvasDef, m_style), sizeof(DataCoreRecordRef<SBuildingBlocks_StyleDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "collisionType", offsetof(SBuildingBlocks_CanvasDef, m_collisionType), sizeof(EPickableCollision), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "cacheAmount", offsetof(SBuildingBlocks_CanvasDef, m_rootCacheAmount), sizeof(uint16), static_cast<EDataCoreFieldType>(7), false, nullptr },
			{ "entityPreviewScene", offsetof(SBuildingBlocks_CanvasDef, m_entitySpacePreviewScene), sizeof(DataCoreOptional<SBuildingBlocks_PreviewSceneEntitySpaceDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "arPreviewScene", offsetof(SBuildingBlocks_CanvasDef, m_augmentedRealityRootRenderToTextureOwnerPreviewScene), sizeof(DataCoreOptional<SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "rttPreviewScene", offsetof(SBuildingBlocks_CanvasDef, m_entityComponentRootRenderToTextureOwnerPreviewScene), sizeof(DataCoreOptional<SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "previewScenes", offsetof(SBuildingBlocks_CanvasDef, m_previewScenes), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_PreviewSceneBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "staticVariables", offsetof(SBuildingBlocks_CanvasDef, m_staticVariables), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_StaticVariableBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "scene", offsetof(SBuildingBlocks_CanvasDef, m_canvasNodes), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_WidgetBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "library", offsetof(SBuildingBlocks_CanvasDef, m_libraryNodes), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_WidgetBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "operations", offsetof(SBuildingBlocks_CanvasDef, m_operationNodes), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_NodeDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "defaultButtonDownSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultButtonDownSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultRightButtonDownSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultRightButtonDownSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultLeftClickSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultLeftClickSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultRightClickSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultRightClickSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultLeftDoubleClickSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultLeftDoubleClickSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultRollOverSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultRollOverSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultRollOffSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultRollOffSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultMovementStartSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultMovementStartSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "defaultMovementStopSoundTag", offsetof(SBuildingBlocks_CanvasDef, m_defaultMovementStopSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "coordinateMethod", offsetof(SBuildingBlocks_CanvasDef, m_coordinateMethod), sizeof(ECanvasCoordinateMethod), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "embeddedStyles", offsetof(SBuildingBlocks_CanvasDef, m_embeddedStyles), sizeof(DataCoreArray<SBuildingBlocks_StyleEntryDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "defaultStyles", offsetof(SBuildingBlocks_CanvasDef, m_defaultStyles), sizeof(SBuildingBlocks_DefaultStylesDef), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "brandStyles", offsetof(SBuildingBlocks_CanvasDef, m_brandStyles), sizeof(DataCoreArray<SBuildingBlocks_BrandStylesDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "proxyRootNode", offsetof(SBuildingBlocks_CanvasDef, m_proxyRootNode), sizeof(DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "overrideDefaultTooltipCanvas", offsetof(SBuildingBlocks_CanvasDef, m_overrideDefaultTooltipCanvas), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "overrideDefaultCalloutCanvas", offsetof(SBuildingBlocks_CanvasDef, m_overrideDefaultCalloutCanvas), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			28u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_CanvasDef));
	}

	uint16 GetStaticVariableCount() const;
	uint16 GetStaticArrayCount() const;
	bool GetUsesProxyRootNode() const;
	SBuildingBlocks_WidgetBaseDef* GetRootWidget() const;
	const std::vector<SFieldTarget>& GetFieldTargets() const;
	void CreatePreviewScenes(IBuildingBlocksPreviewSceneService& rPreviewSceneService, const IBuildingBlocksCanvasEnvironment& rEnvironment) const;
	void DestroyPreviewScenes(IBuildingBlocksPreviewSceneService& rPreviewSceneService, const IBuildingBlocksCanvasEnvironment& rEnvironment) const;
	void InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rSceneNode) const;
};

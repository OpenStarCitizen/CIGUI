#pragma once

#include "PaintCommandBuffer.h"
#include <CryCore/CStringHash.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IComponent.h>
#include <CryEntitySystem/IEntity.h>
#include <CryThreading/CigRWLock.h>
#include <ICIGUI/IEntityComponentUIPaintRenderNode.h>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>

class CPaintRenderNode;
struct IBuildingBlocksPreviewScene;
struct IBuildingBlocksRenderToTextureOwner;
struct IBuildingBlocks_PaintCommand;
struct IBuildingBlocks_SceneOrderingProfile;
struct IPaintRenderNode;
struct IPaintRenderObject;
struct IPickableObject;
struct IZone;
struct SBuildingBlocks_PreviewSceneBaseDef;
struct SBuildingBlocks_SceneOrderingProfileKey;
struct SSlugTextureData;
struct STreeNodeDataUpdateEvent;

struct SUIPaintRenderNodeEntityComponentParams : public SDataCoreComponentParams
{
	virtual ~SUIPaintRenderNodeEntityComponentParams() override = default;
	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override;
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override;
	virtual void PostLoad() override {}
	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override;
	virtual bool CanFreeOnReload() const override { return false; }

	bool m_flashOverride = false;
	DataCoreOptional<SBuildingBlocks_PreviewSceneBaseDef> m_defaultPreviewScene;
};

class CEntityComponentUIPaintRenderNode : public IEntityComponentUIPaintRenderNode
{
public:
	template <typename T>
	struct SComponentThunk__RegisterUpdate0__
	{
		static void Invoke(T* pThis, const SEntityUpdateContext& rContext)
		{
			pThis->Update(rContext);
		}
	};

	struct SSlot
	{
		SSlot(
			IBuildingBlocksRenderToTextureOwner* pRTTOwner,
			IPickableObject* pParentPickable,
			uint8 renderLayer,
			bool sortViaPivot,
			const SBuildingBlocks_SceneOrderingProfileKey* sceneOrderKey,
			const CEntityComponentUIPaintRenderNode* pHostComponent)
			: m_pRTTOwner(pRTTOwner)
			, m_pParentPickable(pParentPickable)
			, m_pPickableObject(nullptr)
			, m_pRenderNode(nullptr)
			, m_refCount(1)
			, m_renderLayer(renderLayer)
			, m_sortViaPivot(sortViaPivot)
			, m_sceneOrderKey(sceneOrderKey)
			, m_pHostComponent(pHostComponent)
		{
		}

		void CreateNode(
			uint8 materialType,
			const SSlugTextureData* pTextureData,
			float minimumSize,
			float sortDistance,
			float fixedScaleMin,
			float fixedScaleMax,
			bool isHolographic,
			IZone* pZone,
			const Matrix34_tpl<double>& rMatrix,
			bool isHidden);
		void DeleteNode();
		void OnEventXForm(const IEntity* rHostEnt);
		void OnEventMoveToZone(const IEntity* rHostEnt);
		QuatTS_tpl<double> GetWorldTransform() const;

		IBuildingBlocksRenderToTextureOwner* const m_pRTTOwner;
		IPickableObject* m_pParentPickable;
		IPickableObject* m_pPickableObject;
		CPaintRenderNode* m_pRenderNode;
		unsigned int m_refCount;
		const uint8 m_renderLayer;
		const bool m_sortViaPivot;
		const SBuildingBlocks_SceneOrderingProfileKey* m_sceneOrderKey;
		const CEntityComponentUIPaintRenderNode* m_pHostComponent;
	};

	CEntityComponentUIPaintRenderNode();
	virtual ~CEntityComponentUIPaintRenderNode() override = default;

	static const CIGInplaceTrie<EComponentTypeIndex>::SEntry& GetUniqueComponentId()
	{
		static CIGInplaceTrie<EComponentTypeIndex>::SEntry s_componentTypeIndex;
		if (!s_componentTypeIndex.IsValid())
		{
			s_componentTypeIndex = gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIPaintRenderNode");
		}
		return s_componentTypeIndex;
	}

	virtual bool IsCompatible(const CIGInplaceTrie<EComponentTypeIndex>::SEntry& componentId) const override
	{
		if (componentId == GetUniqueComponentId())
		{
			return true;
		}
		if (componentId == IEntityComponentUIPaintRenderNode::GetUniqueComponentId())
		{
			return true;
		}
		return IEntityComponentUIPaintRenderNode::IsCompatible(componentId);
	}

	virtual void ProcessEvent(SEntityEvent& evt) override;
	virtual uint64 GetEventSubscriptions() const override { return 0; }
	virtual float GetStreamingAndUpdateRadius() const override { return 0.0f; }

	virtual SComponentUpdateFunction __RegisterUpdate0__() const override
	{
		SComponentUpdateFunction updateFunction;
		updateFunction.eActivatePolicy = EComponentUpdateActivatePolicy::Manual;
		updateFunction.pThunk = reinterpret_cast<void (*)(IComponent*, const SEntityUpdateContext&)>(&SComponentThunk__RegisterUpdate0__<CEntityComponentUIPaintRenderNode>::Invoke);
		updateFunction.eAuthority = EComponentAuthority::All;
		updateFunction.nEnvironment = EEntityComponentEnvironment::All;
		updateFunction.bIsAsyncLowPriorityLeafUpdate = false;
		updateFunction.nPass = EComponentUpdate_Update;
		updateFunction.Apply(SComponentRunAfterPass("EntityComponentRenderToTextureView"));
		return updateFunction;
	}

	virtual void UnregisterFromExternalSystems() override;
	virtual void SetOnPropertyChangedCallbacks(const CigFunction<void(const char*, CigFunction<void(const STreeNodeDataUpdateEvent&)>)>& fnSetOnPropertyChangedCallback) override;

	virtual EStringHandle GetProfileMarker_RWES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("RegisterWithExternalSystems (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_UFES() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("UnregisterFromExternalSystems (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_DONE() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("DONE (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Unregister() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Unregister (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_Initialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("Initialize (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_PostInitialize() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("PostInitialize (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual EStringHandle GetProfileMarker_SpawnBatchComplete() const override
	{
		static EStringHandle s_profileMarker;
		if (!s_profileMarker.IsValid())
		{
			s_profileMarker = gEnv->pCigProfile->FetchScopeHandle("SpawnBatchComplete (%s)", "EntityComponentUIPaintRenderNode");
		}
		return s_profileMarker;
	}

	virtual void Initialize() override;
	virtual void RegisterWithExternalSystems() override;

	virtual void CreateFillObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams) override;
	virtual void CreateLineObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams) override;
	virtual void CreateTextObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* fontFile) override;
	virtual void CreateSVGObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* svgFile) override;
	virtual void CreateImageObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* fileName) override;
	virtual void CreateMovieObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* fileName) override;
	virtual void DestroyObject(TPaintObjectHandle& rHandle) override;
	virtual void DestroyAllObjects() override;
	virtual IBuildingBlocks_SceneOrderingProfile* GetSceneOrderingProfile() const override;
	virtual bool ShouldOverrideFlash() const override;
	virtual const SBuildingBlocks_PreviewSceneBaseDef* GetDefaultPreviewScene() const override;
	virtual void AddPaintCommand(const TPaintObjectHandle& rHandle, const std::vector<IBuildingBlocks_PaintCommand*, TempAllocator<IBuildingBlocks_PaintCommand*>>& rCommandList) override;
	virtual void AddPaintCommand(const TPaintObjectHandle& rHandle, const IBuildingBlocks_PaintCommand& rCommand) override;
	virtual void FlushPaintCommands() override;
	virtual void ClearPaintCommands() override;
	virtual const char* GetPaintFilename(const TPaintObjectHandle& rHandle) const override;
	virtual const Vec2_tpl<float> GetPaintTextDimensions(const TPaintObjectHandle& rHandle, float maxSpan) const override;
	virtual const int GetPaintTextMaxStringLength(const TPaintObjectHandle& rHandle) const override;
	virtual void GetPaintTextPlaceholderInfo(const TPaintObjectHandle& rHandle, unsigned int tagIndex, unsigned int placeholderIndex, Vec2_tpl<float>& rOut_placeholderPos, Vec2_tpl<float>& rOut_placeholderSize) const override;
	virtual const size_t GetPaintSVGPictureCount(const TPaintObjectHandle& rHandle) const override;
	virtual const Vec4_tpl<float> GetPaintSVGViewBox(const TPaintObjectHandle& rHandle, int pictureIndex) const override;
	virtual bool IsHandleValid(const TPaintObjectHandle& rHandle) const override;
	virtual bool DebugGUI_ComponentHasUpdated() const override;
	virtual void DebugGUI_ResetComponentUpdateFlag() override;

protected:
	virtual unsigned int AddRenderNode(const char* materialName, const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey, const IBuildingBlocksPreviewScene& rPreviewScene, bool sortViaPivot, bool isUnique, unsigned int groupId, uint8 materialType) override;
	virtual void RemoveRenderNode(unsigned int nodeId) override;
	virtual void AddPaintObject(TPaintObjectHandle& rHandle, unsigned int nodeId, std::unique_ptr<IPaintRenderObject> upPaint, const SSlugTextureData* pTextureData, float sortValue, uint8 materialType) override;
	virtual void RemovePaintObject(unsigned int nodeId, std::unique_ptr<IPaintRenderObject> upPaint) override;
	virtual void AddPickable(unsigned int nodeId, IPickableObject& rPickable) override;
	virtual void RemovePickable(unsigned int nodeId, IPickableObject& rPickable) override;
	virtual IPaintRenderNode* GetRenderNode(unsigned int nodeId) const override;
	virtual IPickableObject* GetPickableObject(unsigned int nodeId) override { return nullptr; }
	virtual void ForEachNode(const CigFunction<void(const SBuildingBlocks_SceneOrderingProfileKey&, const CCamera&, const QuatTS_tpl<double>&, IPaintRenderNode*, IBuildingBlocksRenderToTextureOwner*)>& cb) const override;

private:
	void Update(const SEntityUpdateContext& rContext);
	void OnPropertiesChanged(const STreeNodeDataUpdateEvent&) {}
	void RunCommand(const EBuildingBlocks_PaintDrawCommands::Enum& cmd, IPaintRenderObject* pPaint);
	void SetupPaintObject(
		TPaintObjectHandle& rHandle,
		std::unique_ptr<IPaintRenderObject> upPaint,
		const char* objectName,
		const char* fileName,
		const SSlugTextureData* pTextureData,
		const SBuildingBlocks_SceneOrderingProfileKey* rSceneOrderKey,
		float sortValue,
		IBuildingBlocksPreviewScene* rScene,
		bool sortViaPivot,
		bool isUnique,
		EBuildingBlocks_PaintObjectSubordering::Enum subSorting,
		unsigned int groupId,
		uint8 materialType);

	std::vector<std::pair<uint16, std::unique_ptr<IPaintRenderObject>>> m_objects;
	SPaintCommandBuffer m_commandBuffer;
	IEntityPtr m_forwardProxyPtr;
	std::unordered_map<CStringHash, SSlot> m_slots;
	CIGRWLock m_lock;
	unsigned int m_idCount;
	AABB_tpl<float> m_minimumBounds;
	bool m_updateEnabled;
	bool m_updateBoundsRequest;
	bool m_isHolographic;
	bool m_debugGUIUpdated;
	std::unique_ptr<IBuildingBlocks_SceneOrderingProfile> m_pSceneOrderingProfile;
};

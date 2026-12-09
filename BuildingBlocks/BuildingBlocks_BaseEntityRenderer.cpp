#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BaseEntityRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUI.h"
#include "CIGUICVars.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GrabControlsPolicy.h"
#include "PickableObjects/PickableObjectBase.h"
#include "EntityService_EntityWrapper.h"
#include "PickableObjects/PickableObjectEntityWrapper.h"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <Cry3DEngine/ITintPalette.h>
#include <CryAnimation/IAttachment.h>
#include <CryAnimation/ICryAnimation.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityClass.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/IGameFramework.h>
#include <CryGame/Items/IItemPort.h>
#include <CryGame/Items/IItemPortContainer.h>
#include <CryGame/Items/IItemPortSystem.h>
#include <CryGame/Items/LoadoutSpawnBatchHelper.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderNode.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/SVisualState.h>
#include <CrySystem/IDebugGUI.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IEntityComponentUIEntityService.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>

static void GetItemPortItemParamsRecursive(SItemPortItemParams& rParentParams, const IItemPort* pPort)
{
	if (const IEntityPtr attachedEntityPtr = pPort->GetCurrAttachPtr())
	{
		SItemPortItemParams itemParams;
		itemParams.itemClass = attachedEntityPtr->GetClass()->GetName();
		itemParams.portName = pPort->GetPortDef().name.c_str();
		itemParams.hasItemsInfo = true;

		if (const IItemPortContainer* const pAttachedPorts = pPort->GetAttachedPorts())
		{
			const int portCount = pAttachedPorts->GetPortCount();
			for (int i = 0; i < portCount; ++i)
			{
				if (const IItemPort* const pSubPort = pAttachedPorts->GetPort(i))
				{
					GetItemPortItemParamsRecursive(itemParams, pSubPort);
				}
			}

			rParentParams.items.push_back(itemParams);
		}
	}
}

CBuildingBlocks_BaseEntityRenderer::CBuildingBlocks_BaseEntityRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIEntityService& rEntityService)
	: m_rSceneNode(&rSceneNode)
	, m_rEntityService(&rEntityService)
	, m_pEntityWrapper(nullptr)
	, m_runtimeImageSource(static_cast<RuntimeImageSource::Enum>(0))
	, m_spawnBatch(0)
	, m_cacheFlags(0x1800000uLL)
	, m_isLightGroup(false)
	, m_alignedBounds(0.0f)
	, m_orientatedBounds(AABB::RESET)
	, m_initialEntityRotation(IDENTITY)
	, m_pPickableObject(nullptr)
	, m_pPreviewScene(nullptr)
	, m_locklessFlags(0)
	, m_showEntity(false)
	, m_hasCachedInitialRotation(false)
	, m_materialLoaded(false)
	, m_opacity(1.0f)
{
	m_geometryTagName = m_rSceneNode->GetField(EBuildingBlocksStringField::EntityGeometryTag);
	m_materialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::EntityMaterialPath);
}

CBuildingBlocks_BaseEntityRenderer::~CBuildingBlocks_BaseEntityRenderer()
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene == nullptr, "[BuildingBlocks] %s : Deactivate not called before being destroyed", "CBuildingBlocks_BaseEntityRenderer::~CBuildingBlocks_BaseEntityRenderer");

	gEnv->pCIGUI->GetAssetManager()->RemoveMaterialEntry(m_materialPath.c_str(), this);
}

void CBuildingBlocks_BaseEntityRenderer::Activate(IBuildingBlocksPreviewScene& rPreviewScene)
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene == nullptr, "[BuildingBlocks] %s : Activate/Deactivate mismatch error", "CBuildingBlocks_BaseEntityRenderer::Activate");
	m_pPreviewScene = &rPreviewScene;
}

void CBuildingBlocks_BaseEntityRenderer::Deactivate()
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene != nullptr, "[BuildingBlocks] %s : Activate/Deactivate mismatch error", "CBuildingBlocks_BaseEntityRenderer::Deactivate");

	const ERenderLayer renderLayer = (m_pPreviewScene != nullptr)
		? m_pPreviewScene->GetRenderLayer()
		: static_cast<ERenderLayer>(0);
	m_pPreviewScene = nullptr;

	if (m_pEntityWrapper != nullptr)
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
			{
				IEntityRenderProxy* const pRawProxy = pRenderProxy.get();
				UnlinkRenderNode(*pRawProxy);
				if (renderLayer == eUIObject)
				{
					if (IRenderNode* const pRenderNode = pRawProxy->GetRenderNode())
					{
						m_rEntityService->RemoveRenderLayerNodeToRuntimeImages(pRenderNode, 8u);
					}
				}
			}
		}
	}

	if (m_spawnBatch != 0)
	{
		gEnv->pEntitySystem->CancelLocalEntitySpawnBatch(m_spawnBatch);
		m_spawnBatch = 0;
	}

	DestroyWrapper();
}

void CBuildingBlocks_BaseEntityRenderer::PrepareUpdate()
{
	if (g_pCIGUICVars->ui_buildingBlocks.enableHelpers != 0)
	{
		RenderDebugHelpers();
	}

	const uint16 locklessFlags = m_locklessFlags;
	m_locklessFlags = 0;
	if (locklessFlags != 0)
	{
		m_rSceneNode->RequestProcessPreparePhase(locklessFlags);
	}

	if (m_rSceneNode->HasProcessPreparePhase(0x200u) && m_pEntityWrapper != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		if (m_materialPtr != nullptr)
		{
			m_pEntityWrapper->SetOverrideMaterial(m_materialPtr);
		}
		m_pEntityWrapper->Hide(false);
	}

	if (m_pEntityWrapper != nullptr)
	{
		m_showEntity = false;
		m_pEntityWrapper->Hide(true);
		if (m_rSceneNode->HasProcessPreparePhase(0x100u))
		{
			if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
			{
				UpdateLocalBounds(*entityPtr);
			}
		}
	}
	else
	{
		m_showEntity = false;
	}
}

void CBuildingBlocks_BaseEntityRenderer::Update()
{
	OnUpdate();

	if (m_rSceneNode->IsDirty(0x4000000uLL) && m_pEntityWrapper != nullptr)
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			OnEntitySpawned(entityPtr);
		}
	}

	if (m_rSceneNode->IsDirty(0x2000000uLL))
	{
		const CryStringT<char>& rGeometryTag = m_rSceneNode->GetField(EBuildingBlocksStringField::EntityGeometryTag);
		if (m_geometryTagName != rGeometryTag)
		{
			m_geometryTagName = rGeometryTag;
			RefreshGeometryTag();
		}
	}

	if (m_rSceneNode->IsDirty(0x800000uLL))
	{
		const CryStringT<char>& rMaterialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::EntityMaterialPath);
		if (m_materialPath != rMaterialPath)
		{
			gEnv->pCIGUI->GetAssetManager()->RemoveMaterialEntry(m_materialPath.c_str(), this);
			m_materialPath = rMaterialPath;
			if (m_pEntityWrapper != nullptr)
			{
				gEnv->pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);
				if (!m_materialLoaded)
				{
					m_pEntityWrapper->Hide(true);
				}
			}
		}
	}

	if (m_rSceneNode->IsDirty(0x1000000uLL))
	{
		RefreshLoadout();
	}

	const bool shouldBeActive = GetIsActive()
		&& m_rSceneNode->HasBoolFlag(2u)
		&& m_rSceneNode->GetAlpha() > 0.0f
		&& m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Canvas).GetLengthSquared() > 1.1920929e-7f;

	if (!shouldBeActive)
	{
		if (m_pEntityWrapper != nullptr)
		{
			DestroyWrapper();
		}
	}
	else
	{
		if (m_pEntityWrapper == nullptr && GetShouldCreateWrapper())
		{
			CreateWrapper();
		}
	}

	if (m_pEntityWrapper != nullptr)
	{
		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			if (m_rSceneNode->IsDirty(0x38780000uLL))
			{
				if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
				{
					IEntityRenderProxy* const pRawProxy = pRenderProxy.get();

					if (m_rSceneNode->IsDirty(0x80000uLL))
					{
						RefreshGlow(*pRawProxy);
					}

					if (m_rSceneNode->IsDirty(0x100000uLL))
					{
						RefreshInterference(*pRawProxy);
					}

					if (m_rSceneNode->IsDirty(0x10000000uLL))
					{
						const float dissolveOpacity = m_rSceneNode->GetField(EBuildingBlocksNumberField::DissolveOpacity);
						if (IRenderNode* const pRenderNode = pRawProxy->GetRenderNode())
						{
							pRenderNode->SetDissolveOut(static_cast<uint8>(std::max(0.0f, dissolveOpacity * 255.0f)));
						}
					}

					if (m_rSceneNode->IsDirty(0x200000uLL))
					{
						RefreshSilhouette(*pRawProxy);
					}

					if (m_rSceneNode->IsDirty(0x400000uLL))
					{
						RefreshTint(*pRawProxy);
					}

					if (m_rSceneNode->IsDirty(0x8000000uLL))
					{
						RefreshTintPalette(*pRawProxy);
					}

					if (m_rSceneNode->IsDirty(0x20000000uLL))
					{
						if (m_runtimeImageSource != static_cast<RuntimeImageSource::Enum>(0))
						{
							UnlinkRenderNode(*pRawProxy);
							if (IBindingsVariableService* const pVarService = m_rSceneNode->GetEnvironment()->GetVariableService())
							{
								pVarService->RemoveVariableNotifier(
									m_rEntityService->GetActiveImageSourceURL(m_runtimeImageSource),
									this,
									true);
							}
						}

						m_runtimeImageSource = static_cast<RuntimeImageSource::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::EntityImageSource));
						if (m_runtimeImageSource != static_cast<RuntimeImageSource::Enum>(0))
						{
							if (IBindingsVariableService* const pVarService = m_rSceneNode->GetEnvironment()->GetVariableService())
							{
								pVarService->AddVariableNotifier(
									m_rEntityService->GetActiveImageSourceURL(m_runtimeImageSource),
									this);
							}
						}
					}
				}
			}

			if (m_rSceneNode->IsDirty(0x114uLL) && m_orientatedBounds.min.x <= m_orientatedBounds.max.x)
			{
				const bool useCustomPivot = m_rSceneNode->GetField(EBuildingBlocksBooleanField::CustomPivot);
				const QuatTS_tpl<double> parentOffset = entityPtr->GetOffsetFromParent();
				const Vec3 sceneSize = m_rSceneNode->GetSize();
				const Vec3 pivot = m_rSceneNode->GetPivot();
				const Quat_tpl<float> sceneRotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::Canvas);
				const Vec3 sceneScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Canvas);
				const bool isUniformScale = (sceneScale.x == sceneScale.y && sceneScale.x == sceneScale.z);
				const float maxSceneScale = std::max(sceneScale.z, std::max(sceneScale.y, sceneScale.x));

				float contentScale = 1.0f;
				const EBuildingBlocks_SizeBehavior::Enum widthBehavior = m_rSceneNode->GetWidthBehaviorAsEnum();
				const EBuildingBlocks_SizeBehavior::Enum heightBehavior = m_rSceneNode->GetHeightBehaviorAsEnum();
				const EBuildingBlocks_SizeBehavior::Enum depthBehavior = m_rSceneNode->GetDepthBehaviorAsEnum();
				if (widthBehavior != EBuildingBlocks_SizeBehavior::Auto
					|| heightBehavior != EBuildingBlocks_SizeBehavior::Auto
					|| depthBehavior != EBuildingBlocks_SizeBehavior::Auto)
				{
					const float sizeManhattan = std::fabs(sceneSize.x) + std::fabs(sceneSize.y) + std::fabs(sceneSize.z);
					if (sizeManhattan > 0.0003f)
					{
						const Vec3 boundsExtent = m_orientatedBounds.GetSize();
						const float floatEps = std::numeric_limits<float>::epsilon();
						const float scaleX = (boundsExtent.x > floatEps) ? (sceneSize.x / boundsExtent.x) : 0.0f;
						const float scaleY = (boundsExtent.y > floatEps) ? (sceneSize.y / boundsExtent.y) : 0.0f;
						const float scaleZ = (boundsExtent.z > floatEps) ? (sceneSize.z / boundsExtent.z) : 0.0f;

						contentScale = std::numeric_limits<float>::max();
						if (widthBehavior != EBuildingBlocks_SizeBehavior::Auto)
						{
							contentScale = std::min(contentScale, scaleX);
						}
						if (heightBehavior != EBuildingBlocks_SizeBehavior::Auto)
						{
							contentScale = std::min(contentScale, scaleY);
						}
						if (depthBehavior != EBuildingBlocks_SizeBehavior::Auto)
						{
							contentScale = std::min(contentScale, scaleZ);
						}

						const float minScaleLimit = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityContentScaleLimitMin);
						if (minScaleLimit > 0.0f)
						{
							contentScale = std::max(contentScale, minScaleLimit);
						}

						const float maxScaleLimit = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityContentScaleLimitMax);
						if (maxScaleLimit > 0.0f)
						{
							contentScale = std::min(contentScale, maxScaleLimit);
						}
					}
				}

				const Vec3 sceneTranslation = m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Canvas);
				const Matrix33_tpl<float> rotScaleMat = Matrix33_tpl<float>(sceneRotation) * Matrix33_tpl<float>::CreateScale(sceneScale);
				const Vec3 scenePivotOffset(
					-sceneSize.x * pivot.x,
					-sceneSize.y * pivot.y,
					-sceneSize.z * pivot.z);

				Vec3_tpl<double> localPos(ZERO);
				if (useCustomPivot)
				{
					localPos = Vec3_tpl<double>(sceneTranslation) - Vec3_tpl<double>(rotScaleMat * scenePivotOffset);
				}
				else
				{
					const Vec3 boundsSize = m_orientatedBounds.GetSize();
					const Vec3 unscaledOffset(
						m_orientatedBounds.min.x + (boundsSize.x - sceneSize.x) * pivot.x,
						m_orientatedBounds.min.y + (boundsSize.y - sceneSize.y) * pivot.y,
						m_orientatedBounds.min.z + (boundsSize.z - sceneSize.z) * pivot.z);
					const Vec3 scaleAdjustOffset(
						(m_orientatedBounds.min.x + boundsSize.x * pivot.x) * (contentScale - 1.0f),
						(m_orientatedBounds.min.y + boundsSize.y * pivot.y) * (contentScale - 1.0f),
						(m_orientatedBounds.min.z + boundsSize.z * pivot.z) * (contentScale - 1.0f));
					localPos = Vec3_tpl<double>(sceneTranslation)
						- Vec3_tpl<double>(rotScaleMat * unscaledOffset)
						- Vec3_tpl<double>(rotScaleMat * scaleAdjustOffset);
				}

				const double doubleEps = std::numeric_limits<double>::epsilon();
				const double parentOffsetScale = std::max(doubleEps, parentOffset.s);
				const Quat_tpl<float> contentOrientation = CalculateContentOrientation();
				const Quat_tpl<double> localRotation = Quat_tpl<double>(sceneRotation) * Quat_tpl<double>(contentOrientation);
				const QuatTS_tpl<double> sceneTransform = GetPreviewScene().GetSceneTransform();

				QuatTS_tpl<double> finalTransform = sceneTransform * QuatTS_tpl<double>(
					localRotation,
					localPos,
					static_cast<double>(contentScale) / parentOffsetScale);
				if (m_isLightGroup)
				{
					finalTransform.s = 1.0;
				}
				else
				{
					finalTransform.s = std::max(doubleEps, static_cast<double>(maxSceneScale) * finalTransform.s);
				}

				if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
				{
					if (!isUniformScale && maxSceneScale > std::numeric_limits<float>::epsilon())
					{
						pRenderProxy->SetSlotScale(0, sceneScale / maxSceneScale);
					}
					else
					{
						pRenderProxy->SetSlotScale(0, Vec3(1.0f, 1.0f, 1.0f));
					}
				}

				if (GetPreviewScene().IsAttachedToParent())
				{
					entityPtr->SetOffsetFromParent(finalTransform, ECUSAccessType::CrossGroup);
					entityPtr->InvalidateTM(static_cast<EntityXFormFlags>(0x02402000), nullptr);
					m_rEntityService->DoTransformRefresh();
				}
				else
				{
					entityPtr->UpdateTransform(
						finalTransform,
						ZoneSystem::ZONE_SPACE,
						static_cast<EntityXFormFlags>(0x8000000E),
						ECUSAccessType::CrossGroup,
						nullptr);
				}

				const float alpha = m_rSceneNode->GetAlpha();
				if (m_opacity != alpha)
				{
					m_opacity = alpha;
					if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
					{
						pRenderProxy->SetOpacity(m_opacity);
					}
				}
			}

			if (m_rSceneNode->IsDirty(0x8000uLL))
			{
				if (IBuildingBlocksGrabControlsPolicy* const pGrabPolicy = m_rSceneNode->GetGrabControlsPolicy())
				{
					const Vec3 entityPos = entityPtr->GetPos();
					const Quat_tpl<double> grabRot = pGrabPolicy->GetCurrentRotation();
					if (!m_hasCachedInitialRotation)
					{
						m_initialEntityRotation = entityPtr->GetRotation(ESceneNodeCoordinateSpace::World, true);
						m_hasCachedInitialRotation = true;
					}

					const Quat_tpl<double> newRotation = grabRot * m_initialEntityRotation;
					entityPtr->SetRotation(newRotation, 0, ESceneNodeCoordinateSpace::World, true);
				}
			}
		}

		if (m_rSceneNode->IsDirty(0x100uLL))
		{
			m_pEntityWrapper->SetIsIncludedInGroundingEffects(
				m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
		}

		if (m_rSceneNode->IsDirty(m_cacheFlags))
		{
			CryStringT<char> newCacheKey = OnCalculateCacheKey();
			if (!newCacheKey.empty())
			{
				for (int field = EBuildingBlocksStringField::EntityLoadoutName0;
					field <= EBuildingBlocksStringField::EntityLoadoutName3;
					++field)
				{
					newCacheKey += m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(field));
				}
				newCacheKey += "_Spawned";
			}
			m_cacheKey = newCacheKey;
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::DebugGUI_OnDraw(IDebugGUI& rDebugGUI) const
{
	const CryStringT<char> spawnCacheKey = OnCalculateCacheKey();
	rDebugGUI.Text("spawn cache-key: %s", spawnCacheKey.c_str());

	CryStringT<char> localCacheKey = OnCalculateCacheKey();
	if (!localCacheKey.empty())
	{
		for (int field = EBuildingBlocksStringField::EntityLoadoutName0;
			field <= EBuildingBlocksStringField::EntityLoadoutName3;
			++field)
		{
			localCacheKey += m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(field));
		}
		localCacheKey += "_Spawned";
	}
	rDebugGUI.Text("local cache-key: %s", localCacheKey.c_str());

	const float radius = (m_orientatedBounds.min.x < m_orientatedBounds.max.x)
		? m_orientatedBounds.GetRadius()
		: 0.0f;
	rDebugGUI.Text("geom radius: %5.2f", radius);
	rDebugGUI.Text(
		"geom ori-bounds: min[%5.3f,%5.3f,%5.3f],max[%5.3f,%5.3f,%5.3f]",
		m_orientatedBounds.min.x,
		m_orientatedBounds.min.y,
		m_orientatedBounds.min.z,
		m_orientatedBounds.max.x,
		m_orientatedBounds.max.y,
		m_orientatedBounds.max.z);
	rDebugGUI.Text(
		"geom ali-bounds:    min[%5.3f,%5.3f,%5.3f],max[%5.3f,%5.3f,%5.3f]",
		m_alignedBounds.min.x,
		m_alignedBounds.min.y,
		m_alignedBounds.min.z,
		m_alignedBounds.max.x,
		m_alignedBounds.max.y,
		m_alignedBounds.max.z);

	if (m_pEntityWrapper != nullptr)
	{
		rDebugGUI.TextColored(ColorF(0.498f, 1.0f, 0.831f, 1.0f), "Materials");
		rDebugGUI.Text("Override Material: %s", m_pEntityWrapper->GetOverrideMaterialName());

		if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
		{
			const _smart_ptr<IMaterial> pEntityMat = entityPtr->GetMaterial();
			rDebugGUI.Text("Entity Material: %s", (pEntityMat != nullptr) ? pEntityMat->GetName() : "<null>");
		}
		else
		{
			rDebugGUI.TextColored(ColorF(1.0f, 0.271f, 0.0f, 1.0f), "Entity <null>");
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::OnVariableUpdated(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (m_rSceneNode->GetEnvironment()->GetCanvasStatus() == IBuildingBlocksCanvasEnvironment::Reloading)
	{
		return;
	}

	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
	if (!entityPtr)
	{
		return;
	}

	const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
	if (rStaticURL.m_variableID == spawnedURL.m_variableID && rVariable.AsBoolean())
	{
		m_rSceneNode->SetDirty(0x4000000uLL, false);
		return;
	}

	const CBindingsURL activeImageURL = m_rEntityService->GetActiveImageSourceURL(m_runtimeImageSource);
	if (rStaticURL.m_variableID == activeImageURL.m_variableID)
	{
		if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
		{
			IEntityRenderProxy* const pRawProxy = pRenderProxy.get();
			if (rVariable.AsBoolean())
			{
				LinkRenderNode(*pRawProxy);
			}
			else
			{
				UnlinkRenderNode(*pRawProxy);
			}
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const
{
	rResult.m_valueName = "Entity Renderer";
	rResult.m_col = ColorF(0.663f, 0.663f, 0.663f, 1.0f);
	rResult.m_hasListeners = false;
}

void CBuildingBlocks_BaseEntityRenderer::OnLoadedMaterial(const _smart_ptr<IMaterial>& rMtrPtr)
{
	if (!m_materialLoaded)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		m_materialPtr = rMtrPtr;
		m_materialLoaded = true;
	}

	_InterlockedOr16(reinterpret_cast<volatile short*>(&m_locklessFlags), 0x200);
}

void CBuildingBlocks_BaseEntityRenderer::OnLoadedMaterialFail()
{
	if (!m_materialLoaded)
	{
		m_materialLoaded = true;
	}

	_InterlockedOr16(reinterpret_cast<volatile short*>(&m_locklessFlags), 0x200);
}

void CBuildingBlocks_BaseEntityRenderer::CreateWrapper()
{
	CRY_ASSERT_MESSAGE(m_pEntityWrapper == nullptr, "[BuildingBlocks] %s creating a wrapper where a wrapper already exists", "CBuildingBlocks_BaseEntityRenderer::CreateWrapper");

	CryStringT<char> cacheKey = OnCalculateCacheKey();
	if (!cacheKey.empty())
	{
		for (int field = EBuildingBlocksStringField::EntityLoadoutName0;
			field <= EBuildingBlocksStringField::EntityLoadoutName3;
			++field)
		{
			cacheKey += m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(field));
		}
		cacheKey += "_Spawned";
	}
	m_cacheKey = cacheKey;

	IUIEntityServiceSpawner* const pSpawner = CreateEntitySpawner();
	m_pEntityWrapper = m_rEntityService->RequestWrapper(m_cacheKey, GetPreviewScene(), pSpawner);
	m_runtimeImageSource = static_cast<RuntimeImageSource::Enum>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::EntityImageSource));

	if (m_pEntityWrapper != nullptr)
	{
		if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
		{
			if (IPickableObject* const pScenePickable = GetPreviewScene().GetPickableObject())
			{
				IBuildingBlocksGrabControlsPolicy* const pGrabPolicy = m_rSceneNode->GetGrabControlsPolicy();
				CPickableObjectEntityWrapper* const pEntityPickable = new CPickableObjectEntityWrapper(
					EPickableSolid::StaticGeometry,
					static_cast<EPickableCollision>(EPickableCollision::Transparent | EPickableCollision::Cutout),
					m_pEntityWrapper,
					pGrabPolicy,
					m_rSceneNode->GetEnvironment()->GetHostPtr());
				m_pPickableObject = pEntityPickable;
				if (pEntityPickable != nullptr)
				{
					pEntityPickable->SetParent(pScenePickable);
					pNodePickable->SetParent(m_pPickableObject);
				}
			}
		}

		if (IBindingsVariableService* const pVarService = m_rSceneNode->GetEnvironment()->GetVariableService())
		{
			const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
			pVarService->AddVariableNotifier(spawnedURL, this);

			if (m_runtimeImageSource != static_cast<RuntimeImageSource::Enum>(0))
			{
				pVarService->AddVariableNotifier(m_rEntityService->GetActiveImageSourceURL(m_runtimeImageSource), this);
			}
		}

		gEnv->pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);
		if (!m_materialLoaded)
		{
			m_pEntityWrapper->Hide(true);
		}

		m_pEntityWrapper->SetIsIncludedInGroundingEffects(
			m_rSceneNode->GetField(EBuildingBlocksBooleanField::IncludeInGroundingEffects));
	}
}

void CBuildingBlocks_BaseEntityRenderer::DestroyWrapper()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
	{
		if (const TComponentPtr<IEntityGeometryResource> pGeometry = entityPtr->GetComponent<IEntityGeometryResource>())
		{
			pGeometry->RemoveListener(this);
		}
	}

	if (IBindingsVariableService* const pVarService = m_rSceneNode->GetEnvironment()->GetVariableService())
	{
		const CBindingsURL spawnedURL(m_pEntityWrapper->GetStatusURL(), "spawned");
		pVarService->RemoveVariableNotifier(spawnedURL, this, true);

		if (m_runtimeImageSource != static_cast<RuntimeImageSource::Enum>(0))
		{
			pVarService->RemoveVariableNotifier(
				m_rEntityService->GetActiveImageSourceURL(m_runtimeImageSource),
				this,
				true);
		}

		m_rEntityService->ReleaseWrapper(m_pEntityWrapper, m_cacheKey);
		gEnv->pCIGUI->GetAssetManager()->RemoveMaterialEntry(m_materialPath.c_str(), this);
		m_pEntityWrapper = nullptr;
		m_alignedBounds = AABB(0.0f);
		m_orientatedBounds.Reset();
		m_runtimeImageSource = static_cast<RuntimeImageSource::Enum>(0);
	}

	if (m_pPickableObject != nullptr)
	{
		if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
		{
			pNodePickable->SetParent(nullptr);
		}
		delete m_pPickableObject;
		m_pPickableObject = nullptr;
	}
}

void CBuildingBlocks_BaseEntityRenderer::UpdateLocalBounds(IEntity& rEntity)
{
	AABB_tpl<float> localBounds(0.0f);

	if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = rEntity.GetComponent<IEntityRenderProxy>())
	{
		localBounds = pRenderProxy->GetLocalBounds(true);

		if (ICharacterInstance* const pCharacter = pRenderProxy->GetCharacter(0))
		{
			if (IAttachmentManager* const pAttachmentManager = pCharacter->GetIAttachmentManager())
			{
				const int attachmentCount = pAttachmentManager->GetAttachmentCount();
				for (int i = 0; i < attachmentCount; ++i)
				{
					IAttachment* const pAttachment = pAttachmentManager->GetInterfaceByIndex(i);
					if (pAttachment != nullptr
						&& pAttachment->GetType() == CA_SKIN
						&& (pAttachment->GetFlags() & 0x110000) == 0)
					{
						if (const std::shared_ptr<IAttachmentObject> pAttachmentObj = pAttachment->GetIAttachmentObjectWeak().lock())
						{
							if (IAttachmentSkin* const pAttachmentSkin = pAttachmentObj->GetIAttachmentSkin())
							{
								if (const _smart_ptr<ISkin> pSkin = pAttachmentSkin->GetISkin())
								{
									localBounds.Add(pSkin->GetAABB());
								}
							}
						}
					}
				}
			}
		}
	}

	if (m_alignedBounds != localBounds || m_orientatedBounds.IsReset())
	{
		m_rSceneNode->SetDirty(4uLL, true);
		m_rSceneNode->ReflowParent(true, true);
		m_alignedBounds = localBounds;

		const Quat_tpl<float> contentOrientation = CalculateContentOrientation();
		if (!localBounds.IsReset())
		{
			m_orientatedBounds.SetTransformedAABB(Matrix34_tpl<float>(contentOrientation), localBounds);
		}
		else
		{
			m_orientatedBounds.Reset();
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::OnEntitySpawned(IEntityPtr entityPtr)
{
	if (const IEntityPtr hostPtr = m_rEntityService->GetHost())
	{
		if (GetPreviewScene().IsAttachedToParent())
		{
			SChildAttachParams attachParams(eBT_Offset, 0);
			const QuatTS_tpl<double> offset(IDENTITY);
			attachParams.m_pAttachmentOffset = &offset;
			hostPtr->AttachChild(entityPtr, attachParams, "");
		}
		else
		{
			entityPtr->DetachThis(0, 0);
		}
	}

	if (!m_geometryTagName.empty())
	{
		RefreshGeometryTag();
	}

	if (m_pEntityWrapper->GetCacheKey() == m_pEntityWrapper->GetSpawnerCacheKey())
	{
		RefreshLoadout();
	}

	if (m_pEntityWrapper != nullptr)
	{
		gEnv->pCIGUI->GetAssetManager()->AddMaterialEntry(m_materialPath.c_str(), this);
		if (!m_materialLoaded)
		{
			m_pEntityWrapper->Hide(true);
		}
	}

	if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>())
	{
		IEntityRenderProxy* const pRawProxy = pRenderProxy.get();
		pRawProxy->SetOpacity(m_rSceneNode->GetAlpha());

		bool isHolographic = m_rEntityService->GetIsHolographic();
		if (!isHolographic)
		{
			if (IBuildingBlocksPreviewScene* const pPreviewScene = m_rSceneNode->GetPreviewScene())
			{
				if (IBuildingBlocksRenderToTextureOwner* const pRttOwner = pPreviewScene->GetRenderToTextureOwner())
				{
					isHolographic = pRttOwner->IsHolographic();
				}
			}
		}

		pRawProxy->SetAsHolographicObject(isHolographic);
		RefreshSilhouette(*pRawProxy);
		RefreshTint(*pRawProxy);
		RefreshGlow(*pRawProxy);
		RefreshInterference(*pRawProxy);
		RefreshTintPalette(*pRawProxy);
		LinkRenderNode(*pRawProxy);

		if (IRenderNode* const pRenderNode = pRawProxy->GetRenderNode())
		{
			if (m_rSceneNode->DoesSortViaPivot())
			{
				pRenderNode->m_nInternalFlags |= 0x20u;
			}
			else
			{
				pRenderNode->m_nInternalFlags &= 0xDFu;
			}
		}

		const ERenderLayer renderLayer = GetPreviewScene().GetRenderLayer();
		if (renderLayer != 0)
		{
			if (SVisualState* const pVisualState = pRawProxy->GetVisualState(0))
			{
				pVisualState->SetRenderLayer(renderLayer);
			}
		}

		if (IRenderNode* const pRenderNode = pRawProxy->GetRenderNode())
		{
			pRenderNode->SetRndFlags(pRenderNode->GetRndFlags() | 0x80000000u);
			if (renderLayer == eUIObject)
			{
				m_rEntityService->AddRenderLayerNodeToRuntimeImages(pRenderNode, 8u);
			}
		}
	}

	OnSpawned(*entityPtr.get());
	RequestUpdateBounds();
}

void CBuildingBlocks_BaseEntityRenderer::RefreshSilhouette(IEntityRenderProxy& rRenderProxy)
{
	const bool enableDrawInGeneralPass = m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableDrawInGeneralPass);
	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::EnableSilhouette))
	{
		const float width = m_rSceneNode->GetField(EBuildingBlocksNumberField::SilhouetteWidth);
		const ColorB linearColor = BuildingBlocks_GammaToLinear(m_rSceneNode->GetField(EBuildingBlocksColorField::SilhouetteColor));
		const ColorF colorF(
			static_cast<float>(linearColor.r) / 255.0f,
			static_cast<float>(linearColor.g) / 255.0f,
			static_cast<float>(linearColor.b) / 255.0f,
			static_cast<float>(linearColor.a) / 255.0f);
		rRenderProxy.SetHUDSilhouettesParams(
			colorF,
			ColorF(1.0f, 1.0f, 1.0f, 1.0f),
			true,
			width,
			true,
			true,
			enableDrawInGeneralPass);
	}
	else
	{
		rRenderProxy.SetHUDSilhouettesParams(
			ColorF(0.0f, 0.0f, 0.0f, 0.0f),
			ColorF(0.0f, 0.0f, 0.0f, 0.0f),
			true,
			1.0f,
			true,
			true,
			enableDrawInGeneralPass);
	}
}

void CBuildingBlocks_BaseEntityRenderer::RefreshTint(IEntityRenderProxy& rRenderProxy)
{
	const float tintStrength = std::min(1.0f, m_rSceneNode->GetField(EBuildingBlocksNumberField::TintStrength));
	if (tintStrength < 0.0f)
	{
		const ColorB zeroColor(0u);
		rRenderProxy.SetObjectTintColorAndStrength(zeroColor);
	}
	else
	{
		const ColorB linearColor = BuildingBlocks_GammaToLinear(m_rSceneNode->GetField(EBuildingBlocksColorField::TintColor));
		const float clampedAlpha = std::clamp(tintStrength * 255.0f, 0.0f, 255.0f);
		const ColorB colorStrength(linearColor.r, linearColor.g, linearColor.b, static_cast<uint8>(clampedAlpha));
		rRenderProxy.SetObjectTintColorAndStrength(colorStrength);
	}
}

void CBuildingBlocks_BaseEntityRenderer::RefreshGlow(IEntityRenderProxy& rRenderProxy)
{
	const float glowAmount = m_rSceneNode->GetField(EBuildingBlocksNumberField::GlowAmount);
	ColorB glowColor(0xFF000000u);
	if (glowAmount >= 0.0f)
	{
		const ColorB linearColor = BuildingBlocks_GammaToLinear(m_rSceneNode->GetField(EBuildingBlocksColorField::GlowColor));
		glowColor = ColorB(linearColor.r, linearColor.g, linearColor.b, 255);
	}
	rRenderProxy.SetGlowColorAndAmount(glowColor, glowAmount);
}

void CBuildingBlocks_BaseEntityRenderer::RefreshInterference(IEntityRenderProxy& rRenderProxy)
{
	const float interference = std::max(0.0f, m_rSceneNode->GetField(EBuildingBlocksNumberField::InterferenceAmount));
	if (SVisualState* const pVisualState = rRenderProxy.GetVisualState(0))
	{
		pVisualState->SetValue(pVisualState->nInterferenceAmount, interference);
		rRenderProxy.ForceVisualStateOnRenderNode(0, [pVisualState](SVisualState& rState) -> void
		{
			rState.nInterferenceAmount = pVisualState->nInterferenceAmount;
		});
	}
}

void CBuildingBlocks_BaseEntityRenderer::RefreshTintPalette(IEntityRenderProxy& rRenderProxy)
{
	const CryStringT<char>& rPalettePath = m_rSceneNode->GetField(EBuildingBlocksStringField::EntityTintPalettePath);
	if (const _smart_ptr<ITintPalette> pTintPalette = gEnv->p3DEngine->GetTintPaletteManager()->LoadTintPalette(rPalettePath.c_str()))
	{
		rRenderProxy.SetTintPalette(pTintPalette);
	}
}

void CBuildingBlocks_BaseEntityRenderer::LinkRenderNode(IEntityRenderProxy& rRenderProxy)
{
	UnlinkRenderNode(rRenderProxy);

	if (m_runtimeImageSource == static_cast<RuntimeImageSource::Enum>(0))
	{
		m_imageSourcePtr.reset();
		return;
	}

	const std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = m_rEntityService->GetImageSource(m_runtimeImageSource).lock();
	if (pWrapper != nullptr)
	{
		m_imageSourcePtr = pWrapper;
		if (IRenderNode* const pRenderNode = rRenderProxy.GetRenderNode())
		{
			if (pWrapper->m_pRTTO != nullptr)
			{
				pWrapper->m_pRTTO->MT_LinkTargetRenderNode(pRenderNode);
			}
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::UnlinkRenderNode(IEntityRenderProxy& rRenderProxy)
{
	if (const std::shared_ptr<SRenderToTextureObjectWrapper> pWrapper = m_imageSourcePtr.lock())
	{
		if (IRenderNode* const pRenderNode = rRenderProxy.GetRenderNode())
		{
			if (pWrapper->m_pRTTO != nullptr)
			{
				pWrapper->m_pRTTO->MT_UnlinkTargetRenderNode(pRenderNode);
			}
		}
		m_imageSourcePtr.reset();
	}
}

void CBuildingBlocks_BaseEntityRenderer::RefreshGeometryTag()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
	{
		if (const TComponentPtr<IEntityGeometryResource> pGeo = entityPtr->GetComponent<IEntityGeometryResource>())
		{
			pGeo->SetTags(m_geometryTagName, "BuildingBlocks");
			pGeo->AddListener(this, "CBuildingBlocks_BaseEntityRenderer");
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::OnPostGeometryChange(
	const IEntityGeometryResource* pResource,
	int targetSlot,
	const char* tags,
	uint32 nLoadingFlags,
	std::shared_ptr<IEntitySpawnBatch> pSpawnBatch)
{
	_InterlockedOr16(reinterpret_cast<volatile short*>(&m_locklessFlags), 0x100);
}

void CBuildingBlocks_BaseEntityRenderer::RefreshLoadout()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	SItemPortLoadoutParams loadoutParams;
	loadoutParams.dirt = false;
	loadoutParams.damage = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityDirt);
	loadoutParams.interference = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityWear);

	for (int field = EBuildingBlocksStringField::EntityLoadoutName0;
		field <= EBuildingBlocksStringField::EntityLoadoutName3;
		++field)
	{
		const CryStringT<char>& rLoadoutName = m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(field));
		if (rLoadoutName.empty())
		{
			continue;
		}

		SItemPortLoadoutParams temp;
		GetLoadoutParams(rLoadoutName, temp);
		if (!temp.dirt)
		{
			continue;
		}

		loadoutParams.dirt = true;
		if (loadoutParams.interference == -1.0f)
		{
			loadoutParams.interference = temp.interference;
		}
		if (loadoutParams.damage == -1.0f)
		{
			loadoutParams.damage = temp.damage;
		}

		for (const SItemPortItemParams& rSrcItem : temp.items)
		{
			std::vector<SItemPortItemParams>::iterator dstIt = std::find_if(
				loadoutParams.items.begin(),
				loadoutParams.items.end(),
				[&rSrcItem](const SItemPortItemParams& rDst) -> bool
				{
					return rDst.portName.compareNoCase(rSrcItem.portName) == 0;
				});

			if (dstIt == loadoutParams.items.end())
			{
				loadoutParams.items.push_back(rSrcItem);
			}
			else
			{
				dstIt->hasItemsInfo |= rSrcItem.hasItemsInfo;
				dstIt->hasInventoryInfo |= rSrcItem.hasInventoryInfo;
				dstIt->inventoryItems.insert(
					dstIt->inventoryItems.end(),
					rSrcItem.inventoryItems.begin(),
					rSrcItem.inventoryItems.end());
				if (dstIt->itemClass.empty())
				{
					dstIt->itemClass = rSrcItem.itemClass;
				}
				if (dstIt->wear == -1.0f)
				{
					dstIt->wear = rSrcItem.wear;
				}
				if (dstIt->dirt == -1.0f)
				{
					dstIt->dirt = rSrcItem.dirt;
				}
				if (dstIt->resourceAmount == 0)
				{
					dstIt->resourceAmount = rSrcItem.resourceAmount;
				}
				if (dstIt->entitlementSourceType == 0)
				{
					dstIt->entitlementSourceType = rSrcItem.entitlementSourceType;
				}
				dstIt->gameFlags |= rSrcItem.gameFlags;
				if (!dstIt->entitlementUrnOverride.IsValid())
				{
					dstIt->entitlementUrnOverride = rSrcItem.entitlementUrnOverride;
				}

				for (const SItemPortItemParams& rSrcSub : rSrcItem.items)
				{
					std::vector<SItemPortItemParams>::iterator subIt = std::find_if(
						dstIt->items.begin(),
						dstIt->items.end(),
						[&rSrcSub](const SItemPortItemParams& rDstSub) -> bool
						{
							return rDstSub.portName.compareNoCase(rSrcSub.portName) == 0;
						});

					if (subIt == dstIt->items.end())
					{
						dstIt->items.push_back(rSrcSub);
					}
					else
					{
						SMergeItemPortLoadouts::Merge(rSrcSub, *subIt, false, false);
					}
				}
			}
		}

		loadoutParams.inventoryItems.insert(
			loadoutParams.inventoryItems.end(),
			temp.inventoryItems.begin(),
			temp.inventoryItems.end());
	}

	if (loadoutParams.dirt)
	{
		const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
		if (entityPtr)
		{
			if (const TComponentPtr<IItemPortContainer> pItemPorts = entityPtr->GetComponent<IItemPortContainer>())
			{
				if (m_spawnBatch != 0)
				{
					gEnv->pEntitySystem->CancelLocalEntitySpawnBatch(m_spawnBatch);
					m_spawnBatch = 0;
				}

				std::unique_ptr<ILocalEntitySpawnBatch> spawnBatchPtr = gEnv->pEntitySystem->CreateLocalEntitySpawnBatch(
					"CBuildingBlocks_BaseEntityRenderer::RefreshLoadout",
					pItemPorts->GetEntityId());
				if (spawnBatchPtr != nullptr)
				{
					const CigFunction<void(SEntitySpawnParams&, std::shared_ptr<IEntitySnapshot>)> addSpawnInfoCb;
					CLoadoutSpawnBatchHelper()(
						pItemPorts.get(),
						loadoutParams,
						spawnBatchPtr->GetCreationBatch(),
						8u,
						addSpawnInfoCb,
						false);
					m_spawnBatch = gEnv->pEntitySystem->SubmitLocalEntitySpawnBatch(std::move(spawnBatchPtr));
				}
			}
		}
	}
}

void CBuildingBlocks_BaseEntityRenderer::GetLoadoutParams(
	const CryStringT<char>& rLoadoutName,
	SItemPortLoadoutParams& rParams)
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr dstEntityPtr = m_pEntityWrapper->GetEntity();
	if (!dstEntityPtr)
	{
		return;
	}

	if (rLoadoutName[0] == '@')
	{
		const uint64 entityIdVal = strtoull(rLoadoutName.c_str() + 1, nullptr, 0);
		if (const IEntityPtr srcEntityPtr = gEnv->pEntitySystem->GetEntityPtr(entityIdVal))
		{
			if (const TComponentPtr<IItemPortContainer> dstItemPortContainerPtr = dstEntityPtr->QueryComponent<IItemPortContainer>())
			{
				if (const TComponentPtr<IEntityGeometryResource> dstGeometryPtr = dstEntityPtr->QueryComponent<IEntityGeometryResource>())
				{
					if (const TComponentPtr<IEntityGeometryResource> srcGeometryPtr = srcEntityPtr->QueryComponent<IEntityGeometryResource>())
					{
						STag modelTag;
						srcGeometryPtr->GetModelTag(modelTag);
						dstGeometryPtr->SetModelTag(modelTag);
					}
				}

				SItemPortItemParams clonedLoadout;
				const int portCount = dstItemPortContainerPtr->GetPortCount();
				for (int i = 0; i < portCount; ++i)
				{
					if (const IItemPort* const pPort = dstItemPortContainerPtr->GetPort(i))
					{
						GetItemPortItemParamsRecursive(clonedLoadout, pPort);
					}
				}

				rParams.items.swap(clonedLoadout.items);
				rParams.hasItemsInfo = true;
			}
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_ERROR,
				"[BuildingBlocks] '%s' - Entity loadout target '%s' is invalid for node '%s'",
				"CBuildingBlocks_BaseEntityRenderer::GetLoadoutParams",
				rLoadoutName.c_str(),
				m_rSceneNode->GetName());
		}
	}
	else
	{
		if (const std::shared_ptr<const SItemPortLoadoutParams> pParams = gEnv->pGame->GetIGameFramework()->GetIItemPortSystem()->GetLoadoutParams(rLoadoutName.c_str()))
		{
			rParams = *pParams;
		}
	}
}

IBuildingBlocksPreviewScene& CBuildingBlocks_BaseEntityRenderer::GetPreviewScene()
{
	CRY_ASSERT_MESSAGE(m_pPreviewScene, "[BuildingBlocks] : Accessing scene before assigned");
	return *m_pPreviewScene;
}

Quat_tpl<float> CBuildingBlocks_BaseEntityRenderer::CalculateContentOrientation() const
{
	const float rx = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityContentOrientationX);
	const float ry = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityContentOrientationY);
	const float rz = m_rSceneNode->GetField(EBuildingBlocksNumberField::EntityContentOrientationZ);
	return Quat_tpl<float>::CreateRotationXYZ(Ang3_tpl<float>(rx, ry, rz));
}

void CBuildingBlocks_BaseEntityRenderer::RequestUpdateBounds()
{
	if (const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity())
	{
		UpdateLocalBounds(*entityPtr);
		m_rSceneNode->RequestProcessPreparePhase(0x100u);
	}
}

void CBuildingBlocks_BaseEntityRenderer::RenderDebugHelpers() const
{
	if (m_pEntityWrapper == nullptr || !m_rSceneNode->ShouldRenderDebug())
	{
		return;
	}

	const char* const pFilter = g_pCIGUICVars->ui_buildingBlocks.entityFilter;
	if (pFilter != nullptr && *pFilter != '\0')
	{
		CryStringT<char> entityFilter(pFilter);
		const IEntityPtr hostPtr = m_rEntityService->GetHost();
		CryStringT<char> entityName(hostPtr ? hostPtr->GetName() : "");
		entityFilter.MakeLower();
		entityName.MakeLower();
		if (std::strstr(entityName.c_str(), entityFilter.c_str()) == nullptr)
		{
			return;
		}
	}

	const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
	if (!entityPtr || entityPtr->IsHidden())
	{
		return;
	}

	const Vec3 pivot = m_rSceneNode->GetPivot();
	const Vec3 sceneScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Canvas);
	const Vec3 sceneSize = m_rSceneNode->GetSize();
	const Vec3 scaledSize(sceneScale.x * sceneSize.x, sceneScale.y * sceneSize.y, sceneScale.z * sceneSize.z);
	const bool useCustomPivot = m_rSceneNode->GetField(EBuildingBlocksBooleanField::CustomPivot);
	const Vec3 sceneTranslation = m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::Canvas);
	const QuatTS_tpl<double> qtsWorld = entityPtr->GetPosRotScale(0, 0, true);

	Vec3 boundsSize(ZERO);
	if (m_orientatedBounds.min.x < m_orientatedBounds.max.x)
	{
		boundsSize = m_orientatedBounds.GetSize();
	}

	const Vec3 boundsOffset(
		m_orientatedBounds.min.x + boundsSize.x * pivot.x,
		m_orientatedBounds.min.y + boundsSize.y * pivot.y,
		m_orientatedBounds.min.z + boundsSize.z * pivot.z);

	const Matrix33_tpl<double> rotScaleMat = Matrix33_tpl<double>(qtsWorld.q) * Matrix33_tpl<double>::CreateScale(Vec3_tpl<double>(sceneScale));

	QuatT_tpl<double> qtsOrient;
	qtsOrient.q = qtsWorld.q;
	if (useCustomPivot)
	{
		qtsOrient.t = qtsWorld.t;
	}
	else
	{
		qtsOrient.t = qtsWorld.t + rotScaleMat * Vec3_tpl<double>(boundsOffset);
	}

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 2) != 0)
	{
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawOrientation(
			qtsOrient,
			g_pCIGUICVars->ui_buildingBlocks.helperSize / 10.0f,
			true,
			-1);
	}

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 1) != 0)
	{
		OBB_tpl<float> obb;
		obb.m33 = Matrix33_tpl<float>(IDENTITY);
		obb.h = scaledSize * 0.5f;
		obb.c = Vec3(
			-scaledSize.x * (pivot.x - 0.5f),
			-scaledSize.y * (pivot.y - 0.5f),
			-scaledSize.z * (pivot.z - 0.5f));
		const Matrix34_tpl<double> matScene(qtsOrient);
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawOBB(obb, matScene, false, ColorB(0xFF0000FFu), eBBD_Faceted, -1);
	}

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 4) != 0)
	{
		CBuildingBlocks_SceneNode* const pParentNode = m_rSceneNode->m_parentNode;
		if (pParentNode != nullptr && pParentNode->m_parentNode != nullptr)
		{
			const Vec3 parentSize = pParentNode->GetSize();
			const Vec3 anchor = m_rSceneNode->GetAnchor();
			const Vec3 anchorPos(parentSize.x * anchor.x, parentSize.y * anchor.y, parentSize.z * anchor.z);

			const Matrix34_tpl<float> matScene = m_rSceneNode->CreateTransform();
			const Matrix34_tpl<float> matParent = pParentNode->CreateTransform();
			const Matrix34_tpl<float> relTM = matParent * matScene.GetInverted();
			const Vec3 localAnchor = (relTM * anchorPos) - Vec3(pivot.x * sceneSize.x, pivot.y * sceneSize.y, pivot.z * sceneSize.z) + boundsOffset;
			const Vec3_tpl<double> anchorWorld = qtsWorld.t + rotScaleMat * Vec3_tpl<double>(localAnchor);

			gEnv->pRenderer->GetIRenderAuxGeom()->DrawSphere(
				anchorWorld,
				g_pCIGUICVars->ui_buildingBlocks.helperSize / 200.0f,
				ColorB(0xFF00FFFFu),
				false,
				-1);

			if ((anchorWorld - qtsOrient.t).GetLengthSquared() >= 1.1920928955078125e-7)
			{
				gEnv->pRenderer->GetIRenderAuxGeom()->DrawLine(
					anchorWorld,
					ColorB(0xFFFFFFFFu),
					qtsOrient.t,
					ColorB(0xFFFFFFFFu),
					1.0f,
					-1);
			}
		}
	}
}

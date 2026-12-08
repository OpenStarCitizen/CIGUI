#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeImageRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeImageSceneNode.h"
#include "PickableObjects/PickableObjectBase.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>

void CBuildingBlocks_RuntimeImageRenderer::Update()
{
	const uint64 dirtyFlags = m_rSceneNode->GetDirtyFlags();
	if ((dirtyFlags & 0x190uLL) != 0)
	{
		if (IsPrimVisible())
		{
			if (!m_addedToService && m_pPrim != nullptr)
			{
				m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrim);
				m_addedToService = true;
				UpdatePrimitiveEffect();

				if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
				{
					if (const IPrimitiveRenderNode* const pRenderNode = m_rPrimitiveService->GetRenderNode(m_slot))
					{
						SPickableCreate_RenderPrimitive createParams;
						createParams.m_solidType = static_cast<EPickableSolidType>(3);
						createParams.m_collisionType = m_rSceneNode->m_rDef->m_interactions.m_blocksCursor
							? EPickableCollision::Opaque
							: EPickableCollision::Transparent;
						createParams.m_rRenderNode = pRenderNode;
						createParams.m_rPrim = m_pPrim;
						createParams.m_tag = m_rRuntimeImageNode->GetPickableTag();

						m_pPickableObject = new CPickableObjectRenderPrimitive(createParams);
						m_rPrimitiveService->AddPickable(m_slot, *m_pPickableObject);
						pNodePickable->SetParent(m_pPickableObject);

						if (IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetEnvironment())
						{
							if (IPickableStorageNotifier* const pNotifier = pEnv->GetPickableStorageNotifier())
							{
								pNotifier->AddPickableObject(m_pPickableObject);
							}
						}
					}
				}
			}
		}
		else
		{
			RemovePrimFromService();
		}

		if (m_pPrim != nullptr)
		{
			UpdateQuad(*m_pPrim);
		}
	}

	if ((m_rSceneNode->GetDirtyFlags() & 0x40000uLL) != 0)
	{
		m_rPrimitiveService->SetSlotInterference(
			m_slot,
			m_rSceneNode->GetField(EBuildingBlocksNumberField::PrimitiveInterferenceEffect));
	}
}

void CBuildingBlocks_RuntimeImageRenderer::OnActivate()
{
	if (m_pPrim != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pPrim == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_RuntimeImageRenderer.cpp:54;[BuildingBlocks] : %s Already created primitive",
			"CBuildingBlocks_RuntimeImageRenderer::OnActivate");
	}

	m_pPrim = new SPrimitiveSegmentedQuad();
	if (m_pPrim != nullptr)
	{
		m_pPrim->m_vUvStart = Vec2(0.0f, 0.0f);
		m_pPrim->m_vUvSize = Vec2(1.0f, 1.0f);
		m_pPrim->SetFlag(0x80u, m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(0x27)));
	}

	const int64 imageSource = m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(0x23));
	if (imageSource >= 15)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"imageSource < RuntimeImageSource::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_RuntimeImageRenderer.cpp:64;[BuildingBlocks] %s : Runtime image source of %d is out of bounds",
			"CBuildingBlocks_RuntimeImageRenderer::OnActivate",
			static_cast<int>(imageSource));
	}

	const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
	if (m_pPreviewScene == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
	}

	const CryStringT<char>& materialPath = m_rSceneNode->GetField(static_cast<EBuildingBlocksStringField::Enum>(0x2A));
	const char* const resolvedMaterial = materialPath.empty()
		? m_rPrimitiveService->GetDefaultMaterialName()
		: materialPath.c_str();

	m_slot = m_rPrimitiveService->AddSlot(
		resolvedMaterial,
		m_rSceneNode->m_rDef->m_layer,
		GetPreviewScene(),
		m_useUniqueSlot,
		static_cast<RuntimeImageSource::Enum>(imageSource),
		0u,
		sortViaPivot,
		true);
}

void CBuildingBlocks_RuntimeImageRenderer::OnDeactivate()
{
	RemovePrimFromService();
	delete m_pPrim;
	m_pPrim = nullptr;
	m_rPrimitiveService->RemoveSlot(m_slot);
}

void CBuildingBlocks_RuntimeImageRenderer::RemovePrimFromService()
{
	if (m_addedToService && m_pPrim != nullptr)
	{
		if (m_pPickableObject != nullptr)
		{
			if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
			{
				pNodePickable->SetParent(nullptr);
			}
			m_rPrimitiveService->RemovePickable(m_slot, *m_pPickableObject);

			if (IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetEnvironment())
			{
				if (IPickableStorageNotifier* const pNotifier = pEnv->GetPickableStorageNotifier())
				{
					pNotifier->RemovePickableObject(m_pPickableObject);
				}
			}

			delete m_pPickableObject;
			m_pPickableObject = nullptr;
		}

		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrim);
		m_addedToService = false;
	}
}

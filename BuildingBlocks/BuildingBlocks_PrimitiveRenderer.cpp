#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_PrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "PickableObjects/PickableObjectBase.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryTag.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>

CBuildingBlocks_PrimitiveRenderer::CBuildingBlocks_PrimitiveRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
	: CBuildingBlocks_BasePrimitiveRenderer(
		rSceneNode,
		rPrimitiveService,
		!rSceneNode.GetField(EBuildingBlocksBooleanField::PrimitiveIsGrouped))
	, m_pPrimBoxBackground(nullptr)
	, m_pPrimQuadBackground(nullptr)
	, m_pPickableObject(nullptr)
{
}

void CBuildingBlocks_PrimitiveRenderer::OnUpdate()
{
	if ((m_rSceneNode->GetDirtyFlags() & 0x190uLL) == 0)
	{
		return;
	}

	const bool enableBackground = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(0x10));
	if ((enableBackground || m_rSceneNode->HasBoolFlag(4u)) && IsPrimVisible())
	{
		const float thickness = m_rSceneNode->GetSize().z - m_rSceneNode->GetField(EBuildingBlocksNumberField::PaddingFront);
		if (thickness <= 0.0f)
		{
			if (m_pPrimBoxBackground != nullptr)
			{
				DestroyPrimitive<SPrimitiveSegmentedBox>(m_pPrimBoxBackground);
			}

			if (m_pPrimQuadBackground == nullptr)
			{
				m_pPrimQuadBackground = CreatePrimitive<SPrimitiveSegmentedQuad>();
			}
		}
		else
		{
			if (m_pPrimQuadBackground != nullptr)
			{
				DestroyPrimitive<SPrimitiveSegmentedQuad>(m_pPrimQuadBackground);
			}

			if (m_pPrimBoxBackground == nullptr)
			{
				m_pPrimBoxBackground = CreatePrimitive<SPrimitiveSegmentedBox>();
			}
		}

		if (m_pPrimBoxBackground != nullptr)
		{
			UpdateBox(*m_pPrimBoxBackground);
			m_pPrimBoxBackground->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_HitTestOnly), !enableBackground);
			return;
		}

		if (m_pPrimQuadBackground != nullptr)
		{
			UpdateQuad(*m_pPrimQuadBackground);
			m_pPrimQuadBackground->SetHiddenFlag(static_cast<uint8>(EHiddenReason::eHR_HitTestOnly), !enableBackground);
		}
	}
	else if (m_pPrimBoxBackground != nullptr)
	{
		DestroyPrimitive<SPrimitiveSegmentedBox>(m_pPrimBoxBackground);
	}
	else if (m_pPrimQuadBackground != nullptr)
	{
		DestroyPrimitive<SPrimitiveSegmentedQuad>(m_pPrimQuadBackground);
	}
}

void CBuildingBlocks_PrimitiveRenderer::OnActivate()
{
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
		static_cast<RuntimeImageSource::Enum>(0),
		0u,
		sortViaPivot,
		true);
}

void CBuildingBlocks_PrimitiveRenderer::OnDeactivate()
{
	DestroyPrimitive<SPrimitiveSegmentedBox>(m_pPrimBoxBackground);
	DestroyPrimitive<SPrimitiveSegmentedQuad>(m_pPrimQuadBackground);
	m_rPrimitiveService->RemoveSlot(m_slot);
}

template <typename TPrimitive>
TPrimitive* CBuildingBlocks_PrimitiveRenderer::CreatePrimitive()
{
	TPrimitive* const pPrimitive = new TPrimitive();
	if (pPrimitive == nullptr)
	{
		return nullptr;
	}

	pPrimitive->m_name = m_rSceneNode->m_rDef->m_name.c_str();
	m_rPrimitiveService->AddPrimitive(m_slot, *pPrimitive);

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
			createParams.m_rPrim = pPrimitive;
			createParams.m_tag = STag();

			m_pPickableObject = new CPickableObjectRenderPrimitive(createParams);
			if (m_pPickableObject != nullptr)
			{
				m_rPrimitiveService->AddPickable(m_slot, *m_pPickableObject);
				pNodePickable->SetParent(m_pPickableObject);
			}
		}
	}

	return pPrimitive;
}

template <typename TPrimitive>
void CBuildingBlocks_PrimitiveRenderer::DestroyPrimitive(TPrimitive*& pPrimitive)
{
	if (m_pPickableObject != nullptr)
	{
		if (IPickableObject* const pNodePickable = m_rSceneNode->GetPickableObject())
		{
			pNodePickable->SetParent(nullptr);
		}
		m_rPrimitiveService->RemovePickable(m_slot, *m_pPickableObject);
		delete m_pPickableObject;
		m_pPickableObject = nullptr;
	}

	if (pPrimitive != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *pPrimitive);
		delete pPrimitive;
		pPrimitive = nullptr;
	}
}

void CBuildingBlocks_PrimitiveRenderer::OnRefreshUVs()
{
	if (m_pPrimQuadBackground != nullptr)
	{
		m_pPrimQuadBackground->m_vUvStart.x = m_rSceneNode->GetField(EBuildingBlocksNumberField::UStart);
		m_pPrimQuadBackground->m_vUvStart.y = m_rSceneNode->GetField(EBuildingBlocksNumberField::VStart);
		m_pPrimQuadBackground->m_vUvSize = m_rSceneNode->GetUVSize();
	}
}

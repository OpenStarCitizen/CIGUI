#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_StripPrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_StripSceneNode.h"
#include <Bindings/IBindingsVariable.h>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Math.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/IPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>

CBuildingBlocks_StripPrimitiveRenderer::CBuildingBlocks_StripPrimitiveRenderer(
	CBuildingBlocks_StripSceneNode& rStripNode,
	IEntityComponentUIPrimitiveRenderNode& rPrimitiveService)
	: CBuildingBlocks_BasePrimitiveRenderer(rStripNode, rPrimitiveService, false)
	, m_rStripNode(&rStripNode)
	, m_pPrimStrip(nullptr)
	, m_materialOverrideName(rStripNode.GetField(EBuildingBlocksStringField::StripMaterialPath).c_str())
	, m_boundsResetCounter(120)
{
}

void CBuildingBlocks_StripPrimitiveRenderer::OnActivate()
{
	m_slot = m_rPrimitiveService->AddSlot(
		m_materialOverrideName.c_str(),
		m_rSceneNode->m_rDef->m_layer,
		GetPreviewScene(),
		m_useUniqueSlot,
		static_cast<RuntimeImageSource::Enum>(0),
		0u,
		m_rSceneNode->DoesSortViaPivot(),
		true);
}

void CBuildingBlocks_StripPrimitiveRenderer::OnDeactivate()
{
	m_rPrimitiveService->RemoveSlot(m_slot);
	if (m_pPrimStrip != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrimStrip);
		delete m_pPrimStrip;
		m_pPrimStrip = nullptr;
	}
}

void CBuildingBlocks_StripPrimitiveRenderer::OnUpdate()
{
	const uint64 dirtyFlags = m_rSceneNode->GetDirtyFlags();
	if ((dirtyFlags & 0x80000ull) != 0)
	{
		const CryStringT<char>& materialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::StripMaterialPath);
		if (m_materialOverrideName.compare(materialPath) != 0)
		{
			m_materialOverrideName = materialPath;
			_smart_ptr<IMaterial> pMaterial = gEnv->p3DEngine->GetMaterialManager()->LoadMaterial(m_materialOverrideName.c_str(), false, false, 0);
			if (IPrimitiveRenderNode* const pRenderNode = m_rPrimitiveService->GetRenderNode(m_slot))
			{
				pRenderNode->SetMaterial(pMaterial);
			}
		}
	}

	if ((dirtyFlags & 0x100000ull) != 0 && m_pPrimStrip != nullptr)
	{
		m_pPrimStrip->m_startColor = BuildingBlocks_GammaToLinear(m_rStripNode->m_localStartColor).pack_abgr8888();
	}

	if ((dirtyFlags & 0x200000ull) != 0 && m_pPrimStrip != nullptr)
	{
		m_pPrimStrip->m_endColor = BuildingBlocks_GammaToLinear(m_rStripNode->m_localEndColor).pack_abgr8888();
	}

	if ((dirtyFlags & 0x110ull) != 0)
	{
		if (m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(48)))
		{
			if (m_pPrimStrip != nullptr)
			{
				m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrimStrip);
				delete m_pPrimStrip;
				m_pPrimStrip = nullptr;
			}

			m_pPrimStrip = new SPrimitiveStrip();
			if (m_pPrimStrip != nullptr)
			{
				m_pPrimStrip->m_name = m_rSceneNode->m_rDef->m_name.c_str();
				m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrimStrip);
				m_pPrimStrip->m_startColor = BuildingBlocks_GammaToLinear(m_rStripNode->m_localStartColor).pack_abgr8888();
				m_pPrimStrip->m_endColor = BuildingBlocks_GammaToLinear(m_rStripNode->m_localEndColor).pack_abgr8888();
				m_pPrimStrip->m_vUvStart.x = m_rStripNode->GetField(EBuildingBlocksNumberField::UStart);
				m_pPrimStrip->m_vUvStart.y = m_rStripNode->GetField(EBuildingBlocksNumberField::VStart);
				m_pPrimStrip->m_vUvSize = m_rStripNode->GetUVSize();
			}
		}
		else if (m_pPrimStrip != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrimStrip);
			delete m_pPrimStrip;
			m_pPrimStrip = nullptr;
		}
	}

	if (m_pPrimStrip == nullptr)
	{
		return;
	}

	if ((dirtyFlags & 0x800000ull) != 0)
	{
		m_pPrimStrip->m_fWidth = m_rStripNode->m_localStripWidth * 0.5f;
	}

	if ((dirtyFlags & 0x400000ull) != 0
		&& !m_rStripNode->m_rStripWidgetDef->m_quatMemberName.empty()
		&& m_rStripNode->m_pSegmentArray != nullptr)
	{
		const size_t arraySize = m_rStripNode->m_pSegmentArray->ArraySize();
		if (arraySize == 0)
		{
			return;
		}
		const double minGapSq = static_cast<double>(m_rStripNode->m_localMinimumSectionGap) * static_cast<double>(m_rStripNode->m_localMinimumSectionGap);
		const QuatT_tpl<double> customEndPosition = m_rStripNode->m_customEndPosition;
		const int64 offsetStartIndex = m_rStripNode->m_offsetStartIndex;
		const int64 offsetEndIndex = m_rStripNode->m_offsetEndIndex;

		m_pPrimStrip->m_segments.reserve(arraySize);

		const size_t startIdx = (offsetStartIndex > -1) ? static_cast<size_t>(offsetStartIndex) : 0u;
		const size_t stopIdx = (offsetEndIndex > -1)
			? ((static_cast<size_t>(offsetEndIndex) + 1u) % arraySize)
			: (arraySize - 1u);

		Vec3d cachedPosition(0.0, 0.0, 0.0);
		size_t outIdx = 0u;

		for (size_t idx = startIdx; idx != stopIdx; idx = (idx + 1u) % arraySize)
		{
			const IBindingsVariable* const pElement = m_rStripNode->m_pSegmentArray->GetArrayElement(idx);
			if (pElement == nullptr)
			{
				continue;
			}

			const IBindingsVariable* const pQuatVar = pElement->GetMember(m_rStripNode->m_rStripWidgetDef->m_quatMemberName.c_str());
			if (pQuatVar == nullptr)
			{
				continue;
			}

			const QuatT_tpl<double>* const pSegmentQuat = static_cast<const QuatT_tpl<double>*>(pQuatVar->AsUser());
			if (pSegmentQuat == nullptr)
			{
				continue;
			}

			if (idx == 0u || (pSegmentQuat->t - cachedPosition).GetLengthSquared() >= minGapSq)
			{
				float alpha = 1.0f;
				if (!m_rStripNode->m_rStripWidgetDef->m_fadeMultiplierMemberName.empty())
				{
					if (const IBindingsVariable* const pFadeVar = pElement->GetMember(m_rStripNode->m_rStripWidgetDef->m_fadeMultiplierMemberName.c_str()))
					{
						alpha = pFadeVar->AsNumber();
					}
				}

				m_pPrimStrip->SetSegmentData(*pSegmentQuat, alpha, outIdx++);
				cachedPosition = pSegmentQuat->t;

				if (offsetEndIndex > -1 && idx == static_cast<size_t>(offsetEndIndex) && customEndPosition != IDENTITY)
				{
					m_pPrimStrip->SetSegmentData(customEndPosition, alpha, outIdx++);
				}
			}
		}

		while (m_pPrimStrip->m_segments.size() > outIdx)
		{
			m_pPrimStrip->m_segments.pop_back();
		}

		if (--m_boundsResetCounter == 0)
		{
			m_boundsResetCounter = 120;
			m_pPrimStrip->RecalculateBounds();
		}

		m_pPrimStrip->m_zoneTransform = m_rStripNode->m_zoneTransform;
		if (const IEntity* const pEntity = m_rPrimitiveService->GetEntity())
		{
			m_pPrimStrip->m_invWorldTM = QuatT_tpl<double>(pEntity->GetWorldTM().GetInverted());
		}
		else
		{
			m_pPrimStrip->m_invWorldTM = QuatT_tpl<double>(IDENTITY);
		}
	}
}

void CBuildingBlocks_StripPrimitiveRenderer::OnRefreshUVs()
{
	if (m_pPrimStrip != nullptr)
	{
		m_pPrimStrip->m_vUvStart.x = m_rStripNode->GetField(EBuildingBlocksNumberField::UStart);
		m_pPrimStrip->m_vUvStart.y = m_rStripNode->GetField(EBuildingBlocksNumberField::VStart);
		m_pPrimStrip->m_vUvSize = m_rStripNode->GetUVSize();
	}
}

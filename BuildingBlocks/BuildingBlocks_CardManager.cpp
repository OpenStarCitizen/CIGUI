#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CardManager.h"

#include "BuildingBlocks/BuildingBlocks_CardSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Vector2.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryString/CryFixedString.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/IEntityComponentUIRenderToTexture.h>
#include <algorithm>
#include <cmath>
#include <limits>

CBuildingBlocks_CardManager::CBuildingBlocks_CardManager(
	IEntityComponentUIPrimitiveRenderNode* rPrimitiveService,
	IEntityComponentUIRenderToTexture* rRTTService,
	IBuildingBlocksFlashService* rFlashService)
	: m_rPimitiveService(rPrimitiveService)
	, m_rRTTService(rRTTService)
	, m_rFlashService(rFlashService)
	, m_requiresRepack(false)
{
}

CBuildingBlocks_CardManager::~CBuildingBlocks_CardManager()
{
	ClearAllTextureGroups();
}

float CBuildingBlocks_CardManager::GetRTTAspect(uint8 textureGroup) const
{
	const SBuildingBlocks_TextureGroup* const pGroup = m_textureGroups[textureGroup].get();
	if (pGroup != nullptr && pGroup->m_pRTTObject != nullptr)
	{
		return pGroup->m_pRTTObject->MT_GetCameraAspectRatio();
	}
	return 16.0f / 9.0f;
}

IRenderToTextureObject* CBuildingBlocks_CardManager::RegisterCard(CBuildingBlocks_CardSceneNode& rNode)
{
	const uint8 textureGroup = rNode.GetTextureGroup();
	std::unique_ptr<SBuildingBlocks_TextureGroup>& rGroupPtr = m_textureGroups[textureGroup];
	if (rGroupPtr == nullptr)
	{
		rGroupPtr = std::make_unique<SBuildingBlocks_TextureGroup>(textureGroup);
	}

	if (rGroupPtr == nullptr)
	{
		return nullptr;
	}

	m_requiresRepack = true;
	if (rGroupPtr->m_nodes.insert(&rNode).second)
	{
		if (rGroupPtr->m_nodes.size() == 1u)
		{
			rGroupPtr->RequestRTTO(*m_rRTTService, *m_rFlashService);
		}

		if (IRenderNode* const pRenderNode = m_rPimitiveService->GetRenderNode(rNode.GetPrimSlot()))
		{
			if (pRenderNode->GetRenderNodeType() == eERType_UIPrimitive)
			{
				if (rGroupPtr->m_pRTTObject != nullptr)
				{
					rGroupPtr->m_pRTTObject->MT_LinkTargetRenderNode(pRenderNode);
				}
			}
		}
	}

	rGroupPtr->m_repackCards = true;
	return rGroupPtr->m_pRTTObject;
}

void CBuildingBlocks_CardManager::UnregisterCard(CBuildingBlocks_CardSceneNode& rNode)
{
	const uint8 textureGroup = rNode.GetTextureGroup();
	std::unique_ptr<SBuildingBlocks_TextureGroup>& rGroupPtr = m_textureGroups[textureGroup];
	if (rGroupPtr == nullptr)
	{
		return;
	}

	const std::set<CBuildingBlocks_CardSceneNode*>::iterator it = rGroupPtr->m_nodes.find(&rNode);
	if (it != rGroupPtr->m_nodes.end())
	{
		if (IRenderNode* const pRenderNode = m_rPimitiveService->GetRenderNode(rNode.GetPrimSlot()))
		{
			if (pRenderNode->GetRenderNodeType() == eERType_UIPrimitive)
			{
				if (rGroupPtr->m_pRTTObject != nullptr)
				{
					rGroupPtr->m_pRTTObject->MT_UnlinkTargetRenderNode(pRenderNode);
				}
			}
		}

		rGroupPtr->m_nodes.erase(it);
		if (!rGroupPtr->m_nodes.empty())
		{
			rGroupPtr->m_repackCards = true;
		}
		else
		{
			m_rRTTService->ReleasePooledRTTObject(&rGroupPtr->m_pRTTObject);
		}
	}

	if (!rGroupPtr->m_nodes.empty())
	{
		m_requiresRepack = true;
	}
	else
	{
		rGroupPtr.reset();
	}
}

void CBuildingBlocks_CardManager::RegisterForTextureGroupChange(CBuildingBlocks_CardSceneNode& rNode)
{
	m_textureGroupChangedNodes.insert(&rNode);
}

void CBuildingBlocks_CardManager::ClearAllTextureGroups()
{
	for (std::unique_ptr<SBuildingBlocks_TextureGroup>& rGroupPtr : m_textureGroups)
	{
		rGroupPtr.reset();
	}
	m_textureGroupChangedNodes.clear();
	m_requiresRepack = false;
}

void CBuildingBlocks_CardManager::MarkForRepacking(uint8 textureGroup)
{
	if (SBuildingBlocks_TextureGroup* const pGroup = m_textureGroups[textureGroup].get())
	{
		pGroup->m_repackCards = true;
		m_requiresRepack = true;
	}
}

void CBuildingBlocks_CardManager::RepackCards()
{
	if (!m_requiresRepack)
	{
		return;
	}

	for (std::unique_ptr<SBuildingBlocks_TextureGroup>& rGroupPtr : m_textureGroups)
	{
		if (rGroupPtr != nullptr && rGroupPtr->m_repackCards)
		{
			rGroupPtr->Repack();
		}
	}

	m_requiresRepack = false;
}

void CBuildingBlocks_CardManager::PerformTextureGroupChanges()
{
	if (m_textureGroupChangedNodes.empty())
	{
		return;
	}

	for (CBuildingBlocks_CardSceneNode* const pNode : m_textureGroupChangedNodes)
	{
		pNode->m_currentTextureGroup = static_cast<uint8>(pNode->GetField(EBuildingBlocksIntegerField::TextureGroup));
		pNode->SetDirty(0x40u, true);
	}

	m_textureGroupChangedNodes.clear();
}

void CBuildingBlocks_CardManager::SBuildingBlocks_TextureGroup::PushColMaxes(
	std::vector<float, TempAllocator<float>>& container,
	size_t start,
	size_t count,
	float value)
{
	if (start > container.size())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"start <= container.size();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardMana"
			"ger.cpp:145;[BuildingBlocks] %s : Start index out of bounds.",
			"CBuildingBlocks_CardManager::SBuildingBlocks_TextureGroup::PushColMaxes");
	}

	const size_t end = start + count;
	for (size_t i = start; i < end; ++i)
	{
		if (i < container.size())
		{
			container[i] = value;
		}
		else
		{
			container.push_back(value);
		}
	}
}

void CBuildingBlocks_CardManager::SBuildingBlocks_TextureGroup::Repack()
{
	if (!m_repackCards)
	{
		return;
	}

	const float kTargetWidth = 1920.0f;
	const float kTargetHeight = 1080.0f;
	const float kUsableWidth = 1918.0f;
	const float kUsableHeight = 1078.0f;
	const float kColWidth = 119.875f;
	const float kPadding = 4.0f;
	const float kHalfPadding = 2.0f;
	const float kEps = std::numeric_limits<float>::epsilon();

	std::vector<SRectItem, TempAllocator<SRectItem>> rectStorage;
	rectStorage.reserve(m_nodes.size());

	std::vector<float, TempAllocator<float>> colMaxes;
	colMaxes.reserve(16u * m_nodes.size());

	for (CBuildingBlocks_CardSceneNode* const pNode : m_nodes)
	{
		const Vec2 textureSize = pNode->GetTextureSize(true);
		if (pNode->HasBoolFlag(CBuildingBlocks_SceneNode::eCalculatedIsActive)
			&& textureSize.x >= kEps
			&& textureSize.y >= kEps)
		{
			float contentScalar = 1.0f;
			if (textureSize.x > kUsableWidth || textureSize.y > kUsableHeight)
			{
				contentScalar = std::min(kUsableWidth / textureSize.x, kUsableHeight / textureSize.y);
			}

			const float paddedWidth = (textureSize.x * contentScalar) + kPadding;
			const float paddedHeight = (textureSize.y * contentScalar) + kPadding;
			const uint8 widthCols = static_cast<uint8>(std::min<float>(16.0f, std::ceil(paddedWidth / kColWidth)));

			SRectItem item;
			item.m_pNode = pNode;
			item.m_width = std::max(paddedWidth, static_cast<float>(widthCols) * kColWidth);
			item.m_height = paddedHeight;
			item.m_y = 0.0f;
			item.m_scalar = contentScalar;
			item.m_widthCols = widthCols;
			item.m_startCol = 0;
			rectStorage.push_back(item);
		}
	}

	if (rectStorage.empty())
	{
		return;
	}

	std::sort(
		rectStorage.begin(),
		rectStorage.end(),
		[](const SRectItem& a, const SRectItem& b) -> bool
		{
			return a.m_height > b.m_height;
		});

	float maxX = 0.0f;
	float maxY = 0.0f;

	for (SRectItem& rRect : rectStorage)
	{
		if (colMaxes.empty())
		{
			maxX = rRect.m_width;
			maxY = rRect.m_height;
			PushColMaxes(colMaxes, 0u, rRect.m_widthCols, rRect.m_height);
		}
		else
		{
			const uint8 colSpan = rRect.m_widthCols;
			const uint8 otherColCount = static_cast<uint8>(colSpan - 1u);
			uint16 bestCol = 0;
			float bestY = std::numeric_limits<float>::max();
			float bestWaste = std::numeric_limits<float>::max();

			for (size_t col = 0; col < colMaxes.size(); ++col)
			{
				if ((col + colSpan - 1u) >= colMaxes.size())
				{
					break;
				}

				float spanMax = -std::numeric_limits<float>::max();
				float spanSum = 0.0f;
				for (size_t offset = 0; offset < colSpan; ++offset)
				{
					const float h = colMaxes[col + offset];
					spanMax = std::max(spanMax, h);
					spanSum += h;
				}

				float waste = spanSum - spanMax;
				if (otherColCount == 1u)
				{
					waste = spanMax - waste;
				}
				else if (otherColCount > 1u)
				{
					const float avgOther = waste / static_cast<float>(otherColCount);
					waste = (spanMax - avgOther) * static_cast<float>(otherColCount);
				}

				if (spanMax < bestY || (spanMax == bestY && waste < bestWaste))
				{
					bestY = spanMax;
					bestCol = static_cast<uint16>(col);
					bestWaste = waste;
				}
			}

			const float nextMaxX = maxX + rRect.m_width;
			const float nextMaxY = std::max(maxY, bestY + rRect.m_height);
			const float scaleExisting = std::min(kUsableWidth / maxX, kUsableHeight / nextMaxY);
			const float scaleNewCol = std::min(kUsableWidth / nextMaxX, kUsableHeight / maxY);

			size_t pushStart = 0;
			float pushVal = 0.0f;
			if (scaleNewCol <= scaleExisting)
			{
				rRect.m_y = bestY;
				rRect.m_startCol = bestCol;
				maxY = nextMaxY;
				pushStart = bestCol;
				pushVal = bestY + rRect.m_height;
			}
			else
			{
				rRect.m_y = 0.0f;
				rRect.m_startCol = static_cast<uint16>(colMaxes.size());
				maxX = nextMaxX;
				pushStart = colMaxes.size();
				pushVal = rRect.m_height;
			}

			PushColMaxes(colMaxes, pushStart, rRect.m_widthCols, pushVal);
		}
	}

	float packingScale = 1.0f;
	if (maxX > kUsableWidth || maxY > kUsableHeight)
	{
		if (maxX >= kEps && maxY >= kEps)
		{
			packingScale = std::min(kUsableWidth / maxX, kUsableHeight / maxY);
		}
	}

	for (const SRectItem& rRect : rectStorage)
	{
		if (rRect.m_pNode == nullptr)
		{
			continue;
		}

		const float scaledW = packingScale * rRect.m_width;
		const float scaledH = packingScale * rRect.m_height;
		const float scaledY = packingScale * rRect.m_y;
		const float scaledX = static_cast<float>(rRect.m_startCol) * kColWidth * packingScale;

		const float paddedW = scaledW - kPadding;
		const float paddedH = scaledH - kPadding;

		const float xOrigin = scaledX + kHalfPadding;
		const float yOrigin = scaledY + kHalfPadding;
		const float posX = std::ceil(xOrigin);
		const float posY = std::ceil(yOrigin);

		const float elemW = std::floor(paddedW - (posX - xOrigin));
		const float elemH = std::floor(paddedH - (posY - yOrigin));

		const Vec2 pos(posX + 1.0f, posY + 1.0f);
		const Vec2 uvStart((pos.x - 1.0f) / kTargetWidth, (pos.y - 1.0f) / kTargetHeight);
		const Vec2 uvSize((elemW + 1.0f) / kTargetWidth, (elemH + 1.0f) / kTargetHeight);

		rRect.m_pNode->UpdateTextureElement(pos, uvStart, uvSize);
	}

	m_repackCards = false;
}

void CBuildingBlocks_CardManager::SBuildingBlocks_TextureGroup::RequestRTTO(
	IEntityComponentUIRenderToTexture& rRTTService,
	IBuildingBlocksFlashService& rFlashService)
{
	CryStackStringT<char, 512> name;
	name.Format("Card_%u", static_cast<unsigned int>(m_textureGroup));

	m_pRTTObject = rRTTService.RequestPooledRTTObject(name.c_str());
	if (m_pRTTObject != nullptr)
	{
		const _smart_ptr<IFlashPlayerWrapper> pWrapper = rFlashService.GetFlashPlayerWrapper();
		m_pRTTObject->MT_SetRenderFlags(184314u);
		m_pRTTObject->MT_UpdateRenderType(eForward);
		m_pRTTObject->MT_UpdateRenderSunLightFlag(false);
		m_pRTTObject->MT_UpdateStreamingActive(true);
		m_pRTTObject->MT_SetAspectRatio(16.0f / 9.0f);
		m_pRTTObject->MT_SetFlags(eRequiresZoneQuery, false);
		m_pRTTObject->MT_UpdateRenderSkyBoxFlag(false);
		m_pRTTObject->MT_UpdateRenderIgnoreFlags(406847744u);
		m_pRTTObject->MT_SetFlashPlayer(pWrapper, 0, true, false);
	}
}

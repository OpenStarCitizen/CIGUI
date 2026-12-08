#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_TextEntityRenderer.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_ClusterEntitySpawner.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_TextSceneNode.h"
#include "CIGUI.h"
#include <ICIGUI/Defs/GeomFont_def.inl>
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IStatObj.h>
#include <CryAnimation/IAttachment.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/SmartPtr.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntityRenderProxy.h>
#include <CryLocalization/ILocalizationManager.h>
#include <ICIGUI/IEntityComponentUIAttachmentCluster.h>
#include <ICIGUI/IFontMetrics.h>
#include <Interfaces/IUIEntityServiceWrapper.h>

CBuildingBlocks_TextEntityRenderer::CBuildingBlocks_TextEntityRenderer(
	CBuildingBlocks_TextSceneNode& rSceneNode,
	IEntityComponentUIEntityService& rEntityService)
	: CBuildingBlocks_BaseEntityRenderer(rSceneNode, rEntityService)
	, m_pFontMetrics(nullptr)
	, m_pGeomFontConfig(nullptr)
	, m_calulatedBounds(AABB::RESET)
{
	m_pGeomFontConfig = SGeomFont_ConfigDef::GetDefaultRecord();
	if (m_pGeomFontConfig != nullptr)
	{
		m_pFontMetrics = g_pCIGUI->GetFontMetricsProvider()->FindFont(m_pGeomFontConfig->m_sMetricsFile.c_str());
	}
}

IUIEntityServiceSpawner* CBuildingBlocks_TextEntityRenderer::CreateEntitySpawner() const
{
	if (m_pGeomFontConfig == nullptr)
	{
		return nullptr;
	}

	const AABB bounds(Vec3(-1.0f, -1.0f, -1.0f), Vec3(1.0f, 1.0f, 1.0f));
	return new CBuildingBlocks_ClusterEntitySpawner(CryStringT<char>(m_pGeomFontConfig->m_sGeometryFile.c_str()), bounds);
}

CryStringT<char> CBuildingBlocks_TextEntityRenderer::OnCalculateCacheKey() const
{
	if (m_pGeomFontConfig != nullptr)
	{
		const AABB bounds(Vec3(-1.0f, -1.0f, -1.0f), Vec3(1.0f, 1.0f, 1.0f));
		return CBuildingBlocks_ClusterEntitySpawner::CreateCacheKey(CryStringT<char>(m_pGeomFontConfig->m_sGeometryFile.c_str()), bounds);
	}
	return CryStringT<char>();
}

bool CBuildingBlocks_TextEntityRenderer::GetShouldCreateWrapper() const
{
	return m_pGeomFontConfig != nullptr && !m_pGeomFontConfig->m_sGeometryFile.empty();
}

void CBuildingBlocks_TextEntityRenderer::OnSpawned(IEntity& rEntity)
{
	if (const TComponentPtr<IEntityComponentUIAttachmentCluster> pClusterComponent = rEntity.GetComponent<IEntityComponentUIAttachmentCluster>())
	{
		RefreshMaterialPath(rEntity, *pClusterComponent);
		RefreshTextContent(rEntity, *pClusterComponent);
		RefreshFormatProperties(rEntity, *pClusterComponent);
	}
}

void CBuildingBlocks_TextEntityRenderer::OnUpdate()
{
	if (m_pEntityWrapper == nullptr)
	{
		return;
	}

	const IEntityPtr entityPtr = m_pEntityWrapper->GetEntity();
	if (!entityPtr)
	{
		return;
	}

	const bool materialDirty = m_rSceneNode->IsDirty(0x100000uLL);
	const bool textDirty = m_rSceneNode->IsDirty(0x80000uLL);
	if (!materialDirty && !textDirty)
	{
		return;
	}

	if (const TComponentPtr<IEntityComponentUIAttachmentCluster> pClusterComponent = entityPtr->GetComponent<IEntityComponentUIAttachmentCluster>())
	{
		if (materialDirty)
		{
			RefreshMaterialPath(*entityPtr, *pClusterComponent);
		}

		if (textDirty)
		{
			RefreshTextContent(*entityPtr, *pClusterComponent);
			RefreshFormatProperties(*entityPtr, *pClusterComponent);
		}
	}
}

void CBuildingBlocks_TextEntityRenderer::RefreshMaterialPath(IEntity& rEntity, IEntityComponentUIAttachmentCluster& rClusterComponent)
{
	const CryStringT<char>& materialPath = m_rSceneNode->GetField(EBuildingBlocksStringField::TextMaterial);
	if (m_materialPath.compare(materialPath) != 0)
	{
		m_materialPath = materialPath;
		if (!m_glyphs.empty())
		{
			const _smart_ptr<IMaterial> replacementMaterialPtr = m_materialPath.empty()
				? nullptr
				: gEnv->p3DEngine->GetMaterialManager()->LoadMaterial(m_materialPath.c_str(), false, 0);

			for (const SGlyph& rGlyph : m_glyphs)
			{
				if (IMatrixStackAttachment* pAttachment = rClusterComponent.GetAttachmentObject(rGlyph.m_handle))
				{
					pAttachment->SetReplacementMaterial(replacementMaterialPtr);
				}
			}
		}
	}
}

void CBuildingBlocks_TextEntityRenderer::RefreshTextContent(IEntity& rEntity, IEntityComponentUIAttachmentCluster& rClusterComponent)
{
	if (m_pFontMetrics == nullptr || m_pGeomFontConfig == nullptr)
	{
		return;
	}

	const Vec3 localScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
	const float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
	if (localScale.x < 0.0001f)
	{
		return;
	}

	const bool validFontSize = fontSize >= 0.0001f;
	(void)validFontSize;
	(void)m_rSceneNode->GetField(EBuildingBlocksNumberField::LetterSpacing);
	(void)m_pFontMetrics->GetHeight();

	CLocString valueCpy(m_rSceneNode->GetField(EBuildingBlocksLocalizationField::Text));
	Bindings_ApplyCaseModifier(valueCpy, m_rSceneNode->GetCaseModifierAsEnum(), 0, valueCpy.length());

	const wchar_t* pText = valueCpy.c_str();
	const size_t textLength = valueCpy.length();

	if (m_glyphs.size() > textLength)
	{
		for (size_t i = textLength; i < m_glyphs.size(); ++i)
		{
			rClusterComponent.RemoveAttachment(m_glyphs[i].m_handle);
		}
		m_glyphs.resize(textLength);
	}

	std::vector<const char*, TempAllocator<const char*>> statObjNames;
	const wchar_t* pTextEnd = pText + textLength;
	for (const wchar_t* pChar = pText; pChar != pTextEnd; ++pChar)
	{
		statObjNames.push_back(m_pGeomFontConfig->GetStatObjName(*pChar));
	}

	for (size_t i = 0; i < m_glyphs.size(); ++i)
	{
		if (m_glyphs[i].m_character != pText[i])
		{
			if (IMatrixStackAttachment* pAttachment = rClusterComponent.GetAttachmentObject(m_glyphs[i].m_handle))
			{
				pAttachment->SetStatObj(rClusterComponent.GetStatObjByName(statObjNames[i]));
			}
			else
			{
				const _smart_ptr<IMaterial> emptyMaterialPtr;
				m_glyphs[i].m_handle = rClusterComponent.CreateAttachment(m_pGeomFontConfig->m_sRootNode.c_str(), statObjNames[i], emptyMaterialPtr);
			}
			m_glyphs[i].m_character = pText[i];
		}
	}

	if (textLength > m_glyphs.size())
	{
		const _smart_ptr<IMaterial> replacementMaterialPtr = m_materialPath.empty()
			? nullptr
			: gEnv->p3DEngine->GetMaterialManager()->LoadMaterial(m_materialPath.c_str(), false, 0);

		m_glyphs.reserve(textLength);
		for (size_t i = m_glyphs.size(); i < textLength; ++i)
		{
			int handle = -1;
			if (statObjNames[i] != nullptr)
			{
				handle = rClusterComponent.CreateAttachment(m_pGeomFontConfig->m_sRootNode.c_str(), statObjNames[i], replacementMaterialPtr);
			}

			SGlyph newGlyph;
			newGlyph.m_handle = handle;
			newGlyph.m_fPosition = 0.0f;
			newGlyph.m_character = pText[i];
			m_glyphs.push_back(newGlyph);
		}
	}
}

void CBuildingBlocks_TextEntityRenderer::RefreshFormatProperties(IEntity& rEntity, IEntityComponentUIAttachmentCluster& rClusterComponent)
{
	if (m_pFontMetrics == nullptr || m_pGeomFontConfig == nullptr)
	{
		return;
	}

	const Vec3 localScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
	const float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
	if (localScale.x < 0.0001f || fontSize < 0.0001f)
	{
		return;
	}

	const float fontScale = m_pFontMetrics->GetHeight() * fontSize;
	const float invScaleX = 1.0f / localScale.x;
	float currentX = 0.0f;
	float totalWidth = 0.0f;

	if (!m_glyphs.empty())
	{
		const float scaledHeight = m_pFontMetrics->GetHeight() * fontSize;
		const float letterSpacing = m_rSceneNode->GetField(EBuildingBlocksNumberField::LetterSpacing) / scaledHeight;

		for (const SGlyph& rGlyph : m_glyphs)
		{
			if (IMatrixStackAttachment* pAttachment = rClusterComponent.GetAttachmentObject(rGlyph.m_handle))
			{
				const SGlyphMetrics* pGlyphMetrics = m_pFontMetrics->FindGlyph(rGlyph.m_character);
				if (pGlyphMetrics == nullptr)
				{
					pGlyphMetrics = m_pFontMetrics->FindGlyph(L' ');
				}

				const Matrix34 baseMatrix =
					Matrix34(Vec3(invScaleX), Quat(IDENTITY), Vec3(currentX * fontScale, 0.0f, 0.0f)) *
					Matrix34::CreateScale(localScale);

				pAttachment->SetScale(fontScale);
				if (Matrix34* pExistingMatrix = pAttachment->GetMatrix("_base_"))
				{
					*pExistingMatrix = baseMatrix;
				}
				else
				{
					pAttachment->AddMatrix("_base_", baseMatrix);
					pAttachment->PushMatrix("_base_");
				}

				const float advance = (pGlyphMetrics != nullptr) ? pGlyphMetrics->m_fAdvance : m_pFontMetrics->GetUnknownWidth();
				currentX += advance + letterSpacing;
			}
		}

		totalWidth = currentX - letterSpacing;
	}

	if (const TComponentPtr<IEntityRenderProxy> pRenderProxy = rEntity.GetComponent<IEntityRenderProxy>())
	{
		AABB proxyBounds(0.0f);
		if (!m_glyphs.empty())
		{
			const float capsHeight = m_pFontMetrics->GetCapsHeight();
			float minY = 0.0f;
			float maxY = fontSize;

			if (const _smart_ptr<IStatObj> statObjPtr = rClusterComponent.GetStatObjByName(m_pGeomFontConfig->GetStatObjName(L'A')))
			{
				minY = statObjPtr->GetAABB().min.y;
				maxY = statObjPtr->GetAABB().max.y;
			}

			const float scaleFactorY = invScaleX * localScale.y;
			const float scaleFactorZ = invScaleX * localScale.z;

			proxyBounds.min.x = 0.0f;
			proxyBounds.min.y = (minY * fontScale) * scaleFactorY;
			proxyBounds.min.z = scaleFactorZ * 0.0f;
			proxyBounds.max.x = totalWidth * fontScale;
			proxyBounds.max.y = (maxY * fontScale) * scaleFactorY;
			proxyBounds.max.z = (capsHeight * fontScale) * scaleFactorZ;
		}

		pRenderProxy->SetLocalBounds(proxyBounds, true);
	}
}

bool CBuildingBlocks_TextEntityRenderer::GetIsActive() const
{
	if (m_pFontMetrics == nullptr || m_pGeomFontConfig == nullptr)
	{
		return false;
	}

	const Vec3 localScale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::Local);
	if (localScale.x < 0.0001f || localScale.y < 0.0001f || localScale.z < 0.0001f)
	{
		return false;
	}

	const float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
	if (fontSize < 0.0001f)
	{
		return false;
	}

	const CLocString& text = m_rSceneNode->GetField(EBuildingBlocksLocalizationField::Text);
	return !text.empty();
}

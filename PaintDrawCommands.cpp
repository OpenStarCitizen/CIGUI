#include "StdAfx.h"
#include "PaintDrawCommands.h"

#include "Interfaces/IPaintRenderObject.h"
#include "PaintRenderObjects.h"
#include <CryCore/Assert/CryAssert.h>
#include <Slug/TSSlug.h>
#include <algorithm>
#include <cstring>
#include <vector>

static const uint32 slugTextSpaceArray[] = { ' ' };

void SBuildingBlocks_PaintSetTransformCommand::Execute(IPaintRenderObject* pPaint)
{
	pPaint->SetTransform(m_previewSceneTransform, m_sceneNodeTransform, m_nodeRotation, m_nodePivot);
}

void SBuildingBlocks_PaintSetAlphaCommand::Execute(IPaintRenderObject* pPaint)
{
	pPaint->SetAlpha(m_alpha);
}

void SBuildingBlocks_PaintSetVisibleCommand::Execute(IPaintRenderObject* pPaint)
{
	pPaint->SetHiddenFlag(8, m_visible);
}

void SBuildingBlocks_PaintUpdateRenderInfoCommand::Execute(IPaintRenderObject* pPaint)
{
	pPaint->ResetBBox();
	pPaint->UpdateRenderInfo(&m_clippingData, m_contentSize);
	pPaint->UpdateBBox();
}

void SBuildingBlocks_PaintResetLayoutDataCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call ResetLayoutData even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	Terathon::Slug::SetDefaultLayoutData(pText->m_pLayoutData);
	pText->m_pLayoutData->layoutFlags |= 1u;
	pText->m_pLayoutData->renderFormat = 0x504F4C59;
	pText->m_pLayoutData->layoutFlags |= 0x18u;
	pText->m_scale = Vec2_tpl<float>(1.0f, 1.0f);
	pText->m_dirtySpan = -1.0f;
	pText->m_isMultiline = false;
}

void SBuildingBlocks_PaintUpdateTextCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call UpdateTextContent even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	if (pText->m_str != m_string)
	{
		pText->m_str = m_string;
		pText->m_hasDirectives = false;
		pText->m_maxStringLength = -1;
		pText->m_dirtySpan = -1.0f;
	}
}

void SBuildingBlocks_PaintUpdateTextCommand::WriteToBuffer(SPaintCommandBuffer& buffer) const
{
	buffer.WriteArg(GetType());
	buffer.WriteBuffer(m_string.c_str(), (m_string.length() + 1) * sizeof(wchar_t));
}

void SBuildingBlocks_PaintSetTextMaxStringLengthCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetMaxStringLength even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->m_maxStringLength = m_maxStringLength;
	if (pText->m_hasDirectives)
	{
		size_t openTagPos = pText->m_str.find(L'{', 0);
		pText->m_str.find(L'}', 0);
		while (openTagPos < static_cast<size_t>(pText->m_maxStringLength))
		{
			const size_t closeTagPos = pText->m_str.find(L'}', openTagPos);
			pText->m_maxStringLength += static_cast<int>(closeTagPos - openTagPos + 1);
			openTagPos = pText->m_str.find(L'{', closeTagPos);
		}
	}
}

void SBuildingBlocks_PaintSetTextFontSizeCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetFontSize even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->m_pLayoutData->fontSize = m_fontSize * m_fontStyleScaler * 0.97f;
	pText->m_dirtySpan = -1.0f;
}

void SBuildingBlocks_PaintSetTextColorCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextColor even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	Terathon::Slug::LayoutData* pLayoutData = pText->m_pLayoutData;
	pLayoutData->textColor.color[0].red = Terathon::Color::srgbFloatLinearizationTable[m_textColor.r];
	pLayoutData->textColor.color[0].green = Terathon::Color::srgbFloatLinearizationTable[m_textColor.g];
	pLayoutData->textColor.color[0].blue = Terathon::Color::srgbFloatLinearizationTable[m_textColor.b];
	pLayoutData->textColor.color[0].alpha = static_cast<float>(m_textColor.a) / 255.0f;
	pLayoutData->effectColor.color[0] = pLayoutData->textColor.color[0];
}

void SBuildingBlocks_PaintSetTextLeadingCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextLeading even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->SetTextLeading(m_lineSpacing, m_fontLeadingModifier, m_fontSize);
}

void SBuildingBlocks_PaintSetTextTrackingCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextTracking even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	if (m_fontSize != 0.0f)
	{
		pText->m_pLayoutData->textTracking = m_letterSpacing / pText->m_pLayoutData->fontSize;
		pText->m_pLayoutData->textTracking /= 0.97f;
		pText->m_dirtySpan = -1.0f;
	}
}

void SBuildingBlocks_PaintSetTextKerningCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextKerning even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	if (m_textKerning)
	{
		pText->m_pLayoutData->layoutFlags &= ~0x10u;
	}
	else
	{
		pText->m_pLayoutData->layoutFlags &= ~0x10000u;
		pText->m_pLayoutData->layoutFlags |= 0x10u;
	}
	pText->m_dirtySpan = -1.0f;
}

void SBuildingBlocks_PaintSetTextFormatCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextFormat even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	Terathon::Slug::LayoutData* pLayoutData = pText->m_pLayoutData;
	pLayoutData->effectType = 0x4F544C4E;
	pLayoutData->effectOffset.x = 0.0f;
	pLayoutData->effectOffset.y = 0.0f;
	pLayoutData->effectWeight = 0;
	if (!m_isBold)
	{
		pLayoutData->effectColor.color[0].alpha = 0.0f;
	}

	pLayoutData->textSkew.x = 0.0f;
	pLayoutData->textSkew.y = 1.0f;
	if (m_isItalic)
	{
		pLayoutData->textSkew.x = 0.1f;
		pLayoutData->textSkew.y = 0.99f;
	}

	pLayoutData->underlineFlag = m_isUnderline;

	switch (static_cast<uint32>(m_horizontalAlignment))
	{
	case 1:
		pLayoutData->textAlignment = 0x43454E54;
		pLayoutData->textSpaceCount = 0;
		break;
	case 2:
		pLayoutData->textAlignment = 0x52474854;
		pLayoutData->textSpaceCount = 0;
		break;
	case 3:
		pLayoutData->textAlignment = 0x4C454654;
		pLayoutData->layoutFlags |= 0x1000u;
		pLayoutData->textSpaceCount = 1;
		pLayoutData->textSpaceArray = slugTextSpaceArray;
		break;
	default:
		pLayoutData->textAlignment = 0x4C454654;
		pLayoutData->textSpaceCount = 0;
		break;
	}

	pText->m_dirtySpan = -1.0f;
	pText->m_verticalAlignment = static_cast<int>(m_verticalAlignment);
}

void SBuildingBlocks_PaintSetTextMultilineCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextMultiline even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->m_isMultiline = m_multiline;
	pText->m_dirtySpan = -1.0f;
}

SBuildingBlocks_PaintSetupTextPlaceholdersCommand::SBuildingBlocks_PaintSetupTextPlaceholdersCommand(
	uint32 placeholderBase,
	const std::vector<Vec2_tpl<float>, TempAllocator<Vec2_tpl<float>>>& placeholderSizes)
	: m_placeholderBase(placeholderBase)
{
	m_placeholderSizes.reserve(placeholderSizes.size());
	m_placeholderSizes.insert(m_placeholderSizes.end(), placeholderSizes.begin(), placeholderSizes.end());
}

void SBuildingBlocks_PaintSetupTextPlaceholdersCommand::WriteToBuffer(SPaintCommandBuffer& buffer) const
{
	buffer.WriteArg(GetType());
	buffer.WriteArg(m_placeholderBase);
	buffer.WriteArg(m_placeholderSizes.size());
	for (const Vec2_tpl<float>& size : m_placeholderSizes)
	{
		buffer.WriteArg(size);
	}
}

void SBuildingBlocks_PaintSetupTextPlaceholdersCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SetTextMultiline even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->SetupPlaceholders(m_placeholderBase, m_placeholderSizes);
}

SBuildingBlocks_PaintApplyTextFormatDirectivesCommand::SBuildingBlocks_PaintApplyTextFormatDirectivesCommand(
	const std::vector<SPaintTextFormatDirective, TempAllocator<SPaintTextFormatDirective>>& rFormatDirectiveList)
{
	m_formatDirectiveList.reserve(rFormatDirectiveList.size());
	m_formatDirectiveList.insert(m_formatDirectiveList.end(), rFormatDirectiveList.begin(), rFormatDirectiveList.end());
}

void SBuildingBlocks_PaintApplyTextFormatDirectivesCommand::WriteToBuffer(SPaintCommandBuffer& buffer) const
{
	buffer.WriteArg(GetType());
	buffer.WriteArg(m_formatDirectiveList.size());
	for (const SPaintTextFormatDirective& directive : m_formatDirectiveList)
	{
		buffer.WriteArg(directive.m_sectionStart);
		buffer.WriteArg(directive.m_sectionEnd);
		buffer.WriteBuffer(directive.m_openTag.c_str(), (directive.m_openTag.length() + 1) * sizeof(wchar_t));
	}
}

void SBuildingBlocks_PaintApplyTextFormatDirectivesCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call ApplyFormatDirectives even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->ApplyFormatDirectives(m_formatDirectiveList);
}

void SBuildingBlocks_PaintApplyTextAutoFontSizeCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call ApplyTextAutoFontSize even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->ApplyAutoFontSize(m_contentSize, m_lineSpacing, m_fontLeadingModifier);
}

void SBuildingBlocks_PaintSquishTextToParentCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call SquishTextToParent even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	float scaleX = 1.0f;
	float scaleY = 1.0f;

	if (static_cast<uint32>(m_squashAxis) != 2 && m_nodeSize.x > m_parentSize.x)
	{
		if (m_nodeSize.x > 0.0f)
		{
			scaleX = m_parentSize.x / m_nodeSize.x;
		}
		pText->m_boundingBox.x = m_nodeSize.x;
	}

	if (static_cast<uint32>(m_squashAxis) != 1 && m_nodeSize.y > m_parentSize.y)
	{
		if (m_nodeSize.y > 0.0f)
		{
			scaleY = m_parentSize.y / m_nodeSize.y;
		}
		pText->m_boundingBox.y = m_nodeSize.y;
	}

	pText->m_scale.x = scaleX;
	pText->m_scale.y = scaleY;
}

void SBuildingBlocks_PaintCalculateTextDimensionsCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call CalculateTextDimensions even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	pText->CalculateTextDimensions(m_maxSpan);
}

void SBuildingBlocks_PaintCalculateTextOffsetCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::TEXT,
		"[BuildingBlocks] PaintObject '%s' is about to call CalculateTextOffset even though it's not a text object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintTextRenderObject* pText = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::TEXT)
		? static_cast<SPaintTextRenderObject*>(pPaint)
		: nullptr;

	Terathon::Slug::LayoutData* pLayoutData = pText->m_pLayoutData;
	pText->m_offset.x = m_fullFontSize * m_leftMarginModifier * 1.03f;

	float horizontalAlignFactor = 0.0f;
	float verticalAlignFactor = 0.0f;

	if (pLayoutData->textAlignment == 0x43454E54)
	{
		horizontalAlignFactor = 0.5f;
		if ((pLayoutData->layoutFlags & 2u) != 0)
		{
			pText->m_offset.x += (m_contentSize.x - pLayoutData->clipRight - pLayoutData->clipLeft);
		}
	}
	else if (pLayoutData->textAlignment == 0x52474854)
	{
		pText->m_offset.x += -4.0f;
		horizontalAlignFactor = 1.0f;
		if ((pLayoutData->layoutFlags & 2u) != 0)
		{
			pText->m_offset.x += (m_contentSize.x - pLayoutData->clipRight);
		}
	}

	pText->m_offset.y = m_topMarginModifier * m_fullFontSize * 1.03f;
	if (pText->m_verticalAlignment == 1)
	{
		verticalAlignFactor = 0.5f;
		pText->m_offset.y = 0.0f;
	}
	else if (pText->m_verticalAlignment == 2)
	{
		verticalAlignFactor = 1.0f;
		pText->m_offset.y = -(m_topMarginModifier * m_fullFontSize);
	}

	pText->m_offset.x = m_contentOffset.x;
	pText->m_offset.y = m_contentOffset.y;

	if (!pText->m_isMultiline && pText->m_scale.x == 1.0f)
	{
		pText->m_offset.x += (m_contentSize.x * horizontalAlignFactor - pText->m_boundingBox.x * horizontalAlignFactor);
	}

	pText->m_offset.y += (m_contentSize.y * verticalAlignFactor - pText->m_boundingBox.y * verticalAlignFactor);
}

void SBuildingBlocks_PaintSetImageColorCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::IMAGE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetImageColor even though it's not an image object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintImageRenderObject* pImage = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::IMAGE)
		? static_cast<SPaintImageRenderObject*>(pPaint)
		: nullptr;

	pImage->m_fillColor = m_color;
}

void SBuildingBlocks_PaintSetImageSizeCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::IMAGE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetImageSize even though it's not an image object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintImageRenderObject* pImage = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::IMAGE)
		? static_cast<SPaintImageRenderObject*>(pPaint)
		: nullptr;

	Vec2_tpl<float> pos(0.0f, 0.0f);
	Vec2_tpl<float> size(1.0f, 1.0f);

	switch (static_cast<uint32>(m_scalingMethod))
	{
	case 0:
		size.x = m_contentSize.x;
		size.y = m_contentSize.y;
		break;
	case 1:
	{
		const float contentAspect = m_contentSize.x / m_contentSize.y;
		const float imageAspect = m_imageSize.x / m_imageSize.y;
		const float scale = (contentAspect < imageAspect) ? (m_contentSize.x / m_imageSize.x) : (m_contentSize.y / m_imageSize.y);
		size.x = m_imageSize.x * scale;
		size.y = m_imageSize.y * scale;
		if (m_containPositionX >= 0.0f)
		{
			pos.x = (m_contentSize.x - size.x) * m_containPositionX;
		}
		if (m_containPositionY >= 0.0f)
		{
			pos.y = (m_contentSize.y - size.y) * m_containPositionY;
		}
		break;
	}
	case 2:
		size.x = m_contentSize.x;
		size.y = m_contentSize.y;
		if (m_imageSize.y < m_imageSize.x)
		{
			size.x *= (m_imageSize.x / m_imageSize.y);
		}
		else
		{
			size.y *= (m_imageSize.y / m_imageSize.x);
		}
		break;
	default:
		break;
	}

	pImage->m_quadStart = pos;
	pImage->m_quadSize = size;
}

void SBuildingBlocks_PaintSetImagePositionOffsetCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::IMAGE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetPositionOffset even though it's not an image object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintImageRenderObject* pImage = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::IMAGE)
		? static_cast<SPaintImageRenderObject*>(pPaint)
		: nullptr;

	pImage->m_posOffset = m_offset;
}

void SBuildingBlocks_PaintFlipImageCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::IMAGE,
		"[BuildingBlocks] PaintObject '%s' is about to call FlipImage even though it's not an image object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintImageRenderObject* pImage = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::IMAGE)
		? static_cast<SPaintImageRenderObject*>(pPaint)
		: nullptr;

	pImage->m_flipHorizontal = m_flipHorizontal;
	pImage->m_flipVertical = m_flipVertical;
}

void SBuildingBlocks_PaintSetMovieSizeCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::MOVIE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetSize even though it's not an movie object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintMovieRenderObject* pMovie = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::MOVIE)
		? static_cast<SPaintMovieRenderObject*>(pPaint)
		: nullptr;

	pMovie->m_quadSize.x = static_cast<float>(m_contentSize.x);
	pMovie->m_quadSize.y = static_cast<float>(m_contentSize.y);
	pMovie->m_quadStart = Vec2_tpl<float>(0.0f, 0.0f);
}

void SBuildingBlocks_PaintSetMovieVideoHandleCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::MOVIE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetSize even though it's not an movie object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintMovieRenderObject* pMovie = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::MOVIE)
		? static_cast<SPaintMovieRenderObject*>(pPaint)
		: nullptr;

	pMovie->m_videoHandle.value = 0;
	if (m_videoHandle.value != 0)
	{
		pMovie->m_videoHandle = m_videoHandle;
	}
}

void SBuildingBlocks_PaintSetSVGPictureIndexCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::SVG,
		"[BuildingBlocks] PaintObject '%s' is about to call SetPictureIndex even though it's not an SVG object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintSVGRenderObject* pSVG = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SVG)
		? static_cast<SPaintSVGRenderObject*>(pPaint)
		: nullptr;

	pSVG->m_pictureIndex = m_index;
}

void SBuildingBlocks_PaintSVGColorOverrideCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::SVG,
		"[BuildingBlocks] PaintObject '%s' is about to call EnableColorOverride even though it's not an SVG object. Will likely crash!",
		pPaint->GetName().c_str());

	if (m_override)
	{
		SPaintSVGRenderObject* pSVG = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SVG)
			? static_cast<SPaintSVGRenderObject*>(pPaint)
			: nullptr;
		pSVG->m_colorOverride = m_color;
		pSVG->m_colorOverridden = true;
	}
	else
	{
		SPaintSVGRenderObject* pSVG = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SVG)
			? static_cast<SPaintSVGRenderObject*>(pPaint)
			: nullptr;
		pSVG->m_colorOverridden = false;
	}
}

void SBuildingBlocks_PaintSetSVGMirrorTransformCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::SVG,
		"[BuildingBlocks] PaintObject '%s' is about to call SetMirrorTransform even though it's not an SVG object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintSVGRenderObject* pSVG = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SVG)
		? static_cast<SPaintSVGRenderObject*>(pPaint)
		: nullptr;

	pSVG->m_mirrorVector = m_vec;
}

void SBuildingBlocks_PaintSetSVGViewScaleVectorCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::SVG,
		"[BuildingBlocks] PaintObject '%s' is about to call SetViewScaleVector even though it's not an SVG object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintSVGRenderObject* pSVG = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SVG)
		? static_cast<SPaintSVGRenderObject*>(pPaint)
		: nullptr;

	pSVG->m_viewBoxScaler = m_vec;
}

void SBuildingBlocks_PaintBeginDrawCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE || pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call BeginDraw even though it's not a shape object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintShapeRenderObject* pShape = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SHAPE)
		? static_cast<SPaintShapeRenderObject*>(pPaint)
		: nullptr;

	pShape->BeginDraw();
}

void SBuildingBlocks_PaintMoveToCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE || pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call MoveTo even though it's not a shape object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintShapeRenderObject* pShape = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SHAPE)
		? static_cast<SPaintShapeRenderObject*>(pPaint)
		: nullptr;

	pShape->MoveTo(m_x, m_y, m_newSegment);
}

void SBuildingBlocks_PaintLineToCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE || pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call LineTo even though it's not a shape object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintShapeRenderObject* pShape = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SHAPE)
		? static_cast<SPaintShapeRenderObject*>(pPaint)
		: nullptr;

	pShape->LineTo(m_x, m_y);
}

void SBuildingBlocks_PaintCurveToCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE || pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call CurveTo even though it's not a shape object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintShapeRenderObject* pShape = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SHAPE)
		? static_cast<SPaintShapeRenderObject*>(pPaint)
		: nullptr;

	pShape->CurveTo(m_cx, m_cy, m_ax, m_ay);
}

void SBuildingBlocks_PaintEndDrawCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE || pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call EndDraw even though it's not a shape object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintShapeRenderObject* pShape = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SHAPE)
		? static_cast<SPaintShapeRenderObject*>(pPaint)
		: nullptr;

	pShape->EndDraw(m_clippingData);
}

void SBuildingBlocks_PaintReverseShapeSegmentCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE || pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call ReverseShapeSegment even though it's not a shape object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintShapeRenderObject* pShape = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::SHAPE)
		? static_cast<SPaintShapeRenderObject*>(pPaint)
		: nullptr;

	pShape->ReverseShapeSegment(m_index, m_offset);
}

void SBuildingBlocks_PaintSetFillColorCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call SetFillColor even though it's not a fill object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintFillRenderObject* pFill = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::FILL)
		? static_cast<SPaintFillRenderObject*>(pPaint)
		: nullptr;

	pFill->SetFillColor(m_color);
}

void SBuildingBlocks_PaintSetFillLineGradientCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call SetFillLineGradient even though it's not a fill object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintFillRenderObject* pFill = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::FILL)
		? static_cast<SPaintFillRenderObject*>(pPaint)
		: nullptr;

	pFill->SetFillLineGradient(m_color, m_colorA, m_colorB, m_line);
}

void SBuildingBlocks_PaintSetFillCircleGradientCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::FILL,
		"[BuildingBlocks] PaintObject '%s' is about to call SetFillCircleGradient even though it's not a fill object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintFillRenderObject* pFill = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::FILL)
		? static_cast<SPaintFillRenderObject*>(pPaint)
		: nullptr;

	pFill->SetFillCircleGradient(m_color, m_colorA, m_colorB, m_centre, m_radius);
}

void SBuildingBlocks_PaintSetLineStyleCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetLineStyle even though it's not a stroke object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintStrokeRenderObject* pStroke = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::STROKE)
		? static_cast<SPaintStrokeRenderObject*>(pPaint)
		: nullptr;

	pStroke->SetLineStyle(m_closedPath, m_lineWidth, m_color, m_lineJoins, m_lineCap, m_miterLimit, m_dashArray, m_dashOffset);
}

void SBuildingBlocks_PaintSetStrokeExtentCommand::Execute(IPaintRenderObject* pPaint)
{
	CRY_ASSERT_MESSAGE(
		pPaint->GetType() == EBuildingBlocks_PaintObjectType::Enum::STROKE,
		"[BuildingBlocks] PaintObject '%s' is about to call SetStrokeExtent even though it's not a stroke object. Will likely crash!",
		pPaint->GetName().c_str());

	SPaintStrokeRenderObject* pStroke = pPaint->IsType(EBuildingBlocks_PaintObjectType::Enum::STROKE)
		? static_cast<SPaintStrokeRenderObject*>(pPaint)
		: nullptr;

	pStroke->m_strokeExtent = m_strokeExtent;
}

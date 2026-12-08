#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_TextPaintRenderer.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_TextSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "CIGUI.h"
#include "Defs/BuildingBlocksFontStyles.inl"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include "PaintManager.h"
#include "PaintTextFormatDirective.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/CryPath.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <algorithm>
#include <intrin.h>

void CBuildingBlocks_TextPaintRenderer::PrepareUpdate()
{
	if (!m_imageTags.empty() && static_cast<uint16>(m_imageTags.size()) == m_imageCounter)
	{
		std::vector<Vec2_tpl<float>, TempAllocator<Vec2_tpl<float>>> imageTagSizes;
		imageTagSizes.reserve(m_imageTags.size());

		for (SPaintImageTag& rTag : m_imageTags)
		{
			CPaintManager::ref()->UpdateTextureData(rTag.m_path, rTag.m_texturePtr);
			if (static_cast<size_t>(rTag.m_placeholderIndex) >= imageTagSizes.size())
			{
				if (rTag.m_texturePtr != nullptr)
				{
					imageTagSizes.emplace_back(
						static_cast<float>(rTag.m_texturePtr->GetWidth()),
						static_cast<float>(rTag.m_texturePtr->GetHeight()));
				}
				else
				{
					imageTagSizes.emplace_back(8.0f, 10.0f);
				}
			}
		}

		AddPaintCommand(m_textHandle, SBuildingBlocks_PaintSetupTextPlaceholdersCommand(0xF000u, imageTagSizes));
		AddPaintCommand(m_textHandle, SBuildingBlocks_PaintUpdateRenderInfoCommand(m_rTextNode->m_calculatedSize, m_clippingData));

		float topMarginModifier = 0.0f;
		float leftMarginModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			topMarginModifier = pFontStyle->m_topMarginModifier;
			leftMarginModifier = pFontStyle->m_leftMarginModifier;
		}

		AddPaintCommand(
			m_textHandle,
			SBuildingBlocks_PaintCalculateTextOffsetCommand(
				m_rTextNode->m_calculatedSize,
				m_rTextNode->m_contentBoxOffset,
				m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize),
				leftMarginModifier,
				topMarginModifier));

		m_rPaintService->FlushPaintCommands();
		UpdateImageTags(true);
		_InterlockedIncrement16(reinterpret_cast<volatile short*>(&m_imageCounter));
		m_rSceneNode->ClearProcessPreparePhase(2);
	}
}

int CBuildingBlocks_TextPaintRenderer::ProcessImgTag(const CryStackStringT<wchar_t, 512>& imgTag, int charOffset)
{
	const size_t foundSrc = imgTag.find(L"src='");
	const size_t srcStart = foundSrc != CryStackStringT<wchar_t, 512>::npos ? (foundSrc + 5) : 4;
	if (srcStart > imgTag.length())
	{
		return -1;
	}

	const size_t srcEnd = imgTag.find(L"'", srcStart);
	if (srcEnd > imgTag.length() && srcEnd > srcStart)
	{
		return -1;
	}

	CryStackStringT<char, 512> imagePath;
	imagePath.Format("UI\\ButtonLibrary\\%S", imgTag.substr(srcStart, srcEnd - srcStart).c_str());
	PathUtil::RemoveExtension(imagePath);
	imagePath.append(".dds");
	imagePath = BuildingBlocksImageHelper::MakeValidImagePath(imagePath.c_str());

	if (imagePath.empty())
	{
		return -1;
	}

	int placeholderIndex = -1;
	for (size_t i = 0; i < m_imageTags.size(); ++i)
	{
		if (m_imageTags[i].m_path == imagePath.c_str())
		{
			if (m_imageTags[i].m_characterOffset == charOffset)
			{
				return static_cast<int>(i);
			}
			placeholderIndex = static_cast<int>(i);
			break;
		}
	}

	if (placeholderIndex == -1 || static_cast<size_t>(placeholderIndex) > m_imageTags.size())
	{
		placeholderIndex = static_cast<int>(m_imageTags.size());
	}

	m_imageTags.emplace_back(imagePath.c_str(), charOffset, placeholderIndex, m_imageCounter);
	m_rTextNode->RequestProcessPreparePhase(8);
	m_rTextNode->EnableUpdatePhase(Prepare);
	return placeholderIndex;
}

void CBuildingBlocks_TextPaintRenderer::UpdateImageTags(bool forceUpdate)
{
	for (size_t i = 0; i < m_imageTags.size(); ++i)
	{
		const SPaintImageTag& rTag = m_imageTags[i];
		Vec2_tpl<float> imagePos(0.0f, 0.0f);
		Vec2_tpl<float> imageSize(
			static_cast<float>(rTag.m_texturePtr->GetWidth()),
			static_cast<float>(rTag.m_texturePtr->GetHeight()));

		m_rPaintService->GetPaintTextPlaceholderInfo(
			m_textHandle,
			static_cast<unsigned int>(i),
			static_cast<unsigned int>(rTag.m_placeholderIndex),
			imagePos,
			imageSize);

		ColorB color = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
		if (m_rTextNode->m_isStringSplit)
		{
			for (const STextSectionFormatting& rSection : m_rTextNode->m_sectionFormatting)
			{
				if (rTag.m_characterOffset >= rSection.m_sectionStart && rTag.m_characterOffset <= rSection.m_sectionEnd)
				{
					if (const SBuildingBlocks_StyleDef* const pStyleDef = m_rSceneNode->GetEnvironment()->GetStyleDef())
					{
						const size_t emphasisIdx = static_cast<size_t>(rSection.m_sectionEmphasis);
						if (emphasisIdx < pStyleDef->m_textFieldModifiers.size())
						{
							for (const DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>& rMod : pStyleDef->m_textFieldModifiers[emphasisIdx].m_textEmphasis)
							{
								if (const SBuildingBlocks_TextFormatModifierBaseDef* const pMod = rMod.GetPtr())
								{
									if (const SBuildingBlocks_ColorSolidDef* const pColor = pMod->GetColor())
									{
										color = pColor->m_color.GetLinearB();
										break;
									}
								}
							}
						}
					}
					break;
				}
			}
		}

		if (forceUpdate || m_rSceneNode->IsDirty(4uLL))
		{
			SetTransformCommand(rTag.m_handle);
		}

		if (forceUpdate || m_rSceneNode->IsDirty(1uLL))
		{
			AddPaintCommand(rTag.m_handle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
		}

		if (forceUpdate || m_rSceneNode->IsDirty(0x3C5uLL))
		{
			bool visible = true;
			if (m_rTextNode->m_typingEnabled)
			{
				const int maxStringLength = m_rPaintService->GetPaintTextMaxStringLength(m_textHandle);
				visible = (rTag.m_characterOffset < maxStringLength) && ShouldRedraw();
			}
			AddPaintCommand(rTag.m_handle, SBuildingBlocks_PaintSetVisibleCommand(visible));
		}

		if (forceUpdate || m_rSceneNode->IsDirty(0x3C0uLL))
		{
			AddPaintCommand(rTag.m_handle, SBuildingBlocks_PaintSetImageColorCommand(BuildingBlocks_GammaToLinear(color)));

			const float textureWidth = static_cast<float>(rTag.m_texturePtr->GetWidth());
			const float textureHeight = static_cast<float>(rTag.m_texturePtr->GetHeight());
			AddPaintCommand(
				rTag.m_handle,
				SBuildingBlocks_PaintSetImageSizeCommand(
					Vec3_tpl<float>(imageSize.x, imageSize.y, 0.0f),
					Vec3_tpl<float>(textureWidth, textureHeight, 0.0f),
					static_cast<EBuildingBlocks_ImageScalingMethod::Enum>(1),
					0.0f,
					0.0f));

			AddPaintCommand(rTag.m_handle, SBuildingBlocks_PaintSetImagePositionOffsetCommand(imagePos));
			AddPaintCommand(
				rTag.m_handle,
				SBuildingBlocks_PaintUpdateRenderInfoCommand(Vec3_tpl<float>(0.0f, 0.0f, 0.0f), m_clippingData));
		}
	}
}

void CBuildingBlocks_TextPaintRenderer::ClearImageTags()
{
	IAssetManager* const pAssetManager = g_pCIGUI->GetAssetManager();
	for (SPaintImageTag& rTag : m_imageTags)
	{
		pAssetManager->RemoveTextureEntry(rTag.m_path.c_str(), &rTag);
		m_rPaintService->DestroyObject(rTag.m_handle);
	}

	for (SPaintImageTag& rTag : m_imageTags)
	{
		rTag.OnLoadedTexture(nullptr);
	}
	m_imageTags.clear();
	m_imageCounter = 0;
}

void CBuildingBlocks_TextPaintRenderer::SetMaxTextLength(int newLength)
{
	AddPaintCommand(m_textHandle, SBuildingBlocks_PaintSetTextMaxStringLengthCommand(newLength));
	m_rTextNode->SetDirty(0x40uLL, true);
}

void CBuildingBlocks_TextPaintRenderer::UpdateLayoutFormat(bool forceUpdate)
{
	if (!forceUpdate && (m_rSceneNode->m_processPrepareFlags & 0x1F00) == 0)
	{
		return;
	}

	const char* const currentPaintFilename = m_rPaintService->GetPaintFilename(m_textHandle);
	if (m_rTextNode->m_fontPaintFile.compare(currentPaintFilename) != 0)
	{
		OnDeactivate();
		OnActivate();
		return;
	}

	const float fontSize = m_rTextNode->GetField(EBuildingBlocksNumberField::FontSize);
	AddPaintCommand(m_textHandle, SBuildingBlocks_PaintResetLayoutDataCommand());

	float scaleModifier = 1.0f;
	float leadingModifier = 0.0f;
	if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
	{
		scaleModifier = pFontStyle->m_scaleModifier;
		leadingModifier = pFontStyle->m_leadingModifier;
	}

	AddPaintCommand(m_textHandle, SBuildingBlocks_PaintSetTextFontSizeCommand(fontSize, scaleModifier));
	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintSetTextLeadingCommand(
			m_rTextNode->GetField(EBuildingBlocksNumberField::LineSpacing),
			leadingModifier,
			fontSize));
	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintSetTextTrackingCommand(
			m_rTextNode->GetField(EBuildingBlocksNumberField::LetterSpacing),
			fontSize));
	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintSetTextColorCommand(m_rTextNode->GetField(EBuildingBlocksColorField::FillColor)));
	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintSetTextKerningCommand(m_rTextNode->GetField(EBuildingBlocksBooleanField::TextKerning)));
	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintSetTextFormatCommand(
			m_rTextNode->GetField(EBuildingBlocksBooleanField::TextBold),
			m_rTextNode->GetField(EBuildingBlocksBooleanField::TextItalic),
			m_rTextNode->GetField(EBuildingBlocksBooleanField::TextUnderline),
			m_rTextNode->GetHorizontalAlignmentAsEnum(),
			m_rTextNode->GetVerticalAlignmentAsEnum()));
	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintSetTextMultilineCommand(m_rTextNode->GetField(EBuildingBlocksBooleanField::WordWrap)));

	m_rSceneNode->ClearProcessPreparePhase(0x1F00);
}

void CBuildingBlocks_TextPaintRenderer::UpdateTextContent(const CLocString& rLocString)
{
	CLocString valueCpy(rLocString);
	std::vector<SPaintTextFormatDirective, TempAllocator<SPaintTextFormatDirective>> tmpFormatList;

	const EBuildingBlocks_CaseModifierType::Enum caseModifier = m_rTextNode->GetCaseModifierAsEnum();
	if (caseModifier != EBuildingBlocks_CaseModifierType::None || m_rTextNode->m_isStringSplit)
	{
		Bindings_ApplyCaseModifier(valueCpy, caseModifier, 0u, valueCpy.length());

		if (const SBuildingBlocks_StyleDef* const pStyleDef = m_rTextNode->GetEnvironment()->GetStyleDef())
		{
			tmpFormatList.reserve(m_rTextNode->m_sectionFormatting.size());

			for (const STextSectionFormatting& rSection : m_rTextNode->m_sectionFormatting)
			{
				const size_t emphasisIdx = static_cast<size_t>(rSection.m_sectionEmphasis);
				if (emphasisIdx < pStyleDef->m_textFieldModifiers.size())
				{
					SPaintTextFormatDirective& rDirective = tmpFormatList.emplace_back();
					rDirective.m_sectionStart = static_cast<uint32>(rSection.m_sectionStart);
					rDirective.m_sectionEnd = static_cast<uint32>(rSection.m_sectionEnd);

					for (const DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>& rMod : pStyleDef->m_textFieldModifiers[emphasisIdx].m_textEmphasis)
					{
						if (const SBuildingBlocks_TextFormatModifierBaseDef* const pMod = rMod.GetPtr())
						{
							const EBuildingBlocks_CaseModifierType::Enum sectionCaseModifier = pMod->GetCaseModifier();
							if (sectionCaseModifier != EBuildingBlocks_CaseModifierType::None)
							{
								const int length = std::max(0, rSection.m_sectionEnd - rSection.m_sectionStart);
								Bindings_ApplyCaseModifier(
									valueCpy,
									sectionCaseModifier,
									static_cast<size_t>(rSection.m_sectionStart),
									static_cast<size_t>(length));
							}
							else
							{
								pMod->ApplyFormatting(&rDirective);
							}
						}
					}
				}
			}
		}
	}

	if (valueCpy.empty())
	{
		OnDeactivate();
	}

	AddPaintCommand(
		m_textHandle,
		SBuildingBlocks_PaintUpdateTextCommand(CryStringT<wchar_t>(valueCpy.c_str(), valueCpy.length())));

	if (!tmpFormatList.empty())
	{
		AddPaintCommand(m_textHandle, SBuildingBlocks_PaintApplyTextFormatDirectivesCommand(tmpFormatList));
	}

	if (m_rTextNode->GetField(EBuildingBlocksBooleanField::AutoFontSize)
		&& m_rTextNode->GetWidthBehaviorAsEnum() != 5
		&& m_rTextNode->GetHeightBehaviorAsEnum() != 5)
	{
		AddPaintCommand(
			m_textHandle,
			SBuildingBlocks_PaintApplyTextAutoFontSizeCommand(
				m_rTextNode->m_calculatedSize,
				m_rTextNode->GetField(EBuildingBlocksNumberField::LineSpacing),
				m_rTextNode->GetFontStyleLeadingModifier()));
	}

	m_rPaintService->FlushPaintCommands();
	m_rTextNode->SetDirty(0x40uLL, true);
}

void CBuildingBlocks_TextPaintRenderer::UpdateRenderInfo()
{
	if (m_imageTags.empty())
	{
		AddPaintCommand(m_textHandle, SBuildingBlocks_PaintUpdateRenderInfoCommand(m_rTextNode->m_contentSize, m_clippingData));

		float topMarginModifier = 0.0f;
		float leftMarginModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			topMarginModifier = pFontStyle->m_topMarginModifier;
			leftMarginModifier = pFontStyle->m_leftMarginModifier;
		}

		AddPaintCommand(
			m_textHandle,
			SBuildingBlocks_PaintCalculateTextOffsetCommand(
				m_rTextNode->m_contentSize,
				m_rTextNode->m_contentBoxOffset,
				m_rTextNode->GetField(EBuildingBlocksNumberField::FontSize),
				leftMarginModifier,
				topMarginModifier));
	}
	else if (m_imageCounter > static_cast<uint16>(m_imageTags.size()))
	{
		m_imageCounter = static_cast<uint16>(m_imageTags.size());
		m_rSceneNode->RequestProcessPreparePhase(2);
		m_rSceneNode->EnableUpdatePhase(Prepare);
	}
}

void CBuildingBlocks_TextPaintRenderer::OnActivate()
{
	CBuildingBlocks_BasePaintRenderer::OnActivate();

	if (!m_rPaintService->IsHandleValid(m_textHandle))
	{
		CryStackStringT<char, 512> name(GetBaseObjectName().c_str());
		name.append("_Text");

		const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
		if (m_pPreviewScene == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
		}

		const SPaintObjectCreationParams params(
			name.c_str(),
			&m_objectOrderKey,
			m_pPreviewScene,
			m_sortValue,
			sortViaPivot,
			false,
			0,
			0);
		m_rPaintService->CreateTextObject(m_textHandle, params, m_rTextNode->m_fontPaintFile.c_str());
		SetObjectDirty();
		UpdateLayoutFormat(true);

		if (!m_textHandle.IsValid())
		{
			cigHandleCodeAssertStaticMessage(
				"m_textHandle.IsValid();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextPaintRenderer.cpp:465;[BuildingBlocks] no valid Paint text object in CBuildingBlocks_TextPaintRenderer");
		}
	}
}

void CBuildingBlocks_TextPaintRenderer::OnDeactivate()
{
	CBuildingBlocks_BasePaintRenderer::OnDeactivate();
	ClearImageTags();
	m_rPaintService->DestroyObject(m_textHandle);
}

void CBuildingBlocks_TextPaintRenderer::OnUpdate()
{
	CBuildingBlocks_BasePaintRenderer::OnUpdate();

	if (m_rPaintService->IsHandleValid(m_textHandle))
	{
		const EBuildingBlocks_Axis::Enum squashAxis = m_rTextNode->GetSquashAxisAsEnum();
		if (squashAxis != EBuildingBlocks_Axis::None)
		{
			if (const CBuildingBlocks_SceneNode* const pParent = m_rTextNode->m_parentNode)
			{
				AddPaintCommand(
					m_textHandle,
					SBuildingBlocks_PaintSquishTextToParentCommand(
						pParent->m_calculatedSize,
						squashAxis,
						m_rTextNode->m_calculatedSize));
			}
		}
		else
		{
			if (m_rTextNode->GetWidthBehaviorAsEnum() != 5
				&& m_rTextNode->GetHeightBehaviorAsEnum() != 5
				&& !m_rTextNode->GetField(EBuildingBlocksBooleanField::AutoFontSize))
			{
				const float maxSpan = m_rTextNode->GetField(EBuildingBlocksBooleanField::WordWrap)
					? m_rTextNode->m_calculatedSize.x
					: 10000.0f;
				AddPaintCommand(m_textHandle, SBuildingBlocks_PaintCalculateTextDimensionsCommand(maxSpan));
			}
		}

		if (m_rSceneNode->IsDirty(4uLL))
		{
			SetTransformCommand(m_textHandle);
		}

		if (m_rSceneNode->IsDirty(1uLL))
		{
			AddPaintCommand(m_textHandle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
		}

		if (m_rSceneNode->IsDirty(5uLL))
		{
			AddPaintCommand(m_textHandle, SBuildingBlocks_PaintSetVisibleCommand(ShouldRedraw()));
		}

		if (static_cast<size_t>(m_imageCounter) > m_imageTags.size())
		{
			UpdateImageTags(false);
		}

		if ((m_rTextNode->m_processPrepareFlags & 8) != 0)
		{
			CreateImagesFromTags();
			m_rTextNode->ClearProcessPreparePhase(8);
		}
	}
}

void CBuildingBlocks_TextPaintRenderer::CreateImagesFromTags()
{
	for (SPaintImageTag& rTag : m_imageTags)
	{
		if (!m_rPaintService->IsHandleValid(rTag.m_handle))
		{
			CryStackStringT<char, 512> name(GetBaseObjectName().c_str());
			name.append("_Text_Tag:");
			name.append(PathUtil::GetFileName(rTag.m_path).c_str());

			const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
			if (m_pPreviewScene == nullptr)
			{
				cigHandleCodeAssertStaticMessage(
					"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
			}

			const SPaintObjectCreationParams params(
				name.c_str(),
				&m_objectOrderKey,
				m_pPreviewScene,
				m_sortValue,
				sortViaPivot,
				false,
				0,
				0);
			m_rPaintService->CreateImageObject(rTag.m_handle, params, rTag.m_path.c_str());
		}
	}
}

void CBuildingBlocks_TextPaintRenderer::SPaintImageTag::OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr)
{
	m_texturePtr = texturePtr;
	_InterlockedIncrement16(reinterpret_cast<volatile short*>(&m_imageCounter));
}

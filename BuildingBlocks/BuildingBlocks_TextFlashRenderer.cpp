#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_TextFlashRenderer.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneOrderingProfile.h"
#include "BuildingBlocks/BuildingBlocks_TextSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksFontStyles.inl"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/CryPath.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>

void CBuildingBlocks_TextFlashRenderer::OnSetFlashObject(IFlashVariableObject* pVarObject)
{
	if (pVarObject != nullptr)
	{
		const Vec4 borders = m_rSceneNode->GetBorderWidths();
		const SBuildingBlocks_BoxData padding = m_rSceneNode->GetPaddingValues();

		SFlashVarValue depth(0);
		pVarObject->Invoke("getNextHighestDepth", nullptr, 0u, &depth);

		const SFlashVarValue createArgs[6] =
		{
			SFlashVarValue("val"),
			SFlashVarValue(static_cast<uint32>(depth.GetAsInt())),
			SFlashVarValue(borders.w + padding.m_left),
			SFlashVarValue(borders.x + padding.m_top),
			SFlashVarValue(m_rSceneNode->m_contentSize.x),
			SFlashVarValue(m_rSceneNode->m_contentSize.y)
		};
		pVarObject->Invoke("createTextField", createArgs, 6u, nullptr);

		m_textFieldObjPtr = pVarObject->GetMember("val").GetObject();
		m_formatVarObjPtr = m_rFlashService->GetFlashPlayer()->CreateObject("TextFormat", nullptr, 0u);
		UpdateEditable();
	}
}

void CBuildingBlocks_TextFlashRenderer::SetTextfieldSize(const Vec3_tpl<float>& sz)
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		float leadingModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			leadingModifier = pFontStyle->m_leadingModifier;
		}

		float leftMarginModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			leftMarginModifier = pFontStyle->m_leftMarginModifier;
		}

		const float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
		pTextField->SetMember("_width", SFlashVarValue(fontSize * leftMarginModifier + sz.x));

		float topMarginModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			topMarginModifier = pFontStyle->m_topMarginModifier;
		}

		const float fontSizeForHeight = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
		const float height = std::max(1.0f, leadingModifier + 1.0f) * sz.y + (fontSizeForHeight * topMarginModifier);
		pTextField->SetMember("_height", SFlashVarValue(height));
	}
}

void CBuildingBlocks_TextFlashRenderer::SetTextfieldPos(const Vec3_tpl<float>& pos)
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		pTextField->SetMember("_x", SFlashVarValue(pos.x));

		float topMarginModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			topMarginModifier = pFontStyle->m_topMarginModifier;
		}

		const float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
		pTextField->SetMember("_y", SFlashVarValue(fontSize * topMarginModifier + pos.y));
	}
}

void CBuildingBlocks_TextFlashRenderer::SetCaretIndex(int index)
{
	const SFlashVarValue caretPos(index);
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		pTextField->SetMember("caretIndex", caretPos);
	}
}

void CBuildingBlocks_TextFlashRenderer::UpdateEditable()
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::Editable))
		{
			pTextField->SetMember("type", SFlashVarValue("input"));
			pTextField->SetForceEditorKit(true);
		}
		else
		{
			pTextField->SetMember("type", SFlashVarValue("dynamic"));
			pTextField->SetForceEditorKit(false);
		}
	}
}

void CBuildingBlocks_TextFlashRenderer::CreateImagesFromTags()
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		pTextField->SetContainsEmbeddedImages(true);
		if (m_rTextNode->m_typingEnabled)
		{
			SetTextContent(m_rTextNode->m_processedLocString);
		}

		SFlashVarValue charBoundary;
		SFlashVarValue lineHeight;
		const SFlashVarValue charArg(0);
		pTextField->Invoke("getExactCharBoundaries", &charArg, 1u, &charBoundary);

		if (charBoundary.GetType() == SFlashVarValue::eObject)
		{
			if (charBoundary.GetObject()->GetMember("height", lineHeight))
			{
				const float height = lineHeight.GetAsFloat();
				m_fImageWidth = height * m_rTextNode->m_imageSizePercent;
				m_fImageHeight = (height + m_fImageWidth) * 0.5f;
			}
		}

		if (m_flashObject != nullptr)
		{
			int subImageIndex = 0;
			for (SImageTag& rTag : m_imageTags)
			{
				if (rTag.m_flashObject == nullptr)
				{
					rTag.m_imageWidth = m_fImageWidth;
					rTag.m_imageHeight = m_fImageHeight;
					rTag.m_color = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);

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
													rTag.m_color = pColor->m_color.GetLinearB();
													break;
												}
											}
										}
									}
								}
								break;
							}
						}

						const SFlashVarValue tagCharArg(rTag.m_characterOffset);
						pTextField->Invoke("getExactCharBoundaries", &tagCharArg, 1u, &charBoundary);
						if (charBoundary.GetType() == SFlashVarValue::eObject)
						{
							if (charBoundary.GetObject()->GetMember("height", lineHeight))
							{
								const float tagLineHeight = lineHeight.GetAsFloat();
								rTag.m_imageWidth = tagLineHeight * m_rTextNode->m_imageSizePercent;
								rTag.m_imageHeight = (tagLineHeight + rTag.m_imageWidth) * 0.5f;
							}
						}
					}

					const std::shared_ptr<IFlashVariableObject> imageParamsObj = m_rFlashService->GetFlashPlayer()->CreateObject(
						"bhvr.widgets.BuildingBlocks.ImageWidget",
						nullptr,
						0u);
					if (imageParamsObj != nullptr)
					{
						CryStackStringT<char, 512> subImageName;
						subImageName.Format("subImage_%i", subImageIndex);
						++subImageIndex;

						imageParamsObj->SetMember("name", SFlashVarValue(subImageName.c_str()));
						imageParamsObj->SetMember("width", SFlashVarValue(rTag.m_imageWidth));
						imageParamsObj->SetMember("height", SFlashVarValue(rTag.m_imageWidth));
						imageParamsObj->SetMember("layer", SFlashVarValue(m_rSceneNode->m_rDef->m_layer));
						imageParamsObj->SetMember("alpha", SFlashVarValue(m_rSceneNode->GetAlpha() * 100.0f));
						imageParamsObj->SetMember("imagePath", SFlashVarValue(rTag.m_path.c_str()));

						SFlashVarValue resultObj;
						SFlashVarValue parentObjValue(std::shared_ptr<IFlashVariableObject>(m_flashObject->Clone()));
						const SBuildingBlocks_SceneOrderingProfileKey orderingKey(0, m_imageflashObjCounter++);
						m_rFlashService->CreateObject(
							imageParamsObj,
							static_cast<uint32>(m_rSceneNode->GetRTTOID()),
							&parentObjValue,
							orderingKey,
							&resultObj);

						if (resultObj.GetType() == SFlashVarValue::eObject)
						{
							rTag.m_flashObject = resultObj.GetObject();
							if (rTag.m_flashObject != nullptr)
							{
								const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
								const SFlashCxform cxform(ColorF(fillColor), ColorF(0.0f, 0.0f, 0.0f, 0.0f));
								rTag.m_flashObject->SetColorTransform(cxform);
							}
						}
					}
				}
			}
		}
	}

	m_createImageTags = false;
	m_rSceneNode->SetDirty(0x400000uLL, true);

	if (m_rTextNode->m_typingEnabled)
	{
		SetTextContent(m_rTextNode->m_cachedDisplayString);
	}
	m_rTextNode->RecalculateSize();
}

void CBuildingBlocks_TextFlashRenderer::UpdateImageTags()
{
	if (m_imageTags.empty())
	{
		return;
	}

	IFlashVariableObject* const pTextField = m_textFieldObjPtr.get();
	if (pTextField == nullptr)
	{
		return;
	}

	bool hasLines = true;
	float verticalOffset = 0.0f;

	if (m_rSceneNode->GetHeightBehaviorAsEnum() != 5 || m_rTextNode->m_typingEnabled)
	{
		const EBuildingBlocks_VerticalTextAlignment::Enum verticalAlign = m_rTextNode->GetVerticalAlignmentAsEnum();
		if (verticalAlign != EBuildingBlocks_VerticalTextAlignment::Top)
		{
			SFlashVarValue numLines;
			if (pTextField->GetMember("numLines", numLines))
			{
				int numLinesInt = numLines.GetAsInt();
				if (numLinesInt > 0)
				{
					SFlashVarValue lineHeight;
					SFlashVarValue lineWidth;
					SFlashVarValue lineMetrics;

					const Vec4 borders = m_rSceneNode->GetBorderWidths();
					float availableHeight = m_rSceneNode->m_calculatedSize.y - 4.0f - borders.x - borders.z;

					const SFlashVarValue lastLineArg(numLinesInt - 1);
					pTextField->Invoke("getLineMetrics", &lastLineArg, 1u, &lineMetrics);
					if (lineMetrics.GetObject()->GetMember("width", lineWidth))
					{
						if (lineWidth.GetAsFloat() == 0.0f)
						{
							--numLinesInt;
						}
					}

					hasLines = numLinesInt >= 1;

					if (m_rTextNode->m_isStringSplit && numLinesInt > 1)
					{
						for (int i = 0; i < numLinesInt; ++i)
						{
							const SFlashVarValue lineIdxArg(i);
							pTextField->Invoke("getLineMetrics", &lineIdxArg, 1u, &lineMetrics);
							if (lineMetrics.GetObject()->GetMember("height", lineHeight))
							{
								availableHeight -= lineHeight.GetAsFloat();
							}
						}
					}
					else
					{
						const SFlashVarValue firstLineArg(0);
						pTextField->Invoke("getLineMetrics", &firstLineArg, 1u, &lineMetrics);
						if (lineMetrics.GetObject()->GetMember("height", lineHeight))
						{
							const float leadingMod = m_rTextNode->GetFontStyleLeadingModifier();
							const float metricHeight = lineHeight.GetAsFloat();
							const float scaleMod = m_rTextNode->GetFontStyleScaleModifier();
							availableHeight -= scaleMod * (leadingMod + metricHeight) * static_cast<float>(numLinesInt);
						}
					}

					if (verticalAlign == EBuildingBlocks_VerticalTextAlignment::Center)
					{
						availableHeight *= 0.5f;
					}

					verticalOffset = std::max(0.0f, availableHeight);
				}
			}
		}
	}

	SFlashVarValue boundary;
	SFlashVarValue left;
	SFlashVarValue right;
	SFlashVarValue bottom;
	SFlashVarValue lineHeight;

	for (SImageTag& rTag : m_imageTags)
	{
		const std::shared_ptr<IFlashVariableObject> tagObjPtr = rTag.m_flashObject;
		if (tagObjPtr != nullptr)
		{
			float posX = 0.0f;
			float posY = 0.0f;

			if (m_rTextNode->m_typingEnabled || !rTag.m_isVisible)
			{
				if (rTag.m_characterOffset < m_currentVisibleTextLength)
				{
					if (!rTag.m_isVisible)
					{
						tagObjPtr->SetMember("_visible", SFlashVarValue(true));
						rTag.m_isVisible = true;
					}
				}
				else
				{
					tagObjPtr->SetMember("_visible", SFlashVarValue(false));
					rTag.m_isVisible = false;
				}
			}

			const SFlashVarValue charArg(rTag.m_characterOffset);
			pTextField->Invoke("getExactCharBoundaries", &charArg, 1u, &boundary);
			if (boundary.GetType() == SFlashVarValue::eNull)
			{
				continue;
			}

			if (boundary.GetObject()->GetMember("left", left) && boundary.GetObject()->GetMember("right", right))
			{
				posX = (left.GetAsFloat() + right.GetAsFloat()) * 0.5f;
				if (!hasLines)
				{
					const float charWidth = right.GetAsFloat() - left.GetAsFloat();
					posX -= static_cast<float>(m_rTextNode->m_numImageReplacementSpaces) * charWidth;
				}
			}

			if (lineHeight.IsUndefined() && boundary.GetObject()->GetMember("height", lineHeight))
			{
				const float heightVal = lineHeight.GetAsFloat();
				const float computedWidth = heightVal * m_rTextNode->m_imageSizePercent;
				const float computedHeight = (heightVal + computedWidth) * 0.5f;
				if (computedWidth != m_fImageWidth)
				{
					m_fImageWidth = computedWidth;
				}
				if (computedHeight != m_fImageHeight)
				{
					m_fImageHeight = computedHeight;
				}
			}

			if (rTag.m_imageWidth != m_fImageWidth || rTag.m_imageHeight != m_fImageHeight)
			{
				rTag.m_imageWidth = m_fImageWidth;
				rTag.m_imageHeight = m_fImageHeight;
				const SFlashVarValue resizeArgs[5] =
				{
					SFlashVarValue(rTag.m_imageWidth),
					SFlashVarValue(rTag.m_imageHeight),
					SFlashVarValue(0),
					SFlashVarValue(0),
					SFlashVarValue(0)
				};
				tagObjPtr->Invoke("Engine_ResizeTexture_Flash", resizeArgs, 5u, nullptr);
			}

			if (boundary.GetObject()->GetMember("bottom", bottom))
			{
				posY = bottom.GetAsFloat() - rTag.m_imageHeight;
			}

			bool insertedNewline = false;
			if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::WordWrap))
			{
				++m_imageTagRecursionCount;
				if (m_imageTagRecursionCount >= 5)
				{
					--m_imageTagRecursionCount;
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_WARNING,
						"[BuildingBlocks] '%s' : Widget '%s' recursively adding too many new line characters! Images will render outside the bounds",
						"CBuildingBlocks_TextFlashRenderer::UpdateImageTags",
						m_rSceneNode->m_rDef->m_name.c_str());
				}
				else if (posX + rTag.m_imageWidth > m_rSceneNode->m_calculatedSize.x)
				{
					insertedNewline = true;
					if (m_rTextNode->m_typingEnabled)
					{
						tagObjPtr->SetMember("_visible", SFlashVarValue(false));
						rTag.m_isVisible = false;
					}

					CryStackStringT<wchar_t, 512> updatedStr(m_rTextNode->m_processedLocString.c_str());
					if (m_rTextNode->m_typingEnabled)
					{
						if (m_currentVisibleTextLength < rTag.m_characterOffset + m_rTextNode->m_numImageReplacementSpaces
							&& static_cast<size_t>(m_currentVisibleTextLength) < updatedStr.length())
						{
							--m_imageTagRecursionCount;
							continue;
						}
					}

					const size_t insertPos = std::min(static_cast<size_t>(rTag.m_characterOffset), updatedStr.length());
					updatedStr.insert(insertPos, 1u, L'\n');

					m_rTextNode->m_processedLocString = CLocString::CreateFormatted(L"%S", updatedStr.c_str());
					if (m_rTextNode->m_typingEnabled)
					{
						const CryStackStringT<wchar_t, 512> truncatedStr = updatedStr.substr(0, static_cast<size_t>(m_currentVisibleTextLength));
						SetTextContent(CLocString::CreateFormatted(L"%S", truncatedStr.c_str()));
					}
					else
					{
						SetTextContent(CLocString::CreateFormatted(L"%S", updatedStr.c_str()));
					}

					if (m_rTextNode->m_isStringSplit)
					{
						for (STextSectionFormatting& rSection : m_rTextNode->m_sectionFormatting)
						{
							if (rTag.m_characterOffset < rSection.m_sectionStart)
							{
								++rSection.m_sectionStart;
								++rSection.m_sectionEnd;
							}
							else if (rTag.m_characterOffset < rSection.m_sectionEnd)
							{
								++rSection.m_sectionEnd;
							}
						}
					}

					for (SImageTag& rOtherTag : m_imageTags)
					{
						if (rOtherTag.m_characterOffset >= rTag.m_characterOffset)
						{
							++rOtherTag.m_characterOffset;
						}
					}

					m_rTextNode->RecalculateSize();
					--m_imageTagRecursionCount;
				}
				else
				{
					--m_imageTagRecursionCount;
				}
			}

			if (!insertedNewline)
			{
				tagObjPtr->SetMember("_x", SFlashVarValue(posX));
				tagObjPtr->SetMember("_y", SFlashVarValue(posY + verticalOffset));
				const SFlashCxform cxform(ColorF(rTag.m_color), ColorF(0.0f, 0.0f, 0.0f));
				tagObjPtr->SetColorTransform(cxform);
			}
		}
	}
}

void CBuildingBlocks_TextFlashRenderer::ProcessImgTag(const CryStackStringT<wchar_t, 512>& imgTag, int charOffset)
{
	const size_t foundSrc = imgTag.find(L"src='");
	const size_t srcStart = foundSrc != CryStackStringT<wchar_t, 512>::npos ? (foundSrc + 5) : 4;
	if (srcStart <= imgTag.length())
	{
		const size_t srcEnd = imgTag.find(L"'", srcStart);
		if (srcEnd <= imgTag.length() || srcEnd <= srcStart)
		{
			CryStackStringT<char, 512> imagePath;
			imagePath.Format("UI\\ButtonLibrary\\%S", imgTag.substr(srcStart, srcEnd - srcStart).c_str());
			PathUtil::RemoveExtension(imagePath);
			imagePath.append(".dds");
			imagePath = BuildingBlocksImageHelper::MakeValidImagePath(imagePath.c_str());

			bool alreadyExists = false;
			for (const SImageTag& rExisting : m_imageTags)
			{
				if (rExisting.m_characterOffset == charOffset && strcmp(rExisting.m_path.c_str(), imagePath.c_str()) == 0)
				{
					alreadyExists = true;
					break;
				}
			}

			if (!alreadyExists)
			{
				SImageTag newTag;
				newTag.m_path = imagePath.c_str();
				newTag.m_characterOffset = charOffset;
				m_imageTags.push_back(std::move(newTag));
				m_rSceneNode->RequestProcessPreparePhase(8);
				m_rSceneNode->EnableUpdatePhase(Prepare);
			}
		}
	}
}

void CBuildingBlocks_TextFlashRenderer::PrepareUpdate()
{
	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::IsActive) && m_createImageTags)
	{
		CreateImagesFromTags();
		m_rSceneNode->ClearProcessPreparePhase(8);
	}

	if ((m_rSceneNode->m_processPrepareFlags & 0x800) != 0)
	{
		UpdateDisplayProperties();
	}

	if ((m_rSceneNode->m_processPrepareFlags & 0x1000) != 0)
	{
		UpdateFormatProperties();
	}

	if ((m_rSceneNode->m_processPrepareFlags & 8) != 0 && !m_imageTags.empty())
	{
		m_createImageTags = true;
	}

	if ((m_rSceneNode->m_processPrepareFlags & 0x200) != 0)
	{
		SetCaretIndex(static_cast<int>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::CaretIndex)));
	}

	if ((m_rSceneNode->m_processPrepareFlags & 0x400) != 0)
	{
		if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
		{
			const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
			const SFlashCxform cxform(ColorF(fillColor), ColorF(0.0f, 0.0f, 0.0f));
			pTextField->SetColorTransform(cxform);
		}

		if (const SBuildingBlocks_StyleDef* const pStyleDef = m_rSceneNode->GetEnvironment()->GetStyleDef())
		{
			for (SImageTag& rTag : m_imageTags)
			{
				if (rTag.m_flashObject != nullptr)
				{
					bool hasSectionColor = false;
					if (m_rTextNode->m_isStringSplit)
					{
						for (const STextSectionFormatting& rSection : m_rTextNode->m_sectionFormatting)
						{
							if (rTag.m_characterOffset >= rSection.m_sectionStart && rTag.m_characterOffset <= rSection.m_sectionEnd)
							{
								const size_t emphasisIdx = static_cast<size_t>(rSection.m_sectionEmphasis);
								if (emphasisIdx < pStyleDef->m_textFieldModifiers.size())
								{
									for (const DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>& rMod : pStyleDef->m_textFieldModifiers[emphasisIdx].m_textEmphasis)
									{
										if (const SBuildingBlocks_TextFormatModifierBaseDef* const pMod = rMod.GetPtr())
										{
											if (pMod->GetColor() != nullptr)
											{
												hasSectionColor = true;
												break;
											}
										}
									}
								}
								break;
							}
						}
					}

					if (!hasSectionColor)
					{
						const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
						rTag.m_color = fillColor;
						const SFlashCxform cxform(ColorF(fillColor), ColorF(0.0f, 0.0f, 0.0f));
						rTag.m_flashObject->SetColorTransform(cxform);
					}
				}
			}
		}
	}
}

void CBuildingBlocks_TextFlashRenderer::ProcessSectionFormats(IFlashVariableObject* pTextField)
{
	if (pTextField == nullptr)
	{
		return;
	}

	const SBuildingBlocks_StyleDef* const pStyleDef = m_rSceneNode->GetEnvironment()->GetStyleDef();
	if (pStyleDef == nullptr)
	{
		return;
	}

	for (const STextSectionFormatting& rSection : m_rTextNode->m_sectionFormatting)
	{
		const std::shared_ptr<IFlashVariableObject> textFormat = m_rFlashService->GetFlashPlayer()->CreateObject("TextFormat", nullptr, 0u);

		const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
		const uint32 packedColor = (static_cast<uint32>(fillColor.a) << 24)
			| (static_cast<uint32>(fillColor.r) << 16)
			| (static_cast<uint32>(fillColor.g) << 8)
			| static_cast<uint32>(fillColor.b);
		textFormat->SetMember("color", SFlashVarValue(packedColor));

		const float alpha = m_rSceneNode->GetField(EBuildingBlocksNumberField::Alpha) * 100.0f;
		textFormat->SetMember("alpha", SFlashVarValue(alpha));

		textFormat->SetMember("font", SFlashVarValue(m_rTextNode->m_fontName.c_str()));
		textFormat->SetMember("bold", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextBold)));
		textFormat->SetMember("size", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize)));

		float leadingModifier = 0.0f;
		if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNode->m_rTextNodeDef->m_fontStyle.GetRootStruct())
		{
			leadingModifier = pFontStyle->m_leadingModifier;
		}
		const float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);
		const float lineSpacing = m_rSceneNode->GetField(EBuildingBlocksNumberField::LineSpacing);
		textFormat->SetMember("leading", SFlashVarValue(lineSpacing + fontSize * leadingModifier));

		textFormat->SetMember("letterSpacing", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksNumberField::LetterSpacing)));
		textFormat->SetMember("italic", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextItalic)));
		textFormat->SetMember("underline", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextUnderline)));
		textFormat->SetMember("kerning", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextKerning)));
		(void)m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize);

		bool appliedFormatting = false;
		const size_t emphasisIdx = static_cast<size_t>(rSection.m_sectionEmphasis);
		if (emphasisIdx < pStyleDef->m_textFieldModifiers.size())
		{
			for (const DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>& rMod : pStyleDef->m_textFieldModifiers[emphasisIdx].m_textEmphasis)
			{
				if (const SBuildingBlocks_TextFormatModifierBaseDef* const pMod = rMod.GetPtr())
				{
					if (pMod->GetCaseModifier() == EBuildingBlocks_CaseModifierType::None)
					{
						pMod->ApplyFormatting(textFormat);
						appliedFormatting = true;
					}
				}
			}

			if (appliedFormatting)
			{
				const SFlashVarValue args[3] =
				{
					SFlashVarValue(rSection.m_sectionStart),
					SFlashVarValue(rSection.m_sectionEnd),
					SFlashVarValue(textFormat)
				};
				pTextField->Invoke("setTextFormat", args, 3u, nullptr);
			}
		}
	}
}

Vec3_tpl<float> CBuildingBlocks_TextFlashRenderer::GetAutosizeDimensions()
{
	Vec3_tpl<float> result(0.0f, 0.0f, 0.0f);
	IFlashVariableObject* const pTextField = m_textFieldObjPtr.get();
	if (pTextField == nullptr)
	{
		return result;
	}

	if ((m_rSceneNode->m_processPrepareFlags & 0x1000) != 0)
	{
		UpdateFormatProperties();
	}

	bool swappedTypingContent = false;
	if (m_rTextNode->m_typingEnabled && m_rTextNode->m_cachedDisplayString != m_rTextNode->m_processedLocString)
	{
		swappedTypingContent = true;
		SetTextContent(m_rTextNode->m_processedLocString);
	}

	const Vec4 borders = m_rSceneNode->GetLocalBorderWidths();
	const SBuildingBlocks_BoxData padding = m_rSceneNode->GetPaddingValues();
	const float totalMarginX = padding.m_right + padding.m_left + borders.y + borders.w;
	const float totalMarginY = padding.m_bottom + padding.m_top + borders.z + borders.x;

	const Vec4 constraints = m_rSceneNode->GetSizeConstraints();
	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = m_rSceneNode->GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = m_rSceneNode->GetHeightBehaviorAsEnum();

	const float minW = constraints.x - (constraints.x > -FLT_MAX ? totalMarginX : 0.0f);
	const float minH = constraints.y - (constraints.y > -FLT_MAX ? totalMarginY : 0.0f);
	float maxW = constraints.z - (constraints.z < FLT_MAX ? totalMarginX : 0.0f);
	float maxH = constraints.w - (constraints.w < FLT_MAX ? totalMarginY : 0.0f);

	if (const CBuildingBlocks_SceneNode* const pParent = m_rSceneNode->m_parentNode)
	{
		if (m_rSceneNode->GetMaxWidthBehaviorAsEnum() == 1 && pParent->m_contentSize.x == 0.0f)
		{
			maxW = FLT_MAX;
		}
		if (m_rSceneNode->GetMaxHeightBehaviorAsEnum() == 1 && pParent->m_contentSize.y == 0.0f)
		{
			maxH = FLT_MAX;
		}
	}

	if (widthBehavior == 5)
	{
		pTextField->SetMember("_width", SFlashVarValue(10000.0f));
	}
	else
	{
		float widthVal = 0.0f;
		if (widthBehavior == 1 && m_rSceneNode->m_parentNode != nullptr)
		{
			widthVal = m_rSceneNode->GetField(EBuildingBlocksNumberField::SizeX) * m_rSceneNode->m_parentNode->m_contentSize.x;
		}
		else
		{
			widthVal = m_rSceneNode->GetField(EBuildingBlocksNumberField::SizeX);
		}
		widthVal -= totalMarginX;
		const float clampedWidth = (minW <= widthVal) ? std::min(widthVal, maxW) : minW;
		result.x = std::max(0.0f, clampedWidth);
		pTextField->SetMember("_width", SFlashVarValue(result.x));
	}

	if (heightBehavior == 5)
	{
		pTextField->SetMember("_height", SFlashVarValue(10000.0f));
	}
	else
	{
		float heightVal = 0.0f;
		if (heightBehavior == 1 && m_rSceneNode->m_parentNode != nullptr)
		{
			heightVal = m_rSceneNode->GetField(EBuildingBlocksNumberField::SizeY) * m_rSceneNode->m_parentNode->m_contentSize.y;
		}
		else
		{
			heightVal = m_rSceneNode->GetField(EBuildingBlocksNumberField::SizeY);
		}
		heightVal -= totalMarginY;
		const float clampedHeight = (minH <= heightVal) ? std::min(heightVal, maxH) : minH;
		result.y = std::max(0.0f, clampedHeight);
		pTextField->SetMember("_height", SFlashVarValue(result.y));
	}

	if (widthBehavior == 5 || heightBehavior == 5)
	{
		Vec3_tpl<float> textDimensions = GetTextDimensions();
		if (widthBehavior == 5)
		{
			result.x = std::min(textDimensions.x, maxW);
			pTextField->SetMember("_width", SFlashVarValue(result.x));
			if (maxW < FLT_MAX)
			{
				textDimensions = GetTextDimensions();
			}

			if (!m_rSceneNode->GetField(EBuildingBlocksBooleanField::WordWrap))
			{
				const char* verticalAlignStr = "top";
				switch (m_rTextNode->GetVerticalAlignmentAsEnum())
				{
				case EBuildingBlocks_VerticalTextAlignment::Center:
					verticalAlignStr = "center";
					break;
				case EBuildingBlocks_VerticalTextAlignment::Bottom:
					verticalAlignStr = "bottom";
					break;
				default:
					break;
				}
				pTextField->SetMember("verticalAlign", SFlashVarValue(verticalAlignStr));
			}
		}

		if (heightBehavior == 5)
		{
			result.y = std::min(textDimensions.y, maxH);
			pTextField->SetMember("_height", SFlashVarValue(result.y));
		}
	}

	if (swappedTypingContent)
	{
		SetTextContent(m_rTextNode->m_cachedDisplayString);
	}

	return result;
}

void CBuildingBlocks_TextFlashRenderer::UpdateDisplayProperties()
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		pTextField->SetMember("selectable", SFlashVarValue(false));
		pTextField->SetMember("tabEnabled", SFlashVarValue(false));
		pTextField->SetMember("antiAliasType", SFlashVarValue("normal"));
		pTextField->SetMember("html", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::RenderAsHTML)));
		pTextField->SetMember("multiline", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::WordWrap)));
		pTextField->SetMember("wordWrap", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::WordWrap)));

		const char* verticalAlignStr = "top";
		switch (m_rTextNode->GetVerticalAlignmentAsEnum())
		{
		case EBuildingBlocks_VerticalTextAlignment::Center:
			verticalAlignStr = "center";
			break;
		case EBuildingBlocks_VerticalTextAlignment::Bottom:
			verticalAlignStr = "bottom";
			break;
		default:
			break;
		}
		pTextField->SetMember("verticalAlign", SFlashVarValue(verticalAlignStr));
	}
}

void CBuildingBlocks_TextFlashRenderer::UpdateFormatProperties()
{
	IFlashVariableObject* const pFormatObj = m_formatVarObjPtr.get();
	IFlashVariableObject* const pTextField = m_textFieldObjPtr.get();
	if (pFormatObj == nullptr || pTextField == nullptr)
	{
		return;
	}

	const EBuildingBlocks_TextAlignment::Enum horizontalAlign = m_rTextNode->GetHorizontalAlignmentAsEnum();
	const float scaleModifier = m_rTextNode->GetFontStyleScaleModifier();
	float fontSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize) * scaleModifier;
	float fontScaleFactor = 1.0f;

	if (fontSize >= 127.0f)
	{
		fontSize = 127.0f;
		fontScaleFactor = (m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize) * scaleModifier) / 127.0f;
	}

	pFormatObj->SetMember("color", SFlashVarValue(0xFFFFFFFFu));
	pFormatObj->SetMember("alpha", SFlashVarValue(100.0f));
	pFormatObj->SetMember("font", SFlashVarValue(m_rTextNode->m_fontName.c_str()));
	pFormatObj->SetMember("bold", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextBold)));

	const float leftMargin = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize) * m_rTextNode->GetFontStyleLeftMarginModifier();
	pFormatObj->SetMember("leftMargin", SFlashVarValue(leftMargin));

	if (!m_rSceneNode->GetField(EBuildingBlocksBooleanField::AutoFontSize)
		|| m_rSceneNode->GetWidthBehaviorAsEnum() == 5
		|| m_rSceneNode->GetHeightBehaviorAsEnum() == 5)
	{
		pTextField->SetMember("textAutoSize", SFlashVarValue("none"));
		pFormatObj->SetMember("size", SFlashVarValue(fontSize));
	}
	else
	{
		pTextField->SetMember("textAutoSize", SFlashVarValue("fit"));
	}

	const float leadingFloat = m_rSceneNode->GetField(EBuildingBlocksNumberField::LineSpacing)
		+ m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize) * m_rTextNode->GetFontStyleLeadingModifier();
	pFormatObj->SetMember("leading", SFlashVarValue(static_cast<int>(std::round(leadingFloat))));

	pFormatObj->SetMember("letterSpacing", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksNumberField::LetterSpacing)));

	const char* alignStr = "left";
	switch (horizontalAlign)
	{
	case EBuildingBlocks_TextAlignment::Center:
		alignStr = "center";
		break;
	case EBuildingBlocks_TextAlignment::Right:
		alignStr = "right";
		break;
	case EBuildingBlocks_TextAlignment::Justify:
		alignStr = "justify";
		break;
	default:
		break;
	}
	pFormatObj->SetMember("align", SFlashVarValue(alignStr));

	pFormatObj->SetMember("italic", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextItalic)));
	pFormatObj->SetMember("underline", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextUnderline)));
	pFormatObj->SetMember("kerning", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::TextKerning)));

	const SFlashVarValue pFmtVarValue(std::shared_ptr<IFlashVariableObject>(pFormatObj->Clone()));
	pTextField->Invoke("setNewTextFormat", &pFmtVarValue, 1u, nullptr);
	pTextField->Invoke("setTextFormat", &pFmtVarValue, 1u, nullptr);
	pTextField->SetMember("fontScaleFactor", SFlashVarValue(fontScaleFactor));

	if (m_rTextNode->m_isStringSplit)
	{
		ProcessSectionFormats(pTextField);
	}
}

void CBuildingBlocks_TextFlashRenderer::SetTextContent(const CLocString& content)
{
	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::RenderAsHTML))
	{
		m_rSceneNode->RequestProcessPreparePhase(4096);
		m_rSceneNode->EnableUpdatePhase(Prepare);
	}

	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		m_currentVisibleTextLength = static_cast<int>(content.length());
		if (m_rSceneNode->GetCaseModifierAsEnum() != EBuildingBlocks_CaseModifierType::None || m_rTextNode->m_isStringSplit)
		{
			CLocString valueCpy(content);
			Bindings_ApplyCaseModifier(valueCpy, m_rSceneNode->GetCaseModifierAsEnum(), 0u, valueCpy.length());

			if (const SBuildingBlocks_StyleDef* const pStyleDef = m_rSceneNode->GetEnvironment()->GetStyleDef())
			{
				for (const STextSectionFormatting& rSection : m_rTextNode->m_sectionFormatting)
				{
					const size_t emphasisIdx = static_cast<size_t>(rSection.m_sectionEmphasis);
					if (emphasisIdx < pStyleDef->m_textFieldModifiers.size())
					{
						for (const DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>& rMod : pStyleDef->m_textFieldModifiers[emphasisIdx].m_textEmphasis)
						{
							if (const SBuildingBlocks_TextFormatModifierBaseDef* const pMod = rMod.GetPtr())
							{
								const EBuildingBlocks_CaseModifierType::Enum caseModifier = pMod->GetCaseModifier();
								if (caseModifier != EBuildingBlocks_CaseModifierType::None)
								{
									const int length = std::max(0, rSection.m_sectionEnd - rSection.m_sectionStart);
									Bindings_ApplyCaseModifier(valueCpy, caseModifier, static_cast<size_t>(rSection.m_sectionStart), static_cast<size_t>(length));
								}
							}
						}
					}
				}
			}

			if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::RenderAsHTML))
			{
				pTextField->SetTextHTML(valueCpy.c_str());
			}
			else
			{
				pTextField->SetText(valueCpy.c_str());
			}
		}
		else
		{
			if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::RenderAsHTML))
			{
				pTextField->SetTextHTML(content.c_str());
			}
			else
			{
				pTextField->SetText(content.c_str());
			}
		}
	}

	if (m_rTextNode->m_isStringSplit && m_formatVarObjPtr != nullptr)
	{
		if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
		{
			float fontScaleFactor = 1.0f;
			if (m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize) >= 127.0f)
			{
				fontScaleFactor = m_rSceneNode->GetField(EBuildingBlocksNumberField::FontSize) / 127.0f;
			}

			const SFlashVarValue pFmtVarValue(std::shared_ptr<IFlashVariableObject>(m_formatVarObjPtr->Clone()));
			pTextField->Invoke("setNewTextFormat", &pFmtVarValue, 1u, nullptr);
			pTextField->Invoke("setTextFormat", &pFmtVarValue, 1u, nullptr);
			pTextField->SetMember("fontScaleFactor", SFlashVarValue(fontScaleFactor));
			ProcessSectionFormats(pTextField);
		}
	}

	SetCaretIndex(static_cast<int>(m_rSceneNode->GetField(EBuildingBlocksIntegerField::CaretIndex)));
}

Vec3_tpl<float> CBuildingBlocks_TextFlashRenderer::GetTextDimensions()
{
	Vec3_tpl<float> result(0.0f, 0.0f, 0.0f);
	IFlashVariableObject* const pTextField = m_textFieldObjPtr.get();
	if (pTextField != nullptr)
	{
		SFlashVarValue numLines;
		SFlashVarValue lineMetrics;
		SFlashVarValue lineString;
		SFlashVarValue charBoundary;
		SFlashVarValue sizeValue;
		SFlashVarValue leading;

		int numLinesInt = 0;
		if (pTextField->GetMember("numLines", numLines))
		{
			numLinesInt = numLines.GetAsInt();
		}

		if (m_rSceneNode->GetWidthBehaviorAsEnum() == 5)
		{
			for (int i = 0; i < numLinesInt; ++i)
			{
				const SFlashVarValue lineArg(i);
				pTextField->Invoke("getLineMetrics", &lineArg, 1u, &lineMetrics);

				if (lineMetrics.GetObject()->GetMember("width", sizeValue))
				{
					float lineWidth = sizeValue.GetAsFloat();
					const CLocString& activeStr = m_rTextNode->m_typingEnabled
						? m_rTextNode->m_cachedDisplayString
						: m_rTextNode->m_processedLocString;
					CryStackStringT<wchar_t, 512> str(activeStr.c_str());

					if (numLinesInt == 1 && str.c_str()[str.length()] == L' ')
					{
						const SFlashVarValue charArg(static_cast<int>(str.length()) - 1);
						if (pTextField->Invoke("getExactCharBoundaries", &charArg, 1u, &charBoundary)
							&& charBoundary.GetType() == SFlashVarValue::eObject)
						{
							charBoundary.GetObject()->GetMember("width", sizeValue);
							float trailingSpacesWidth = std::ceil(sizeValue.GetAsFloat());
							for (int charIdx = static_cast<int>(str.length()) - 2; charIdx >= 0; --charIdx)
							{
								if (str[charIdx] != L' ')
								{
									lineWidth += trailingSpacesWidth;
									break;
								}
								trailingSpacesWidth += std::ceil(sizeValue.GetAsFloat());
							}
						}
					}

					result.x = std::max(lineWidth, result.x);
				}

				if (i == 0 && lineMetrics.GetObject()->GetMember("height", sizeValue))
				{
					float leadingVal = 0.0f;
					if (numLinesInt > 1 && lineMetrics.GetObject()->GetMember("leading", leading))
					{
						leadingVal = leading.GetAsFloat();
					}
					result.y = static_cast<float>(numLinesInt) * sizeValue.GetAsFloat()
						+ static_cast<float>(numLinesInt - 1) * leadingVal;
				}
			}
		}
		else if (numLinesInt > 0)
		{
			const SFlashVarValue lineArg(0);
			pTextField->Invoke("getLineMetrics", &lineArg, 1u, &lineMetrics);
			if (lineMetrics.GetObject()->GetMember("height", sizeValue))
			{
				float leadingVal = 0.0f;
				if (numLinesInt > 1 && lineMetrics.GetObject()->GetMember("leading", leading))
				{
					leadingVal = leading.GetAsFloat();
				}
				result.y = static_cast<float>(numLinesInt) * sizeValue.GetAsFloat()
					+ static_cast<float>(numLinesInt - 1) * leadingVal;
			}
		}
	}

	result.x += 4.0f;
	result.y += 4.0f;
	return result;
}

void CBuildingBlocks_TextFlashRenderer::SetSelectionBkgColor(const ColorB& newCol)
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		const uint32 packedColor = (static_cast<uint32>(newCol.a) << 24)
			| (static_cast<uint32>(newCol.r) << 16)
			| (static_cast<uint32>(newCol.g) << 8)
			| static_cast<uint32>(newCol.b);
		pTextField->SetMember("inactiveSelectionBkgColor", SFlashVarValue(packedColor));
	}
}

void CBuildingBlocks_TextFlashRenderer::SetWideCursorColor(const ColorB& newCol)
{
	if (IFlashVariableObject* const pTextField = m_textFieldObjPtr.get())
	{
		const uint32 packedColor = (static_cast<uint32>(newCol.a) << 24)
			| (static_cast<uint32>(newCol.r) << 16)
			| (static_cast<uint32>(newCol.g) << 8)
			| static_cast<uint32>(newCol.b);
		pTextField->SetWideCursorColor(packedColor);
	}
}

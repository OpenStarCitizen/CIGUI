#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ImageFlashRenderer.h"

#include "CIGUI.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryMath/Cry_Math.h>
#include <cmath>
#include <cstring>

CBuildingBlocks_ImageFlashRenderer::~CBuildingBlocks_ImageFlashRenderer()
{
	if (!m_filename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_filename.c_str(), this);
	}
}

void CBuildingBlocks_ImageFlashRenderer::Update()
{
	CBuildingBlocks_BaseFlashRenderer::Update();

	if (m_rSceneNode->IsDirty(0x100000uLL))
	{
		UpdateImagePath();
	}

	if (m_rSceneNode->IsDirty(0x400000uLL) && m_flashObject != nullptr)
	{
		const SFlashVarValue args[2] =
		{
			SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipHorizontal)),
			SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipVertical))
		};
		m_flashObject->Invoke("Engine_FlipTexture_Flash", args, 2u, nullptr);
	}

	if (m_rSceneNode->IsDirty(0x80000uLL))
	{
		UpdateSize();
	}

	if (m_rSceneNode->IsDirty(0x200000uLL) && m_flashObject != nullptr)
	{
		const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
		const float nodeAlpha = m_rSceneNode->GetAlpha();
		const float combinedAlpha = clamp_tpl((static_cast<float>(fillColor.a) / 255.0f) * nodeAlpha, 0.0f, 1.0f);
		const ColorB cxformColor(fillColor.r, fillColor.g, fillColor.b, static_cast<uint8>(combinedAlpha * 255.0f));
		const SFlashCxform cxform(ColorF(cxformColor), ColorF(0.0f, 0.0f, 0.0f, 0.0f));
		m_flashObject->SetColorTransform(cxform);
	}
}

const char* CBuildingBlocks_ImageFlashRenderer::GetFlashClassName() const
{
	return "bhvr.widgets.BuildingBlocks.ImageWidget";
}

void CBuildingBlocks_ImageFlashRenderer::UpdateImagePath()
{
	m_rbgaImage.clear();

	if (m_flashObject == nullptr)
	{
		return;
	}

	if (!m_filename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_filename.c_str(), this);
	}

	const CryStackStringT<char, 512> imagePath = BuildingBlocksImageHelper::MakeValidImagePath(
		m_rSceneNode->GetField(EBuildingBlocksStringField::ImagePath).c_str());

	AddTextureCacheEntry(imagePath);

	const Vec2 size = m_rSceneNode->GetSize();
	const int scalingMethod = static_cast<int>(m_rSceneNode->GetImageScalingMethodAsEnum());
	const bool flipHorizontal = m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipHorizontal);
	const bool flipVertical = m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipVertical);
	const float containPosX = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX);
	const float containPosY = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY);

	const SFlashVarValue args[8] =
	{
		SFlashVarValue(imagePath.c_str()),
		SFlashVarValue(size.x),
		SFlashVarValue(size.y),
		SFlashVarValue(scalingMethod),
		SFlashVarValue(flipHorizontal),
		SFlashVarValue(flipVertical),
		SFlashVarValue(containPosX),
		SFlashVarValue(containPosY)
	};
	m_flashObject->Invoke("Engine_LoadTexture_Flash", args, 6u, nullptr);
}

Color_tpl<float> CBuildingBlocks_ImageFlashRenderer::GetPixelColour(float nx, float ny) const
{
	Color_tpl<float> color(0.0f, 0.0f, 0.0f, 1.0f);

	if (!m_texturePtr)
	{
		return color;
	}

	if (!(m_texturePtr->GetFlags() & FT_KEEP_CPU_VERSION))
	{
		cigHandleDataAssertDynamicMessageImpl(
			m_rSceneNode->Development_GetAssetName(),
			static_cast<EDevTeam>(34),
			"m_texturePtr->GetFlags() & FT_KEEP_CPU_VERSION;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImageFlashRenderer.cpp:113;[BuildingBlocks] %s : Texture '%s' isn't loaded to CPU",
			"CBuildingBlocks_ImageFlashRenderer::GetPixelColour",
			m_texturePtr->GetName());
	}

	if (m_rbgaImage.empty())
	{
		const int width = m_texturePtr->GetWidth();
		const int height = m_texturePtr->GetHeight();
		m_rbgaImage.resize(static_cast<size_t>(4 * width * height));
		const bool bSuccess = m_texturePtr->DecompressToRGBA8(m_rbgaImage.data(), m_rbgaImage.size());
		if (!bSuccess)
		{
			cigHandleDataAssertDynamicMessageImpl(
				m_rSceneNode->Development_GetAssetName(),
				static_cast<EDevTeam>(34),
				"bSuccess;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImageFlashRenderer.cpp:120;[BuildingBlocks] %s : Texture '%s' isn't in the correct format to be used in a ColorPicker",
				"CBuildingBlocks_ImageFlashRenderer::GetPixelColour",
				m_texturePtr->GetName());
		}
	}

	if (!m_rbgaImage.empty())
	{
		const int width = m_texturePtr->GetWidth();
		const int height = m_texturePtr->GetHeight();
		const int x = static_cast<int>(std::floor(static_cast<float>(width) * nx));
		const int y = static_cast<int>(std::floor(static_cast<float>(height) * ny));
		const size_t offset = static_cast<size_t>(4 * (y * width + x));
		color.r = static_cast<float>(m_rbgaImage[offset]) / 255.0f;
		color.g = static_cast<float>(m_rbgaImage[offset + 1]) / 255.0f;
		color.b = static_cast<float>(m_rbgaImage[offset + 2]) / 255.0f;
		color.a = static_cast<float>(m_rbgaImage[offset + 3]) / 255.0f;
	}

	return color;
}

void CBuildingBlocks_ImageFlashRenderer::PopulateFlashObject(IFlashVariableObject& rParams) const
{
	CBuildingBlocks_BaseFlashRenderer::PopulateFlashObject(rParams);

	const CryStackStringT<char, 512> imagePath = BuildingBlocksImageHelper::MakeValidImagePath(
		m_rSceneNode->GetField(EBuildingBlocksStringField::ImagePath).c_str());

	if (!imagePath.empty())
	{
		rParams.SetMember("imagePath", SFlashVarValue(imagePath.c_str()));
		rParams.SetMember("bFlipHorizontal", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipHorizontal)));
		rParams.SetMember("bFlipVertical", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipVertical)));
		rParams.SetMember("imageScalingMethod", SFlashVarValue(static_cast<int>(m_rSceneNode->GetImageScalingMethodAsEnum())));
		rParams.SetMember("containPosX", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX)));
		rParams.SetMember("containPosY", SFlashVarValue(m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY)));
	}
}

void CBuildingBlocks_ImageFlashRenderer::UpdateSize()
{
	if (m_flashObject == nullptr)
	{
		return;
	}

	const Vec2 size = m_rSceneNode->GetSize();
	const int scalingMethod = static_cast<int>(m_rSceneNode->GetImageScalingMethodAsEnum());
	const float containPosX = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX);
	const float containPosY = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY);

	const SFlashVarValue args[5] =
	{
		SFlashVarValue(size.x),
		SFlashVarValue(size.y),
		SFlashVarValue(scalingMethod),
		SFlashVarValue(containPosX),
		SFlashVarValue(containPosY)
	};
	m_flashObject->Invoke("Engine_ResizeTexture_Flash", args, 5u, nullptr);
}

void CBuildingBlocks_ImageFlashRenderer::AddTextureCacheEntry(const CryStackStringT<char, 512>& rImagePath)
{
	const CryStringT<char> prefix("img://");
	if (rImagePath.length() >= prefix.length() && std::strncmp(rImagePath.c_str(), prefix.c_str(), prefix.length()) == 0)
	{
		m_filename = rImagePath.c_str() + prefix.length();
		g_pCIGUI->GetAssetManager()->AddTextureEntry(m_filename.c_str(), this);
	}
}

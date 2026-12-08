#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "PaintObjectHandle.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Color.h>
#include <CryRenderer/ITexture.h>
#include <CryString/CryFixedString.h>
#include <CryString/CryString.h>
#include <CryThreading/CryThread.h>
#include <cmath>
#include <vector>

class CBuildingBlocks_ImagePaintRenderer
	: public CBuildingBlocks_BasePaintRenderer
	, public ITextureCacheEntry
{
public:
	CBuildingBlocks_ImagePaintRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rRenderNode)
		: CBuildingBlocks_BasePaintRenderer(rSceneNode, rRenderNode)
	{
		const CryStackStringT<char, 512> imagePath = BuildingBlocksImageHelper::MakeValidImagePath(
			m_rSceneNode->GetField(EBuildingBlocksStringField::ImagePath).c_str());
		AddTextureCacheEntry(imagePath);
	}

	virtual ~CBuildingBlocks_ImagePaintRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1095781705u;
	}

	virtual uint32 GetType() const override
	{
		return 1095781705u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void PrepareUpdate() override;
	virtual void OnUpdate() override;

	Color_tpl<float> GetPixelColour(float nx, float ny) const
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
				"m_texturePtr->GetFlags() & FT_KEEP_CPU_VERSION;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImagePaintRenderer.h;[BuildingBlocks] %s : Texture '%s' isn't loaded to CPU",
				"CBuildingBlocks_ImagePaintRenderer::GetPixelColour",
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
					"bSuccess;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImagePaintRenderer.h;[BuildingBlocks] %s : Texture '%s' isn't in the correct format to be used in a ColorPicker",
					"CBuildingBlocks_ImagePaintRenderer::GetPixelColour",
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

protected:
	virtual bool KeepCPUVersion() const override
	{
		return true;
	}

	virtual void OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr) override
	{
		CryAutoLock<CIGCriticalSection> lock(m_loadedTextureLock);
		m_loadedTexturePtr = texturePtr;
		m_hasLoaded = true;
	}

private:
	void UpdateImagePath();
	void AddTextureCacheEntry(const CryStackStringT<char, 512>& rImagePath);

	_smart_ptr<ITexture> m_texturePtr;
	mutable std::vector<unsigned char> m_rbgaImage;
	CryStringT<char> m_filename;
	TPaintObjectHandle m_imageHandle;
	CIGCriticalSection m_loadedTextureLock;
	_smart_ptr<ITexture> m_loadedTexturePtr;
	bool m_hasLoaded = false;
};

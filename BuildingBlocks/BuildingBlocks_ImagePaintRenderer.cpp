#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ImagePaintRenderer.h"

#include "CIGUI.h"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include "PaintManager.h"
#include <cstring>

CBuildingBlocks_ImagePaintRenderer::~CBuildingBlocks_ImagePaintRenderer()
{
	if (!m_filename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_filename.c_str(), this);
	}
}

void CBuildingBlocks_ImagePaintRenderer::OnActivate()
{
	CBuildingBlocks_BasePaintRenderer::OnActivate();

	if (m_filename.empty() || m_rPaintService->IsHandleValid(m_imageHandle))
	{
		return;
	}

	CryStackStringT<char, 256> name = GetBaseObjectName();
	name.append("_Image");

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
		m_rSceneNode->DoesSortViaPivot(),
		false,
		0,
		0);
	m_rPaintService->CreateImageObject(m_imageHandle, params, m_filename.c_str());

	if (m_texturePtr != nullptr)
	{
		SetObjectDirty();
		if (!CPaintManager::ref()->UpdateTextureData(m_filename, m_texturePtr))
		{
			if (!m_texturePtr || m_texturePtr->IsNoTexture())
			{
				cigHandleCodeAssertDynamicMessageImpl(
					static_cast<EDevTeam>(34),
					"m_texturePtr && !m_texturePtr->IsNoTexture();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImagePaintRenderer.cpp:93;[BuildingBlocks] Texture Data does not exist for %s",
					m_filename.c_str());
			}
		}
	}
}

void CBuildingBlocks_ImagePaintRenderer::OnDeactivate()
{
	CBuildingBlocks_BasePaintRenderer::OnDeactivate();
	m_rPaintService->DestroyObject(m_imageHandle);
}

void CBuildingBlocks_ImagePaintRenderer::PrepareUpdate()
{
	CryAutoLock<CIGCriticalSection> lock(m_loadedTextureLock);
	if (m_hasLoaded)
	{
		m_texturePtr = m_loadedTexturePtr;
		m_hasLoaded = false;

		if (!CPaintManager::ref()->UpdateTextureData(m_filename, m_texturePtr))
		{
			if (!m_texturePtr || m_texturePtr->IsNoTexture())
			{
				cigHandleCodeAssertDynamicMessageImpl(
					static_cast<EDevTeam>(34),
					"m_texturePtr && !m_texturePtr->IsNoTexture();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImagePaintRenderer.cpp:115;[BuildingBlocks] Texture Data does not exist for %s",
					m_filename.c_str());
			}
		}

		SetObjectDirty();
		m_rSceneNode->SetDirty(0x680000uLL);
		m_rSceneNode->ClearProcessPreparePhase(2u);
	}
}

void CBuildingBlocks_ImagePaintRenderer::OnUpdate()
{
	CBuildingBlocks_BasePaintRenderer::OnUpdate();

	if (m_rSceneNode->IsDirty(4uLL))
	{
		SetTransformCommand(m_imageHandle);
	}

	if (m_rSceneNode->IsDirty(1uLL))
	{
		AddPaintCommand(m_imageHandle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
	}

	if (m_rSceneNode->IsDirty(5uLL))
	{
		AddPaintCommand(m_imageHandle, SBuildingBlocks_PaintSetVisibleCommand(ShouldRedraw()));
	}

	if (m_rSceneNode->IsDirty(0x1003C0uLL))
	{
		UpdateImagePath();
	}

	if (!m_texturePtr)
	{
		return;
	}

	if (m_rSceneNode->IsDirty(0x2003C0uLL))
	{
		const ColorB fillColor = m_rSceneNode->GetField(EBuildingBlocksColorField::FillColor);
		const ColorF linearColor = BuildingBlocks_GammaToLinear(BuildingBlocks_GammaToLinear(fillColor));
		AddPaintCommand(m_imageHandle, SBuildingBlocks_PaintSetImageColorCommand(linearColor));
	}

	if (m_rSceneNode->IsDirty(0x803C0uLL))
	{
		const Vec2 size = m_rSceneNode->GetSize();
		const float width = m_loadedTexturePtr ? static_cast<float>(m_loadedTexturePtr->GetWidth()) : 0.0f;
		const float height = m_loadedTexturePtr ? static_cast<float>(m_loadedTexturePtr->GetHeight()) : 0.0f;
		const EBuildingBlocks_ImageScalingMethod::Enum scalingMethod = m_rSceneNode->GetImageScalingMethodAsEnum();
		const float containX = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX);
		const float containY = m_rSceneNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY);

		AddPaintCommand(
			m_imageHandle,
			SBuildingBlocks_PaintSetImageSizeCommand(size, Vec3(width, height, 0.0f), scalingMethod, containX, containY));
		AddPaintCommand(
			m_imageHandle,
			SBuildingBlocks_PaintUpdateRenderInfoCommand(Vec3(0.0f, 0.0f, 0.0f), m_clippingData));
	}

	if (m_rSceneNode->IsDirty(0x4003C0uLL))
	{
		AddPaintCommand(
			m_imageHandle,
			SBuildingBlocks_PaintFlipImageCommand(
				m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipHorizontal),
				m_rSceneNode->GetField(EBuildingBlocksBooleanField::ImageFlipVertical)));
	}
}

void CBuildingBlocks_ImagePaintRenderer::UpdateImagePath()
{
	const CryStackStringT<char, 512> newPath = BuildingBlocksImageHelper::MakeValidImagePath(
		m_rSceneNode->GetField(EBuildingBlocksStringField::ImagePath).c_str());
	const CryStackStringT<char, 512> currentPath = BuildingBlocksImageHelper::MakeValidImagePath(m_filename.c_str());

	if (newPath == currentPath)
	{
		return;
	}

	OnDeactivate();
	m_rbgaImage.clear();

	if (!m_filename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_filename.c_str(), this);
	}

	if (newPath.length() >= 7)
	{
		AddTextureCacheEntry(newPath);
		OnActivate();
	}
	else
	{
		m_filename.clear();
	}
}

void CBuildingBlocks_ImagePaintRenderer::AddTextureCacheEntry(const CryStackStringT<char, 512>& rImagePath)
{
	const CryStringT<char> prefix("img://");
	if (rImagePath.length() >= prefix.length() && std::strncmp(rImagePath.c_str(), prefix.c_str(), prefix.length()) == 0)
	{
		m_filename = rImagePath.c_str() + prefix.length();
		g_pCIGUI->GetAssetManager()->AddTextureEntry(m_filename.c_str(), this);
		m_rSceneNode->RequestProcessPreparePhase(2u);
		m_rSceneNode->CleanDirty(0x780000uLL);
	}
}

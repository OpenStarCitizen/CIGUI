#include "StdAfx.h"
#include "PaintManager.h"

CPaintManager* CPaintManager::m_pInstance = nullptr;

CPaintManager::CPaintManager()
{
	IMaterialManager* pMaterialManager = gEnv->p3DEngine->GetMaterialManager();
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::Default)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::Strokes)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_strokes.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::EvenOdd)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_evenodd.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::StrokesAndEvenOdd)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_se.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::Gradients)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_gradients.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::StrokesAndGradients)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_sg.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::EvenOddAndGradients)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_eg.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::StrokesEvenOddAndGradients)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_seg.mtl", true, 0);
	m_materialArray[static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::Image)] = pMaterialManager->LoadMaterial("Materials/UI/Paint/master_image.mtl", true, 0);
}

_smart_ptr<ITexture> CPaintManager::CreateSLUGTexture(
	const uint32 width,
	const uint32 height,
	void* data,
	const EGPUFormat format)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	return gEnv->pRenderer->EF_CreateTexture(
		width,
		height,
		1,
		1,
		static_cast<uint8*>(data),
		format,
		262145,
		nullptr,
		eTM_None);
}

bool SSlugFileData::Load(const CryStringT<char>& slugFilePath)
{
	CryStackStringT<char, 512> slugFileName;
	CryStringT<char> fullPath;
	fullPath.reserve(CryStringT<char>::_strlen("./Data/") + slugFilePath.length());
	fullPath.append("./Data/");
	fullPath.append(slugFilePath);
	slugFileName = fullPath.c_str();

	FILE* pFile = gEnv->pCryPak->FOpen(slugFileName.c_str(), "rb", 0);
	if (pFile == nullptr)
	{
		return false;
	}

	m_size = gEnv->pCryPak->FGetSize(pFile);
	m_data = gMemoryFunctions.pMallocFunc(m_size, 0x40u, __G_CURRENT_ENGINE_MODULE__);
	gEnv->pCryPak->FReadRaw(m_data, m_size, 1u, pFile, __FUNCSIG__);
	gEnv->pCryPak->FClose(pFile);

	return m_data != nullptr;
}

CPaintManager* CPaintManager::ref()
{
	if (m_pInstance == nullptr)
	{
		m_pInstance = new CPaintManager();
	}
	return m_pInstance;
}

void CPaintManager::Shutdown()
{
	if (m_pInstance != nullptr)
	{
		delete m_pInstance;
		m_pInstance = nullptr;
	}
}

void CPaintManager::Update()
{
	const int frameId = gEnv->pRenderer->GetFrameID();
	if ((frameId & 0xF) == 0)
	{
		for (SSlugCompiledStorageData& storageData : m_compiledStorageArray)
		{
			if (storageData.m_pStorage != nullptr && static_cast<uint32>(frameId - storageData.m_startFrameId) > 30u)
			{
				storageData.m_pStorage.reset();
				storageData.m_startFrameId = -1;
			}
		}
	}
}

const Terathon::Slug::FontHeader* CPaintManager::GetFontHeader(const CryStringT<char>& fontFilePath)
{
	if (fontFilePath.empty())
	{
		return nullptr;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(fontFilePath.c_str());

	std::unordered_map<CStringHash, SSlugFileData>::iterator it = m_fileMap.find(hash);
	const void* pRawData = nullptr;
	if (it == m_fileMap.end())
	{
		std::pair<std::unordered_map<CStringHash, SSlugFileData>::iterator, bool> inserted = m_fileMap.try_emplace(hash);
		if (inserted.first->second.Load(fontFilePath) && inserted.first->second.m_data != nullptr)
		{
			pRawData = inserted.first->second.m_data;
		}
	}
	else
	{
		++it->second.m_refCount;
		if (it->second.m_data != nullptr)
		{
			pRawData = it->second.m_data;
		}
	}

	if (pRawData == nullptr)
	{
		return nullptr;
	}

	return reinterpret_cast<const Terathon::Slug::FontHeader*>(static_cast<const uint8*>(pRawData) + 80);
}

const Terathon::Slug::AlbumHeader* CPaintManager::GetAlbumHeader(const CryStringT<char>& svgFilePath)
{
	if (svgFilePath.empty())
	{
		return nullptr;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(svgFilePath.c_str());

	std::unordered_map<CStringHash, SSlugFileData>::iterator it = m_fileMap.find(hash);
	const void* pRawData = nullptr;
	if (it == m_fileMap.end())
	{
		std::pair<std::unordered_map<CStringHash, SSlugFileData>::iterator, bool> inserted = m_fileMap.try_emplace(hash);
		if (inserted.first->second.Load(svgFilePath) && inserted.first->second.m_data != nullptr)
		{
			pRawData = inserted.first->second.m_data;
		}
	}
	else
	{
		++it->second.m_refCount;
		if (it->second.m_data != nullptr)
		{
			pRawData = it->second.m_data;
		}
	}

	if (pRawData == nullptr)
	{
		return nullptr;
	}

	return reinterpret_cast<const Terathon::Slug::AlbumHeader*>(static_cast<const uint8*>(pRawData) + 80);
}

const _smart_ptr<IMaterial>& CPaintManager::GetMaterial(const uint8 type) const
{
	CRY_ASSERT_MESSAGE(
		type < static_cast<uint8>(EBuildingBlocks_PaintMaterialType::Enum::NUM),
		"[BuilidngBlocks] Getting a paint material type that doesn't exist!");
	return m_materialArray[type];
}

SSlugTextureData* CPaintManager::GetOrCreateTextureDataFromFile(const CryStringT<char>& filename)
{
	if (filename.empty())
	{
		return nullptr;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(filename.c_str());

	std::unordered_map<CStringHash, SSlugTextureData>::iterator texIt = m_textureMap.find(hash);
	if (texIt != m_textureMap.end())
	{
		++texIt->second.m_refCount;
		return &texIt->second;
	}

	CryStackStringT<char, 512> slugFilePath;
	slugFilePath.append(filename.c_str(), filename.length());
	if (filename.find(".slug") == CryStringT<char>::npos)
	{
		slugFilePath.append(".slug", 5);
	}

	const Terathon::Slug::SlugFileHeader* pFileHeader = nullptr;
	std::unordered_map<CStringHash, SSlugFileData>::iterator fileIt = m_fileMap.find(hash);
	if (fileIt == m_fileMap.end())
	{
		std::pair<std::unordered_map<CStringHash, SSlugFileData>::iterator, bool> inserted = m_fileMap.try_emplace(hash);
		if (inserted.first->second.Load(filename))
		{
			pFileHeader = static_cast<const Terathon::Slug::SlugFileHeader*>(inserted.first->second.m_data);
		}
	}
	else
	{
		pFileHeader = static_cast<const Terathon::Slug::SlugFileHeader*>(fileIt->second.m_data);
	}

	if (pFileHeader == nullptr)
	{
		return nullptr;
	}

	std::pair<std::unordered_map<CStringHash, SSlugTextureData>::iterator, bool> insertedTex = m_textureMap.try_emplace(hash);
	SSlugTextureData& textureData = insertedTex.first->second;

	const uint32 curveTextureWidth = pFileHeader->curveTextureWidth;
	const uint32 curveTextureHeight = pFileHeader->curveTextureHeight;
	if (pFileHeader->curveTextureFormat == Terathon::Slug::kCurveTextureFloat32)
	{
		std::vector<Terathon::Slug::Texel32, TempAllocator<Terathon::Slug::Texel32>> curveTextureData32(
			static_cast<size_t>(curveTextureWidth) * static_cast<size_t>(curveTextureHeight));
		Terathon::Slug::ExtractCurveTexture(pFileHeader, curveTextureData32.data());
		textureData.m_pCurveTexture = CreateSLUGTexture(
			curveTextureWidth,
			curveTextureHeight,
			curveTextureData32.data(),
			EGPUFormat::RGBA32F);
	}
	else
	{
		std::vector<Terathon::Slug::Texel16, TempAllocator<Terathon::Slug::Texel16>> curveTextureData(
			static_cast<size_t>(curveTextureWidth) * static_cast<size_t>(curveTextureHeight));
		Terathon::Slug::ExtractCurveTexture(pFileHeader, curveTextureData.data());
		textureData.m_pCurveTexture = CreateSLUGTexture(
			curveTextureWidth,
			curveTextureHeight,
			curveTextureData.data(),
			EGPUFormat::RGBA16F);
	}

	const uint32 bandTextureWidth = pFileHeader->bandTextureWidth;
	const uint32 bandTextureHeight = pFileHeader->bandTextureHeight;
	std::vector<Terathon::Slug::BandTexel, TempAllocator<Terathon::Slug::BandTexel>> bandTextureData(
		static_cast<size_t>(bandTextureWidth) * static_cast<size_t>(bandTextureHeight));
	Terathon::Slug::ExtractBandTexture(pFileHeader, bandTextureData.data());
	textureData.m_pBandTexture = CreateSLUGTexture(
		bandTextureWidth,
		bandTextureHeight,
		bandTextureData.data(),
		EGPUFormat::RG16_UINT);

	textureData.m_filename = slugFilePath.c_str();
	return &textureData;
}

SSlugTextureData* CPaintManager::GetOrCreateTextureData(
	const CryStringT<char>& name,
	const uint32 curveTextureWidth,
	const uint32 curveTextureHeight,
	void* curveTextureData,
	const bool floatFlag,
	const uint32 bandTextureWidth,
	const uint32 bandTextureHeight,
	void* bandTextureData)
{
	if (name.empty())
	{
		return nullptr;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(name.c_str());

	std::unordered_map<CStringHash, SSlugTextureData>::iterator it = m_textureMap.find(hash);
	SSlugTextureData* pTextureData = nullptr;
	if (it == m_textureMap.end())
	{
		std::pair<std::unordered_map<CStringHash, SSlugTextureData>::iterator, bool> inserted = m_textureMap.try_emplace(hash);
		pTextureData = &inserted.first->second;
		UpdateTextureData(
			name,
			curveTextureWidth,
			curveTextureHeight,
			curveTextureData,
			floatFlag,
			bandTextureWidth,
			bandTextureHeight,
			bandTextureData);
		pTextureData->m_filename = name;
	}
	else
	{
		pTextureData = &it->second;
		++pTextureData->m_refCount;
		UpdateTextureData(
			name,
			curveTextureWidth,
			curveTextureHeight,
			curveTextureData,
			floatFlag,
			bandTextureWidth,
			bandTextureHeight,
			bandTextureData);
	}

	return pTextureData;
}

bool CPaintManager::UpdateTextureData(
	const CryStringT<char>& name,
	const uint32 curveTextureWidth,
	const uint32 curveTextureHeight,
	void* curveTextureData,
	const bool floatFlag,
	const uint32 bandTextureWidth,
	const uint32 bandTextureHeight,
	void* bandTextureData)
{
	if (curveTextureWidth == 0
		|| curveTextureHeight == 0
		|| curveTextureData == nullptr
		|| bandTextureWidth == 0
		|| bandTextureHeight == 0
		|| bandTextureData == nullptr)
	{
		return false;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(name.c_str());

	std::unordered_map<CStringHash, SSlugTextureData>::iterator it = m_textureMap.find(hash);
	if (it == m_textureMap.end())
	{
		return false;
	}

	SSlugTextureData& textureData = it->second;
	if (textureData.m_pCurveTexture != nullptr
		&& textureData.m_pCurveTexture->GetWidth() >= curveTextureWidth
		&& textureData.m_pCurveTexture->GetHeight() >= curveTextureHeight)
	{
		const Vec2_tpl<int> vOffset(0, 0);
		const Vec2_tpl<int> vSize(static_cast<int>(curveTextureWidth), static_cast<int>(curveTextureHeight));
		gEnv->pGen12Renderer->UpdateTextureBeforeFrame(
			gEnv->pRenderer->GetFillTheadID(),
			curveTextureData,
			textureData.m_pCurveTexture,
			vOffset,
			vSize,
			0);
	}
	else
	{
		const EGPUFormat curveFormat = floatFlag ? EGPUFormat::RGBA32F : EGPUFormat::RGBA16F;
		textureData.m_pCurveTexture = CreateSLUGTexture(
			curveTextureWidth,
			curveTextureHeight,
			curveTextureData,
			curveFormat);
	}

	if (textureData.m_pBandTexture != nullptr
		&& textureData.m_pBandTexture->GetWidth() >= bandTextureWidth
		&& textureData.m_pBandTexture->GetHeight() >= bandTextureHeight)
	{
		const Vec2_tpl<int> vOffset(0, 0);
		const Vec2_tpl<int> vSize(static_cast<int>(bandTextureWidth), static_cast<int>(bandTextureHeight));
		gEnv->pGen12Renderer->UpdateTextureBeforeFrame(
			gEnv->pRenderer->GetFillTheadID(),
			bandTextureData,
			textureData.m_pBandTexture,
			vOffset,
			vSize,
			0);
	}
	else
	{
		textureData.m_pBandTexture = CreateSLUGTexture(
			bandTextureWidth,
			bandTextureHeight,
			bandTextureData,
			EGPUFormat::RG16_UINT);
	}

	return true;
}

bool CPaintManager::UpdateTextureData(const CryStringT<char>& name, _smart_ptr<ITexture> pTextureData)
{
	if (pTextureData == nullptr || pTextureData->IsNoTexture())
	{
		return false;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(name.c_str());

	std::unordered_map<CStringHash, SSlugTextureData>::iterator it = m_textureMap.find(hash);
	if (it == m_textureMap.end())
	{
		return false;
	}

	it->second.m_pCurveTexture = pTextureData;
	it->second.m_pBandTexture = gEnv->pRenderer->GetTextureHelpers()->FindTexDefault(eTU_Other);
	return true;
}

bool CPaintManager::ClearTextureData(const CryStringT<char>& name)
{
	if (name.empty())
	{
		return false;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(name.c_str());

	std::unordered_map<CStringHash, SSlugTextureData>::iterator it = m_textureMap.find(hash);
	if (it == m_textureMap.end())
	{
		return false;
	}

	it->second.m_pCurveTexture = nullptr;
	it->second.m_pBandTexture = nullptr;
	return true;
}

void CPaintManager::ReleaseSlugFile(const CryStringT<char>& filename)
{
	if (filename.empty())
	{
		return;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(filename.c_str());

	std::unordered_map<CStringHash, SSlugFileData>::iterator it = m_fileMap.find(hash);
	if (it != m_fileMap.end() && it->second.m_refCount-- == 1)
	{
		gMemoryFunctions.pFreeFunc(it->second.m_data, __G_CURRENT_ENGINE_MODULE__);
		it->second.m_size = 0;
		m_fileMap.erase(it);
	}
}

void CPaintManager::ReleaseTextureData(const CryStringT<char>& filename)
{
	if (filename.empty())
	{
		return;
	}

	CryAutoLock<CIGCriticalSection> lock(m_lock, __FUNCSIG__, true);
	const CStringHash hash(filename.c_str());

	std::unordered_map<CStringHash, SSlugTextureData>::iterator it = m_textureMap.find(hash);
	if (it != m_textureMap.end() && it->second.m_refCount-- == 1)
	{
		m_textureMap.erase(it);
	}
}

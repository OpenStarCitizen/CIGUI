#include "StdAfx.h"
#include "AssetManager.h"

#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryCore/DataPipeline/IDataPipeline.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/ITexture.h>
#include <CrySystem/File/ICryPak.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/ICIGUI.h>
#include <cstdio>
#include <cstring>
#include <utility>

static bool g_TextureCacheIsSleeping = false;

static CStringHash CreateKey(const char* pFilename)
{
	CryStackStringT<char, 512> temp(pFilename);
	temp.MakeLower();
	temp.replace(".tif", ".dds");
	temp.replace("\\", "/");
	return CStringHash(temp.c_str());
}

static bool GetDimensionsByFileDDS(const char* pFilename, unsigned int& rWidth, unsigned int& rHeight)
{
	ICryPak* pCryPak = gEnv->pCryPak;
	CryStackStringT<char, 512> finalPath;
	gEnv->pSystem->GetDataPipeline()->GetTargetPath(
		pFilename,
		finalPath,
		gEnv->pRenderer->GetDataPipelineImageFinalFileType(),
		false,
		IDataPipeline::EConvFlag_None,
		CigFunction<bool(const char*, const IDataPipeline::FileType&)>());

	FILE* pFile = pCryPak->FOpen(finalPath.c_str(), "rb");
	if (pFile != nullptr)
	{
		pCryPak->FSeek(pFile, 12, SEEK_SET);
		pCryPak->FReadRaw(&rHeight, sizeof(unsigned int), 1, pFile, __FUNCTION_NAME__);
		pCryPak->FReadRaw(&rWidth, sizeof(unsigned int), 1, pFile, __FUNCTION_NAME__);
		pCryPak->FClose(pFile);
		return true;
	}

	if (gEnv->pCIGUI->GetAssetManager()->DebugGUI_GetVariables()->m_debugState != 0)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "GetDimensionsByFileDDS: %s file not found", pFilename);
	}
	return false;
}

CAssetManager::CAssetManager()
	: m_totalAllocatedTextureSize(0)
{
	m_debugVariables.m_debugState = 0;
	m_debugVariables.m_forcedSleepTime = 0;
	m_debugVariables.m_cachingEnable = true;
}

void CAssetManager::DrawDebug()
{
	if (m_debugVariables.m_debugState == 0)
	{
		return;
	}

	float y = 80.0f;
	const float textSize = 1.2f;
	const float lineHeight = 16.0f;
	size_t activeCount = 0;

	CryAutoLock<CIGCriticalSection> lock(m_textureContentsLock);
	for (const std::pair<const CStringHash, TTextureCacheItem>& pair : m_textureContents)
	{
		const TTextureCacheItem& item = pair.second;
		const char* pName = (pair.first.c_str() != nullptr) ? pair.first.c_str() : "";
		if (m_debugVariables.m_debugState == 1)
		{
			if (item.m_texturePtr == nullptr)
			{
				continue;
			}
			const ColorF col(1.0f, 0.753f, 0.796f, 1.0f);
			gEnv->pRenderer->Draw2dLabel(16.0f, y, textSize, col, false, "count: %zu", item.m_entries.size());
			gEnv->pRenderer->Draw2dLabel(92.0f, y, textSize, col, false, " : %s", pName);
		}
		else
		{
			ColorF col(1.0f, 1.0f, 1.0f, 1.0f);
			size_t memSize = 0;
			if (item.m_texturePtr != nullptr)
			{
				++activeCount;
				col = ColorF(1.0f, 0.753f, 0.796f, 1.0f);
				memSize = item.m_texturePtr->GetDeviceDataSize();
			}
			else if (item.m_workState.IsJobRunning())
			{
				col = ColorF(0.98f, 0.502f, 0.447f, 1.0f);
				++activeCount;
			}
			else if (m_debugVariables.m_debugState == 3)
			{
				continue;
			}

			gEnv->pRenderer->Draw2dLabel(16.0f, y, textSize, col, false, "(%4u x %4u) ", item.m_width, item.m_height);
			gEnv->pRenderer->Draw2dLabel(92.0f, y, textSize, col, false, " : %s", pName);
			gEnv->pRenderer->Draw2dLabel(616.0f, y, textSize, col, false, "mem: %zu (%zuk)", memSize, memSize >> 10);
		}

		y += lineHeight;
		if (y >= 800.0f)
		{
			break;
		}
	}

	const ColorF summaryCol(0.827f, 0.827f, 0.827f, 1.0f);
	gEnv->pRenderer->Draw2dLabel(
		16.0f,
		64.0f,
		textSize,
		summaryCol,
		false,
		"total: %zu active: %zu mem: %zu (%zuk)",
		m_textureContents.size(),
		activeCount,
		m_totalAllocatedTextureSize,
		m_totalAllocatedTextureSize >> 10);
}

void CAssetManager::AddTextureEntry(const char* pFilename, ITextureCacheEntry* pEntry)
{
	if (pFilename == nullptr || *pFilename == '\0' || pEntry == nullptr)
	{
		return;
	}

	if (!m_debugVariables.m_cachingEnable)
	{
		const _smart_ptr<ITexture> loadedTex = gEnv->pRenderer->EF_LoadTexture(pFilename, 0, 0, PROFILE_RENDER_STATIC_TEXTURES);
		pEntry->OnLoadedTexture(loadedTex);
		return;
	}

	const CStringHash key = CreateKey(pFilename);
	CryAutoLock<CIGCriticalSection> lock(m_textureContentsLock);
	const std::unordered_map<CStringHash, TTextureCacheItem>::iterator it = m_textureContents.find(key);
	if (it != m_textureContents.end())
	{
		TTextureCacheItem& item = it->second;
		item.m_entries.emplace(pEntry);
		if (item.m_texturePtr != nullptr)
		{
			pEntry->OnLoadedTexture(item.m_texturePtr);
			return;
		}
		if (item.m_workState.IsJobRunning())
		{
			return;
		}
	}

	if (m_debugVariables.m_debugState != 0)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "Load:   %s", pFilename);
	}

	TTextureCacheItem& item = m_textureContents[key];
	item.m_entries.emplace(pEntry);

	const CryStringT<char> fileName(pFilename);
	const bool keepCPUVersion = pEntry->KeepCPUVersion();

	SBackgroundJob backgroundTask;
	backgroundTask.pWorkState = &item.m_workState;
	backgroundTask.sJobName = "UI TextureCache";
	backgroundTask.pFunctor = [this, key, fileName, keepCPUVersion]()
	{
		if (m_debugVariables.m_forcedSleepTime > 0 && !g_TextureCacheIsSleeping)
		{
			g_TextureCacheIsSleeping = true;
			CrySleep(m_debugVariables.m_forcedSleepTime);
			g_TextureCacheIsSleeping = false;
		}

		const uint32 flags = keepCPUVersion ? 262146u : 262144u;
		const _smart_ptr<ITexture> texPtr = gEnv->pRenderer->EF_LoadTexture(fileName.c_str(), flags, 0, PROFILE_RENDER_STATIC_TEXTURES);
		if (texPtr != nullptr)
		{
			CryAutoLock<CIGCriticalSection> lock(m_textureContentsLock);
			const std::unordered_map<CStringHash, TTextureCacheItem>::iterator foundIt = m_textureContents.find(key);
			if (m_debugVariables.m_debugState != 0)
			{
				const size_t count = (foundIt != m_textureContents.end()) ? foundIt->second.m_entries.size() : 0;
				CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "Done:   %s (%zu)", fileName.c_str(), count);
			}
			if (foundIt != m_textureContents.end() && !foundIt->second.m_entries.empty())
			{
				TTextureCacheItem& foundItem = foundIt->second;
				if (foundItem.m_texturePtr == nullptr)
				{
					m_totalAllocatedTextureSize += texPtr->GetDeviceDataSize();
				}
				foundItem.m_texturePtr = texPtr;
				foundItem.m_width = texPtr->GetWidth();
				foundItem.m_height = texPtr->GetHeight();
				for (ITextureCacheEntry* pCacheEntry : foundItem.m_entries)
				{
					pCacheEntry->OnLoadedTexture(texPtr);
				}
			}
		}
	};

	static SBackgroundJobRefillQueue* s_refillQueue = nullptr;
	if (s_refillQueue == nullptr)
	{
		gEnv->pJobManager->RegisterRefillQueue(&s_refillQueue);
	}
	backgroundTask.pRefillQueue = s_refillQueue;
	gEnv->pJobManager->SubmitBackgroundWork(backgroundTask);
}

void CAssetManager::AddMaterialEntry(const char* pFilename, IMaterialCacheEntry* pEntry)
{
	if (pFilename == nullptr || *pFilename == '\0' || pEntry == nullptr)
	{
		return;
	}

	if (!m_debugVariables.m_cachingEnable)
	{
		const _smart_ptr<IMaterial> loadedMaterial = gEnv->p3DEngine->GetMaterialManager()->LoadMaterial(pFilename, true, 0);
		pEntry->OnLoadedMaterial(loadedMaterial);
		return;
	}

	const CStringHash key = CreateKey(pFilename);
	_smart_ptr<IMaterial> pMaterial = nullptr;

	m_materialContentsLock.Lock(__FUNCTION_NAME__, true);
	const std::unordered_map<CStringHash, TMaterialCacheItem>::iterator it = m_materialContents.find(key);
	if (it != m_materialContents.end())
	{
		TMaterialCacheItem& item = it->second;
		item.m_entries.emplace(pEntry);
		if (item.m_materialPtr != nullptr)
		{
			pMaterial = item.m_materialPtr;
		}
		else if (item.m_workState.IsJobRunning())
		{
			m_materialContentsLock.Unlock();
			return;
		}
	}
	m_materialContentsLock.Unlock();

	if (pMaterial == nullptr)
	{
		if (m_debugVariables.m_debugState != 0)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "Material Load:   %s", pFilename);
		}

		CryAutoLock<CIGCriticalSection> lock(m_materialContentsLock);
		TMaterialCacheItem& item = m_materialContents[key];
		item.m_entries.emplace(pEntry);

		const CryStringT<char> fileName(pFilename);

		SBackgroundJob backgroundTask;
		backgroundTask.pWorkState = &item.m_workState;
		backgroundTask.sJobName = "UI MaterialCache";
		backgroundTask.pFunctor = [this, key, fileName]()
		{
			if (m_debugVariables.m_forcedSleepTime > 0)
			{
				CrySleep(m_debugVariables.m_forcedSleepTime);
			}

			const _smart_ptr<IMaterial> mtrPtr = gEnv->p3DEngine->GetMaterialManager()->LoadMaterial(fileName.c_str(), true, 0);
			if (mtrPtr != nullptr)
			{
				CryAutoLock<CIGCriticalSection> lock(m_materialContentsLock);
				const std::unordered_map<CStringHash, TMaterialCacheItem>::iterator foundIt = m_materialContents.find(key);
				if (m_debugVariables.m_debugState != 0)
				{
					const size_t count = (foundIt != m_materialContents.end()) ? foundIt->second.m_entries.size() : 0;
					CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "Material Load Done:   %s (%zu)", fileName.c_str(), count);
				}
				if (foundIt != m_materialContents.end() && !foundIt->second.m_entries.empty())
				{
					TMaterialCacheItem& foundItem = foundIt->second;
					foundItem.m_materialPtr = mtrPtr;
					for (IMaterialCacheEntry* pCacheEntry : foundItem.m_entries)
					{
						pCacheEntry->OnLoadedMaterial(mtrPtr);
					}
				}
			}
		};

		static SBackgroundJobRefillQueue* s_refillQueue = nullptr;
		if (s_refillQueue == nullptr)
		{
			gEnv->pJobManager->RegisterRefillQueue(&s_refillQueue);
		}
		backgroundTask.pRefillQueue = s_refillQueue;
		gEnv->pJobManager->SubmitBackgroundWork(backgroundTask);
	}
	else
	{
		pEntry->OnLoadedMaterial(pMaterial);
	}
}

void CAssetManager::RemoveTextureEntry(const char* pFilename, ITextureCacheEntry* pEntry)
{
	if (pFilename == nullptr || *pFilename == '\0' || pEntry == nullptr)
	{
		return;
	}

	const CStringHash key = CreateKey(pFilename);
	CryAutoLock<CIGCriticalSection> lock(m_textureContentsLock);
	const std::unordered_map<CStringHash, TTextureCacheItem>::iterator it = m_textureContents.find(key);
	if (it == m_textureContents.end())
	{
		return;
	}

	TTextureCacheItem& item = it->second;
	item.m_entries.erase(pEntry);
	if (item.m_entries.empty())
	{
		if (item.m_texturePtr != nullptr)
		{
			m_totalAllocatedTextureSize -= item.m_texturePtr->GetDeviceDataSize();
			item.m_texturePtr = nullptr;
		}
		if (m_debugVariables.m_debugState != 0)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "Remove: %s", pFilename);
		}
	}
}

void CAssetManager::RemoveMaterialEntry(const char* pFilename, IMaterialCacheEntry* pEntry)
{
	if (pFilename == nullptr || *pFilename == '\0' || pEntry == nullptr)
	{
		return;
	}

	const CStringHash key = CreateKey(pFilename);
	CryAutoLock<CIGCriticalSection> lock(m_materialContentsLock);
	const std::unordered_map<CStringHash, TMaterialCacheItem>::iterator it = m_materialContents.find(key);
	if (it == m_materialContents.end())
	{
		return;
	}

	TMaterialCacheItem& item = it->second;
	item.m_entries.erase(pEntry);
	if (item.m_entries.empty())
	{
		if (item.m_materialPtr != nullptr)
		{
			item.m_materialPtr = nullptr;
		}
		if (m_debugVariables.m_debugState != 0)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_LOG, "Remove: %s", pFilename);
		}
	}
}

bool CAssetManager::GetDimensionsDDS(const char* pFilename, unsigned int& rWidth, unsigned int& rHeight)
{
	if (pFilename == nullptr || *pFilename == '\0')
	{
		return false;
	}

	if (!m_debugVariables.m_cachingEnable)
	{
		return GetDimensionsByFileDDS(pFilename, rWidth, rHeight);
	}

	const CStringHash key = CreateKey(pFilename);
	m_textureContentsLock.Lock(__FUNCTION_NAME__, true);
	const std::unordered_map<CStringHash, TTextureCacheItem>::iterator it = m_textureContents.find(key);
	if (it == m_textureContents.end()
		|| it->second.m_texturePtr == nullptr
		|| it->second.m_workState.IsJobRunning())
	{
		m_textureContentsLock.Unlock();
		if (GetDimensionsByFileDDS(pFilename, rWidth, rHeight))
		{
			CryAutoLock<CIGCriticalSection> lock(m_textureContentsLock);
			TTextureCacheItem& item = m_textureContents[key];
			item.m_width = rWidth;
			item.m_height = rHeight;
			return true;
		}
		return false;
	}

	rWidth = it->second.m_width;
	rHeight = it->second.m_height;
	m_textureContentsLock.Unlock();
	return true;
}

void CAssetManager::DebugGUI_ForEachTexture(bool includeUnloaded, const CigFunction<void(const SDebugGUI_TextureCacheEntry&)>& cb) const
{
	CryAutoLock<CIGCriticalSection> lock(m_textureContentsLock);
	for (const std::pair<const CStringHash, TTextureCacheItem>& pair : m_textureContents)
	{
		const CStringHash key = pair.first;
		const TTextureCacheItem item = pair.second;
		if (!item.m_entries.empty() || includeUnloaded)
		{
			int state = 2;
			if (!item.m_entries.empty())
			{
				state = (item.m_workState.IsJobRunning()) ? 1 : 0;
			}
			const int deviceDataSize = (item.m_texturePtr != nullptr) ? static_cast<int>(item.m_texturePtr->GetDeviceDataSize()) : 0;
			const char* pFilename = (key.c_str() != nullptr) ? key.c_str() : "";
			const int textureId = (item.m_texturePtr != nullptr) ? item.m_texturePtr->GetID() : -1;

			const SDebugGUI_TextureCacheEntry entry
			{
				static_cast<SDebugGUI_TextureCacheEntry::EState>(state),
				item.m_entries.size(),
				item.m_width,
				item.m_height,
				deviceDataSize,
				textureId,
				CryStackStringT<char, 512>(pFilename)
			};
			cb(entry);
		}
	}
}

void CAssetManager::DebugGUI_ForEachMaterial(const CigFunction<void(const SDebugGUI_MaterialCacheEntry&)>& cb) const
{
	CryAutoLock<CIGCriticalSection> lock(m_materialContentsLock);
	for (const std::pair<const CStringHash, TMaterialCacheItem>& pair : m_materialContents)
	{
		const CStringHash key = pair.first;
		const TMaterialCacheItem item = pair.second;
		if (!item.m_entries.empty())
		{
			const bool isLoading = item.m_workState.IsJobRunning();
			const char* pFilename = (key.c_str() != nullptr) ? key.c_str() : "";
			const SDebugGUI_MaterialCacheEntry entry
			{
				isLoading,
				CryStackStringT<char, 512>(pFilename)
			};
			cb(entry);
		}
	}
}

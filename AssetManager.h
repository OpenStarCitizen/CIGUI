#pragma once

#include <CryCore/Containers/CigFunction.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryCore/smartptr.h>
#include <CryThreading/CigCriticalSection.h>
#include <CryThreading/IJobManager.h>
#include <ICIGUI/IAssetManager.h>
#include <unordered_map>
#include <unordered_set>

struct IMaterial;
struct ITexture;

class CAssetManager final : public IAssetManager
{
public:
	struct TTextureCacheItem
	{
		SBackgroundWorkState m_workState;
		std::unordered_set<ITextureCacheEntry*> m_entries;
		_smart_ptr<ITexture> m_texturePtr;
		unsigned int m_width = 0;
		unsigned int m_height = 0;
	};

	struct TMaterialCacheItem
	{
		SBackgroundWorkState m_workState;
		std::unordered_set<IMaterialCacheEntry*> m_entries;
		_smart_ptr<IMaterial> m_materialPtr;
	};

	CAssetManager();
	virtual ~CAssetManager() override = default;

	void DrawDebug();

	virtual void AddTextureEntry(const char* pFilename, ITextureCacheEntry* pEntry) override;
	virtual void AddMaterialEntry(const char* pFilename, IMaterialCacheEntry* pEntry) override;
	virtual void RemoveTextureEntry(const char* pFilename, ITextureCacheEntry* pEntry) override;
	virtual void RemoveMaterialEntry(const char* pFilename, IMaterialCacheEntry* pEntry) override;
	virtual bool GetDimensionsDDS(const char* pFilename, unsigned int& rWidth, unsigned int& rHeight) override;
	virtual void DebugGUI_ForEachTexture(bool includeUnloaded, const CigFunction<void(const SDebugGUI_TextureCacheEntry&)>& cb) const override;
	virtual void DebugGUI_ForEachMaterial(const CigFunction<void(const SDebugGUI_MaterialCacheEntry&)>& cb) const override;
	virtual SDebugGUI_DebugVariables* DebugGUI_GetVariables() override { return &m_debugVariables; }

private:
	SDebugGUI_DebugVariables m_debugVariables;
	std::unordered_map<CStringHash, TTextureCacheItem> m_textureContents;
	mutable CIGCriticalSection m_textureContentsLock;
	size_t m_totalAllocatedTextureSize;
	std::unordered_map<CStringHash, TMaterialCacheItem> m_materialContents;
	mutable CIGCriticalSection m_materialContentsLock;
};

#pragma once

#include <array>
#include <memory>
#include <unordered_map>

namespace Terathon
{
namespace Slug
{
struct AlbumHeader;
class CompiledStorage;
struct FontHeader;
}
}

struct IMaterial;
struct ITexture;
enum EGPUFormat : int;

struct EBuildingBlocks_PaintMaterialType
{
	enum Enum : uint8
	{
		Default = 0,
		Strokes = 1,
		EvenOdd = 2,
		StrokesAndEvenOdd = 3,
		Gradients = 4,
		StrokesAndGradients = 5,
		EvenOddAndGradients = 6,
		StrokesEvenOddAndGradients = 7,
		Image = 8,
		NUM = 9,
	};
};

struct SSlugFileData
{
	bool Load(const CryStringT<char>& slugFilePath);

	char* m_storage = nullptr;
	void* m_data = nullptr;
	size_t m_size = 0;
	uint32 m_refCount = 1;
};

struct SSlugTextureData
{
	_smart_ptr<ITexture> m_pCurveTexture;
	Vec2_tpl<float> m_currentCurveTextureSize = Vec2_tpl<float>(0.0f, 0.0f);
	_smart_ptr<ITexture> m_pBandTexture;
	Vec2_tpl<float> m_currentBandTextureSize = Vec2_tpl<float>(0.0f, 0.0f);
	CryStringT<char> m_filename;
	uint32 m_refCount = 1;
};

class CPaintManager
{
public:
	struct SSlugCompiledStorageData
	{
		std::unique_ptr<Terathon::Slug::CompiledStorage> m_pStorage;
		int m_startFrameId = -1;
		CIGExclusiveAccessCheck m_accessCheck{ "m_accessCheck" };
	};

protected:
	CPaintManager();
	virtual ~CPaintManager() = default;

public:
	static CPaintManager* ref();
	static void Shutdown();

	void Update();

	const Terathon::Slug::FontHeader* GetFontHeader(const CryStringT<char>& fontFilePath);
	const Terathon::Slug::AlbumHeader* GetAlbumHeader(const CryStringT<char>& svgFilePath);

	const _smart_ptr<IMaterial>& GetMaterial(const uint8 type) const;

	SSlugTextureData* GetOrCreateTextureDataFromFile(const CryStringT<char>& filename);
	SSlugTextureData* GetOrCreateTextureData(
		const CryStringT<char>& name,
		const uint32 curveTextureWidth,
		const uint32 curveTextureHeight,
		void* curveTextureData,
		const bool floatFlag,
		const uint32 bandTextureWidth,
		const uint32 bandTextureHeight,
		void* bandTextureData);

	bool UpdateTextureData(
		const CryStringT<char>& name,
		const uint32 curveTextureWidth,
		const uint32 curveTextureHeight,
		void* curveTextureData,
		const bool floatFlag,
		const uint32 bandTextureWidth,
		const uint32 bandTextureHeight,
		void* bandTextureData);

	bool UpdateTextureData(const CryStringT<char>& name, _smart_ptr<ITexture> pTextureData);
	bool ClearTextureData(const CryStringT<char>& name);

	void ReleaseSlugFile(const CryStringT<char>& filename);
	void ReleaseTextureData(const CryStringT<char>& filename);

private:
	_smart_ptr<ITexture> CreateSLUGTexture(
		const uint32 width,
		const uint32 height,
		void* data,
		const EGPUFormat format);

public:
	static CPaintManager* m_pInstance;

	std::unordered_map<CStringHash, SSlugFileData> m_fileMap;
	std::unordered_map<CStringHash, SSlugTextureData> m_textureMap;
	std::array<_smart_ptr<IMaterial>, static_cast<size_t>(EBuildingBlocks_PaintMaterialType::Enum::NUM)> m_materialArray;
	std::array<SSlugCompiledStorageData, 254> m_compiledStorageArray;
	CIGCriticalSection m_lock;
	CIGExclusiveAccessCheck m_accessCheck{ "m_accessCheck" };
};

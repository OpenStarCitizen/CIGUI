#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "PaintObjectHandle.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/CryString.h>
#include <CryCore/SmartPtr.h>
#include <CryRenderer/ITexture.h>
#include <CryString/CryFixedString.h>
#include <vector>

class CBuildingBlocks_TextSceneNode;
class CLocString;
struct IEntityComponentUIPaintRenderNode;

class CBuildingBlocks_TextPaintRenderer : public CBuildingBlocks_BasePaintRenderer
{
	friend class CBuildingBlocks_TextSceneNode;

public:
	struct SPaintImageTag : public ITextureCacheEntry
	{
		SPaintImageTag(const char* path, int charOffset, int placeholderIndex, uint16& rImageCounter)
			: m_path(path)
			, m_imageCounter(rImageCounter)
			, m_characterOffset(charOffset)
			, m_placeholderIndex(placeholderIndex)
		{
		}

		SPaintImageTag(const SPaintImageTag&) = default;
		SPaintImageTag(SPaintImageTag&&) noexcept = default;
		virtual ~SPaintImageTag() override = default;

		CryStringT<char> m_path;
		uint16& m_imageCounter;
		int m_characterOffset = 0;
		int m_placeholderIndex = 0;
		TPaintObjectHandle m_handle;
		_smart_ptr<ITexture> m_texturePtr;

	private:
		virtual bool KeepCPUVersion() const override
		{
			return true;
		}

		virtual void OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr) override;
	};

	CBuildingBlocks_TextPaintRenderer(
		CBuildingBlocks_TextSceneNode& rSceneNode,
		IEntityComponentUIPaintRenderNode& rRenderNode)
		: CBuildingBlocks_BasePaintRenderer(rSceneNode, rRenderNode)
		, m_rTextNode(&rSceneNode)
	{
	}

	virtual ~CBuildingBlocks_TextPaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1380997204u;
	}

	virtual uint32 GetType() const override
	{
		return 1380997204u;
	}

	virtual void PrepareUpdate() override;

	int ProcessImgTag(const CryStackStringT<wchar_t, 512>& imgTag, int charOffset);
	void UpdateImageTags(bool forceUpdate);
	void ClearImageTags();
	void SetMaxTextLength(int newLength);
	void UpdateLayoutFormat(bool forceUpdate);
	void UpdateTextContent(const CLocString& rLocString);
	void UpdateRenderInfo();

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;

private:
	void CreateImagesFromTags();

	CBuildingBlocks_TextSceneNode* m_rTextNode = nullptr;
	TPaintObjectHandle m_textHandle;
	std::vector<SPaintImageTag> m_imageTags;
	uint16 m_imageCounter = 0;
	bool m_customFormatting = true;
};

#pragma once

#include "AssetManager.h"
#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include <CryCore/SmartPtr.h>
#include <CryMath/Cry_Color.h>
#include <CryRenderer/ITexture.h>
#include <CryString/CryFixedString.h>
#include <CryString/CryString.h>
#include <vector>

class CBuildingBlocks_ImageFlashRenderer
	: public CBuildingBlocks_BaseFlashRenderer
	, public ITextureCacheEntry
{
public:
	CBuildingBlocks_ImageFlashRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksFlashService& rFlashService)
		: CBuildingBlocks_BaseFlashRenderer(rSceneNode, rFlashService)
	{
		const CryStackStringT<char, 512> imagePath = BuildingBlocksImageHelper::MakeValidImagePath(
			m_rSceneNode->GetField(EBuildingBlocksStringField::ImagePath).c_str());
		AddTextureCacheEntry(imagePath);
	}

	virtual ~CBuildingBlocks_ImageFlashRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1279675721u;
	}

	virtual uint32 GetType() const override
	{
		return 1279675721u;
	}

	virtual void Update() override;
	virtual const char* GetFlashClassName() const override;
	virtual void PopulateFlashObject(IFlashVariableObject& rParams) const override;

	Color_tpl<float> GetPixelColour(float nx, float ny) const;

protected:
	virtual bool KeepCPUVersion() const override
	{
		return true;
	}

	virtual void OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr) override
	{
		m_texturePtr = texturePtr;
	}

private:
	void UpdateImagePath();
	void UpdateSize();
	void AddTextureCacheEntry(const CryStackStringT<char, 512>& rImagePath);

	_smart_ptr<ITexture> m_texturePtr;
	mutable std::vector<unsigned char> m_rbgaImage;
	CryStringT<char> m_filename;
};

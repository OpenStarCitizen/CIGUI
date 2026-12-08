#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/CryString.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryString/CryFixedString.h>
#include <memory>
#include <vector>

class CBuildingBlocks_TextSceneNode;
class CLocString;
struct IBuildingBlocksFlashService;
struct IFlashVariableObject;

struct SImageTag
{
	CryStringT<char> m_path;
	int m_characterOffset = 0;
	std::shared_ptr<IFlashVariableObject> m_flashObject;
	float m_imageWidth = 8.0f;
	float m_imageHeight = 10.0f;
	ColorB m_color = ColorB(255, 66, 255, 255);
	bool m_isVisible = true;
};

class CBuildingBlocks_TextFlashRenderer : public CBuildingBlocks_BaseFlashRenderer
{
	friend class CBuildingBlocks_TextSceneNode;

public:
	CBuildingBlocks_TextFlashRenderer(CBuildingBlocks_TextSceneNode& rSceneNode, IBuildingBlocksFlashService& rFlashService)
		: CBuildingBlocks_BaseFlashRenderer(rSceneNode, rFlashService)
		, m_rTextNode(&rSceneNode)
	{
	}

	virtual ~CBuildingBlocks_TextFlashRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279678548u;
	}

	virtual uint32 GetType() const override
	{
		return 1279678548u;
	}

	virtual void PrepareUpdate() override;
	virtual void OnSetFlashObject(IFlashVariableObject* pVarObject) override;

	void SetTextfieldSize(const Vec3_tpl<float>& sz);
	void SetTextfieldPos(const Vec3_tpl<float>& pos);
	void SetCaretIndex(int index);
	void UpdateEditable();
	void CreateImagesFromTags();
	void UpdateImageTags();
	void ProcessImgTag(const CryStackStringT<wchar_t, 512>& imgTag, int charOffset);
	void ProcessSectionFormats(IFlashVariableObject* pTextField);
	Vec3_tpl<float> GetAutosizeDimensions();
	void UpdateDisplayProperties();
	void UpdateFormatProperties();
	void SetTextContent(const CLocString& content);
	Vec3_tpl<float> GetTextDimensions();
	void SetSelectionBkgColor(const ColorB& newCol);
	void SetWideCursorColor(const ColorB& newCol);

private:
	CBuildingBlocks_TextSceneNode* m_rTextNode = nullptr;
	std::shared_ptr<IFlashVariableObject> m_formatVarObjPtr;
	std::shared_ptr<IFlashVariableObject> m_textFieldObjPtr;
	bool m_updateFormatProperties = false;
	std::vector<SImageTag> m_imageTags;
	bool m_createImageTags = false;
	int m_imageflashObjCounter = 0;
	float m_fImageWidth = 8.0f;
	float m_fImageHeight = 10.0f;
	int m_currentVisibleTextLength = 0;
	int m_imageTagRecursionCount = 0;
	bool m_bAllowCustomFormatting = true;
};

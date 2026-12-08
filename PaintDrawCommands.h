#pragma once

#include "BinkVideoManager.h"
#include "PaintClippingData.h"
#include "PaintCommandBuffer.h"
#include "PaintTextFormatDirective.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryMath/Cry_Geo.h>
#include <memory>
#include <vector>

struct IPaintRenderObject;

namespace EBuildingBlocks_Axis
{
	enum Enum : uint32;
}

namespace EBuildingBlocks_ImageScalingMethod
{
	enum Enum : uint32;
}

namespace EBuildingBlocks_PaintLineSettings
{
	enum ELineCap : uint8;
	enum ELineJoins : uint8;
}

namespace EBuildingBlocks_TextAlignment
{
	enum Enum : uint32;
}

namespace EBuildingBlocks_VerticalTextAlignment
{
	enum Enum : uint8;
}

namespace EBuildingBlocks_PaintDrawCommands
{
	enum Enum : uint8
	{
		SetTransform = 0,
		SetAlpha = 1,
		SetVisible = 2,
		UpdateRenderInfo = 3,
		ResetTextLayoutData = 4,
		UpdateTextContent = 5,
		SetTextMaxLength = 6,
		SetTextFontSize = 7,
		SetTextColor = 8,
		SetTextLeading = 9,
		SetTextTracking = 10,
		SetTextKerning = 11,
		SetTextFormat = 12,
		SetTextMultiline = 13,
		SetupTextPlaceholders = 14,
		ApplyTextAutoFontSize = 15,
		ApplyTextFormatDirectives = 16,
		SquishTextToParent = 17,
		CalculateTextDimensions = 18,
		CalculateTextOffset = 19,
		SetImageColor = 20,
		SetImageSize = 21,
		SetImagePositionOffset = 22,
		FlipImage = 23,
		SetMovieSize = 24,
		SetMovieHandle = 25,
		SetSVGPictureIndex = 26,
		SVGColorOverride = 27,
		SetSVGMirrorTransform = 28,
		SetSVGViewScaleVector = 29,
		BeginDraw = 30,
		MoveTo = 31,
		LineTo = 32,
		CurveTo = 33,
		EndDraw = 34,
		ReverseShapeSegment = 35,
		SetFillColor = 36,
		SetFillLineGradient = 37,
		SetFillCircleGradient = 38,
		SetLineStyle = 39,
		SetStrokeExtent = 40
	};
}

struct IBuildingBlocks_PaintCommand
{
	virtual void Execute(IPaintRenderObject* pPaint) = 0;
	virtual void WriteToBuffer(SPaintCommandBuffer& buffer) const = 0;
	virtual EBuildingBlocks_PaintDrawCommands::Enum GetType() const = 0;
};

using IBuildingBlocks_PaintCommandPtr = std::unique_ptr<IBuildingBlocks_PaintCommand>;

struct SBuildingBlocks_PaintSetTransformCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTransformCommand() = default;
	SBuildingBlocks_PaintSetTransformCommand(
		const Matrix34_tpl<float>& previewSceneTransform,
		const Matrix34_tpl<float>& sceneNodeTransform,
		const Quat_tpl<float>& nodeRotation,
		const Vec3_tpl<float>& nodePivot)
		: m_previewSceneTransform(previewSceneTransform)
		, m_sceneNodeTransform(sceneNodeTransform)
		, m_nodeRotation(nodeRotation)
		, m_nodePivot(nodePivot)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTransform;
	}

	Matrix34_tpl<float> m_previewSceneTransform;
	Matrix34_tpl<float> m_sceneNodeTransform;
	Quat_tpl<float> m_nodeRotation;
	Vec3_tpl<float> m_nodePivot;
};

struct SBuildingBlocks_PaintSetAlphaCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetAlphaCommand() = default;
	explicit SBuildingBlocks_PaintSetAlphaCommand(float alpha)
		: m_alpha(alpha)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetAlpha;
	}

	float m_alpha;
};

struct SBuildingBlocks_PaintSetVisibleCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetVisibleCommand() = default;
	explicit SBuildingBlocks_PaintSetVisibleCommand(bool visible)
		: m_visible(visible)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetVisible;
	}

	bool m_visible;
};

struct SBuildingBlocks_PaintUpdateRenderInfoCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintUpdateRenderInfoCommand() = default;
	SBuildingBlocks_PaintUpdateRenderInfoCommand(
		const Vec3_tpl<float>& contentSize,
		const SBuildingBlocks_PaintClippingData& clippingData)
		: m_contentSize(contentSize)
		, m_clippingData(clippingData)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::UpdateRenderInfo;
	}

	Vec3_tpl<float> m_contentSize;
	SBuildingBlocks_PaintClippingData m_clippingData;
};

struct SBuildingBlocks_PaintResetLayoutDataCommand : public IBuildingBlocks_PaintCommand
{
	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::ResetTextLayoutData;
	}
};

struct SBuildingBlocks_PaintUpdateTextCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintUpdateTextCommand() = default;
	explicit SBuildingBlocks_PaintUpdateTextCommand(const CryStringT<wchar_t>& string)
		: m_string(string)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override;
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::UpdateTextContent;
	}

	CryStringT<wchar_t> m_string;
};

struct SBuildingBlocks_PaintSetTextMaxStringLengthCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextMaxStringLengthCommand() = default;
	explicit SBuildingBlocks_PaintSetTextMaxStringLengthCommand(int maxStringLength)
		: m_maxStringLength(maxStringLength)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextMaxLength;
	}

	int m_maxStringLength;
};

struct SBuildingBlocks_PaintSetTextFontSizeCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextFontSizeCommand() = default;
	SBuildingBlocks_PaintSetTextFontSizeCommand(float fontSize, float fontStyleScaler)
		: m_fontSize(fontSize)
		, m_fontStyleScaler(fontStyleScaler)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextFontSize;
	}

	float m_fontSize;
	float m_fontStyleScaler;
};

struct SBuildingBlocks_PaintSetTextColorCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextColorCommand() = default;
	explicit SBuildingBlocks_PaintSetTextColorCommand(const Color_tpl<uint8>& textColor)
		: m_textColor(textColor)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextColor;
	}

	Color_tpl<uint8> m_textColor;
};

struct SBuildingBlocks_PaintSetTextLeadingCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextLeadingCommand() = default;
	SBuildingBlocks_PaintSetTextLeadingCommand(float lineSpacing, float fontLeadingModifier, float fontSize)
		: m_lineSpacing(lineSpacing)
		, m_fontLeadingModifier(fontLeadingModifier)
		, m_fontSize(fontSize)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextLeading;
	}

	float m_lineSpacing;
	float m_fontLeadingModifier;
	float m_fontSize;
};

struct SBuildingBlocks_PaintSetTextTrackingCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextTrackingCommand() = default;
	SBuildingBlocks_PaintSetTextTrackingCommand(float letterSpacing, float fontSize)
		: m_letterSpacing(letterSpacing)
		, m_fontSize(fontSize)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextTracking;
	}

	float m_letterSpacing;
	float m_fontSize;
};

struct SBuildingBlocks_PaintSetTextKerningCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextKerningCommand() = default;
	explicit SBuildingBlocks_PaintSetTextKerningCommand(bool textKerning)
		: m_textKerning(textKerning)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextKerning;
	}

	bool m_textKerning;
};

struct SBuildingBlocks_PaintSetTextFormatCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextFormatCommand() = default;
	SBuildingBlocks_PaintSetTextFormatCommand(
		bool isBold,
		bool isItalic,
		bool isUnderline,
		EBuildingBlocks_TextAlignment::Enum horizontalAlignment,
		EBuildingBlocks_VerticalTextAlignment::Enum verticalAlignment)
		: m_isBold(isBold)
		, m_isItalic(isItalic)
		, m_isUnderline(isUnderline)
		, m_horizontalAlignment(horizontalAlignment)
		, m_verticalAlignment(verticalAlignment)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextFormat;
	}

	bool m_isBold;
	bool m_isItalic;
	bool m_isUnderline;
	EBuildingBlocks_TextAlignment::Enum m_horizontalAlignment;
	EBuildingBlocks_VerticalTextAlignment::Enum m_verticalAlignment;
};

struct SBuildingBlocks_PaintSetTextMultilineCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetTextMultilineCommand() = default;
	explicit SBuildingBlocks_PaintSetTextMultilineCommand(bool multiline)
		: m_multiline(multiline)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetTextMultiline;
	}

	bool m_multiline;
};

struct SBuildingBlocks_PaintSetupTextPlaceholdersCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetupTextPlaceholdersCommand() = default;
	SBuildingBlocks_PaintSetupTextPlaceholdersCommand(
		uint32 placeholderBase,
		const std::vector<Vec2_tpl<float>, TempAllocator<Vec2_tpl<float>>>& placeholderSizes);

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override;
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetupTextPlaceholders;
	}

	uint32 m_placeholderBase;
	std::vector<Vec2_tpl<float>> m_placeholderSizes;
};

struct SBuildingBlocks_PaintApplyTextAutoFontSizeCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintApplyTextAutoFontSizeCommand() = default;
	SBuildingBlocks_PaintApplyTextAutoFontSizeCommand(
		const Vec3_tpl<float>& contentSize,
		float lineSpacing,
		float fontLeadingModifier)
		: m_contentSize(contentSize)
		, m_lineSpacing(lineSpacing)
		, m_fontLeadingModifier(fontLeadingModifier)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::ApplyTextAutoFontSize;
	}

	Vec3_tpl<float> m_contentSize;
	float m_lineSpacing;
	float m_fontLeadingModifier;
};

struct SBuildingBlocks_PaintApplyTextFormatDirectivesCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintApplyTextFormatDirectivesCommand() = default;
	explicit SBuildingBlocks_PaintApplyTextFormatDirectivesCommand(
		const std::vector<SPaintTextFormatDirective, TempAllocator<SPaintTextFormatDirective>>& rFormatDirectiveList);

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override;
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::ApplyTextFormatDirectives;
	}

	std::vector<SPaintTextFormatDirective> m_formatDirectiveList;
};

struct SBuildingBlocks_PaintSquishTextToParentCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSquishTextToParentCommand() = default;
	SBuildingBlocks_PaintSquishTextToParentCommand(
		const Vec3_tpl<float>& parentSize,
		EBuildingBlocks_Axis::Enum squashAxis,
		const Vec3_tpl<float>& nodeSize)
		: m_parentSize(parentSize)
		, m_squashAxis(squashAxis)
		, m_nodeSize(nodeSize)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SquishTextToParent;
	}

	Vec3_tpl<float> m_parentSize;
	EBuildingBlocks_Axis::Enum m_squashAxis;
	Vec3_tpl<float> m_nodeSize;
};

struct SBuildingBlocks_PaintCalculateTextDimensionsCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintCalculateTextDimensionsCommand() = default;
	explicit SBuildingBlocks_PaintCalculateTextDimensionsCommand(float maxSpan)
		: m_maxSpan(maxSpan)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::CalculateTextDimensions;
	}

	float m_maxSpan;
};

struct SBuildingBlocks_PaintCalculateTextOffsetCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintCalculateTextOffsetCommand() = default;
	SBuildingBlocks_PaintCalculateTextOffsetCommand(
		const Vec3_tpl<float>& contentSize,
		const Vec3_tpl<float>& contentOffset,
		float fullFontSize,
		float leftMarginModifier,
		float topMarginModifier)
		: m_contentSize(contentSize)
		, m_contentOffset(contentOffset)
		, m_fullFontSize(fullFontSize)
		, m_leftMarginModifier(leftMarginModifier)
		, m_topMarginModifier(topMarginModifier)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::CalculateTextOffset;
	}

	Vec3_tpl<float> m_contentSize;
	Vec3_tpl<float> m_contentOffset;
	float m_fullFontSize;
	float m_leftMarginModifier;
	float m_topMarginModifier;
};

struct SBuildingBlocks_PaintSetImageColorCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetImageColorCommand() = default;
	explicit SBuildingBlocks_PaintSetImageColorCommand(const Color_tpl<uint8>& color)
		: m_color(color)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetImageColor;
	}

	Color_tpl<uint8> m_color;
};

struct SBuildingBlocks_PaintSetImageSizeCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetImageSizeCommand() = default;
	SBuildingBlocks_PaintSetImageSizeCommand(
		const Vec3_tpl<float>& contentSize,
		const Vec3_tpl<float>& imageSize,
		EBuildingBlocks_ImageScalingMethod::Enum scalingMethod,
		float containPositionX,
		float containPositionY)
		: m_contentSize(contentSize)
		, m_imageSize(imageSize)
		, m_scalingMethod(scalingMethod)
		, m_containPositionX(containPositionX)
		, m_containPositionY(containPositionY)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetImageSize;
	}

	Vec3_tpl<float> m_contentSize;
	Vec3_tpl<float> m_imageSize;
	EBuildingBlocks_ImageScalingMethod::Enum m_scalingMethod;
	float m_containPositionX;
	float m_containPositionY;
};

struct SBuildingBlocks_PaintSetImagePositionOffsetCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetImagePositionOffsetCommand() = default;
	explicit SBuildingBlocks_PaintSetImagePositionOffsetCommand(const Vec2_tpl<float>& offset)
		: m_offset(offset)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetImagePositionOffset;
	}

	Vec2_tpl<float> m_offset;
};

struct SBuildingBlocks_PaintFlipImageCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintFlipImageCommand() = default;
	SBuildingBlocks_PaintFlipImageCommand(bool flipHorizontal, bool flipVertical)
		: m_flipHorizontal(flipHorizontal)
		, m_flipVertical(flipVertical)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::FlipImage;
	}

	bool m_flipHorizontal;
	bool m_flipVertical;
};

struct SBuildingBlocks_PaintSetMovieSizeCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetMovieSizeCommand() = default;
	SBuildingBlocks_PaintSetMovieSizeCommand(const Vec2_tpl<int>& contentSize, const Vec2_tpl<int>& movieSize)
		: m_contentSize(contentSize)
		, m_movieSize(movieSize)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetMovieSize;
	}

	Vec2_tpl<int> m_contentSize;
	Vec2_tpl<int> m_movieSize;
};

struct SBuildingBlocks_PaintSetMovieVideoHandleCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetMovieVideoHandleCommand() = default;
	explicit SBuildingBlocks_PaintSetMovieVideoHandleCommand(TBinkVideoHandle videoHandle)
		: m_videoHandle(videoHandle)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetMovieHandle;
	}

	TBinkVideoHandle m_videoHandle;
};

struct SBuildingBlocks_PaintSetSVGPictureIndexCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetSVGPictureIndexCommand() = default;
	explicit SBuildingBlocks_PaintSetSVGPictureIndexCommand(uint32 index)
		: m_index(index)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetSVGPictureIndex;
	}

	uint32 m_index;
};

struct SBuildingBlocks_PaintSVGColorOverrideCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSVGColorOverrideCommand() = default;
	SBuildingBlocks_PaintSVGColorOverrideCommand(bool enableOverride, const Color_tpl<uint8>& color)
		: m_override(enableOverride)
		, m_color(color)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SVGColorOverride;
	}

	bool m_override;
	Color_tpl<uint8> m_color;
};

struct SBuildingBlocks_PaintSetSVGMirrorTransformCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetSVGMirrorTransformCommand() = default;
	explicit SBuildingBlocks_PaintSetSVGMirrorTransformCommand(const Vec4_tpl<float>& vec)
		: m_vec(vec)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetSVGMirrorTransform;
	}

	Vec4_tpl<float> m_vec;
};

struct SBuildingBlocks_PaintSetSVGViewScaleVectorCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetSVGViewScaleVectorCommand() = default;
	explicit SBuildingBlocks_PaintSetSVGViewScaleVectorCommand(const Vec4_tpl<float>& vec)
		: m_vec(vec)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetSVGViewScaleVector;
	}

	Vec4_tpl<float> m_vec;
};

struct SBuildingBlocks_PaintBeginDrawCommand : public IBuildingBlocks_PaintCommand
{
	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::BeginDraw;
	}
};

struct SBuildingBlocks_PaintMoveToCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintMoveToCommand() = default;
	SBuildingBlocks_PaintMoveToCommand(float x, float y, bool newSegment)
		: m_x(x)
		, m_y(y)
		, m_newSegment(newSegment)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::MoveTo;
	}

	float m_x;
	float m_y;
	bool m_newSegment;
};

struct SBuildingBlocks_PaintLineToCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintLineToCommand() = default;
	SBuildingBlocks_PaintLineToCommand(float x, float y)
		: m_x(x)
		, m_y(y)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::LineTo;
	}

	float m_x;
	float m_y;
};

struct SBuildingBlocks_PaintCurveToCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintCurveToCommand() = default;
	SBuildingBlocks_PaintCurveToCommand(float cx, float cy, float ax, float ay)
		: m_cx(cx)
		, m_cy(cy)
		, m_ax(ax)
		, m_ay(ay)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::CurveTo;
	}

	float m_cx;
	float m_cy;
	float m_ax;
	float m_ay;
};

struct SBuildingBlocks_PaintEndDrawCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintEndDrawCommand() = default;
	explicit SBuildingBlocks_PaintEndDrawCommand(const SBuildingBlocks_PaintClippingData& clippingData)
		: m_clippingData(clippingData)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::EndDraw;
	}

	SBuildingBlocks_PaintClippingData m_clippingData;
};

struct SBuildingBlocks_PaintReverseShapeSegmentCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintReverseShapeSegmentCommand() = default;
	SBuildingBlocks_PaintReverseShapeSegmentCommand(size_t index, size_t offset)
		: m_index(index)
		, m_offset(offset)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::ReverseShapeSegment;
	}

	size_t m_index;
	size_t m_offset;
};

struct SBuildingBlocks_PaintSetFillColorCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetFillColorCommand() = default;
	explicit SBuildingBlocks_PaintSetFillColorCommand(const Color_tpl<uint8>& color)
		: m_color(color)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetFillColor;
	}

	Color_tpl<uint8> m_color;
};

struct SBuildingBlocks_PaintSetFillLineGradientCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetFillLineGradientCommand() = default;
	SBuildingBlocks_PaintSetFillLineGradientCommand(
		const Color_tpl<uint8>& color,
		const Color_tpl<uint8>& colorA,
		const Color_tpl<uint8>& colorB,
		const Vec2_tpl<float>& line)
		: m_color(color)
		, m_colorA(colorA)
		, m_colorB(colorB)
		, m_line(line)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetFillLineGradient;
	}

	Color_tpl<uint8> m_color;
	Color_tpl<uint8> m_colorA;
	Color_tpl<uint8> m_colorB;
	Vec2_tpl<float> m_line;
};

struct SBuildingBlocks_PaintSetFillCircleGradientCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetFillCircleGradientCommand() = default;
	SBuildingBlocks_PaintSetFillCircleGradientCommand(
		const Color_tpl<uint8>& color,
		const Color_tpl<uint8>& colorA,
		const Color_tpl<uint8>& colorB,
		const Vec2_tpl<float>& centre,
		float radius)
		: m_color(color)
		, m_colorA(colorA)
		, m_colorB(colorB)
		, m_centre(centre)
		, m_radius(radius)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetFillCircleGradient;
	}

	Color_tpl<uint8> m_color;
	Color_tpl<uint8> m_colorA;
	Color_tpl<uint8> m_colorB;
	Vec2_tpl<float> m_centre;
	float m_radius;
};

struct SBuildingBlocks_PaintSetLineStyleCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetLineStyleCommand() = default;
	SBuildingBlocks_PaintSetLineStyleCommand(
		bool closedPath,
		float lineWidth,
		const Color_tpl<uint8>& color,
		EBuildingBlocks_PaintLineSettings::ELineJoins lineJoins,
		EBuildingBlocks_PaintLineSettings::ELineCap lineCap,
		float miterLimit,
		const std::vector<float>& dashArray,
		float dashOffset)
		: m_closedPath(closedPath)
		, m_lineWidth(lineWidth)
		, m_color(color)
		, m_lineJoins(lineJoins)
		, m_lineCap(lineCap)
		, m_miterLimit(miterLimit)
		, m_dashArray(dashArray)
		, m_dashOffset(dashOffset)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetLineStyle;
	}

	bool m_closedPath;
	float m_lineWidth;
	Color_tpl<uint8> m_color;
	EBuildingBlocks_PaintLineSettings::ELineJoins m_lineJoins;
	EBuildingBlocks_PaintLineSettings::ELineCap m_lineCap;
	float m_miterLimit;
	std::vector<float> m_dashArray;
	float m_dashOffset;
};

struct SBuildingBlocks_PaintSetStrokeExtentCommand : public IBuildingBlocks_PaintCommand
{
	SBuildingBlocks_PaintSetStrokeExtentCommand() = default;
	explicit SBuildingBlocks_PaintSetStrokeExtentCommand(float strokeExtent)
		: m_strokeExtent(strokeExtent)
	{
	}

	void Execute(IPaintRenderObject* pPaint) override;
	void WriteToBuffer(SPaintCommandBuffer& buffer) const override
	{
		buffer.WriteArg(GetType());
		buffer.WriteArg(*this);
	}
	EBuildingBlocks_PaintDrawCommands::Enum GetType() const override
	{
		return EBuildingBlocks_PaintDrawCommands::SetStrokeExtent;
	}

	float m_strokeExtent;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryMath/Cry_Vector2.h>
#include <vector>

struct IBuildingBlocksCanvasEnvironment;
struct IFlashVariableObject;
struct SBuildingBlocks_StyleDef;

struct IDrawCommand
{
	virtual ~IDrawCommand() = default;
	virtual void Execute(IFlashVariableObject& rObject) = 0;
	virtual void Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) = 0;
	virtual void ExecuteEach(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) = 0;
	virtual void ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec) = 0;
	virtual bool IsPointCommand() const = 0;
	virtual void SetColorOverride(const Color_tpl<uint8>& newColor) = 0;
	virtual void SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef) = 0;
	virtual Vec2_tpl<float> GetEndPoint() const = 0;
	virtual float CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute) = 0;
	virtual void AppendSelfToFlatList(std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList, bool includeStyleCommands, bool asCopy) = 0;
	virtual IDrawCommand* Clone() const = 0;
};

struct SDrawCommand_Base : public IDrawCommand
{
	virtual ~SDrawCommand_Base() override = default;

	virtual void Execute(IFlashVariableObject& rObject) override {}
	virtual void Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override {}
	virtual void ExecuteEach(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override {}
	virtual void ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec) override {}
	virtual bool IsPointCommand() const override { return false; }
	virtual void SetColorOverride(const Color_tpl<uint8>& newColor) override {}
	virtual void SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef) override {}
	virtual Vec2_tpl<float> GetEndPoint() const override { return Vec2_tpl<float>(0.0f, 0.0f); }
	virtual float CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute) override { return 0.0f; }
	virtual void AppendSelfToFlatList(std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList, bool includeStyleCommands, bool asCopy) override;
	virtual IDrawCommand* Clone() const override { return nullptr; }
};

struct SDrawCommand_StyleBase : public SDrawCommand_Base
{
	virtual ~SDrawCommand_StyleBase() override = default;
	virtual void AppendSelfToFlatList(std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList, bool includeStyleCommands, bool asCopy) override;
};

struct SDrawCommand_MoveTo : public SDrawCommand_Base
{
	SDrawCommand_MoveTo() = default;
	SDrawCommand_MoveTo(float x, float y)
		: m_point(x, y)
	{
	}

	virtual ~SDrawCommand_MoveTo() override = default;
	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual void Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override;
	virtual void ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec) override;
	virtual bool IsPointCommand() const override { return true; }
	virtual Vec2_tpl<float> GetEndPoint() const override;
	virtual IDrawCommand* Clone() const override;

	Vec2_tpl<float> m_point = Vec2_tpl<float>(0.0f, 0.0f);
};

struct SDrawCommand_LineTo : public SDrawCommand_Base
{
	SDrawCommand_LineTo() = default;
	SDrawCommand_LineTo(float x, float y)
		: m_point(x, y)
	{
	}

	virtual ~SDrawCommand_LineTo() override = default;
	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual void Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override;
	virtual void ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec) override;
	virtual bool IsPointCommand() const override { return true; }
	virtual Vec2_tpl<float> GetEndPoint() const override;
	virtual float CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute) override;
	virtual IDrawCommand* Clone() const override;

	Vec2_tpl<float> m_point = Vec2_tpl<float>(0.0f, 0.0f);
	float m_length = 0.0f;
};

struct SDrawCommand_CurveTo : public SDrawCommand_Base
{
	SDrawCommand_CurveTo() = default;
	SDrawCommand_CurveTo(float cx, float cy, float ax, float ay)
		: m_controlPoint(cx, cy)
		, m_point(ax, ay)
	{
	}

	virtual ~SDrawCommand_CurveTo() override = default;
	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual void Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override;
	virtual void ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec) override;
	virtual bool IsPointCommand() const override { return true; }
	virtual Vec2_tpl<float> GetEndPoint() const override;
	virtual float CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute) override;
	virtual IDrawCommand* Clone() const override;

	Vec2_tpl<float> m_controlPoint = Vec2_tpl<float>(0.0f, 0.0f);
	Vec2_tpl<float> m_point = Vec2_tpl<float>(0.0f, 0.0f);
	float m_length = 0.0f;
};

struct SDrawCommand_SetLineStyle : public SDrawCommand_StyleBase
{
	SDrawCommand_SetLineStyle() = default;
	SDrawCommand_SetLineStyle(
		float strokeWidth,
		uint32 strokeColor,
		EBuildingBlocks_ColorStyle::Enum strokeColorStyle = EBuildingBlocks_ColorStyle::LAST,
		bool hinting = false,
		EBuildingBlocks_LineScaleStyle::Enum lineScaling = EBuildingBlocks_LineScaleStyle::Normal,
		EBuildingBlocks_StrokeCapStyle::Enum capStyle = EBuildingBlocks_StrokeCapStyle::Round,
		EBuildingBlocks_StrokeJointStyle::Enum jointStyle = EBuildingBlocks_StrokeJointStyle::Round,
		float miterLimit = 3.0f)
		: m_strokeWidth(strokeWidth)
		, m_strokeColor(strokeColor)
		, m_strokeColorStyle(strokeColorStyle)
		, m_hinting(hinting)
		, m_lineScaling(lineScaling)
		, m_jointStyle(jointStyle)
		, m_capStyle(capStyle)
		, m_miterLimit(miterLimit)
	{
	}

	SDrawCommand_SetLineStyle(
		float strokeWidth,
		const ColorB& color,
		EBuildingBlocks_ColorStyle::Enum strokeColorStyle = EBuildingBlocks_ColorStyle::LAST,
		bool hinting = false,
		EBuildingBlocks_LineScaleStyle::Enum lineScaling = EBuildingBlocks_LineScaleStyle::Normal,
		EBuildingBlocks_StrokeCapStyle::Enum capStyle = EBuildingBlocks_StrokeCapStyle::Round,
		EBuildingBlocks_StrokeJointStyle::Enum jointStyle = EBuildingBlocks_StrokeJointStyle::Round,
		float miterLimit = 3.0f)
		: m_strokeWidth(strokeWidth)
		, m_strokeColor((static_cast<uint32>(color.a) << 24) | (static_cast<uint32>(color.r) << 16) | (static_cast<uint32>(color.g) << 8) | static_cast<uint32>(color.b))
		, m_strokeColorStyle(strokeColorStyle)
		, m_hinting(hinting)
		, m_lineScaling(lineScaling)
		, m_jointStyle(jointStyle)
		, m_capStyle(capStyle)
		, m_miterLimit(miterLimit)
	{
	}

	virtual ~SDrawCommand_SetLineStyle() override = default;
	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual void SetColorOverride(const Color_tpl<uint8>& newColor) override;
	virtual void SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef) override;
	virtual IDrawCommand* Clone() const override;
	bool IsEqual(const SDrawCommand_SetLineStyle& rOther) const;

	float m_strokeWidth = 1.0f;
	uint32 m_strokeColor = 0xFFFFFFFFu;
	EBuildingBlocks_ColorStyle::Enum m_strokeColorStyle = EBuildingBlocks_ColorStyle::LAST;
	bool m_hinting = false;
	EBuildingBlocks_LineScaleStyle::Enum m_lineScaling = EBuildingBlocks_LineScaleStyle::Normal;
	EBuildingBlocks_StrokeJointStyle::Enum m_jointStyle = EBuildingBlocks_StrokeJointStyle::Round;
	EBuildingBlocks_StrokeCapStyle::Enum m_capStyle = EBuildingBlocks_StrokeCapStyle::Round;
	float m_miterLimit = 3.0f;
};

struct SDrawCommand_BeginFill : public SDrawCommand_StyleBase
{
	SDrawCommand_BeginFill() = default;
	SDrawCommand_BeginFill(
		uint32 fillColor,
		EBuildingBlocks_ColorStyle::Enum fillColorStyle = EBuildingBlocks_ColorStyle::LAST)
		: m_fillColor(fillColor)
		, m_fillColorStyle(fillColorStyle)
	{
	}

	SDrawCommand_BeginFill(
		const ColorB& fillColor,
		EBuildingBlocks_ColorStyle::Enum fillColorStyle = EBuildingBlocks_ColorStyle::LAST)
		: m_fillColor((static_cast<uint32>(fillColor.a) << 24) | (static_cast<uint32>(fillColor.r) << 16) | (static_cast<uint32>(fillColor.g) << 8) | static_cast<uint32>(fillColor.b))
		, m_fillColorStyle(fillColorStyle)
	{
	}

	virtual ~SDrawCommand_BeginFill() override = default;
	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual void SetColorOverride(const Color_tpl<uint8>& newColor) override;
	virtual void SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef) override;
	virtual IDrawCommand* Clone() const override;

	uint32 m_fillColor = 0xFFFFFFFFu;
	EBuildingBlocks_ColorStyle::Enum m_fillColorStyle = EBuildingBlocks_ColorStyle::LAST;
};

struct SDrawCommand_EndFill : public SDrawCommand_StyleBase
{
	virtual ~SDrawCommand_EndFill() override = default;
	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual IDrawCommand* Clone() const override;
};

struct SDrawCommand_Batch : public SDrawCommand_Base
{
	SDrawCommand_Batch() = default;
	SDrawCommand_Batch(const SDrawCommand_Batch& rOther);
	SDrawCommand_Batch& operator=(const SDrawCommand_Batch& rOther);
	virtual ~SDrawCommand_Batch() override;

	virtual void Execute(IFlashVariableObject& rObject) override;
	virtual void Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override;
	virtual void ExecuteEach(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t) override;
	virtual void ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec) override;
	virtual bool IsPointCommand() const override { return true; }
	virtual void SetColorOverride(const Color_tpl<uint8>& newColor) override;
	virtual void SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef) override;
	virtual Vec2_tpl<float> GetEndPoint() const override;
	virtual float CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute) override;
	virtual void AppendSelfToFlatList(std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList, bool includeStyleCommands, bool asCopy) override;
	virtual IDrawCommand* Clone() const override;

	void SetDrawCommands(const std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& commands, bool preComputeLength);
	void ClearDrawCommands();
	void PreDraw(IFlashVariableObject& rObject) const;
	void Copy(const SDrawCommand_Batch& rOther);

	std::vector<IDrawCommand*> m_commands;
	SDrawCommand_BeginFill* m_fillCommand = nullptr;
	SDrawCommand_SetLineStyle* m_strokeCommand = nullptr;
	float m_length = FLT_MIN;
	uint16 m_groupId = 0;
	bool m_drawFullAlways = false;
	bool m_executeAlways = false;
	bool m_keepBatched = false;
};

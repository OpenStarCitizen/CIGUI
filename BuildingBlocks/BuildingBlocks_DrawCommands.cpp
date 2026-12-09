#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_DrawCommands.h"

#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryFlash/IFlashPlayer.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cmath>

namespace
{
	IFlashVariableObject::ELineScaling ConvertLineScaling(EBuildingBlocks_LineScaleStyle::Enum scaling)
	{
		switch (scaling)
		{
		case EBuildingBlocks_LineScaleStyle::None:
			return IFlashVariableObject::ELineScaling::None;
		case EBuildingBlocks_LineScaleStyle::Normal:
			return IFlashVariableObject::ELineScaling::Normal;
		case EBuildingBlocks_LineScaleStyle::Vertical:
			return IFlashVariableObject::ELineScaling::Vertical;
		case EBuildingBlocks_LineScaleStyle::Horizontal:
			return IFlashVariableObject::ELineScaling::Horizontal;
		default:
			return IFlashVariableObject::ELineScaling::Normal;
		}
	}

	IFlashVariableObject::ELineCap ConvertLineCap(EBuildingBlocks_StrokeCapStyle::Enum cap)
	{
		switch (cap)
		{
		case EBuildingBlocks_StrokeCapStyle::None:
			return IFlashVariableObject::ELineCap::None;
		case EBuildingBlocks_StrokeCapStyle::Round:
			return IFlashVariableObject::ELineCap::Round;
		case EBuildingBlocks_StrokeCapStyle::Square:
			return IFlashVariableObject::ELineCap::Square;
		default:
			return IFlashVariableObject::ELineCap::Round;
		}
	}

	IFlashVariableObject::ELineJoins ConvertLineJoins(EBuildingBlocks_StrokeJointStyle::Enum joint)
	{
		switch (joint)
		{
		case EBuildingBlocks_StrokeJointStyle::Round:
			return IFlashVariableObject::ELineJoins::Round;
		case EBuildingBlocks_StrokeJointStyle::Bevel:
			return IFlashVariableObject::ELineJoins::Bevel;
		case EBuildingBlocks_StrokeJointStyle::Miter:
			return IFlashVariableObject::ELineJoins::Miter;
		default:
			return IFlashVariableObject::ELineJoins::Round;
		}
	}

	Vec2 TransformPoint2D(const Matrix33_tpl<float>& rMatrix, const Vec2_tpl<float>& rPoint)
	{
		return Vec2(
			rMatrix.m00 * rPoint.x + rMatrix.m01 * rPoint.y + rMatrix.m02,
			rMatrix.m10 * rPoint.x + rMatrix.m11 * rPoint.y + rMatrix.m12);
	}

	uint32 ApplyOverrideColorARGB(uint32 currentColor, const Color_tpl<uint8>& newColor)
	{
		const float alphaFactor = static_cast<float>(newColor.a) / 255.0f;
		const uint8 alphaByte = (alphaFactor < 1.0f)
			? static_cast<uint8>(static_cast<float>((currentColor >> 24) & 0xFFu) * alphaFactor)
			: newColor.a;
		return (static_cast<uint32>(alphaByte) << 24)
			| (static_cast<uint32>(newColor.r) << 16)
			| (static_cast<uint32>(newColor.g) << 8)
			| static_cast<uint32>(newColor.b);
	}
}

void SDrawCommand_Base::AppendSelfToFlatList(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList,
	bool includeStyleCommands,
	bool asCopy)
{
	rOutList.push_back(asCopy ? Clone() : this);
}

void SDrawCommand_StyleBase::AppendSelfToFlatList(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList,
	bool includeStyleCommands,
	bool asCopy)
{
	if (includeStyleCommands)
	{
		rOutList.push_back(asCopy ? Clone() : this);
	}
}

void SDrawCommand_MoveTo::Execute(IFlashVariableObject& rObject)
{
	rObject.MoveTo(m_point.x, m_point.y);
}

void SDrawCommand_MoveTo::Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t)
{
	if (t < 0.0f)
	{
		rObject.MoveTo(startPt.x, startPt.y);
	}
	else
	{
		rObject.MoveTo(m_point.x, m_point.y);
	}
}

void SDrawCommand_MoveTo::ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec)
{
	m_point = TransformPoint2D(xformVec, m_point);
}

Vec2_tpl<float> SDrawCommand_MoveTo::GetEndPoint() const
{
	return m_point;
}

IDrawCommand* SDrawCommand_MoveTo::Clone() const
{
	return new SDrawCommand_MoveTo(m_point.x, m_point.y);
}

void SDrawCommand_LineTo::Execute(IFlashVariableObject& rObject)
{
	rObject.LineTo(m_point.x, m_point.y);
}

void SDrawCommand_LineTo::Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t)
{
	if (t <= -1.0f)
	{
		if (t < 0.0f)
		{
			rObject.LineTo(startPt.x, startPt.y);
		}
		else
		{
			rObject.LineTo(m_point.x, m_point.y);
		}
		return;
	}

	const float clampedT = clamp_tpl(t, 0.0f, 1.0f);
	if (t < 0.0f)
	{
		const float invT = std::abs(t);
		const Vec2 pt = startPt * invT + m_point * (1.0f - invT);
		rObject.LineTo(pt.x, pt.y);
	}
	else
	{
		const Vec2 pt = startPt * (1.0f - clampedT) + m_point * clampedT;
		rObject.LineTo(pt.x, pt.y);
	}
}

void SDrawCommand_LineTo::ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec)
{
	m_point = TransformPoint2D(xformVec, m_point);
}

Vec2_tpl<float> SDrawCommand_LineTo::GetEndPoint() const
{
	return m_point;
}

float SDrawCommand_LineTo::CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute)
{
	if (m_length == FLT_MIN || forceRecompute)
	{
		m_length = (m_point - startPt).GetLength();
	}
	return m_length;
}

IDrawCommand* SDrawCommand_LineTo::Clone() const
{
	SDrawCommand_LineTo* const pClone = new SDrawCommand_LineTo(m_point.x, m_point.y);
	pClone->m_length = m_length;
	return pClone;
}

void SDrawCommand_CurveTo::Execute(IFlashVariableObject& rObject)
{
	rObject.CurveTo(m_controlPoint.x, m_controlPoint.y, m_point.x, m_point.y);
}

void SDrawCommand_CurveTo::Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t)
{
	if (t <= -1.0f)
	{
		if (t < 0.0f)
		{
			rObject.CurveTo(startPt.x, startPt.y, startPt.x, startPt.y);
		}
		else
		{
			rObject.CurveTo(m_controlPoint.x, m_controlPoint.y, m_point.x, m_point.y);
		}
		return;
	}

	const float clampedT = clamp_tpl(t, 0.0f, 1.0f);
	const float oneMinusT = 1.0f - clampedT;
	const Vec2 subControl = startPt * oneMinusT + m_controlPoint * clampedT;
	const Vec2 cToA = m_controlPoint * oneMinusT + m_point * clampedT;
	const Vec2 subAnchor = subControl * oneMinusT + cToA * clampedT;
	rObject.CurveTo(subControl.x, subControl.y, subAnchor.x, subAnchor.y);
}

void SDrawCommand_CurveTo::ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec)
{
	m_controlPoint = TransformPoint2D(xformVec, m_controlPoint);
	m_point = TransformPoint2D(xformVec, m_point);
}

Vec2_tpl<float> SDrawCommand_CurveTo::GetEndPoint() const
{
	return m_point;
}

float SDrawCommand_CurveTo::CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute)
{
	if (m_length != FLT_MIN && !forceRecompute)
	{
		return m_length;
	}

	const Vec2 a(
		startPt.x - 2.0f * m_controlPoint.x + m_point.x,
		startPt.y - 2.0f * m_controlPoint.y + m_point.y);
	const Vec2 b(
		2.0f * m_controlPoint.x - 2.0f * startPt.x,
		2.0f * m_controlPoint.y - 2.0f * startPt.y);

	const float A = 4.0f * (a.x * a.x + a.y * a.y);
	if (A < 1e-6f)
	{
		m_length = (m_point - startPt).GetLength();
		return m_length;
	}

	const float B = 4.0f * (a.x * b.x + a.y * b.y);
	const float C = b.x * b.x + b.y * b.y;
	const float Sabc = 2.0f * std::sqrt(A + B + C);
	const float A2 = std::sqrt(A);
	const float A32 = 2.0f * A * A2;
	const float C2 = 2.0f * std::sqrt(C);
	const float BA = B / A2;

	const float term1 = A32 * Sabc + A2 * B * (Sabc - C2);
	const float logDenom = BA + C2;
	const float logNum = 2.0f * A2 + BA + Sabc;
	float logVal = 0.0f;
	if (logDenom > 1e-6f && logNum > 1e-6f)
	{
		logVal = std::log(logNum / logDenom);
	}
	const float term2 = (4.0f * C * A - B * B) * logVal;
	m_length = (term1 + term2) / (4.0f * A32);
	return m_length;
}

IDrawCommand* SDrawCommand_CurveTo::Clone() const
{
	SDrawCommand_CurveTo* const pClone = new SDrawCommand_CurveTo(m_controlPoint.x, m_controlPoint.y, m_point.x, m_point.y);
	pClone->m_length = m_length;
	return pClone;
}

void SDrawCommand_SetLineStyle::Execute(IFlashVariableObject& rObject)
{
	rObject.SetLineStyle(
		m_strokeWidth,
		m_strokeColor,
		m_hinting,
		ConvertLineScaling(m_lineScaling),
		ConvertLineJoins(m_jointStyle),
		ConvertLineCap(m_capStyle),
		m_miterLimit);
}

void SDrawCommand_SetLineStyle::SetColorOverride(const Color_tpl<uint8>& newColor)
{
	m_strokeColor = ApplyOverrideColorARGB(m_strokeColor, newColor);
}

void SDrawCommand_SetLineStyle::SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef)
{
	if (m_strokeColorStyle != EBuildingBlocks_ColorStyle::LAST)
	{
		if (const SBuildingBlocks_ColorBaseDef* const pColorDef = rStyleDef.m_colorStyles[m_strokeColorStyle].GetPtr())
		{
			SetColorOverride(pColorDef->AsSolidColor(rEnvironment));
		}
	}
}

IDrawCommand* SDrawCommand_SetLineStyle::Clone() const
{
	return new SDrawCommand_SetLineStyle(
		m_strokeWidth,
		m_strokeColor,
		m_strokeColorStyle,
		m_hinting,
		m_lineScaling,
		m_capStyle,
		m_jointStyle,
		m_miterLimit);
}

bool SDrawCommand_SetLineStyle::IsEqual(const SDrawCommand_SetLineStyle& rOther) const
{
	return m_strokeWidth == rOther.m_strokeWidth
		&& m_strokeColor == rOther.m_strokeColor
		&& m_strokeColorStyle == rOther.m_strokeColorStyle
		&& m_hinting == rOther.m_hinting
		&& m_lineScaling == rOther.m_lineScaling
		&& m_jointStyle == rOther.m_jointStyle
		&& m_capStyle == rOther.m_capStyle
		&& m_miterLimit == rOther.m_miterLimit;
}

void SDrawCommand_BeginFill::Execute(IFlashVariableObject& rObject)
{
	rObject.BeginFill(m_fillColor);
}

void SDrawCommand_BeginFill::SetColorOverride(const Color_tpl<uint8>& newColor)
{
	m_fillColor = ApplyOverrideColorARGB(m_fillColor, newColor);
}

void SDrawCommand_BeginFill::SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef)
{
	if (m_fillColorStyle != EBuildingBlocks_ColorStyle::LAST)
	{
		if (const SBuildingBlocks_ColorBaseDef* const pColorDef = rStyleDef.m_colorStyles[m_fillColorStyle].GetPtr())
		{
			SetColorOverride(pColorDef->AsSolidColor(rEnvironment));
		}
	}
}

IDrawCommand* SDrawCommand_BeginFill::Clone() const
{
	return new SDrawCommand_BeginFill(m_fillColor, m_fillColorStyle);
}

void SDrawCommand_EndFill::Execute(IFlashVariableObject& rObject)
{
	rObject.EndFill();
}

IDrawCommand* SDrawCommand_EndFill::Clone() const
{
	return new SDrawCommand_EndFill();
}

SDrawCommand_Batch::SDrawCommand_Batch(const SDrawCommand_Batch& rOther)
{
	Copy(rOther);
}

SDrawCommand_Batch& SDrawCommand_Batch::operator=(const SDrawCommand_Batch& rOther)
{
	if (this != &rOther)
	{
		ClearDrawCommands();
		Copy(rOther);
	}
	return *this;
}

SDrawCommand_Batch::~SDrawCommand_Batch()
{
	ClearDrawCommands();
}

void SDrawCommand_Batch::Execute(IFlashVariableObject& rObject)
{
	PreDraw(rObject);

	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr)
		{
			pCmd->Execute(rObject);
		}
	}

	if (m_fillCommand != nullptr)
	{
		rObject.EndFill();
	}
	if (m_strokeCommand != nullptr)
	{
		rObject.SetNoLine();
	}
}

void SDrawCommand_Batch::Execute(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t)
{
	const float execT = (m_drawFullAlways || t >= -1.0f) ? 1.0f : t;
	ExecuteEach(rObject, startPt, execT);
}

void SDrawCommand_Batch::ExecuteEach(IFlashVariableObject& rObject, const Vec2_tpl<float>& startPt, float t)
{
	if (m_executeAlways)
	{
		Execute(rObject);
		return;
	}

	PreDraw(rObject);

	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr)
		{
			const float cmdT = m_drawFullAlways ? 1.0f : t;
			pCmd->ExecuteEach(rObject, startPt, cmdT);
		}
	}

	if (m_fillCommand != nullptr)
	{
		rObject.EndFill();
	}
	if (m_strokeCommand != nullptr)
	{
		rObject.SetNoLine();
	}
}

void SDrawCommand_Batch::PreDraw(IFlashVariableObject& rObject) const
{
	if (m_fillCommand != nullptr)
	{
		rObject.BeginFill(m_fillCommand->m_fillColor);
	}
	if (m_strokeCommand != nullptr)
	{
		m_strokeCommand->Execute(rObject);
	}
}

void SDrawCommand_Batch::SetDrawCommands(const std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& commands, bool preComputeLength)
{
	ClearDrawCommands();

	m_commands.reserve(commands.size());
	for (IDrawCommand* const pCmd : commands)
	{
		if (pCmd != nullptr)
		{
			m_commands.push_back(pCmd);
		}
	}

	if (preComputeLength)
	{
		CalculateLength(Vec2_tpl<float>(0.0f, 0.0f), true);
	}
}

void SDrawCommand_Batch::ClearDrawCommands()
{
	for (IDrawCommand* const pCmd : m_commands)
	{
		delete pCmd;
	}
	m_commands.clear();

	delete m_fillCommand;
	m_fillCommand = nullptr;

	delete m_strokeCommand;
	m_strokeCommand = nullptr;

	m_length = FLT_MIN;
}

void SDrawCommand_Batch::Copy(const SDrawCommand_Batch& rOther)
{
	ClearDrawCommands();

	m_length = rOther.m_length;
	m_groupId = rOther.m_groupId;
	m_drawFullAlways = rOther.m_drawFullAlways;
	m_executeAlways = rOther.m_executeAlways;
	m_keepBatched = rOther.m_keepBatched;

	m_commands.reserve(rOther.m_commands.size());
	for (const IDrawCommand* const pCmd : rOther.m_commands)
	{
		if (pCmd != nullptr)
		{
			m_commands.push_back(pCmd->Clone());
		}
	}

	if (rOther.m_fillCommand != nullptr)
	{
		m_fillCommand = static_cast<SDrawCommand_BeginFill*>(rOther.m_fillCommand->Clone());
	}

	if (rOther.m_strokeCommand != nullptr)
	{
		m_strokeCommand = static_cast<SDrawCommand_SetLineStyle*>(rOther.m_strokeCommand->Clone());
	}
}

void SDrawCommand_Batch::ApplyMatrixTransform(const Matrix33_tpl<float>& xformVec)
{
	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr && pCmd->IsPointCommand())
		{
			pCmd->ApplyMatrixTransform(xformVec);
		}
	}
}

float SDrawCommand_Batch::CalculateLength(const Vec2_tpl<float>& startPt, bool forceRecompute)
{
	if (m_length != FLT_MIN && !forceRecompute)
	{
		return m_length;
	}

	m_length = 0.0f;
	Vec2_tpl<float> currPos = startPt;
	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr && pCmd->IsPointCommand())
		{
			m_length += pCmd->CalculateLength(currPos, forceRecompute);
			currPos = pCmd->GetEndPoint();
		}
	}
	return m_length;
}

void SDrawCommand_Batch::SetColorOverride(const Color_tpl<uint8>& newColor)
{
	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr)
		{
			pCmd->SetColorOverride(newColor);
		}
	}
	if (m_fillCommand != nullptr)
	{
		m_fillCommand->SetColorOverride(newColor);
	}
	if (m_strokeCommand != nullptr)
	{
		m_strokeCommand->SetColorOverride(newColor);
	}
}

void SDrawCommand_Batch::SetStyleColors(const IBuildingBlocksCanvasEnvironment& rEnvironment, const SBuildingBlocks_StyleDef& rStyleDef)
{
	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr)
		{
			pCmd->SetStyleColors(rEnvironment, rStyleDef);
		}
	}
	if (m_fillCommand != nullptr)
	{
		m_fillCommand->SetStyleColors(rEnvironment, rStyleDef);
	}
	if (m_strokeCommand != nullptr)
	{
		m_strokeCommand->SetStyleColors(rEnvironment, rStyleDef);
	}
}

Vec2_tpl<float> SDrawCommand_Batch::GetEndPoint() const
{
	for (std::vector<IDrawCommand*>::const_reverse_iterator it = m_commands.rbegin(); it != m_commands.rend(); ++it)
	{
		const IDrawCommand* const pCmd = *it;
		if (pCmd != nullptr && pCmd->IsPointCommand())
		{
			return pCmd->GetEndPoint();
		}
	}
	return Vec2_tpl<float>(0.0f, 0.0f);
}

void SDrawCommand_Batch::AppendSelfToFlatList(
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>& rOutList,
	bool includeStyleCommands,
	bool asCopy)
{
	if (includeStyleCommands)
	{
		if (m_fillCommand != nullptr)
		{
			rOutList.push_back(asCopy ? m_fillCommand->Clone() : m_fillCommand);
		}
		if (m_strokeCommand != nullptr)
		{
			rOutList.push_back(asCopy ? m_strokeCommand->Clone() : m_strokeCommand);
		}
	}

	for (IDrawCommand* const pCmd : m_commands)
	{
		if (pCmd != nullptr)
		{
			pCmd->AppendSelfToFlatList(rOutList, includeStyleCommands, asCopy);
		}
	}

	if (includeStyleCommands)
	{
		if (m_fillCommand != nullptr)
		{
			rOutList.push_back(new SDrawCommand_EndFill());
		}
	}
}

IDrawCommand* SDrawCommand_Batch::Clone() const
{
	SDrawCommand_Batch* const pClone = new SDrawCommand_Batch();
	pClone->Copy(*this);
	return pClone;
}

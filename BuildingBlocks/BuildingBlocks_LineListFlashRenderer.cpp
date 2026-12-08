#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LineListFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_LineListSceneNode.h"
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <vector>

void CBuildingBlocks_LineListFlashRenderer::OnBuildDrawCommands()
{
	const uint16 vertexCount = m_rLineListNode->GetVertexCount();
	if (vertexCount < 2)
	{
		std::vector<SDrawCommand> empty;
		m_drawCommands.SetDrawCommands(empty, false);
		return;
	}

	const float strokeWidth = m_rLineListNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const ColorB strokeColor = m_rLineListNode->GetField(EBuildingBlocksColorField::StrokeColor);
	const bool hasCurves = m_rLineListNode->HasCurves();

	std::vector<SDrawCommand> tmp;
	tmp.reserve(static_cast<size_t>(vertexCount) + 1);
	tmp.push_back(SDrawCommand_SetLineStyle(strokeWidth, strokeColor));

	const Vec2 firstPos = m_rLineListNode->GetVertex(0);
	tmp.push_back(SDrawCommand_MoveTo(firstPos.x, firstPos.y));

	if (hasCurves)
	{
		for (uint16 i = 1; i < vertexCount; ++i)
		{
			const Vec2 curvePos = m_rLineListNode->GetCurveVertex(i);
			const Vec2 pos = m_rLineListNode->GetVertex(i);
			tmp.push_back(SDrawCommand_CurveTo(curvePos.x, curvePos.y, pos.x, pos.y));
		}
	}
	else
	{
		for (uint16 i = 1; i < vertexCount; ++i)
		{
			const Vec2 pos = m_rLineListNode->GetVertex(i);
			tmp.push_back(SDrawCommand_LineTo(pos.x, pos.y));
		}
	}

	m_drawCommands.SetDrawCommands(tmp, false);
}

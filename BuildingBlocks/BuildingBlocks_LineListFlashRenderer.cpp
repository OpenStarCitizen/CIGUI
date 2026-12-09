#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LineListFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_DrawCommands.h"
#include "BuildingBlocks/BuildingBlocks_LineListSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <vector>

void CBuildingBlocks_LineListFlashRenderer::OnBuildDrawCommands()
{
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> tmp;

	const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const ColorB strokeColor = m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor);
	const uint16 vertexCount = m_rLineListNode->GetVertexCount();

	tmp.reserve(static_cast<size_t>(vertexCount) + 1);
	tmp.push_back(new SDrawCommand_SetLineStyle(strokeWidth, strokeColor));

	if (vertexCount != 0)
	{
		const Vec2 firstPos = m_rLineListNode->GetVertex(0);
		tmp.push_back(new SDrawCommand_MoveTo(firstPos.x, firstPos.y));

		for (uint16 i = 1; i < vertexCount; ++i)
		{
			if (m_rLineListNode->HasCurves())
			{
				const Vec2 pos = m_rLineListNode->GetVertex(i);
				const Vec2 curvePos = m_rLineListNode->GetCurveVertex(i);
				tmp.push_back(new SDrawCommand_CurveTo(curvePos.x, curvePos.y, pos.x, pos.y));
			}
			else
			{
				const Vec2 pos = m_rLineListNode->GetVertex(i);
				tmp.push_back(new SDrawCommand_LineTo(pos.x, pos.y));
			}
		}
	}

	m_drawCommands.SetDrawCommands(tmp, false);
}

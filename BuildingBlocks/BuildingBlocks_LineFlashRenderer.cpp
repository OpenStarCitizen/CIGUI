#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LineFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_DrawCommands.h"
#include "BuildingBlocks/BuildingBlocks_LineSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <vector>

void CBuildingBlocks_LineFlashRenderer::OnBuildDrawCommands()
{
	std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> tmp;

	const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const ColorB strokeColor = m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor);
	tmp.push_back(new SDrawCommand_SetLineStyle(strokeWidth, strokeColor));

	const uint16 vertexCount = m_rLineNode->GetVertexCount();
	if (vertexCount != 0)
	{
		const Vec3 firstPos = m_rLineNode->GetVertex(0);
		tmp.push_back(new SDrawCommand_MoveTo(firstPos.x, firstPos.y));

		for (uint16 i = 1; i < vertexCount; ++i)
		{
			const Vec3 pos = m_rLineNode->GetVertex(i);
			tmp.push_back(new SDrawCommand_LineTo(pos.x, pos.y));
		}
	}

	m_drawCommands.SetDrawCommands(tmp, false);
}

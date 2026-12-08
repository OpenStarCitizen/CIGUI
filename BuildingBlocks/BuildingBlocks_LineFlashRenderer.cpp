#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LineFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_LineSceneNode.h"
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <vector>

void CBuildingBlocks_LineFlashRenderer::OnBuildDrawCommands()
{
	const float strokeWidth = m_rLineNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
	const ColorB strokeColor = m_rLineNode->GetField(EBuildingBlocksColorField::StrokeColor);
	const Vec2 size = m_rLineNode->GetSize();

	std::vector<SDrawCommand> tmp;
	tmp.reserve(3);
	tmp.push_back(SDrawCommand_SetLineStyle(strokeWidth, strokeColor));
	tmp.push_back(SDrawCommand_MoveTo(0.0f, 0.0f));
	tmp.push_back(SDrawCommand_LineTo(size.x, size.y));
	m_drawCommands.SetDrawCommands(tmp, false);
}

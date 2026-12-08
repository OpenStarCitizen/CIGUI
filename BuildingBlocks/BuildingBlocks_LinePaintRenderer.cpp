#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LinePaintRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LineSceneNode.h"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryString/CryFixedString.h>
#include <vector>

void CBuildingBlocks_LinePaintRenderer::OnActivate()
{
	CBuildingBlocks_BasePaintRenderer::OnActivate();

	if (!m_rPaintService->IsHandleValid(m_strokeHandle))
	{
		CryStackStringT<char, 256> name = GetBaseObjectName();
		name.append("_Line");

		if (m_pPreviewScene == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pPreviewScene;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_BaseRenderer.cpp:55;[BuildingBlocks] : Accessing scene before assigned");
		}

		const SPaintObjectCreationParams params(
			name.c_str(),
			&m_objectOrderKey,
			m_pPreviewScene,
			m_sortValue,
			m_rSceneNode->DoesSortViaPivot(),
			m_rLineNode->GetVertexCount() > 2,
			0,
			0);
		m_rPaintService->CreateLineObject(m_strokeHandle, params);
		SetObjectDirty();
	}

	if (m_rSceneNode->GetField(EBuildingBlocksNumberField::SizeX) == 0.0f)
	{
		m_rSceneNode->SetField(
			EBuildingBlocksNumberField::SizeX,
			1.0f,
			static_cast<EFieldModifyReason::Enum>(1));
	}

	if (m_rSceneNode->GetField(EBuildingBlocksNumberField::SizeY) == 0.0f)
	{
		m_rSceneNode->SetField(
			EBuildingBlocksNumberField::SizeY,
			1.0f,
			static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_LinePaintRenderer::OnDeactivate()
{
	CBuildingBlocks_BasePaintRenderer::OnDeactivate();
	m_rPaintService->DestroyObject(m_strokeHandle);
}

void CBuildingBlocks_LinePaintRenderer::OnUpdate()
{
	CBuildingBlocks_BasePaintRenderer::OnUpdate();

	if (m_rSceneNode->IsDirty(4uLL))
	{
		SetTransformCommand(m_strokeHandle);
	}

	if (m_rSceneNode->IsDirty(1uLL))
	{
		AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
	}

	if (m_rSceneNode->IsDirty(5uLL))
	{
		AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintSetVisibleCommand(ShouldRedraw()));
	}

	if (m_rSceneNode->IsDirty(0x3C0uLL))
	{
		const uint16 vertexCount = m_rLineNode->GetVertexCount();
		if (vertexCount < 2)
		{
			return;
		}

		const float strokeWidth = m_rLineNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
		const ColorB strokeColor = m_rLineNode->GetField(EBuildingBlocksColorField::StrokeColor);
		const ColorB linearColor = BuildingBlocks_GammaToLinear(strokeColor);
		const Vec2 firstPos = m_rLineNode->GetVertex(0);

		SBuildingBlocks_PaintBeginDrawCommand beginDrawCmd;
		SBuildingBlocks_PaintSetLineStyleCommand lineStyleCmd(
			false,
			strokeWidth,
			linearColor,
			EBuildingBlocks_PaintLineSettings::LineJoin_Round,
			EBuildingBlocks_PaintLineSettings::LineCap_Round,
			0.0f,
			std::vector<float>(),
			0.0f);
		SBuildingBlocks_PaintMoveToCommand moveToCmd(firstPos.x, firstPos.y, true);
		SBuildingBlocks_PaintEndDrawCommand endDrawCmd(m_clippingData);

		std::vector<SBuildingBlocks_PaintLineToCommand, TempAllocator<SBuildingBlocks_PaintLineToCommand>> lineCmds;
		std::vector<IBuildingBlocks_PaintCommand*, TempAllocator<IBuildingBlocks_PaintCommand*>> commandList;
		commandList.reserve(static_cast<size_t>(vertexCount) + 3);
		commandList.push_back(&beginDrawCmd);
		commandList.push_back(&lineStyleCmd);
		commandList.push_back(&moveToCmd);

		lineCmds.reserve(vertexCount - 1);
		for (uint16 i = 1; i < vertexCount; ++i)
		{
			const Vec2 pos = m_rLineNode->GetVertex(i);
			lineCmds.emplace_back(pos.x, pos.y);
			commandList.push_back(&lineCmds.back());
		}

		commandList.push_back(&endDrawCmd);
		m_rPaintService->AddPaintCommand(m_strokeHandle, commandList);
	}
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_PolygonPaintRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryString/CryFixedString.h>
#include <algorithm>
#include <cmath>
#include <vector>

void CBuildingBlocks_PolygonPaintRenderer::OnUpdate()
{
	CBuildingBlocks_BasePaintRenderer::OnUpdate();

	const bool doFill = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(8));
	const bool doStroke = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(9));

	if (!doFill && !doStroke)
	{
		m_rPaintService->DestroyObject(m_fillHandle);
		m_rPaintService->DestroyObject(m_strokeHandle);
		return;
	}

	if (doStroke)
	{
		const SBuildingBlocks_PaintBeginDrawCommand beginDrawCmd;
		m_rPaintService->AddPaintCommand(m_strokeHandle, beginDrawCmd);

		const EBuildingBlocks_PaintLineSettings::ELineCap lineCap =
			static_cast<EBuildingBlocks_PaintLineSettings::ELineCap>(
				m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(0x2C)));
		const EBuildingBlocks_PaintLineSettings::ELineJoins lineJoin =
			static_cast<EBuildingBlocks_PaintLineSettings::ELineJoins>(
				m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(0x2D)));
		const ColorB strokeColor = m_rSceneNode->GetField(static_cast<EBuildingBlocksColorField::Enum>(0xD));
		const float strokeWidth = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(0x85));

		const SBuildingBlocks_PaintSetLineStyleCommand lineStyleCmd(
			true,
			strokeWidth,
			BuildingBlocks_GammaToLinear(strokeColor),
			lineJoin,
			lineCap,
			0.0f,
			std::vector<float>(),
			0.0f);
		m_rPaintService->AddPaintCommand(m_strokeHandle, lineStyleCmd);
	}

	if (doFill)
	{
		const SBuildingBlocks_PaintBeginDrawCommand beginDrawCmd;
		m_rPaintService->AddPaintCommand(m_fillHandle, beginDrawCmd);

		const ColorB fillColor = m_rSceneNode->GetField(static_cast<EBuildingBlocksColorField::Enum>(9));
		const SBuildingBlocks_PaintSetFillColorCommand fillColorCmd(BuildingBlocks_GammaToLinear(fillColor));
		m_rPaintService->AddPaintCommand(m_fillHandle, fillColorCmd);
	}

	UpdateDraw(m_fillHandle);
	UpdateDraw(m_strokeHandle);
}

void CBuildingBlocks_PolygonPaintRenderer::OnActivate()
{
	CBuildingBlocks_BasePaintRenderer::OnActivate();

	CryStackStringT<char, 512> name = GetBaseObjectName();
	name.append("_Polygon");

	const bool hasFill = m_rPaintService->IsHandleValid(m_fillHandle);
	const bool hasStroke = m_rPaintService->IsHandleValid(m_strokeHandle);

	if (m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(8)))
	{
		if (!hasFill)
		{
			const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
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
				sortViaPivot,
				false,
				1,
				0);
			m_rPaintService->CreateFillObject(m_fillHandle, params);
			SetObjectDirty();
		}
	}
	else if (hasFill)
	{
		m_rPaintService->DestroyObject(m_fillHandle);
	}

	if (m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(9)))
	{
		if (!hasStroke)
		{
			const bool sortViaPivot = m_rSceneNode->DoesSortViaPivot();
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
				sortViaPivot,
				true,
				1,
				0);
			m_rPaintService->CreateLineObject(m_strokeHandle, params);
			SetObjectDirty();
		}
	}
	else if (hasStroke)
	{
		m_rPaintService->DestroyObject(m_strokeHandle);
	}
}

void CBuildingBlocks_PolygonPaintRenderer::OnDeactivate()
{
	CBuildingBlocks_BasePaintRenderer::OnDeactivate();
	m_rPaintService->DestroyObject(m_fillHandle);
	m_rPaintService->DestroyObject(m_strokeHandle);
}

void CBuildingBlocks_PolygonPaintRenderer::UpdateDraw(TPaintObjectHandle& rShapeHandle)
{
	if (m_rSceneNode->IsDirty(4uLL))
	{
		SetTransformCommand(rShapeHandle);
	}

	if (m_rSceneNode->IsDirty(1uLL))
	{
		SetAlphaCommand(rShapeHandle);
	}

	if (m_rSceneNode->IsDirty(5uLL))
	{
		AddPaintCommand(rShapeHandle, SBuildingBlocks_PaintSetVisibleCommand(ShouldRedraw()));
	}

	if (!m_rSceneNode->IsDirty(0x3C0uLL))
	{
		return;
	}

	SBuildingBlocks_PaintEndDrawCommand endDraw(m_clippingData);
	SBuildingBlocks_PaintMoveToCommand moveToCmd(0.0f, 0.0f, true);
	std::vector<SBuildingBlocks_PaintLineToCommand, TempAllocator<SBuildingBlocks_PaintLineToCommand>> lineToCmdList;
	std::vector<SBuildingBlocks_PaintCurveToCommand, TempAllocator<SBuildingBlocks_PaintCurveToCommand>> curveToCmdList;
	std::vector<IBuildingBlocks_PaintCommand*, TempAllocator<IBuildingBlocks_PaintCommand*>> commandList;

	const int64 sides = m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(0x35));
	const float cornerRatio = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(0x12));
	const Vec3 size = m_rSceneNode->GetSize();
	const Vec3 anchorOffset(
		-m_rSceneNode->GetField(EBuildingBlocksNumberField::AnchorX) * size.x,
		-m_rSceneNode->GetField(EBuildingBlocksNumberField::AnchorY) * size.y,
		0.0f);
	const float alignmentOffset = GetStrokeAlignmentOffset();
	const float radius = (std::min(size.x, size.y) * 0.5f) + alignmentOffset;
	const float centerOffset = radius - alignmentOffset;
	const float angleStep = 360.0f / static_cast<float>(sides);
	const float startAngle = m_rSceneNode->GetField(static_cast<EBuildingBlocksNumberField::Enum>(0x7B));

	if (cornerRatio > 0.0f)
	{
		commandList.reserve(static_cast<size_t>((sides * 2) + 2));

		const float halfAngleStep = angleStep * 0.5f;
		const float angleOffset = halfAngleStep * cornerRatio;
		const float sinHalfAngle = std::sin(DEG2RAD(halfAngleStep));
		const float apothemDiff = radius - std::sqrt((radius * radius) - ((sinHalfAngle * radius) * (sinHalfAngle * radius)));
		const float cornerRadius = radius - (apothemDiff * cornerRatio);

		const float initialExitAngle = (startAngle + angleOffset) - (angleOffset * 2.0f);
		const float initialX = (std::cos(DEG2RAD(initialExitAngle)) * cornerRadius) + centerOffset + anchorOffset.x;
		const float initialY = (std::sin(DEG2RAD(initialExitAngle)) * cornerRadius) + centerOffset + anchorOffset.y;
		moveToCmd.m_x = initialX;
		moveToCmd.m_y = initialY;
		commandList.push_back(&moveToCmd);

		const bool chamfer = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(5));
		lineToCmdList.reserve(static_cast<size_t>(sides * 2));
		curveToCmdList.reserve(static_cast<size_t>(sides));

		for (int64 i = 0; i < sides; ++i)
		{
			const float cornerAngle = startAngle + (static_cast<float>(i) * angleStep);
			const float enterAngle = cornerAngle + angleOffset;
			const float enterX = (std::cos(DEG2RAD(enterAngle)) * cornerRadius) + centerOffset + anchorOffset.x;
			const float enterY = (std::sin(DEG2RAD(enterAngle)) * cornerRadius) + centerOffset + anchorOffset.y;
			lineToCmdList.emplace_back(enterX, enterY);
			commandList.push_back(&lineToCmdList.back());

			const float nextCornerAngle = cornerAngle + angleStep;
			const float exitAngle = nextCornerAngle - angleOffset;
			const float exitX = (std::cos(DEG2RAD(exitAngle)) * cornerRadius) + centerOffset + anchorOffset.x;
			const float exitY = (std::sin(DEG2RAD(exitAngle)) * cornerRadius) + centerOffset + anchorOffset.y;

			if (chamfer)
			{
				lineToCmdList.emplace_back(exitX, exitY);
				commandList.push_back(&lineToCmdList.back());
			}
			else
			{
				const float ctrlX = (std::cos(DEG2RAD(nextCornerAngle)) * radius) + centerOffset + anchorOffset.x;
				const float ctrlY = (std::sin(DEG2RAD(nextCornerAngle)) * radius) + centerOffset + anchorOffset.y;
				curveToCmdList.emplace_back(ctrlX, ctrlY, exitX, exitY);
				commandList.push_back(&curveToCmdList.back());
			}
		}
	}
	else
	{
		commandList.reserve(static_cast<size_t>(sides + 2));
		lineToCmdList.reserve(static_cast<size_t>(sides));

		for (int64 i = 0; i <= sides; ++i)
		{
			const float angle = startAngle + (static_cast<float>(i) * angleStep);
			const float px = (std::cos(DEG2RAD(angle)) * radius) + centerOffset + anchorOffset.x;
			const float py = (std::sin(DEG2RAD(angle)) * radius) + centerOffset + anchorOffset.y;
			if (i == 0)
			{
				moveToCmd.m_x = px;
				moveToCmd.m_y = py;
				commandList.push_back(&moveToCmd);
			}
			else
			{
				lineToCmdList.emplace_back(px, py);
				commandList.push_back(&lineToCmdList.back());
			}
		}
	}

	commandList.push_back(&endDraw);
	m_rPaintService->AddPaintCommand(rShapeHandle, commandList);
}

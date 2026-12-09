#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CustomShapePaintRenderer.h"

#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include "PaintManager.h"
#include "PaintSVGParser.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/PathUtil.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <algorithm>
#include <cmath>

namespace
{
	Matrix33 ComputeViewBoxScaleMatrix(
		const Vec2& viewBoxDims,
		const Vec3& contentSize,
		EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior,
		float containPosX,
		float containPosY)
	{
		Matrix33 result(IDENTITY);
		if (viewBoxDims.x <= 0.0f || viewBoxDims.y <= 0.0f)
		{
			return result;
		}

		float scaleX = contentSize.x / viewBoxDims.x;
		float scaleY = contentSize.y / viewBoxDims.y;
		float offsetX = 0.0f;
		float offsetY = 0.0f;

		if (scalingBehavior == EBuildingBlocks_SVGScalingBehavior::Contain)
		{
			const float uniformScale = std::min(scaleX, scaleY);
			scaleX = uniformScale;
			scaleY = uniformScale;
			offsetX = (contentSize.x - viewBoxDims.x * uniformScale) * containPosX;
			offsetY = (contentSize.y - viewBoxDims.y * uniformScale) * containPosY;
		}
		else if (scalingBehavior == EBuildingBlocks_SVGScalingBehavior::Center)
		{
			scaleX = 1.0f;
			scaleY = 1.0f;
			offsetX = (contentSize.x - viewBoxDims.x) * 0.5f;
			offsetY = (contentSize.y - viewBoxDims.y) * 0.5f;
		}
		else if (scalingBehavior == EBuildingBlocks_SVGScalingBehavior::StretchX)
		{
			scaleY = 1.0f;
			offsetY = (contentSize.y - viewBoxDims.y) * 0.5f;
		}
		else if (scalingBehavior == EBuildingBlocks_SVGScalingBehavior::StretchY)
		{
			scaleX = 1.0f;
			offsetX = (contentSize.x - viewBoxDims.x) * 0.5f;
		}

		result.m00 = scaleX;
		result.m11 = scaleY;
		result.m02 = offsetX;
		result.m12 = offsetY;
		return result;
	}

	Matrix33 ComputeMirrorMatrix(bool flipH, bool flipV, const Vec3& contentSize)
	{
		Matrix33 mirror(IDENTITY);
		if (flipH)
		{
			mirror.m00 = -1.0f;
			mirror.m02 = contentSize.x;
		}
		if (flipV)
		{
			mirror.m11 = -1.0f;
			mirror.m12 = contentSize.y;
		}
		return mirror;
	}

	CryStackStringT<char, 512> BuildSlugPath(const CryStringT<char>& svgPath)
	{
		CryStackStringT<char, 512> slugPath(svgPath.c_str());
		const size_t svgExtPos = slugPath.find(".svg");
		if (svgExtPos != CryStackStringT<char, 512>::npos)
		{
			slugPath.replace(".svg", ".slug");
		}
		return slugPath;
	}
}

SRenderPaintStaticSVG::SRenderPaintStaticSVG(
	CBuildingBlocks_BasePaintRenderer& rPaintRenderer,
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPaintRenderNode& rPaintService,
	IBuildingBlocksPreviewScene& rPreviewScene,
	SBuildingBlocks_SceneOrderingProfileKey& rObjectOrderKey,
	float sortValue,
	SBuildingBlocks_PaintClippingData& rClippingData)
	: m_rRenderer(&rPaintRenderer)
	, m_rShapeNode(&rSceneNode)
	, m_rPaintService(&rPaintService)
	, m_rPreviewScene(&rPreviewScene)
	, m_rObjectOrderKey(&rObjectOrderKey)
	, m_rClippingData(&rClippingData)
	, m_viewBoxDimensions(0.0f, 0.0f)
	, m_sortValue(sortValue)
{
}

void SRenderPaintStaticSVG::Activate()
{
	if (m_rShapeNode == nullptr || m_rPaintService == nullptr || m_rRenderer == nullptr)
	{
		return;
	}

	const CryStringT<char>& svgPath = m_rShapeNode->GetField(EBuildingBlocksStringField::SvgPath);
	if (svgPath.empty())
	{
		return;
	}

	if (m_rPaintService->IsHandleValid(m_handle))
	{
		return;
	}

	const CryStackStringT<char, 512> slugPath = BuildSlugPath(svgPath);

	CryStackStringT<char, 512> name = m_rRenderer->GetBaseObjectName();
	name.append("_Static");

	const SPaintObjectCreationParams params(
		name.c_str(),
		m_rObjectOrderKey,
		m_rPreviewScene,
		m_sortValue,
		m_rShapeNode->DoesSortViaPivot(),
		false,
		false,
		false);

	m_rPaintService->CreateSVGObject(m_handle, params, slugPath.c_str());
	m_rRenderer->SetObjectDirty();
}

void SRenderPaintStaticSVG::Deactivate()
{
	if (m_rPaintService != nullptr && m_rPaintService->IsHandleValid(m_handle))
	{
		m_rPaintService->DestroyObject(m_handle);
	}
}

void SRenderPaintStaticSVG::Update()
{
	if (m_rShapeNode == nullptr || m_rPaintService == nullptr || m_rRenderer == nullptr || m_rClippingData == nullptr)
	{
		return;
	}

	if (!m_rPaintService->IsHandleValid(m_handle))
	{
		return;
	}

	if (m_rShapeNode->IsDirty(4uLL))
	{
		m_rRenderer->SetTransformCommand(m_handle);
	}

	if (m_rShapeNode->IsDirty(1uLL))
	{
		m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetAlphaCommand(m_rShapeNode->GetAlpha()));
	}

	if (m_rShapeNode->IsDirty(5uLL))
	{
		m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetVisibleCommand(m_rRenderer->ShouldRedraw()));
	}

	if (!m_rShapeNode->IsDirty(0x80080uLL))
	{
		return;
	}

	const bool renderShape = m_rShapeNode->GetField(EBuildingBlocksBooleanField::RenderShape);
	m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetVisibleCommand(renderShape && m_rRenderer->ShouldRedraw()));
	if (!renderShape)
	{
		return;
	}

	const CryStringT<char>& svgPath = m_rShapeNode->GetField(EBuildingBlocksStringField::SvgPath);
	const CryStackStringT<char, 512> slugPath = BuildSlugPath(svgPath);
	const float playhead = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgPlayhead);
	uint32 pictureIndex = 0;
	if (const Terathon::Slug::AlbumHeader* const pAlbumHeader = CPaintManager::ref()->GetAlbumHeader(slugPath.c_str()))
	{
		const uint32 numPictures = 1u;
		(void)pAlbumHeader;
		pictureIndex = static_cast<uint32>(std::max(0.0f, playhead * static_cast<float>(numPictures)));
	}
	m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetSVGPictureIndexCommand(pictureIndex));

	const bool enableColorOverlay = m_rShapeNode->GetField(EBuildingBlocksBooleanField::EnableColorOverlay);
	const ColorB overlayColor = BuildingBlocks_GammaToLinear(m_rShapeNode->GetField(EBuildingBlocksColorField::FillColor));
	m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSVGColorOverrideCommand(enableColorOverlay, overlayColor));

	const Vec3 contentSize = m_rShapeNode->GetContentSize();
	const bool flipH = m_rShapeNode->GetField(EBuildingBlocksBooleanField::SvgFlipHorizontal);
	const bool flipV = m_rShapeNode->GetField(EBuildingBlocksBooleanField::SvgFlipVertical);
	const Vec4 mirrorVec(
		flipH ? -1.0f : 1.0f,
		flipV ? -1.0f : 1.0f,
		flipH ? contentSize.x : 0.0f,
		flipV ? contentSize.y : 0.0f);
	m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetSVGMirrorTransformCommand(mirrorVec));

	const EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior = m_rShapeNode->GetScalingBehaviorAsEnum();
	const float containPosX = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX);
	const float containPosY = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY);
	const Vec4 viewScaleVec(
		static_cast<float>(scalingBehavior),
		containPosX,
		containPosY,
		1.0f);
	m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetSVGViewScaleVectorCommand(viewScaleVec));

	const float strokeExtent = m_rShapeNode->GetField(EBuildingBlocksNumberField::StrokeExtent);
	m_rRenderer->AddPaintCommand(m_handle, SBuildingBlocks_PaintSetStrokeExtentCommand(strokeExtent));
	m_rRenderer->AddPaintCommand(
		m_handle,
		SBuildingBlocks_PaintUpdateRenderInfoCommand(contentSize, *m_rClippingData));
}

SRenderPaintDynamicSVG::SRenderPaintDynamicSVG(
	CBuildingBlocks_BasePaintRenderer& rPaintRenderer,
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPaintRenderNode& rPaintService,
	IBuildingBlocksPreviewScene& rPreviewScene,
	SBuildingBlocks_SceneOrderingProfileKey& rObjectOrderKey,
	float sortValue,
	SBuildingBlocks_PaintClippingData& rClippingData)
	: m_pSVGElementDatabase(nullptr)
	, m_pLoadedSVGElementDatabase(nullptr)
	, m_rRenderer(&rPaintRenderer)
	, m_rShapeNode(&rSceneNode)
	, m_rPaintService(&rPaintService)
	, m_rPreviewScene(&rPreviewScene)
	, m_rObjectOrderKey(&rObjectOrderKey)
	, m_rClippingData(&rClippingData)
	, m_viewBoxDimensions(0.0f, 0.0f)
	, m_sortValue(sortValue)
{
}

SRenderPaintDynamicSVG::~SRenderPaintDynamicSVG()
{
	UnloadFile();
}

void SRenderPaintDynamicSVG::LoadFile()
{
	if (m_rShapeNode == nullptr)
	{
		return;
	}

	const CryStringT<char>& svgPath = m_rShapeNode->GetField(EBuildingBlocksStringField::SvgPath);
	if (!svgPath.empty())
	{
		if (CPaintSVGParser* const pParser = CPaintSVGParser::GetInstance())
		{
			if (const SPaintSVGElementDataBase* const pData = pParser->GetSVGData(svgPath.c_str()))
			{
				++const_cast<SPaintSVGElementDataBase*>(pData)->m_refCount;
				OnSVGElementLoaded(pData);
			}
			else
			{
				SBackgroundJob loadJob;
				loadJob.eSubSystem = PROFILE_UI;
				loadJob.sJobName = "LoadSVGData";
				loadJob.pWaitState = GetBackgroundWorkState();
				loadJob.ePriority = 1;
				loadJob.bRunAsBackgroundJob = true;
				loadJob.pFunctor = [pParser, svgPath, pEntry = static_cast<IPaintSVGEntry*>(this)]() -> void
				{
					pParser->LoadData(svgPath.c_str(), pEntry);
				};

				static SBackgroundJobRefillQueue* s_refillQueue = nullptr;
				if (s_refillQueue == nullptr)
				{
					gEnv->pJobManager->RegisterRefillQueue(&s_refillQueue);
				}
				loadJob.pFunctor.pRefillQueue = s_refillQueue;
				gEnv->pJobManager->SubmitBackgroundWork(loadJob);
			}
		}
	}

	m_rShapeNode->RequestProcessPreparePhase(2);
	m_rShapeNode->EnableUpdatePhase(Prepare);
}

void SRenderPaintDynamicSVG::UnloadFile()
{
	if (m_backgroundWorkState.m_pWorkItem != nullptr && gEnv != nullptr && gEnv->pJobManager != nullptr)
	{
		static const cig::static_function_name funcName("void __cdecl SRenderPaintDynamicSVG::UnloadFile(void)");
		gEnv->pJobManager->WaitForBackgroundJob(
			m_backgroundWorkState.m_pWorkItem,
			m_backgroundWorkState.m_nSalt,
			funcName);
	}
	m_pSVGElementDatabase = nullptr;
	m_pLoadedSVGElementDatabase = nullptr;
}

void SRenderPaintDynamicSVG::PrepareUpdate()
{
	if (m_pLoadedSVGElementDatabase != nullptr)
	{
		m_pSVGElementDatabase = m_pLoadedSVGElementDatabase;
		m_pLoadedSVGElementDatabase = nullptr;

		const float strokeExtent = m_rShapeNode->GetField(EBuildingBlocksNumberField::StrokeExtent);
		const float playhead = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgPlayhead);
		const SPaintSVGCommandBatch* const pBatch = m_pSVGElementDatabase->GetDrawCommands(playhead);
		const bool hasStroke = (pBatch != nullptr) && pBatch->HasStrokeCommands();
		if (strokeExtent > -1.0f && strokeExtent < 1.0f && !hasStroke)
		{
			const char* const pSvgPath = m_rShapeNode->GetField(EBuildingBlocksStringField::SvgPath).c_str();
			const char* const pAssetName = m_rShapeNode->Development_GetAssetName();
			CRY_ASSERT_DATA(pAssetName, static_cast<EDevTeam>(34), false, "Stroke extents to SVG file '%s' with no stroke commands. This is wasted performance.", pSvgPath);
		}
	}
	else if (m_pSVGElementDatabase == nullptr)
	{
		LoadFile();
	}
}

void SRenderPaintDynamicSVG::Activate()
{
	if (m_rShapeNode == nullptr || m_rPaintService == nullptr || m_rRenderer == nullptr)
	{
		return;
	}

	CryStackStringT<char, 512> baseName = m_rRenderer->GetBaseObjectName();
	baseName.append("_Dynamic_");

	if (!m_rPaintService->IsHandleValid(m_fillHandle))
	{
		const SPaintObjectCreationParams params(
			baseName.c_str(),
			m_rObjectOrderKey,
			m_rPreviewScene,
			m_sortValue,
			m_rShapeNode->DoesSortViaPivot(),
			false,
			false,
			false);
		m_rPaintService->CreateShapeObject(m_fillHandle, params);
	}

	if (!m_rPaintService->IsHandleValid(m_strokeHandle))
	{
		CryStackStringT<char, 512> strokeName(baseName.c_str());
		strokeName.append("_");
		const SPaintObjectCreationParams params(
			strokeName.c_str(),
			m_rObjectOrderKey,
			m_rPreviewScene,
			m_sortValue,
			m_rShapeNode->DoesSortViaPivot(),
			true,
			true,
			true);
		m_rPaintService->CreateLineObject(m_strokeHandle, params);
	}

	m_rRenderer->SetObjectDirty();
	LoadFile();
}

void SRenderPaintDynamicSVG::Deactivate()
{
	UnloadFile();
	if (m_rPaintService != nullptr)
	{
		if (m_rPaintService->IsHandleValid(m_fillHandle))
		{
			m_rPaintService->DestroyObject(m_fillHandle);
		}
		if (m_rPaintService->IsHandleValid(m_strokeHandle))
		{
			m_rPaintService->DestroyObject(m_strokeHandle);
		}
	}
}

void SRenderPaintDynamicSVG::Update()
{
	if (m_rShapeNode == nullptr || m_rPaintService == nullptr || m_rRenderer == nullptr || m_rClippingData == nullptr)
	{
		return;
	}

	const bool hasFill = m_rPaintService->IsHandleValid(m_fillHandle);
	const bool hasStroke = m_rPaintService->IsHandleValid(m_strokeHandle);
	if (!hasFill && !hasStroke)
	{
		return;
	}

	if (m_rShapeNode->IsDirty(4uLL))
	{
		if (hasFill)
		{
			m_rRenderer->SetTransformCommand(m_fillHandle);
		}
		if (hasStroke)
		{
			m_rRenderer->SetTransformCommand(m_strokeHandle);
		}
	}

	if (m_rShapeNode->IsDirty(1uLL))
	{
		const float alpha = m_rShapeNode->GetAlpha();
		if (hasFill)
		{
			m_rRenderer->AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetAlphaCommand(alpha));
		}
		if (hasStroke)
		{
			m_rRenderer->AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintSetAlphaCommand(alpha));
		}
	}

	if (m_rShapeNode->IsDirty(5uLL))
	{
		const bool visible = m_rRenderer->ShouldRedraw() && m_rShapeNode->GetField(EBuildingBlocksBooleanField::RenderShape);
		if (hasFill)
		{
			m_rRenderer->AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintSetVisibleCommand(visible));
		}
		if (hasStroke)
		{
			m_rRenderer->AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintSetVisibleCommand(visible));
		}
	}

	if (!m_rShapeNode->IsDirty(0x80080uLL) || m_pSVGElementDatabase == nullptr)
	{
		return;
	}

	const float playhead = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgPlayhead);
	const SPaintSVGCommandBatch* const pBatch = m_pSVGElementDatabase->GetDrawCommands(playhead);
	if (pBatch == nullptr || !pBatch->HasCommands())
	{
		return;
	}

	const Vec3 contentSize = m_rShapeNode->GetContentSize();
	m_viewBoxDimensions = Vec2(m_pSVGElementDatabase->m_viewBox.z, m_pSVGElementDatabase->m_viewBox.w);
	const EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior = m_rShapeNode->GetScalingBehaviorAsEnum();
	const float containPosX = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgContainPositionX);
	const float containPosY = m_rShapeNode->GetField(EBuildingBlocksNumberField::SvgContainPositionY);
	const bool flipH = m_rShapeNode->GetField(EBuildingBlocksBooleanField::SvgFlipHorizontal);
	const bool flipV = m_rShapeNode->GetField(EBuildingBlocksBooleanField::SvgFlipVertical);

	const Matrix33 viewBoxScaler = ComputeViewBoxScaleMatrix(m_viewBoxDimensions, contentSize, scalingBehavior, containPosX, containPosY);
	const Matrix33 mirrorTransform = ComputeMirrorMatrix(flipH, flipV, contentSize);

	const bool enableNineSlice = m_rShapeNode->GetField(EBuildingBlocksBooleanField::EnableNineSliceRect);
	const float nineSliceScale = m_rShapeNode->GetField(EBuildingBlocksNumberField::NineSliceScale);
	const float nineSliceLeft = m_rShapeNode->GetField(EBuildingBlocksNumberField::NineSliceLeft);
	const float nineSliceRight = m_rShapeNode->GetField(EBuildingBlocksNumberField::NineSliceRight);
	const float nineSliceTop = m_rShapeNode->GetField(EBuildingBlocksNumberField::NineSliceTop);
	const float nineSliceBottom = m_rShapeNode->GetField(EBuildingBlocksNumberField::NineSliceBottom);

	const bool overrideColor = m_rShapeNode->GetField(EBuildingBlocksBooleanField::EnableColorOverlay);
	const ColorB newColor = m_rShapeNode->GetField(EBuildingBlocksColorField::FillColor);

	const IBuildingBlocksCanvasEnvironment* const pEnv = m_rShapeNode->GetEnvironment();
	if (pEnv == nullptr)
	{
		return;
	}

	if (hasFill)
	{
		m_rRenderer->AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintBeginDrawCommand());
	}
	if (hasStroke)
	{
		m_rRenderer->AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintBeginDrawCommand());
	}

	pBatch->ApplyDrawCommands(
		m_fillHandle,
		m_strokeHandle,
		*m_rPaintService,
		*pEnv,
		nullptr,
		viewBoxScaler,
		m_viewBoxDimensions,
		mirrorTransform,
		contentSize,
		scalingBehavior,
		enableNineSlice,
		nineSliceScale,
		nineSliceLeft,
		nineSliceRight,
		nineSliceTop,
		nineSliceBottom,
		overrideColor,
		newColor);

	if (hasFill)
	{
		m_rRenderer->AddPaintCommand(m_fillHandle, SBuildingBlocks_PaintEndDrawCommand(*m_rClippingData));
	}
	if (hasStroke)
	{
		m_rRenderer->AddPaintCommand(m_strokeHandle, SBuildingBlocks_PaintEndDrawCommand(*m_rClippingData));
	}
}

void SRenderPaintDynamicSVG::OnSVGElementLoaded(const SPaintSVGElementDataBase* pSVGElementData)
{
	m_pLoadedSVGElementDatabase = pSVGElementData;
	if (m_rShapeNode != nullptr)
	{
		m_rShapeNode->SetDirty(0x80000uLL, false);
	}
}

SBackgroundWorkState* SRenderPaintDynamicSVG::GetBackgroundWorkState()
{
	return &m_backgroundWorkState;
}

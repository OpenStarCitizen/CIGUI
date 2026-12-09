#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_MoviePaintRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_MovieSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "EntityComponentUIPaintRenderNode.h"
#include "PaintDrawCommands.h"
#include "PaintManager.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>

CBuildingBlocks_MoviePaintRenderer::CBuildingBlocks_MoviePaintRenderer(
	CBuildingBlocks_MovieSceneNode& rMovieNode,
	IEntityComponentUIPaintRenderNode& rRenderNode)
	: CBuildingBlocks_BasePaintRenderer(rMovieNode, rRenderNode)
	, m_movieSeeks(rMovieNode.GetMovieSeeks())
	, m_rMovieNode(&rMovieNode)
	, m_movieHandle()
	, m_fileHandle()
	, m_movieDurationMs(0)
	, m_pAudioInterface(nullptr)
{
	m_fileHandle.value = 0;
}

void CBuildingBlocks_MoviePaintRenderer::PrepareUpdate()
{
	if (CBinkVideoManager::ref()->HasVideoFinished(m_fileHandle))
	{
		if (m_rMovieNode != nullptr)
		{
			m_rMovieNode->OnMovieFinished();
		}
		StopVideo();
	}
}

void CBuildingBlocks_MoviePaintRenderer::OnActivate()
{
	CBuildingBlocks_BasePaintRenderer::OnActivate();

	if (!m_rPaintService->IsHandleValid(m_movieHandle))
	{
		const bool moviePlaying = m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying);
		const int64 startTimeField = m_rSceneNode->GetField(EBuildingBlocksIntegerField::MovieStartTimeMs);
		const CryStringT<char> filename = GetFilename();
		CryStackStringT<char, 512> name = GetBaseObjectName().c_str();
		name.append("_Movie");

		CRY_ASSERT_MESSAGE(m_pPreviewScene, "[BuildingBlocks] : Accessing scene before assigned");

		const SPaintObjectCreationParams params(
			name.c_str(),
			&m_objectOrderKey,
			m_pPreviewScene,
			m_sortingLayerValue,
			m_rSceneNode->DoesSortViaPivot(),
			false,
			0,
			0);
		m_rPaintService->CreateMovieObject(m_movieHandle, params, filename.c_str());
		SetObjectDirty();

		if (moviePlaying)
		{
			const bool hasStartOffset = m_rMovieNode->GetMovieSeeks() || !m_rMovieNode->m_movieList.empty();
			if (m_fileHandle.value == 0)
			{
				m_fileHandle = CBinkVideoManager::ref()->LoadVideo(
					m_rMovieNode->m_validPath.c_str(),
					m_pAudioInterface,
					!m_rMovieNode->m_movieList.empty(),
					false);
				AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintSetMovieVideoHandleCommand(m_fileHandle));
			}

			float startTimeSec = 0.0f;
			if (hasStartOffset)
			{
				const int64 nowMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
				int64 movieStartTimeMs = startTimeField;
				if (m_rMovieNode->m_rMovieDef->m_movieStartTimeMs > 0)
				{
					movieStartTimeMs = m_rMovieNode->m_rMovieDef->m_movieStartTimeMs;
				}
				int64 movieOffset = nowMs - movieStartTimeMs;
				if (m_rMovieNode->m_validPath.empty())
				{
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_WARNING,
						"[BuildingBlocks] %s : No movie path specified",
						"CBuildingBlocks_MoviePaintRenderer::OnActivate");
				}
				else
				{
					const int64 durationMs = CBinkVideoManager::ref()->GetDuration(m_rMovieNode->m_validPath.c_str());
					if (durationMs > 0 && m_rMovieNode->IsLooping() && movieOffset >= durationMs)
					{
						movieOffset %= durationMs;
					}
				}
				startTimeSec = static_cast<float>(movieOffset) / 1000.0f;
			}

			StartVideo(startTimeSec);
		}
	}
}

void CBuildingBlocks_MoviePaintRenderer::OnDeactivate()
{
	CBuildingBlocks_BasePaintRenderer::OnDeactivate();

	if (m_fileHandle.value != 0)
	{
		CBinkVideoManager::ref()->UnloadVideo(m_fileHandle);
		m_fileHandle.value = 0;
	}

	m_rPaintService->DestroyObject(m_movieHandle);
}

void CBuildingBlocks_MoviePaintRenderer::OnUpdate()
{
	CBuildingBlocks_BasePaintRenderer::OnUpdate();

	if (m_rSceneNode->IsDirty(4uLL))
	{
		SetTransformCommand(m_movieHandle);
	}

	if (m_rSceneNode->IsDirty(1uLL))
	{
		AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintSetAlphaCommand(m_rSceneNode->GetAlpha()));
	}

	if (m_rSceneNode->IsDirty(5uLL))
	{
		AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintSetVisibleCommand(ShouldRedraw()));
	}

	if (m_rSceneNode->IsDirty(0x80000uLL))
	{
		UpdatePath();
	}

	if (m_rSceneNode->IsDirty(0x100000uLL))
	{
		UpdatePlaying();
	}

	if (m_movieSeeks && m_rSceneNode->IsDirty(0x200000uLL))
	{
		UpdateTime();
	}

	if (m_rSceneNode->IsDirty(0x200uLL))
	{
		const Vec2 size = m_rSceneNode->GetSize();
		ResizeVideo(static_cast<int>(size.x), static_cast<int>(size.y));
	}

	if (m_fileHandle.value != 0 && m_rPaintService->IsHandleValid(m_movieHandle))
	{
		CBinkVideoManager::ref()->RequestTextureUpdate(m_fileHandle, ShouldRedraw());
		AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintUpdateRenderInfoCommand(Vec3(0.0f, 0.0f, 0.0f), m_clippingData));
	}
}

void CBuildingBlocks_MoviePaintRenderer::UpdatePath()
{
	OnDeactivate();

	if (!m_rMovieNode->m_validPath.empty())
	{
		OnActivate();
		m_fileHandle = CBinkVideoManager::ref()->LoadVideo(
			m_rMovieNode->m_validPath.c_str(),
			m_pAudioInterface,
			!m_rMovieNode->m_movieList.empty(),
			m_movieSeeks);
		AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintSetMovieVideoHandleCommand(m_fileHandle));

		const Vec2 size = m_rSceneNode->GetSize();
		ResizeVideo(static_cast<int>(size.x), static_cast<int>(size.y));

		float startTimeSec = 0.0f;
		if (m_movieSeeks)
		{
			m_movieDurationMs = CBinkVideoManager::ref()->GetDuration(m_fileHandle);
			int64 movieOffset = m_rMovieNode->GetMovieOffset();
			if (m_rMovieNode->IsLooping()
				&& m_movieDurationMs > 0
				&& m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying)
				&& movieOffset >= m_movieDurationMs)
			{
				movieOffset %= m_movieDurationMs;
			}
			startTimeSec = static_cast<float>(movieOffset) / 1000.0f;
		}

		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying))
		{
			StartVideo(startTimeSec);
		}
	}
}

void CBuildingBlocks_MoviePaintRenderer::UpdatePlaying()
{
	if (m_rMovieNode == nullptr || m_rMovieNode->m_validPath.empty())
	{
		return;
	}

	if (m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(53)))
	{
		if (m_movieSeeks)
		{
			if (m_fileHandle.value != 0)
			{
				const bool isLooping = m_rMovieNode->IsLooping();
				m_fileHandle = CBinkVideoManager::ref()->LoadVideo(
					m_rMovieNode->m_validPath.c_str(),
					m_pAudioInterface,
					!isLooping,
					true);
				AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintSetMovieVideoHandleCommand(m_fileHandle));
			}

			m_movieDurationMs = CBinkVideoManager::ref()->GetDuration(m_fileHandle);
			int64 movieOffset = m_rMovieNode->GetMovieOffset();
			if (m_rMovieNode->IsLooping() && m_movieDurationMs > 0 && movieOffset >= m_movieDurationMs)
			{
				if (m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(53)))
				{
					movieOffset %= m_movieDurationMs;
				}
			}
			StartVideo(static_cast<float>(movieOffset) / 1000.0f);
		}
		else
		{
			ResumeVideo();
		}
	}
	else
	{
		PauseVideo();
	}
}

void CBuildingBlocks_MoviePaintRenderer::UpdateTime()
{
	if (m_rMovieNode == nullptr)
	{
		return;
	}

	if (m_movieDurationMs < 1)
	{
		m_movieDurationMs = CBinkVideoManager::ref()->GetDuration(m_fileHandle);
	}

	if (!m_rMovieNode->m_validPath.empty())
	{
		int64 movieOffset = m_rMovieNode->GetMovieOffset();
		if (m_rMovieNode->IsLooping() && m_movieDurationMs > 0 && m_movieSeeks && movieOffset >= m_movieDurationMs)
		{
			movieOffset %= m_movieDurationMs;
		}
		StartVideo(static_cast<float>(movieOffset) / 1000.0f);
	}
}

void CBuildingBlocks_MoviePaintRenderer::StartVideo(float startTime)
{
	CRY_ASSERT_MESSAGE(m_fileHandle.value != 0, "[BuildingBlocks] Starting video without a loaded video present.");

	const bool shouldLoop = m_rMovieNode->m_movieList.empty() && m_rMovieNode->IsLooping();
	CBinkVideoManager::ref()->SetLooping(m_fileHandle, shouldLoop);
	CBinkVideoManager::ref()->SetNeverSeeks(m_fileHandle, m_rMovieNode->GetNeverSeeks());
	CBinkVideoManager::ref()->StartVideo(m_fileHandle, m_pAudioInterface, startTime);
	CPaintManager::ref()->UpdateTextureData(GetFilename(), CBinkVideoManager::ref()->GetTexturePtr(m_fileHandle));
}

void CBuildingBlocks_MoviePaintRenderer::PauseVideo()
{
	if (m_fileHandle.value != 0)
	{
		CBinkVideoManager::ref()->PauseVideo(m_fileHandle);
	}
}

void CBuildingBlocks_MoviePaintRenderer::ResumeVideo()
{
	if (m_fileHandle.value != 0)
	{
		CBinkVideoManager::ref()->ResumeVideo(m_fileHandle);
	}
}

void CBuildingBlocks_MoviePaintRenderer::StopVideo()
{
	CRY_ASSERT_MESSAGE(m_fileHandle.value != 0, "[BuildingBlocks] Stopping video without a loaded video present.");

	CBinkVideoManager::ref()->StopVideo(m_fileHandle);
	CPaintManager::ref()->ClearTextureData(GetFilename());
}

void CBuildingBlocks_MoviePaintRenderer::ResizeVideo(int width, int height)
{
	if (!m_rPaintService->IsHandleValid(m_movieHandle))
	{
		return;
	}

	const Vec2_tpl<int> contentSize(width, height);
	Vec2_tpl<int> movieSize = contentSize;

	if (m_fileHandle.value != 0)
	{
		const Vec3 dims = CBinkVideoManager::ref()->GetDimensions(m_fileHandle);
		if (dims.x > 0.0f && dims.y > 0.0f)
		{
			movieSize.x = static_cast<int>(dims.x);
			movieSize.y = static_cast<int>(dims.y);
		}
	}

	AddPaintCommand(m_movieHandle, SBuildingBlocks_PaintSetMovieSizeCommand(contentSize, movieSize));
}

CryStringT<char> CBuildingBlocks_MoviePaintRenderer::GetFilename() const
{
	if (m_rMovieNode != nullptr)
	{
		return m_rMovieNode->GetValidMoviePath();
	}

	CryStackStringT<char, 256> fallbackName = GetBaseObjectName();
	fallbackName.append("_MovieList");
	return CryStringT<char>(fallbackName.c_str());
}

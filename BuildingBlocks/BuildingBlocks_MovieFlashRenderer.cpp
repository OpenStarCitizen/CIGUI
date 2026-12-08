#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_MovieFlashRenderer.h"

#include "BinkVideoManager.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_MovieSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryFlash/IFlashPlayer.h>
#include <CryMath/Cry_Math.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <cstring>

CBuildingBlocks_MovieFlashRenderer::CBuildingBlocks_MovieFlashRenderer(
	CBuildingBlocks_MovieSceneNode& rMovieNode,
	IBuildingBlocksFlashService& rFlashService)
	: CBuildingBlocks_BaseFlashRenderer(rMovieNode, rFlashService)
	, m_movieSeeks(rMovieNode.GetMovieSeeks())
	, m_rMovieNode(&rMovieNode)
	, m_flashPlayerWrapperPtr(rFlashService.GetFlashPlayerWrapper())
	, m_movieDurationMs(0)
{
}

const char* CBuildingBlocks_MovieFlashRenderer::GetFlashClassName() const
{
	return "bhvr.widgets.BuildingBlocks.MovieWidget";
}

void CBuildingBlocks_MovieFlashRenderer::OnSetFlashObject(IFlashVariableObject* pFlashObject)
{
	CBuildingBlocks_BaseFlashRenderer::OnSetFlashObject(pFlashObject);

	if (m_flashObject != nullptr && m_rMovieNode != nullptr)
	{
		UpdatePath();
		const Vec2 size = m_rSceneNode->GetSize();
		ResizeVideo(static_cast<int>(size.x), static_cast<int>(size.y));
		if (m_rMovieNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(53)))
		{
			const float offsetSec = static_cast<float>(m_rMovieNode->GetMovieOffset()) / 1000.0f;
			StartVideo(offsetSec);
		}
	}
}

void CBuildingBlocks_MovieFlashRenderer::UpdatePath()
{
	if (m_flashObject == nullptr || m_rMovieNode == nullptr)
	{
		return;
	}

	const CryStringT<char>& validPath = m_rMovieNode->m_validPath;
	if (validPath.empty())
	{
		return;
	}

	const Vec2 size = m_rSceneNode->GetSize();
	const SFlashVarValue args[3] =
	{
		SFlashVarValue(validPath.c_str()),
		SFlashVarValue(size.x),
		SFlashVarValue(size.y)
	};
	m_flashObject->Invoke("Engine_LoadMovie_Flash", args, 3u, nullptr);

	if (m_movieSeeks)
	{
		ReadDuration();
		int64 movieOffset = m_rMovieNode->GetMovieOffset();
		if (m_rMovieNode->IsLooping() && m_movieDurationMs > 0 && movieOffset >= m_movieDurationMs)
		{
			movieOffset %= m_movieDurationMs;
		}
		if (m_rMovieNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(53)))
		{
			StartVideo(static_cast<float>(movieOffset) / 1000.0f);
		}
	}
}

void CBuildingBlocks_MovieFlashRenderer::Update()
{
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

	if (m_rSceneNode->IsDirty(0x200uLL) && m_rMovieNode != nullptr)
	{
		const Vec2 size = m_rMovieNode->GetSize();
		ResizeVideo(static_cast<int>(size.x), static_cast<int>(size.y));
	}

	CBuildingBlocks_BaseFlashRenderer::Update();
}

void CBuildingBlocks_MovieFlashRenderer::UpdatePlaying()
{
	if (m_rMovieNode == nullptr || m_rMovieNode->m_validPath.empty())
	{
		return;
	}

	if (m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(53)))
	{
		const int64 nowMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
		if (m_movieSeeks)
		{
			ReadDuration();
			int64 movieOffset = m_rMovieNode->GetMovieOffset();
			if (m_rMovieNode->IsLooping() && m_movieDurationMs > 0 && movieOffset >= m_movieDurationMs)
			{
				movieOffset %= m_movieDurationMs;
			}
			StartVideo(static_cast<float>(movieOffset) / 1000.0f);
			m_rMovieNode->SetMovieStartTime(nowMs - movieOffset);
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

void CBuildingBlocks_MovieFlashRenderer::UpdateTime()
{
	if (m_rMovieNode == nullptr)
	{
		return;
	}

	if (m_movieDurationMs < 1)
	{
		ReadDuration();
	}

	if (!m_rMovieNode->m_validPath.empty())
	{
		const int64 nowMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
		int64 movieOffset = m_rMovieNode->GetMovieOffset();
		if (m_rMovieNode->IsLooping() && m_movieDurationMs > 0 && m_movieSeeks && movieOffset >= m_movieDurationMs)
		{
			movieOffset %= m_movieDurationMs;
		}
		StartVideo(static_cast<float>(movieOffset) / 1000.0f);
		m_rMovieNode->SetMovieStartTime(nowMs - movieOffset);
	}
}

void CBuildingBlocks_MovieFlashRenderer::StartVideo(float startTime)
{
	if (m_flashObject != nullptr)
	{
		m_flashObject->SetMember("movieFrameToStartAt", SFlashVarValue(startTime));
		const SFlashVarValue args[1] =
		{
			SFlashVarValue(startTime)
		};
		m_flashObject->Invoke("Engine_PlayMovieFromFrame_Flash", args, 1u, nullptr);
	}
}

void CBuildingBlocks_MovieFlashRenderer::PopulateFlashObject(IFlashVariableObject& rParams) const
{
	CBuildingBlocks_BaseFlashRenderer::PopulateFlashObject(rParams);

	if (m_rMovieNode == nullptr)
	{
		return;
	}

	const CryStringT<char>& validPath = m_rMovieNode->m_validPath;
	if (validPath.empty())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : No movie path specified",
			"CBuildingBlocks_MovieFlashRenderer::PopulateFlashObject");
	}

	const bool shouldAutoPlay = m_rSceneNode->GetField(static_cast<EBuildingBlocksBooleanField::Enum>(53));
	const bool shouldLoop = m_rMovieNode->IsLooping();
	const bool neverSeeks = m_rMovieNode->GetNeverSeeks();
	const int64 movieStartTimeMs = m_rSceneNode->GetField(static_cast<EBuildingBlocksIntegerField::Enum>(33));

	rParams.SetMember("moviePath", SFlashVarValue(validPath.c_str()));
	rParams.SetMember("shouldAutoPlay", SFlashVarValue(shouldAutoPlay));
	rParams.SetMember("shouldLoop", SFlashVarValue(shouldLoop));
	rParams.SetMember("neverSeeks", SFlashVarValue(neverSeeks));
	rParams.SetMember("movieFrameToStartAt", SFlashVarValue(static_cast<float>(movieStartTimeMs) / 1000.0f));
}

void CBuildingBlocks_MovieFlashRenderer::ReadDuration()
{
	m_movieDurationMs = 0;
	if (m_rMovieNode != nullptr && !m_rMovieNode->m_validPath.empty())
	{
		gEnv->pSystem->LoadFlashVideoInfo(m_rMovieNode->m_validPath.c_str(), &m_movieDurationMs);
		m_rMovieNode->SetMovieDuration(m_movieDurationMs);
	}
}

void CBuildingBlocks_MovieFlashRenderer::PauseVideo()
{
	if (m_flashObject != nullptr)
	{
		m_flashObject->Invoke("Engine_PauseMovie_Flash", nullptr, 0u, nullptr);
	}
}

void CBuildingBlocks_MovieFlashRenderer::ResumeVideo()
{
	if (m_flashObject != nullptr)
	{
		m_flashObject->Invoke("Engine_ResumeMovie_Flash", nullptr, 0u, nullptr);
	}
}

void CBuildingBlocks_MovieFlashRenderer::StopVideo()
{
	if (m_flashObject != nullptr)
	{
		m_flashObject->Invoke("Engine_StopMovie_Flash", nullptr, 0u, nullptr);
	}
}

void CBuildingBlocks_MovieFlashRenderer::ResizeVideo(int width, int height)
{
	if (m_flashObject == nullptr)
	{
		return;
	}

	const SFlashVarValue args[2] =
	{
		SFlashVarValue(width),
		SFlashVarValue(height)
	};
	m_flashObject->Invoke("Engine_ResizeMovie_Flash", args, 2u, nullptr);
}

void CBuildingBlocks_MovieFlashRenderer::OnPlayerDeactivate()
{
	StopVideo();
}

void CBuildingBlocks_MovieFlashRenderer::HandleExternalInterfaceCall(
	const char* methodName,
	const SFlashVarValue* pArgs,
	uint32 numArgs)
{
	if (methodName != nullptr && std::strcmp(methodName, "OnMovieFinished") == 0)
	{
		if (m_rMovieNode != nullptr)
		{
			m_rMovieNode->OnMovieFinished();
		}
	}
}

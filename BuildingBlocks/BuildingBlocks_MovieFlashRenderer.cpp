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
	(void)pFlashObject;

	ReadDuration();

	if (const IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment())
	{
		if (const IBuildingBlocksFlashService* const pFlashService = pEnv->GetFlashService())
		{
			m_flashPlayerWrapperPtr = pFlashService->GetFlashPlayerWrapper();
		}
	}

	if (m_flashPlayerWrapperPtr != nullptr)
	{
		if (IFlashPlayer* const pFlashPlayer = m_flashPlayerWrapperPtr->GetSourceTemp())
		{
			pFlashPlayer->AddExternalInterfaceHandler(this);
			pFlashPlayer->Release();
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

	int64 startTimeMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
	const Vec3 size = m_rSceneNode->GetSize();
	const SFlashVarValue args[3] =
	{
		SFlashVarValue(validPath.c_str()),
		SFlashVarValue(size.x),
		SFlashVarValue(size.y)
	};

	float startTimeSec = 0.0f;
	if (m_movieSeeks)
	{
		ReadDuration();
		int64 movieOffset = m_rMovieNode->GetMovieOffset();
		if (m_rMovieNode->IsLooping()
			&& m_movieDurationMs > 0
			&& m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying)
			&& movieOffset >= m_movieDurationMs)
		{
			movieOffset %= m_movieDurationMs;
		}
		startTimeSec = static_cast<float>(movieOffset) / 1000.0f;
		startTimeMs -= movieOffset;
	}

	m_flashObject->Invoke("Engine_LoadMovie_Flash", args, 3u, nullptr);

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying))
	{
		m_rMovieNode->SetMovieStartTime(startTimeMs);
		StartVideo(startTimeSec);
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

	if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying))
	{
		int64 startTimeMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
		if (m_movieSeeks)
		{
			ReadDuration();
			if (m_flashObject != nullptr)
			{
				int64 movieOffset = m_rMovieNode->GetMovieOffset();
				if (m_rMovieNode->IsLooping()
					&& m_movieDurationMs > 0
					&& m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying)
					&& movieOffset >= m_movieDurationMs)
				{
					movieOffset %= m_movieDurationMs;
				}
				startTimeMs -= movieOffset;
				m_flashObject->SetMember(
					"movieFrameToStartAt",
					SFlashVarValue(static_cast<float>(movieOffset) / 1000.0f));
			}
			m_rMovieNode->SetMovieStartTime(startTimeMs);
		}
		ResumeVideo();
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
		if (m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying))
		{
			m_flashObject->Invoke("Engine_PlayMovieFromFrame_Flash", nullptr, 0u, nullptr);
		}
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
	const bool shouldAutoPlay = m_rSceneNode->GetField(EBuildingBlocksBooleanField::MoviePlaying);
	int64 movieStartTimeMs = m_rSceneNode->GetField(EBuildingBlocksIntegerField::MovieStartTimeMs);

	rParams.SetMember("moviePath", SFlashVarValue(validPath.c_str()));
	rParams.SetMember("shouldAutoPlay", SFlashVarValue(shouldAutoPlay));
	rParams.SetMember("shouldLoop", SFlashVarValue(m_rMovieNode->m_movieList.empty() && m_rMovieNode->IsLooping()));
	rParams.SetMember("neverSeeks", SFlashVarValue(m_rMovieNode->GetNeverSeeks()));

	if (shouldAutoPlay && (m_rMovieNode->GetMovieSeeks() || !m_rMovieNode->m_movieList.empty()))
	{
		const int64 nowMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
		if (m_rMovieNode->m_rMovieDef->m_movieStartTimeMs > 0)
		{
			movieStartTimeMs = m_rMovieNode->m_rMovieDef->m_movieStartTimeMs;
		}
		int64 movieOffset = nowMs - movieStartTimeMs;

		int64 movieDurationMs = 0;
		if (validPath.empty())
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] %s : No movie path specified",
				"CBuildingBlocks_MovieFlashRenderer::PopulateFlashObject");
		}
		else
		{
			gEnv->pSystem->LoadFlashVideoInfo(validPath.c_str(), &movieDurationMs);
		}

		if (movieDurationMs > 0 && m_rMovieNode->IsLooping() && movieOffset >= movieDurationMs)
		{
			movieOffset %= movieDurationMs;
		}

		rParams.SetMember("movieFrameToStartAt", SFlashVarValue(static_cast<float>(movieOffset) / 1000.0f));
	}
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
	if (m_flashPlayerWrapperPtr != nullptr)
	{
		if (IFlashPlayer* const pFlashPlayer = m_flashPlayerWrapperPtr->GetSourceTemp())
		{
			pFlashPlayer->RemoveExternalInterfaceHandler(this);
			pFlashPlayer->Release();
		}
		m_flashPlayerWrapperPtr = nullptr;
	}
}

void CBuildingBlocks_MovieFlashRenderer::HandleExternalInterfaceCall(
	const char* methodName,
	const SFlashVarValue* pArgs,
	uint32 numArgs)
{
	if (methodName != nullptr
		&& pArgs != nullptr
		&& numArgs > 1u
		&& std::strcmp(methodName, "OnMovieFinished") == 0
		&& pArgs[1].GetType() == SFlashVarValue::eObject)
	{
		const std::shared_ptr<IFlashVariableObject> pTarget = pArgs[1].GetObject();
		if (pTarget != nullptr && m_flashObject != nullptr && (*pTarget == *m_flashObject))
		{
			if (m_rMovieNode != nullptr)
			{
				m_rMovieNode->OnMovieFinished();
			}
		}
	}
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_MovieSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_MovieFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_MoviePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/IFileSystem.h>
#include <CryString/CryFixedString.h>
#include <CryString/CryPath.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_MovieSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_MovieSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_MovieSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_MovieSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_MovieSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_MovieSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_MovieSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_MovieSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetMovieDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("moviePath", offsetof(SBuildingBlocks_WidgetMovieDef, m_moviePath)),
			SDataCoreFieldDesc::Create<DataCoreArray<DCString>>("m_movieList", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieList)),
			SDataCoreFieldDesc::Create<int32>("movieStartTimeMs", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieStartTimeMs)),
			SDataCoreFieldDesc::Create<bool>("moviePlaying", offsetof(SBuildingBlocks_WidgetMovieDef, m_moviePlaying)),
			SDataCoreFieldDesc::Create<bool>("movieLooping", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieLooping)),
			SDataCoreFieldDesc::Create<bool>("movieSeeks", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieSeeks)),
			SDataCoreFieldDesc::Create<bool>("neverSeeks", offsetof(SBuildingBlocks_WidgetMovieDef, m_neverSeeks)),
			SDataCoreFieldDesc::Create<DCString>("movieCompleteURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieCompleteURL)),
			SDataCoreFieldDesc::Create<DCString>("movieSkipOffsetURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieSkipOffsetURL)),
			SDataCoreFieldDesc::Create<DCString>("currentMovieIndexURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_currentMovieIndexURL)),
			SDataCoreFieldDesc::Create<DCString>("movieListContainerURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieListContainerURL)),
			SDataCoreFieldDesc::Create<DCString>("movieListVariableURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_movieListVariableURL)),
			SDataCoreFieldDesc::Create<DCString>("currentMovieStartTimeURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_currentMovieStartTimeURL)),
			SDataCoreFieldDesc::Create<DCString>("currentMovieLengthURL", offsetof(SBuildingBlocks_WidgetMovieDef, m_currentMovieLengthURL)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetMovieDef::TypeName(),
			&creator,
			defs,
			14u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetMovieDef));
	}
};

static _CBuildingBlocks_MovieSceneNode_AutoRegister s___CBuildingBlocks_MovieSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetMovieDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_MovieSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetMovieDef::Development_GetURLDescriptor(size_t index) const
{
	const DCString* const urls[7] =
	{
		&m_movieCompleteURL,
		&m_movieSkipOffsetURL,
		&m_currentMovieIndexURL,
		&m_movieListContainerURL,
		&m_movieListVariableURL,
		&m_currentMovieStartTimeURL,
		&m_currentMovieLengthURL
	};
	if (index < 7)
	{
		return urls[index]->c_str();
	}
	return SBuildingBlocks_WidgetDisplayBaseDef::Development_GetURLDescriptor(index - 7);
}

void CBuildingBlocks_MovieSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[static_cast<EBuildingBlocksBooleanField::Enum>(53)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_MovieSceneNode, m_localMoviePlaying), 0x100000uLL, 0u, 0u, 0u, 0u, 0u);
	s_kIntegerFieldUpdaterSettings[static_cast<EBuildingBlocksIntegerField::Enum>(33)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_MovieSceneNode, m_localServerTimeStartedAtMs), 0x200000uLL, 0u, 25u, 0u, 2u, 0u);
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(26)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_MovieSceneNode, m_localMoviePath), 0x80000uLL, 0u, 23u, 0u, 2u, 0u);
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(24)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_MovieSceneNode, m_localMovieListContainerURL), 0x80000uLL, 0u, 24u, 0u, 2u, 0u);
	s_kStringFieldUpdaterSettings[static_cast<EBuildingBlocksStringField::Enum>(25)] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_MovieSceneNode, m_localMovieListVariableURL), 0x80000uLL, 0u, 24u, 0u, 0u, 0u);
}

CBuildingBlocks_MovieSceneNode::CBuildingBlocks_MovieSceneNode(
	const SBuildingBlocks_WidgetMovieDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rMovieDef(&rDef)
	, m_pMoviePlayer(nullptr)
	, m_movieStartOffset(0)
	, m_totalMovieTime(0)
	, m_movieIndex(0)
{
	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	const EBuildingBlocks_RendererType::Enum rendererType = GetRendererType();

	if (!m_rMovieDef->m_movieListContainerURL.empty() && !m_rMovieDef->m_movieListVariableURL.empty())
	{
		m_localMovieListContainerURL = m_rMovieDef->m_movieListContainerURL.c_str();
		m_localMovieListVariableURL = m_rMovieDef->m_movieListVariableURL.c_str();
		AddAsListener(m_localMovieListContainerURL, m_movieListContainerURL, pVariableService);
	}
	else if (m_rMovieDef->m_movieList.size() > 0)
	{
		m_movieLengths.reserve(m_rMovieDef->m_movieList.size());
		for (const DCString& rEntry : m_rMovieDef->m_movieList)
		{
			if (!gEnv->pCryPak->IsFileExist(rEntry.c_str(), ICryPak::eFileLocation_Any))
			{
				CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] Movie scene node '%s' is pointing to a Bink movie which doesn't exist (%s).", m_rDef->m_name.c_str(), rEntry.c_str());
				continue;
			}

			int64 movieDurationMs = 0;
			if (rendererType == EBuildingBlocks_RendererType::Flash)
			{
				gEnv->pSystem->LoadFlashVideoInfo(rEntry.c_str(), &movieDurationMs);
			}
			else if (rendererType == EBuildingBlocks_RendererType::Paint)
			{
				movieDurationMs = CBinkVideoManager::ref()->GetDuration(rEntry.c_str());
			}
			else
			{
				CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] Movie scene node '%s' is pointing to a Bink movie which doesn't exist (%s).", m_rDef->m_name.c_str(), rEntry.c_str());
				continue;
			}

			if (movieDurationMs > 0)
			{
				m_movieList.push_back(CryStringT<char>(rEntry.c_str()));
				m_movieLengths.push_back(movieDurationMs);
				m_totalMovieTime += movieDurationMs;
			}
		}
	}

	if (!m_rMovieDef->m_currentMovieStartTimeURL.empty())
	{
		m_currentMovieStartTimeURL = CBindingsDynamicURL(m_namespaceURL, m_rMovieDef->m_currentMovieStartTimeURL.c_str()).GetStaticURL();
	}

	if (!m_rMovieDef->m_currentMovieLengthURL.empty())
	{
		m_currentMovieLengthURL = CBindingsDynamicURL(m_namespaceURL, m_rMovieDef->m_currentMovieLengthURL.c_str()).GetStaticURL();
	}

	m_localMoviePlaying = m_rMovieDef->m_moviePlaying;
	if (m_localMoviePlaying)
	{
		m_localServerTimeStartedAtMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
	}

	if (!m_movieList.empty())
	{
		const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		const CTimeValue startTime(static_cast<int64>(GetField(EBuildingBlocksIntegerField::MovieStartTimeMs)) * 10000LL);
		m_movieIndex = CalculateCurrentMovie((currentTime - startTime).GetMilliSecondsAsInt64());
	}

	CryStackStringT<char, 512> pathStr("/");
	if (m_movieIndex >= 0 && static_cast<size_t>(m_movieIndex) < m_movieList.size())
	{
		pathStr.append(m_movieList[static_cast<size_t>(m_movieIndex)].c_str());
	}
	else
	{
		pathStr.append(m_rMovieDef->m_moviePath.c_str());
	}
	m_localMoviePath = pathStr.c_str();
	RefreshValidPath();

	if (!m_rMovieDef->m_movieCompleteURL.empty())
	{
		m_movieCompleteURL = CBindingsDynamicURL(m_namespaceURL, m_rMovieDef->m_movieCompleteURL.c_str()).GetStaticURL();
	}

	if (!m_rMovieDef->m_currentMovieIndexURL.empty())
	{
		m_currentMovieIndexURL = CBindingsDynamicURL(m_namespaceURL, m_rMovieDef->m_currentMovieIndexURL.c_str()).GetStaticURL();
	}

	AddAsListener(CryStringT<char>(m_rMovieDef->m_movieSkipOffsetURL.c_str()), m_offsetIndexURL, pVariableService);
	RequestProcessPreparePhase(1u);
}

void CBuildingBlocks_MovieSceneNode::OnCallFunction(uint8 functionID)
{
	switch (functionID)
	{
	case 23:
	{
		const bool bPlaying = GetField(EBuildingBlocksBooleanField::MoviePlaying) || m_rMovieDef->m_moviePlaying;
		SetField(EBuildingBlocksBooleanField::MoviePlaying, bPlaying, static_cast<EFieldModifyReason::Enum>(1));
		RefreshValidPath();
		if (m_validPath.empty() && m_pMoviePlayer != nullptr)
		{
			m_pMoviePlayer->StopVideo();
		}
		break;
	}
	case 24:
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			if (m_movieListContainerURL.IsValid())
			{
				pService->RemoveVariableListener(m_movieListContainerURL, this, true);
			}
			AddAsListener(m_localMovieListContainerURL, m_movieListContainerURL, pService);
		}
		break;
	case 25:
		if (!m_movieList.empty())
		{
			RefreshCurrentMovieListIndex(false);
		}
		break;
	default:
		CBuildingBlocks_SceneNode::OnCallFunction(functionID);
		break;
	}
}

void CBuildingBlocks_MovieSceneNode::RefreshCurrentMovieListIndex(bool bForce)
{
	const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
	const CTimeValue timeStarted(static_cast<int64>(GetField(EBuildingBlocksIntegerField::MovieStartTimeMs)) * 10000LL);
	const int nextIdx = CalculateCurrentMovie((currentTime - timeStarted).GetMilliSecondsAsInt64());
	if ((bForce || nextIdx != m_movieIndex) && nextIdx >= 0)
	{
		m_movieIndex = nextIdx;
		if (static_cast<size_t>(m_movieIndex) >= m_movieList.size())
		{
			if (!m_rMovieDef->m_movieLooping)
			{
				return;
			}
			m_movieIndex = 0;
		}

		CryStackStringT<char, 512> pathStr("/");
		pathStr.append(m_movieList[static_cast<size_t>(m_movieIndex)].c_str());
		SetField(EBuildingBlocksStringField::MoviePath, CryStringT<char>(pathStr.c_str()), static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_MovieSceneNode::RefreshValidPath()
{
	const CryStackStringT<char, 512> oldPath(m_validPath.c_str());
	m_validPath.clear();

	CryStackStringT<char, 512> validPath(GetField(EBuildingBlocksStringField::MoviePath).c_str());
	PathUtil::ToUnixPath(validPath);

	if (!validPath.empty())
	{
		while (!validPath.empty() && validPath[0] == '/')
		{
			validPath.erase(0, 1);
		}

		if (!validPath.empty() && gEnv->pCryPak->IsFileExist(validPath.c_str(), ICryPak::eFileLocation_Any))
		{
			m_validPath.Format("/%s", validPath.c_str());
		}
	}

	if (m_currentMovieLengthURL.IsValid() && std::strcmp(oldPath.c_str(), m_validPath.c_str()) != 0)
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			int64 movieDurationMs = 0;
			if (m_movieList.empty())
			{
				gEnv->pSystem->LoadFlashVideoInfo(m_validPath.c_str(), &movieDurationMs);
			}
			else
			{
				if (m_movieIndex < 0 || static_cast<size_t>(m_movieIndex) >= m_movieLengths.size())
				{
					CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] %s : MovieIndex outside of bounds of m_movieLengths array size, something has gone wrong with the calculations in MovieNode for '%s'", "CBuildingBlocks_MovieSceneNode::RefreshValidPath", m_rDef->m_name.c_str());
					return;
				}
				movieDurationMs = m_movieLengths[static_cast<size_t>(m_movieIndex)];
			}
			pService->RequestModifyVariable(m_currentMovieLengthURL, gEnv->pGame->GetClientActor(), movieDurationMs, true);
		}
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_MovieSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	CBuildingBlocks_MovieFlashRenderer* const pRenderer = new CBuildingBlocks_MovieFlashRenderer(*this, rFlashService);
	m_pMoviePlayer = pRenderer;
	return pRenderer;
}

IBuildingBlocksRenderer* CBuildingBlocks_MovieSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	CBuildingBlocks_MoviePaintRenderer* const pRenderer = new CBuildingBlocks_MoviePaintRenderer(*this, rRenderNode);
	m_pMoviePlayer = pRenderer;
	return pRenderer;
}

uint64 CBuildingBlocks_MovieSceneNode::GetInitialNonDirtyFlags() const
{
	return 3688448uLL;
}

uint8 CBuildingBlocks_MovieSceneNode::GetSupportedRenderers() const
{
	return 12u;
}

void CBuildingBlocks_MovieSceneNode::OnRendererDeactivated()
{
	if (m_pMoviePlayer != nullptr)
	{
		m_pMoviePlayer->OnPlayerDeactivate();
		m_pMoviePlayer = nullptr;
	}
	else if (IBuildingBlocksMoviePlayer* const pPlayer = GetMoviePlayer())
	{
		pPlayer->OnPlayerDeactivate();
	}
	CBuildingBlocks_SceneNode::OnRendererDeactivated();
}

int CBuildingBlocks_MovieSceneNode::CalculateCurrentMovie(int64 elapsedTimeMs)
{
	int64 remainingMs = elapsedTimeMs;
	if (m_totalMovieTime > 0)
	{
		remainingMs = elapsedTimeMs % m_totalMovieTime;
	}

	for (size_t i = 0; i < m_movieLengths.size(); ++i)
	{
		if (remainingMs - m_movieLengths[i] < 0)
		{
			m_movieStartOffset = remainingMs;
			if (m_currentMovieIndexURL.IsValid())
			{
				if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
				{
					if (pService->FindVariable(m_currentMovieIndexURL) != nullptr)
					{
						pService->RequestModifyVariable(m_currentMovieIndexURL, gEnv->pGame->GetClientActor(), static_cast<int64>(i), true);
					}
					else
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_WARNING,
							"[BuildingBlocks] MovieSceneNode : '%s' failed to find variable '%s'",
							m_rDef->m_name.c_str(),
							m_currentMovieIndexURL.GetDebugName());
					}
				}
			}
			return static_cast<int>(i);
		}
		remainingMs -= m_movieLengths[i];
	}

	CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] %s : MovieIndex not calculated correctly, something has gone wrong with the calculations in MovieNode for '%s'", "CBuildingBlocks_MovieSceneNode::CalculateCurrentMovie", m_rDef->m_name.c_str());
	return -1;
}

void CBuildingBlocks_MovieSceneNode::OnMovieFinished()
{
	if (m_movieCompleteURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			if (pService->FindVariable(m_movieCompleteURL) != nullptr)
			{
				pService->RequestModifyVariable(m_movieCompleteURL, gEnv->pGame->GetClientActor(), true);
			}
			else
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] MovieSceneNode : '%s' failed to find variable '%s'",
					m_rDef->m_name.c_str(),
					m_movieCompleteURL.GetDebugName());
			}
		}
	}

	if (!m_movieList.empty())
	{
		const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		const CTimeValue timeStarted(static_cast<int64>(GetField(EBuildingBlocksIntegerField::MovieStartTimeMs)) * 10000LL);
		const int nextIdx = CalculateCurrentMovie((currentTime - timeStarted).GetMilliSecondsAsInt64());
		if (nextIdx == m_movieIndex || nextIdx < 0)
		{
			SetBoolFlag(0x10u, true);
			RequestProcessPreparePhase(1u);
		}
		else
		{
			m_movieIndex = nextIdx;
			if (static_cast<size_t>(m_movieIndex) >= m_movieList.size())
			{
				if (!m_rMovieDef->m_movieLooping)
				{
					return;
				}
				m_movieIndex = 0;
			}

			CryStackStringT<char, 512> pathStr("/");
			pathStr.append(m_movieList[static_cast<size_t>(m_movieIndex)].c_str());
			SetField(EBuildingBlocksStringField::MoviePath, CryStringT<char>(pathStr.c_str()), static_cast<EFieldModifyReason::Enum>(1));
		}
	}
}

void CBuildingBlocks_MovieSceneNode::OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase)
{
	if (HasBoolFlag(0x10u))
	{
		const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		const CTimeValue timeStarted(static_cast<int64>(GetField(EBuildingBlocksIntegerField::MovieStartTimeMs)) * 10000LL);
		const int nextIdx = CalculateCurrentMovie((currentTime - timeStarted).GetMilliSecondsAsInt64());
		if (nextIdx != m_movieIndex && nextIdx >= 0)
		{
			m_movieIndex = nextIdx;
			if (static_cast<size_t>(m_movieIndex) >= m_movieList.size())
			{
				if (!m_rMovieDef->m_movieLooping)
				{
					return;
				}
				m_movieIndex = 0;
			}

			CryStackStringT<char, 512> pathStr("/");
			pathStr.append(m_movieList[static_cast<size_t>(m_movieIndex)].c_str());
			SetField(
				EBuildingBlocksStringField::MoviePath,
				CryStringT<char>(pathStr.c_str()),
				static_cast<EFieldModifyReason::Enum>(1));
			RefreshValidPath();
			SetDirty(0x80000uLL);
			SetBoolFlag(0x10u, false);
		}
	}
}

void CBuildingBlocks_MovieSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL == m_offsetIndexURL && rVariable.IsRegistered())
	{
		const int64 delta = rVariable.AsInteger();
		if (delta != 0)
		{
			const size_t listSize = m_movieList.size();
			const int targetIdx = static_cast<int>((static_cast<int64>(m_movieIndex) + delta + static_cast<int64>(listSize)) % static_cast<int64>(listSize));
			int64 accumOffset = 0;
			for (int i = 0; i < targetIdx; ++i)
			{
				accumOffset += m_movieLengths[static_cast<size_t>(i)];
			}

			const CTimeValue expectedMovieStartTime(accumOffset * 10000LL);
			const int64 newStartMs = (gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME) - expectedMovieStartTime).GetMilliSecondsAsInt64();
			SetField(EBuildingBlocksIntegerField::MovieStartTimeMs, newStartMs, static_cast<EFieldModifyReason::Enum>(0));
			OnMovieFinished();

			if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
			{
				pService->RequestModifyVariable(m_offsetIndexURL, m_pEnvironment->GetHostPtr(), static_cast<int64>(0), true);
			}
		}
		return;
	}

	if (rStaticURL == m_movieListContainerURL)
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			const size_t count = static_cast<size_t>(rVariable.AsInteger());
			m_movieList.resize(count);
			m_movieLengths.resize(count, 0);
			int movieIdx = 0;
			m_totalMovieTime = 0;
			const CryStringT<char>& rVarURL = GetField(EBuildingBlocksStringField::MovieListVariableURL);

			rVariable.VisitAddresses(
				[this, pService, &rVarURL, &movieIdx](const CBindingsURL& rItemAddr) -> void
				{
					if (movieIdx < 0 || static_cast<size_t>(movieIdx) >= m_movieList.size())
					{
						CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] %s : MovieIndex outside of bounds of m_movieList array size, something has gone wrong with the calculations in MovieNode for '%s'", "CBuildingBlocks_MovieSceneNode::OnVariableUpdatedImpl::<lambda_1>::operator ()", m_rDef->m_name.c_str());
						return;
					}

					const CBindingsURL subItemURL(rItemAddr, rVarURL.c_str());
					if (const IBindingsVariable* const pSubVar = pService->FindVariable(subItemURL))
					{
						const CryStringT<char> pathStr = pSubVar->AsString();
						m_movieList[static_cast<size_t>(movieIdx)] = pathStr;
						if (!gEnv->pCryPak->IsFileExist(pathStr.c_str(), ICryPak::eFileLocation_Any))
						{
							CRY_ASSERT_DATA(Development_GetAssetName(), static_cast<EDevTeam>(34), false, "[BuildingBlocks] Movie scene node hosted by entity '%s' Is pointing to a Bink movie which doesn't exist (%s).", Development_GetAssetName(), pathStr.c_str());
						}
						else
						{
							int64 movieDurationMs = 0;
							gEnv->pSystem->LoadFlashVideoInfo(pathStr.c_str(), &movieDurationMs);
							if (movieDurationMs > 0)
							{
								m_movieLengths[static_cast<size_t>(movieIdx)] = movieDurationMs;
								m_totalMovieTime += movieDurationMs;
							}
						}
					}
					++movieIdx;
				});

			if (static_cast<size_t>(movieIdx) < count)
			{
				m_movieList.resize(static_cast<size_t>(movieIdx));
				m_movieLengths.resize(static_cast<size_t>(movieIdx));
			}

			if (m_movieList.empty())
			{
				m_movieIndex = 0;
				SetField(EBuildingBlocksStringField::MoviePath, CryStringT<char>(), static_cast<EFieldModifyReason::Enum>(1));
			}
			else
			{
				RefreshCurrentMovieListIndex(true);
			}
		}
	}
}

void CBuildingBlocks_MovieSceneNode::DebugGUI_AddParams(IDebugGUI& rDebugGUI, DebugGuiUser::SBuildingBlocks_AddParamsOptions& rOptions) const
{
	CBuildingBlocks_SceneNode::DebugGUI_AddParams(rDebugGUI, rOptions);

	if (rDebugGUI.TreeNode(UniqueID(this, __LINE__), "Movie"))
	{
		if (m_movieList.empty())
		{
			const CryStringT<char>& rMoviePath = GetField(EBuildingBlocksStringField::MoviePath);
			rDebugGUI.Text("File: %s", rMoviePath.empty() ? "<empty>" : rMoviePath.c_str());
		}
		else
		{
			const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime();
			const CTimeValue timeStarted = CTimeValue(static_cast<int64>(GetField(EBuildingBlocksIntegerField::MovieStartTimeMs)) * 10000);
			const int64 totalTimePlayedMs = (currentTime - timeStarted).GetMilliSecondsAsInt64();
			const int64 modulatedTimePlayedMs = (m_totalMovieTime > 0) ? (totalTimePlayedMs % m_totalMovieTime) : 0;

			rDebugGUI.Text("Current ServerTime: %lld", currentTime.GetValue());
			rDebugGUI.Text("time Started playing: %lld", timeStarted.GetValue());
			rDebugGUI.Text("Total Time Played : %lld", totalTimePlayedMs);
			rDebugGUI.Text("Modulated Time Played : %lld", modulatedTimePlayedMs);

			for (int i = 0; i < static_cast<int>(m_movieList.size()); ++i)
			{
				rDebugGUI.Text("Movie[%i] length : %lld", i, m_movieLengths[static_cast<size_t>(i)]);
			}

			rDebugGUI.Text(
				"We are actually playing Movie[%i], with an offset of %lld\nthe MovieList a that index has filename: %s\n_Actual_ Playing movie filename: %s,",
				m_movieIndex,
				m_movieStartOffset,
				m_movieList[static_cast<size_t>(m_movieIndex)].c_str(),
				m_validPath.c_str());
		}

		rDebugGUI.Text("Playing: [%c]", GetField(EBuildingBlocksBooleanField::MoviePlaying) ? 'x' : ' ');
		rDebugGUI.TreePop();
	}
}

int64 CBuildingBlocks_MovieSceneNode::GetMovieOffset() const
{
	if (!m_movieList.empty())
	{
		return m_movieStartOffset;
	}
	return gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetValue() - GetField(EBuildingBlocksIntegerField::MovieStartTimeMs);
}

void CBuildingBlocks_MovieSceneNode::SetMovieStartTime(int64 startTimeMs)
{
	if (m_currentMovieStartTimeURL.IsValid())
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			pService->RequestModifyVariable(m_currentMovieStartTimeURL, gEnv->pGame->GetClientActor(), startTimeMs, true);
		}
	}
}

void CBuildingBlocks_MovieSceneNode::SetMovieDuration(int64 durationMs)
{
	if (m_currentMovieLengthURL.IsValid() && m_pEnvironment != nullptr)
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			pService->RequestModifyVariable(m_currentMovieLengthURL, IEntityPtr(), durationMs, true);
		}
	}
}

void CBuildingBlocks_MovieSceneNode::OnRevived()
{
	m_processPrepareFlags |= 1u;
	if ((m_updatePhaseEnabledFlags & 1u) == 0)
	{
		m_updatePhaseEnabledFlags |= 1u;
		m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
	}
}

IBuildingBlocksMoviePlayer* CBuildingBlocks_MovieSceneNode::GetMoviePlayer() const
{
	if (m_pMoviePlayer != nullptr)
	{
		return m_pMoviePlayer;
	}
	if (CBuildingBlocks_MoviePaintRenderer* const pPaintRenderer = GetRenderer<CBuildingBlocks_MoviePaintRenderer>())
	{
		return pPaintRenderer;
	}
	if (CBuildingBlocks_MovieFlashRenderer* const pFlashRenderer = GetRenderer<CBuildingBlocks_MovieFlashRenderer>())
	{
		return pFlashRenderer;
	}
	return nullptr;
}

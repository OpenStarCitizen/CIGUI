#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_MovieSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_MovieFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_MoviePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/IFileSystem.h>
#include <CryString/CryFixedString.h>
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

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:64;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:65;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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
	, m_localMoviePlaying(rDef.m_moviePlaying)
	, m_localServerTimeStartedAtMs(rDef.m_movieStartTimeMs)
	, m_localMoviePath(rDef.m_moviePath.c_str())
	, m_localMovieListContainerURL(rDef.m_movieListContainerURL.c_str())
	, m_localMovieListVariableURL(rDef.m_movieListVariableURL.c_str())
	, m_pMoviePlayer(nullptr)
	, m_movieStartOffset(0)
	, m_totalMovieTime(0)
	, m_movieIndex(0)
{
	if (!rDef.m_movieCompleteURL.empty())
	{
		m_movieCompleteURL = CBindingsURL(rDef.m_movieCompleteURL.c_str());
	}

	if (!rDef.m_movieSkipOffsetURL.empty())
	{
		AddAsListener(rDef.m_movieSkipOffsetURL.c_str(), m_offsetIndexURL);
	}

	if (!rDef.m_currentMovieIndexURL.empty())
	{
		AddAsListener(rDef.m_currentMovieIndexURL.c_str(), m_currentMovieIndexURL);
	}

	if (!rDef.m_currentMovieStartTimeURL.empty())
	{
		m_currentMovieStartTimeURL = CBindingsURL(rDef.m_currentMovieStartTimeURL.c_str());
	}

	if (!rDef.m_currentMovieLengthURL.empty())
	{
		m_currentMovieLengthURL = CBindingsURL(rDef.m_currentMovieLengthURL.c_str());
	}

	for (const DCString& rEntry : rDef.m_movieList)
	{
		CryStringT<char> fullPath = "/";
		fullPath.append(rEntry.c_str());
		m_movieList.push_back(fullPath);

		int64 durationMs = 0;
		if (gEnv && gEnv->pCryPak && !gEnv->pCryPak->IsFileExist(fullPath.c_str(), ICryPak::eFileLocation_Any))
		{
			cigHandleDataAssertDynamicMessageImpl(
				Development_GetAssetName(),
				static_cast<EDevTeam>(34),
				"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:113;[BuildingBlocks] Movie scene node '%s' is pointing to a Bink movie which doesn't exist (%s).",
				GetName(),
				fullPath.c_str());
		}
		else if (gEnv && gEnv->pSystem)
		{
			gEnv->pSystem->LoadFlashVideoInfo(fullPath.c_str(), &durationMs);
		}
		m_movieLengths.push_back(durationMs);
		m_totalMovieTime += durationMs;
	}

	RefreshCurrentMovieListIndex();
	RefreshValidPath();
}

void CBuildingBlocks_MovieSceneNode::OnCallFunction(uint8 functionID)
{
	switch (functionID)
	{
	case 23:
		RefreshValidPath();
		break;
	case 24:
		RefreshCurrentMovieListIndex();
		RefreshValidPath();
		break;
	case 25:
		SetMovieStartTime(m_localServerTimeStartedAtMs);
		break;
	default:
		CBuildingBlocks_SceneNode::OnCallFunction(functionID);
		break;
	}
}

void CBuildingBlocks_MovieSceneNode::RefreshCurrentMovieListIndex()
{
	m_movieList.clear();
	m_movieLengths.clear();
	m_totalMovieTime = 0;

	if (m_localMovieListContainerURL.empty())
	{
		return;
	}

	if (AddAsListener(m_localMovieListContainerURL, m_movieListContainerURL))
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			if (const IBindingsVariable* const pVar = pService->FindVariable(m_movieListContainerURL))
			{
				const size_t arrayCount = pVar->GetArraySize();
				m_movieList.resize(arrayCount);
				m_movieLengths.resize(arrayCount, 0);
				pVar->VisitAddresses(
					[this, pService](const CBindingsURL& rItemAddr) -> void
					{
						const CBindingsURL subItemURL(rItemAddr, m_localMovieListVariableURL.c_str());
						if (const IBindingsVariable* const pSubVar = pService->FindVariable(subItemURL))
						{
							CryStringT<char> fullPath = "/";
							fullPath.append(pSubVar->AsString().c_str());
							m_movieList.push_back(fullPath);
						}
					});
			}
		}
	}
}

void CBuildingBlocks_MovieSceneNode::RefreshValidPath()
{
	CryStringT<char> candidatePath;

	if (!m_localMoviePath.empty())
	{
		candidatePath = "/";
		candidatePath.append(m_localMoviePath.c_str());
	}
	else if (!m_movieList.empty())
	{
		if (m_movieIndex < 0 || static_cast<size_t>(m_movieIndex) >= m_movieLengths.size())
		{
			cigHandleDataAssertDynamicMessageImpl(
				Development_GetAssetName(),
				static_cast<EDevTeam>(34),
				"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:259;[BuildingBlocks] %s : MovieIndex outside of bounds of m_movieLengths array size, something has gone wrong with the calculations in MovieNode for '%s'",
				"CBuildingBlocks_MovieSceneNode::RefreshValidPath",
				GetName());
		}
		else if (static_cast<size_t>(m_movieIndex) < m_movieList.size())
		{
			candidatePath = m_movieList[static_cast<size_t>(m_movieIndex)];
		}
	}

	if (m_validPath != candidatePath)
	{
		m_validPath = candidatePath;
		SetDirty(0x80000uLL);
		if (IBuildingBlocksMoviePlayer* const pPlayer = GetMoviePlayer())
		{
			pPlayer->UpdatePath();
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
	if (m_movieList.empty() || m_movieLengths.empty())
	{
		return 0;
	}

	if (m_totalMovieTime <= 0)
	{
		cigHandleDataAssertDynamicMessageImpl(
			Development_GetAssetName(),
			static_cast<EDevTeam>(34),
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:396;[BuildingBlocks] %s : MovieIndex not calculated correctly, something has gone wrong with the calculations in MovieNode for '%s'",
			"CBuildingBlocks_MovieSceneNode::CalculateCurrentMovie",
			GetName());
		return 0;
	}

	const int64 modTime = (m_rMovieDef != nullptr && m_rMovieDef->m_movieLooping)
		? (elapsedTimeMs % m_totalMovieTime)
		: elapsedTimeMs;

	int64 accum = 0;
	int idx = 0;
	for (size_t i = 0; i < m_movieLengths.size(); ++i)
	{
		if (modTime < accum + m_movieLengths[i])
		{
			m_movieStartOffset = modTime - accum;
			idx = static_cast<int>(i);
			break;
		}
		accum += m_movieLengths[i];
		idx = static_cast<int>(i + 1);
	}

	if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
	{
		if (m_currentMovieIndexURL.IsValid())
		{
			if (!pService->RequestModifyVariable(m_currentMovieIndexURL, IEntityPtr(), static_cast<int64>(idx), true))
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] MovieSceneNode : '%s' failed to find variable '%s'",
					GetName(),
					m_currentMovieIndexURL.GetDebugName());
			}
		}
	}

	return idx;
}

void CBuildingBlocks_MovieSceneNode::OnMovieFinished()
{
	if (!m_movieList.empty() && static_cast<size_t>(m_movieIndex + 1) < m_movieList.size())
	{
		++m_movieIndex;
		RefreshValidPath();
		if (IBuildingBlocksMoviePlayer* const pPlayer = GetMoviePlayer())
		{
			pPlayer->StartVideo(0.0f);
		}
		return;
	}

	if (m_movieCompleteURL.IsValid() && m_pEnvironment != nullptr)
	{
		if (IBindingsVariableService* const pService = m_pEnvironment->GetVariableService())
		{
			if (!pService->CallTrigger(m_movieCompleteURL, IEntityPtr(), nullptr, 0))
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] MovieSceneNode : '%s' failed to find variable '%s'",
					GetName(),
					m_movieCompleteURL.GetDebugName());
			}
		}
	}
}

void CBuildingBlocks_MovieSceneNode::OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase)
{
	CBuildingBlocks_SceneNode::OnPrepareUpdatePostStyle(isPrepareUpdatePhase);

	if (HasBoolFlag(0x10u) && !m_movieList.empty())
	{
		const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME);
		const CTimeValue timeStarted(static_cast<int64>(GetField(static_cast<EBuildingBlocksIntegerField::Enum>(33))) * 10000LL);
		const int64 elapsedMs = (currentTime - timeStarted).GetMilliSecondsAsInt64();
		int nextIdx = CalculateCurrentMovie(elapsedMs);
		if (nextIdx != m_movieIndex && nextIdx >= 0)
		{
			m_movieIndex = nextIdx;
			if (static_cast<size_t>(m_movieIndex) >= m_movieList.size())
			{
				if (m_rMovieDef == nullptr || !m_rMovieDef->m_movieLooping)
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
		}
	}
}

void CBuildingBlocks_MovieSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	CBuildingBlocks_SceneNode::OnVariableUpdatedImpl(rVariable, rStaticURL);

	if (rStaticURL == m_offsetIndexURL && rVariable.IsRegistered())
	{
		const int64 delta = rVariable.AsInteger();
		if (delta != 0 && !m_movieList.empty())
		{
			const size_t listSize = m_movieList.size();
			int movieIdx = static_cast<int>((static_cast<int64>(m_movieIndex) + delta + static_cast<int64>(listSize)) % static_cast<int64>(listSize));
			int64 accumOffset = 0;
			for (int i = 0; i < movieIdx; ++i)
			{
				accumOffset += m_movieLengths[static_cast<size_t>(i)];
			}
			m_movieStartOffset = accumOffset;
			const int64 nowMs = gEnv->pTimer->GetFrameStartTime(ITimer::ETIMER_GAME).GetMilliSecondsAsInt64();
			SetMovieStartTime(nowMs - m_movieStartOffset);
		}
		return;
	}

	if (rStaticURL == m_movieListContainerURL)
	{
		if (IBindingsVariableService* const pService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
		{
			const CryStringT<char>& fieldVarURL = GetField(EBuildingBlocksStringField::MovieListVariableURL);
			int movieIdx = m_movieIndex;
			rVariable.VisitAddresses(
				[this, pService, &fieldVarURL, &movieIdx](const CBindingsURL& rItemAddr) -> void
				{
					if (movieIdx < 0 || static_cast<size_t>(movieIdx) >= m_movieList.size())
					{
						cigHandleDataAssertDynamicMessageImpl(
							Development_GetAssetName(),
							static_cast<EDevTeam>(34),
							"movieIdx < m_movieList.size();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:525;[BuildingBlocks] %s : MovieIndex outside of bounds of m_movieList array size, something has gone wrong with the calculations in MovieNode for '%s'",
							"CBuildingBlocks_MovieSceneNode::OnVariableUpdatedImpl::<lambda_1>::operator ()",
							GetName());
						return;
					}

					const CBindingsURL subItemURL(rItemAddr, fieldVarURL.c_str());
					if (const IBindingsVariable* const pSubVar = pService->FindVariable(subItemURL))
					{
						CryStringT<char> pathStr = pSubVar->AsString();
						m_movieList[static_cast<size_t>(movieIdx)] = pathStr;
						if (gEnv && gEnv->pCryPak && !gEnv->pCryPak->IsFileExist(pathStr.c_str(), ICryPak::eFileLocation_Any))
						{
							cigHandleDataAssertDynamicMessageImpl(
								Development_GetAssetName(),
								static_cast<EDevTeam>(34),
								"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_MovieSceneNode.cpp:542;[BuildingBlocks] Movie scene node hosted by entity '%s' Is pointing to a Bink movie which doesn't exist (%s).",
								Development_GetAssetName(),
								pathStr.c_str());
						}
						else if (gEnv && gEnv->pSystem)
						{
							int64 movieDurationMs = 0;
							gEnv->pSystem->LoadFlashVideoInfo(pathStr.c_str(), &movieDurationMs);
							if (movieDurationMs > 0 && static_cast<size_t>(movieIdx) < m_movieLengths.size())
							{
								m_movieLengths[static_cast<size_t>(movieIdx)] = movieDurationMs;
								m_totalMovieTime += movieDurationMs;
							}
						}
					}
					++movieIdx;
				});
		}
	}
}

void CBuildingBlocks_MovieSceneNode::DebugGUI_AddParams(IDebugGUI& rDebugGUI, DebugGuiUser::SBuildingBlocks_AddParamsOptions& rOptions) const
{
	CBuildingBlocks_SceneNode::DebugGUI_AddParams(rDebugGUI, rOptions);
}

int64 CBuildingBlocks_MovieSceneNode::GetMovieOffset() const
{
	return m_movieStartOffset;
}

void CBuildingBlocks_MovieSceneNode::SetMovieStartTime(int64 startTimeMs)
{
	m_localServerTimeStartedAtMs = startTimeMs;
	SetDirty(0x200000uLL);
	if (IBuildingBlocksMoviePlayer* const pPlayer = GetMoviePlayer())
	{
		pPlayer->UpdateTime();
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

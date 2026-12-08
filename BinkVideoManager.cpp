#include "StdAfx.h"
#include "BinkVideoManager.h"

#include <CryCore/Profiling/CigProfile.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/ITexture.h>
#include <CrySystem/File/ICryPak.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <ICIGUI/ICIGVideoAudioInterface.h>
#include <algorithm>
#include <cmath>
#include <cstring>

CBinkVideoManager* CBinkVideoManager::m_pInstance = nullptr;
unsigned int CBinkVideoManager::s_BinkThreads[8] = {};
unsigned int CBinkVideoManager::s_BinkThreadCount = 0;

static int FillBuffer(uint64 cookie, void* pBuffer, const int nBytes)
{
	CIG_PROFILE_FUNCTION(PROFILE_UI_TECH);

	CBinkVideoManager::SCIGVideoAudioInfo* pAudioInfo = reinterpret_cast<CBinkVideoManager::SCIGVideoAudioInfo*>(cookie);
	if (pAudioInfo->hTrack != nullptr && pAudioInfo->hTrack->bink != nullptr && pAudioInfo->hTrack->bink->Playing != 0)
	{
		if (!pAudioInfo->bBuffered)
		{
			if (pAudioInfo->nBytesAvailable <= 1024)
			{
				std::memset(pBuffer, 0, static_cast<size_t>(nBytes));
				return nBytes;
			}
			pAudioInfo->bBuffered = true;
		}

		if (static_cast<int>(pAudioInfo->nBytesAvailable) > nBytes)
		{
			if (pAudioInfo->nCurrentBufferReadPos + static_cast<uint32>(nBytes) <= pAudioInfo->nSampleBufferSize)
			{
				std::memcpy(pBuffer, pAudioInfo->pSampleBuffer + pAudioInfo->nCurrentBufferReadPos, static_cast<size_t>(nBytes));
				pAudioInfo->nCurrentBufferReadPos += static_cast<uint32>(nBytes);
				pAudioInfo->nBytesAvailable -= static_cast<uint32>(nBytes);
			}
			else
			{
				const uint32 firstChunk = pAudioInfo->nSampleBufferSize - pAudioInfo->nCurrentBufferReadPos;
				if (firstChunk != 0)
				{
					std::memcpy(pBuffer, pAudioInfo->pSampleBuffer + pAudioInfo->nCurrentBufferReadPos, firstChunk);
				}
				const uint32 secondChunk = static_cast<uint32>(nBytes) + pAudioInfo->nCurrentBufferReadPos - pAudioInfo->nSampleBufferSize;
				if (secondChunk != 0)
				{
					std::memcpy(static_cast<uint8*>(pBuffer) + firstChunk, pAudioInfo->pSampleBuffer, secondChunk);
				}
				pAudioInfo->nBytesAvailable -= static_cast<uint32>(nBytes);
				pAudioInfo->nCurrentBufferReadPos = secondChunk;
			}
		}
		else
		{
			std::memset(pBuffer, 0, static_cast<size_t>(nBytes));
		}

		return nBytes;
	}

	return 0;
}

CBinkVideoManager* CBinkVideoManager::ref()
{
	if (m_pInstance == nullptr)
	{
		m_pInstance = new CBinkVideoManager();
		if (m_pInstance != nullptr)
		{
			m_pInstance->m_list.reserve(5);
			BinkStartAsyncThread(0, 0);
			s_BinkThreads[0] = 0;
			s_BinkThreadCount = 1;
		}
	}
	return m_pInstance;
}

TBinkVideoHandle CBinkVideoManager::LoadVideo(const char* filepath, ICIGVideoAudioInterface* pAudioInterface, bool unique, bool preload)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	TBinkVideoHandle result{};

	if (!unique)
	{
		for (size_t i = 0; i < m_list.size(); ++i)
		{
			if (m_list[i] != nullptr && m_list[i]->m_filepath.compare(filepath) == 0)
			{
				SBinkVideoData* pExisting = m_list[i].get();
				++pExisting->m_refCount;
				if (preload)
				{
					pExisting->Load(filepath, pAudioInterface);
				}
				result.id[0] = static_cast<uint16>(i);
				result.id[1] = pExisting->m_salt;
				return result;
			}
		}
	}

	for (size_t i = 0; i < m_list.size(); ++i)
	{
		if (m_list[i] == nullptr)
		{
			m_list[i].reset(new SBinkVideoData(filepath, pAudioInterface, preload));
			++m_uniqueSalt;
			m_list[i]->m_salt = static_cast<uint16>(m_uniqueSalt);
			result.id[0] = static_cast<uint16>(i);
			result.id[1] = m_list[i]->m_salt;
			return result;
		}
	}

	m_list.push_back(std::unique_ptr<SBinkVideoData>(new SBinkVideoData(filepath, pAudioInterface, preload)));
	result.id[0] = static_cast<uint16>(m_list.size() - 1);
	result.id[1] = m_list.back()->m_salt;
	return result;
}

bool CBinkVideoManager::UnloadVideo(const TBinkVideoHandle& handle)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		SBinkVideoData* pData = m_list[handle.id[0]].get();
		if (--pData->m_refCount == 0)
		{
			pData->m_readyToUnload = true;
		}
		return true;
	}
	return false;
}

int64 CBinkVideoManager::GetDuration(const char* filepath) const
{
	int64 duration = 0;
	BINK* pBink = BinkOpen(filepath, 0);
	if (pBink != nullptr)
	{
		if (pBink->FrameRate != 0)
		{
			duration = (1000LL * static_cast<int64>(pBink->Frames)) / static_cast<int64>(pBink->FrameRate);
		}
		BinkClose(pBink);
	}
	return duration;
}

int64 CBinkVideoManager::GetDuration(const TBinkVideoHandle& handle) const
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		const BINK* pBink = m_list[handle.id[0]]->m_binkHandle;
		if (pBink != nullptr && pBink->FrameRate != 0)
		{
			return (1000LL * static_cast<int64>(pBink->Frames)) / static_cast<int64>(pBink->FrameRate);
		}
	}
	return 0;
}

const Vec3_tpl<float> CBinkVideoManager::GetDimensions(const TBinkVideoHandle& handle) const
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		const BINK* pBink = m_list[handle.id[0]]->m_binkHandle;
		if (pBink != nullptr)
		{
			return Vec3_tpl<float>(static_cast<float>(pBink->Width), static_cast<float>(pBink->Height), 1.0f);
		}
	}
	return Vec3_tpl<float>(1.0f, 1.0f, 1.0f);
}

_smart_ptr<ITexture> CBinkVideoManager::GetTexturePtr(const TBinkVideoHandle& handle) const
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		return m_list[handle.id[0]]->m_texturePtr;
	}
	return nullptr;
}

void CBinkVideoManager::SetLooping(const TBinkVideoHandle& handle, bool looping)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		m_list[handle.id[0]]->m_looping = looping;
	}
}

void CBinkVideoManager::SetNeverSeeks(const TBinkVideoHandle& handle, bool neverSeeks)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		m_list[handle.id[0]]->m_neverSeeks = neverSeeks;
	}
}

void CBinkVideoManager::RequestTextureUpdate(const TBinkVideoHandle& handle, bool update)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		m_list[handle.id[0]]->m_updateTexture = update;
	}
}

void CBinkVideoManager::StartVideo(const TBinkVideoHandle& handle, ICIGVideoAudioInterface* pAudioInterface, float startTime)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		SBinkVideoData* pData = m_list[handle.id[0]].get();
		if (!pData->m_filepath.empty() && !pData->m_active && pData->Load(pData->m_filepath.c_str(), pAudioInterface))
		{
			const float frameRate = static_cast<float>(pData->m_binkHandle->FrameRate) / static_cast<float>(pData->m_binkHandle->FrameRateDiv);
			const int startFrame = static_cast<int>(frameRate * startTime);
			BinkGoto(pData->m_binkHandle, static_cast<uint32>(startFrame + 1), 1);

			if (pData->m_binkHandle->NumTracks > 0 && pData->m_audioInfo.pInterface != nullptr)
			{
				pData->m_audioInfo.pInterface->VideoPlay();
				pData->ReadAudio(static_cast<unsigned int>(startFrame));
				pData->m_audioPlaying = true;
			}

			pData->m_active = true;
			BinkDoFrameAsyncMulti(pData->m_binkHandle, s_BinkThreads, s_BinkThreadCount);
		}
	}
}

void CBinkVideoManager::PauseVideo(const TBinkVideoHandle& handle)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		m_list[handle.id[0]]->Pause();
	}
}

void CBinkVideoManager::ResumeVideo(const TBinkVideoHandle& handle)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		m_list[handle.id[0]]->Resume();
	}
}

void CBinkVideoManager::StopVideo(const TBinkVideoHandle& handle)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		m_list[handle.id[0]]->Stop();
	}
}

bool CBinkVideoManager::HasVideoFinished(const TBinkVideoHandle& handle) const
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (!m_list.empty()
		&& handle.value != 0
		&& handle.id[0] < m_list.size()
		&& m_list[handle.id[0]] != nullptr
		&& m_list[handle.id[0]]->m_salt == handle.id[1])
	{
		return m_list[handle.id[0]]->HasFinished();
	}
	return false;
}

CBinkVideoManager::SBinkVideoData::SBinkVideoData(const char* filepath, ICIGVideoAudioInterface* pAudioInterface, bool preload)
	: m_refCount(1)
	, m_salt(1)
	, m_updateBatchID(JobManager::INVALID_BATCH_ID)
	, m_filename("")
	, m_binkHandle(nullptr)
	, m_active(false)
	, m_looping(false)
	, m_neverSeeks(false)
	, m_audioPlaying(false)
	, m_updateTexture(true)
	, m_readyToUnload(false)
	, m_firstFrameTicks(0)
	, m_firstFrameNum(0)
	, m_seekPos(0)
	, m_textureData(nullptr)
{
	CryStackStringT<char, 512> cleanPath(filepath);
	PathUtil::ToUnixPath(cleanPath);
	while (!cleanPath.empty() && cleanPath[0] == '/')
	{
		cleanPath.erase(0, 1);
	}

	if (!cleanPath.empty() && gEnv->pCryPak->IsFileExist(cleanPath.c_str(), ICryPak::eFileLocation_Any))
	{
		m_filepath = cleanPath.c_str();
		m_filename = m_filepath.c_str();
		const size_t lastSlash = m_filepath.find_last_of('/');
		if (lastSlash != CryStringT<char>::npos)
		{
			m_filename += lastSlash + 1;
		}
	}

	if (preload)
	{
		Load(m_filepath.c_str(), pAudioInterface);
	}
}

bool CBinkVideoManager::SBinkVideoData::Load(const char* filepath, ICIGVideoAudioInterface* pAudioInterface)
{
	if (m_binkHandle != nullptr)
	{
		return true;
	}

	m_firstFrameTicks = 0;
	m_firstFrameNum = 0;
	m_binkHandle = BinkOpen(filepath, 1065024);
	CRY_DATA_ASSERT_MESSAGE(filepath, EDevTeam::UI, m_binkHandle != nullptr, "[CBinkVideoManager] Bink file failed to open. Error desc: '%s'", BinkGetError());

	if (m_binkHandle != nullptr && m_binkHandle->NumTracks > 0 && pAudioInterface != nullptr && pAudioInterface->HasEvents())
	{
		m_audioInfo.pInterface = pAudioInterface;
		m_audioInfo.hTrack = BinkOpenTrack(m_binkHandle, 0);
		if (m_audioInfo.hTrack != nullptr)
		{
			m_audioInfo.nMaxSize = m_audioInfo.hTrack->MaxSize;
			m_audioInfo.nSampleBufferSize = 2 * m_audioInfo.hTrack->MaxSize;
			m_audioInfo.pSampleBuffer = new uint8[m_audioInfo.nSampleBufferSize];
			m_audioInfo.bBuffered = false;
			pAudioInterface->SetVideoCallbacks(reinterpret_cast<uint64>(&m_audioInfo), FillBuffer);
		}
	}

	m_textureData = CryModuleMemalign(m_binkHandle->Height * ((4 * m_binkHandle->Width + 16) & ~16u) + 16, 16);
	m_texturePtr = gEnv->pRenderer->EF_CreateTexture(
		m_binkHandle->Width,
		m_binkHandle->Height,
		1,
		1,
		m_textureData,
		RGBA8,
		262145,
		nullptr,
		eTM_None);

	return m_binkHandle != nullptr;
}

bool CBinkVideoManager::SBinkVideoData::CloseAudio(bool freeBuffer)
{
	m_scratchBuffer.clear();
	m_scratchBuffer.shrink_to_fit();

	if (m_audioInfo.pInterface == nullptr)
	{
		return false;
	}

	ICIGVideoAudioInterface* pInterface = m_audioInfo.pInterface;
	if (freeBuffer)
	{
		m_audioInfo.pInterface = nullptr;
		if (m_audioInfo.pSampleBuffer != nullptr)
		{
			delete[] m_audioInfo.pSampleBuffer;
			m_audioInfo.pSampleBuffer = nullptr;
		}
	}

	pInterface->VideoStop();
	pInterface->ClearVideoCallbacks();
	return true;
}

void CBinkVideoManager::SBinkVideoData::Stop()
{
	if (m_active)
	{
		BinkGoto(m_binkHandle, 1, 0);
		BinkDoFrameAsyncMulti(m_binkHandle, s_BinkThreads, s_BinkThreadCount);
		BinkDoFrameAsyncWait(m_binkHandle, -1);
		UpdateTexture(true);
		CloseAudio(false);
		m_active = false;
	}
}

void CBinkVideoManager::SBinkVideoData::ReadAudio(unsigned int numFrames)
{
	if (m_audioInfo.pInterface != nullptr && m_audioInfo.pInterface->IsPlaying())
	{
		CIG_PROFILE_FUNCTION(PROFILE_UI_TECH);

		const uint32 sampleBufferSize = m_audioInfo.nSampleBufferSize;
		const size_t scratchSize = static_cast<size_t>(sampleBufferSize) + 15;
		if (scratchSize > m_scratchBuffer.size())
		{
			m_scratchBuffer.resize(scratchSize, 0);
		}

		uint8* pAlignedScratch = reinterpret_cast<uint8*>((reinterpret_cast<uintptr_t>(m_scratchBuffer.data()) + 15) & ~uintptr_t(15));
		if (numFrames != 0)
		{
			std::memset(pAlignedScratch, 0, scratchSize);
		}

		const double frameRate = static_cast<double>(m_binkHandle->FrameRate) / static_cast<double>(m_binkHandle->FrameRateDiv);
		const uint32 bytesPerFrame = static_cast<uint32>(48000.0 / frameRate);

		if (numFrames != 0)
		{
			for (unsigned int i = 0; i < numFrames; ++i)
			{
				const uint32 writePos = m_audioInfo.nCurrentBufferWritePos;
				if (writePos + bytesPerFrame <= m_audioInfo.nSampleBufferSize)
				{
					if (bytesPerFrame != 0)
					{
						std::memcpy(m_audioInfo.pSampleBuffer + writePos, pAlignedScratch, bytesPerFrame);
						m_audioInfo.nCurrentBufferWritePos += bytesPerFrame;
					}
				}
				else
				{
					const uint32 firstChunk = m_audioInfo.nSampleBufferSize - writePos;
					if (firstChunk != 0)
					{
						std::memcpy(m_audioInfo.pSampleBuffer + writePos, pAlignedScratch, firstChunk);
					}
					const uint32 secondChunk = bytesPerFrame + m_audioInfo.nCurrentBufferWritePos - m_audioInfo.nSampleBufferSize;
					if (secondChunk != 0)
					{
						std::memcpy(m_audioInfo.pSampleBuffer, pAlignedScratch + firstChunk, secondChunk);
					}
					m_audioInfo.nCurrentBufferWritePos = secondChunk;
				}
				m_audioInfo.nBytesAvailable += bytesPerFrame;
			}
		}
		else
		{
			const uint32 trackBytes = BinkGetTrackData(m_audioInfo.hTrack, pAlignedScratch, sampleBufferSize);
			const uint32 writePos = m_audioInfo.nCurrentBufferWritePos;
			if (writePos + trackBytes <= m_audioInfo.nSampleBufferSize)
			{
				if (trackBytes != 0)
				{
					std::memcpy(m_audioInfo.pSampleBuffer + writePos, pAlignedScratch, trackBytes);
					m_audioInfo.nCurrentBufferWritePos += trackBytes;
				}
			}
			else
			{
				const uint32 firstChunk = m_audioInfo.nSampleBufferSize - writePos;
				if (firstChunk != 0)
				{
					std::memcpy(m_audioInfo.pSampleBuffer + writePos, pAlignedScratch, firstChunk);
				}
				const uint32 secondChunk = trackBytes + m_audioInfo.nCurrentBufferWritePos - m_audioInfo.nSampleBufferSize;
				if (secondChunk != 0)
				{
					std::memcpy(m_audioInfo.pSampleBuffer, pAlignedScratch + firstChunk, secondChunk);
				}
				m_audioInfo.nCurrentBufferWritePos = secondChunk;
			}
			m_audioInfo.nBytesAvailable += trackBytes;
		}
	}
}

void CBinkVideoManager::SBinkVideoData::UpdateTexture(bool forceUpdate)
{
	if (m_binkHandle != nullptr && m_texturePtr != nullptr && m_active && (forceUpdate || m_updateTexture))
	{
		SBatchJob<void> updateBatchJob(PROFILE_UI_TECH, EBatchJobAccess::None, "Bink Texture Update: %s", m_filename);
		updateBatchJob.SetWork([this](void*, const SWorkerThreadContext&)
		{
			if (m_binkHandle != nullptr && m_texturePtr != nullptr && m_textureData != nullptr)
			{
				const uint32 pitch = (4 * m_binkHandle->Width + 16) & ~16u;
				BinkCopyToBuffer(m_binkHandle, m_textureData, pitch, m_binkHandle->Height, 0, 0, BINKSURFACE32A);
				m_texturePtr->UpdateTextureData(static_cast<uint8*>(m_textureData), 0, 0, m_binkHandle->Width, m_binkHandle->Height, 0, RGBA8);
			}
		});
		m_updateTexture = false;
		m_updateBatchID = gEnv->pJobManager->QueueBatchJob(updateBatchJob);
	}
}

void CBinkVideoManager::SBinkVideoData::Update()
{
	if (m_binkHandle == nullptr || m_texturePtr == nullptr || !m_active)
	{
		return;
	}

	if (m_looping)
	{
		BinkSetWillLoop(m_binkHandle, 1);
	}

	if (m_firstFrameTicks == 0)
	{
		m_firstFrameTicks = static_cast<uint64>(gEnv->pTimer->GetFrameStartTime().GetMilliSecondsAsInt64());
		m_firstFrameNum = m_binkHandle->FrameNum - 1;
	}

	const double frameRate = static_cast<double>(m_binkHandle->FrameRate) / static_cast<double>(m_binkHandle->FrameRateDiv);
	const uint64 framesElapsed = (static_cast<uint64>(m_binkHandle->FrameNum) - m_firstFrameNum) + 1;
	const double expectedTime = static_cast<double>(framesElapsed) / frameRate;
	const int64 currentTicks = gEnv->pTimer->GetFrameStartTime().GetMilliSecondsAsInt64();
	const double elapsedTime = static_cast<double>(currentTicks - static_cast<int64>(m_firstFrameTicks)) / 1000.0;

	if (expectedTime > elapsedTime)
	{
		return;
	}

	if (BinkDoFrameAsyncWait(m_binkHandle, 0) == 0 || m_binkHandle->ReadError != 0)
	{
		return;
	}

	if (m_seekPos != 0)
	{
		BinkGoto(m_binkHandle, m_seekPos, 0);
		m_firstFrameTicks = 0;
		m_seekPos = 0;
		BinkDoFrameAsyncMulti(m_binkHandle, s_BinkThreads, s_BinkThreadCount);
		ReadAudio(0);
	}
	else
	{
		int32 framesToSkip = static_cast<int32>(std::floor((elapsedTime - expectedTime) * frameRate));
		if (m_neverSeeks)
		{
			framesToSkip = std::min(framesToSkip, 1);
		}

		const uint32 framesRemaining = m_binkHandle->Frames - m_binkHandle->FrameNum - 1;
		if (static_cast<uint32>(framesToSkip) > framesRemaining)
		{
			framesToSkip = static_cast<int32>(framesRemaining);
		}

		if (framesToSkip > 12)
		{
			BinkGoto(m_binkHandle, m_binkHandle->Frames + static_cast<uint32>(framesToSkip), 1);
			ReadAudio(static_cast<unsigned int>(framesToSkip));
			BinkDoFrameAsyncMulti(m_binkHandle, s_BinkThreads, s_BinkThreadCount);
			BinkDoFrameAsyncWait(m_binkHandle, -1);
		}
		else if (framesToSkip > 0)
		{
			for (int32 i = 0; i < framesToSkip; ++i)
			{
				BinkNextFrame(m_binkHandle);
				BinkDoFrameAsyncMulti(m_binkHandle, s_BinkThreads, s_BinkThreadCount);
				BinkDoFrameAsyncWait(m_binkHandle, -1);
				ReadAudio(0);
			}
		}
	}

	UpdateTexture(false);

	if (!HasFinished())
	{
		BinkNextFrame(m_binkHandle);
		BinkDoFrameAsyncMulti(m_binkHandle, s_BinkThreads, s_BinkThreadCount);
		ReadAudio(0);
	}
	else if (m_looping)
	{
		m_firstFrameTicks = 0;
		m_firstFrameNum = 0;
		BinkNextFrame(m_binkHandle);
		BinkDoFrameAsyncMulti(m_binkHandle, s_BinkThreads, s_BinkThreadCount);
		ReadAudio(0);
	}
	else
	{
		Stop();
	}
}

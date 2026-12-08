#pragma once

#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/smartptr.h>
#include <CryThreading/CigCriticalSection.h>
#include <CryThreading/IJobManager.h>
#include <bink.h>
#include <cstring>
#include <memory>
#include <vector>

struct ICIGVideoAudioInterface;
struct ITexture;

union TBinkVideoHandle
{
	uint16 id[2];
	uint32 value;
};

class CBinkVideoManager
{
public:
	struct SCIGVideoAudioInfo
	{
		ICIGVideoAudioInterface* pInterface = nullptr;
		BINKTRACK* hTrack = nullptr;
		uint8* pSampleBuffer = nullptr;
		uint32 nSampleBufferSize = 0;
		uint32 nCurrentBufferWritePos = 0;
		uint32 nCurrentBufferReadPos = 0;
		uint32 nMaxSize = 0;
		uint32 nBytesAvailable = 0;
		bool bBuffered = false;
	};

	struct SBinkVideoData
	{
		SBinkVideoData(const char* filepath, ICIGVideoAudioInterface* pAudioInterface, bool preload);
		~SBinkVideoData()
		{
			CloseAudio(true);
			if (m_binkHandle != nullptr)
			{
				BinkClose(m_binkHandle);
				m_binkHandle = nullptr;
			}
			if (m_textureData != nullptr)
			{
				CryModuleMemalignFree(m_textureData);
				m_textureData = nullptr;
			}
		}

		bool Load(const char* filepath, ICIGVideoAudioInterface* pAudioInterface);
		bool CloseAudio(bool freeBuffer);
		void Pause()
		{
			CRY_ASSERT_MESSAGE(m_binkHandle, "[CBinkVideoManager] Trying to pause a video with filename '%s' despite no BINK handle.", m_filepath.c_str());
			if (m_binkHandle != nullptr && m_active)
			{
				BinkPause(m_binkHandle, 1);
			}
		}
		void Resume()
		{
			CRY_ASSERT_MESSAGE(m_binkHandle, "[CBinkVideoManager] Trying to resume a video with filename '%s' despite no BINK handle.", m_filepath.c_str());
			if (m_binkHandle != nullptr && m_active)
			{
				if (m_binkHandle->Paused != 0)
				{
					m_firstFrameTicks = static_cast<uint64>(gEnv->pTimer->GetFrameStartTime().GetMilliSecondsAsInt64());
					m_firstFrameNum = m_binkHandle->FrameNum - 1;
				}
				BinkPause(m_binkHandle, 0);
			}
		}
		void Stop();
		void ReadAudio(unsigned int numFrames);
		void UpdateTexture(bool forceUpdate);
		void Update();

		bool HasFinished() const
		{
			return m_binkHandle == nullptr || !m_active || (!m_looping && m_binkHandle->FrameNum == m_binkHandle->Frames);
		}

		uint16 m_refCount;
		uint16 m_salt;
		JobManager::EBatchID m_updateBatchID;
		CryStringT<char> m_filepath;
		const char* m_filename;
		BINK* m_binkHandle;
		bool m_active;
		bool m_looping;
		bool m_neverSeeks;
		bool m_audioPlaying;
		bool m_updateTexture;
		bool m_readyToUnload;
		uint64 m_firstFrameTicks;
		uint64 m_firstFrameNum;
		uint32 m_seekPos;
		void* m_textureData;
		_smart_ptr<ITexture> m_texturePtr;
		std::vector<uint8> m_scratchBuffer;
		SCIGVideoAudioInfo m_audioInfo;
	};

	virtual ~CBinkVideoManager()
	{
		m_list.clear();
		BinkRequestStopAsyncThreadsMulti(s_BinkThreads, s_BinkThreadCount);
		BinkWaitStopAsyncThreadsMulti(s_BinkThreads, s_BinkThreadCount);
		s_BinkThreadCount = 0;
		std::memset(s_BinkThreads, 0, sizeof(s_BinkThreads));
	}

	static CBinkVideoManager* ref();
	static void Shutdown()
	{
		if (m_pInstance != nullptr)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}

	void Update()
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		for (std::unique_ptr<SBinkVideoData>& pEntry : m_list)
		{
			if (pEntry != nullptr && gEnv->pJobManager->IsBatchJobDone(pEntry->m_updateBatchID))
			{
				if (pEntry->m_readyToUnload)
				{
					pEntry->m_readyToUnload = false;
					pEntry.reset();
				}
				else if (!pEntry->HasFinished())
				{
					pEntry->Update();
				}
			}
		}
	}

	TBinkVideoHandle LoadVideo(const char* filepath, ICIGVideoAudioInterface* pAudioInterface, bool unique, bool preload);
	bool UnloadVideo(const TBinkVideoHandle& handle);
	int64 GetDuration(const char* filepath) const;
	int64 GetDuration(const TBinkVideoHandle& handle) const;
	const Vec3_tpl<float> GetDimensions(const TBinkVideoHandle& handle) const;
	_smart_ptr<ITexture> GetTexturePtr(const TBinkVideoHandle& handle) const;
	void SetLooping(const TBinkVideoHandle& handle, bool looping);
	void SetNeverSeeks(const TBinkVideoHandle& handle, bool neverSeeks);
	void RequestTextureUpdate(const TBinkVideoHandle& handle, bool update);
	void StartVideo(const TBinkVideoHandle& handle, ICIGVideoAudioInterface* pAudioInterface, float startTime);
	void PauseVideo(const TBinkVideoHandle& handle);
	void ResumeVideo(const TBinkVideoHandle& handle);
	void StopVideo(const TBinkVideoHandle& handle);
	bool HasVideoFinished(const TBinkVideoHandle& handle) const;

private:
	CBinkVideoManager()
		: m_uniqueSalt(0)
	{
	}

	static CBinkVideoManager* m_pInstance;
	static unsigned int s_BinkThreads[8];
	static unsigned int s_BinkThreadCount;

	mutable CIGCriticalSection m_lock;
	std::vector<std::unique_ptr<SBinkVideoData>> m_list;
	unsigned int m_uniqueSalt;
};

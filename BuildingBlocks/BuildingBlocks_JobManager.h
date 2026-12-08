#pragma once

#include <CryCore/CigFunction.h>
#include <ICIGUI/IBuildingBlocksJobManager.h>
#include <list>

class CBuildingBlocks_SceneNode;

class CBuildingBlocks_JobManager : public IBuildingBlocksJobManager
{
public:
	struct SJob
	{
		SJob(const CBuildingBlocks_SceneNode& rOwner, const CigFunction<void()>& rCallback, unsigned int jobId)
			: m_pOwner(&rOwner)
			, m_callback(rCallback)
			, m_jobId(jobId)
		{
		}

		const CBuildingBlocks_SceneNode* m_pOwner;
		CigFunction<void()> m_callback;
		unsigned int m_jobId;
	};

	CBuildingBlocks_JobManager();
	virtual ~CBuildingBlocks_JobManager() override;

	virtual void SetPaused(bool isPaused) override;
	virtual void PerformNextConstructionJob() override;
	virtual unsigned int AddJob(CBuildingBlocks_SceneNode& rOwner, const CigFunction<void()>& rCallback) override;
	virtual unsigned int AddConstructionJob(CBuildingBlocks_SceneNode& rOwner, const CigFunction<void()>& rCallback) override;
	virtual void CancelOwnedJobs(CBuildingBlocks_SceneNode& rOwner) override;
	virtual void CancelJob(CBuildingBlocks_SceneNode& rOwner, unsigned int& rId) override;

	bool HasConstructionJobs() const;

private:
	bool m_isPaused = false;
	unsigned int m_jobId = 0;
	unsigned int m_constructionJobId = 0;
	std::list<SJob> m_jobs;
	std::list<SJob> m_constructionJobs;
};

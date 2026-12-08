#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_JobManager.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUI.h"
#include "CIGUICVars.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CryContainerUtils.h>

CBuildingBlocks_JobManager::CBuildingBlocks_JobManager()
{
}

CBuildingBlocks_JobManager::~CBuildingBlocks_JobManager()
{
}

void CBuildingBlocks_JobManager::SetPaused(bool isPaused)
{
	m_isPaused = isPaused;
	if (!isPaused && !m_jobs.empty())
	{
		do
		{
			m_jobs.front().m_callback();
			m_jobs.pop_front();
		}
		while (!m_jobs.empty());
	}
}

void CBuildingBlocks_JobManager::PerformNextConstructionJob()
{
	if (!m_constructionJobs.empty())
	{
		m_constructionJobs.front().m_callback();
		m_constructionJobs.pop_front();
	}
}

unsigned int CBuildingBlocks_JobManager::AddJob(
	CBuildingBlocks_SceneNode& rOwner,
	const CigFunction<void()>& rCallback)
{
	if (!rCallback)
	{
		cigHandleCodeAssertStaticMessage(
			"rCallback;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_JobManager.cpp:47;");
	}

	if (m_isPaused && g_pCIGUICVars->ui_buildingBlocks.jobManagerMode != 0)
	{
		if (m_jobId++ == static_cast<unsigned int>(-1))
		{
			m_jobId = 1;
		}
		m_jobs.emplace_back(rOwner, rCallback, m_jobId);
		return m_jobId;
	}

	rCallback();
	return 0;
}

void CBuildingBlocks_JobManager::CancelJob(
	CBuildingBlocks_SceneNode& rOwner,
	unsigned int& rId)
{
	const unsigned int jobId = rId;
	if (jobId != 0)
	{
		std::list<SJob>::iterator it = m_jobs.begin();
		while (it != m_jobs.end())
		{
			if (it->m_jobId == jobId)
			{
				break;
			}
			++it;
		}

		if (it == m_jobs.end())
		{
			cigHandleCodeAssertDynamicMessageImpl(
				"it != m_jobs.end();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_JobManager.cpp:80;[BuildingBlocks] Job %u not found",
				jobId);
		}
		else
		{
			if (&rOwner != it->m_pOwner)
			{
				cigHandleCodeAssertStaticMessage(
					"&rOwner == it->m_pOwner;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_JobManager.cpp:83;[BuildingBlocks] Incorrect owner");
			}
			m_jobs.erase(it);
		}

		rId = 0;
	}
}

bool CBuildingBlocks_JobManager::HasConstructionJobs() const
{
	return !m_constructionJobs.empty();
}

unsigned int CBuildingBlocks_JobManager::AddConstructionJob(
	CBuildingBlocks_SceneNode& rOwner,
	const CigFunction<void()>& rCallback)
{
	if (!rCallback)
	{
		cigHandleCodeAssertStaticMessage(
			"rCallback;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_JobManager.cpp:96;");
	}

	if (m_constructionJobId++ == static_cast<unsigned int>(-1))
	{
		m_constructionJobId = 1;
	}
	m_constructionJobs.emplace_back(rOwner, rCallback, m_constructionJobId);
	return m_constructionJobId;
}

void CBuildingBlocks_JobManager::CancelOwnedJobs(CBuildingBlocks_SceneNode& rOwner)
{
	if (!m_jobs.empty())
	{
		stl::find_and_erase_all_if(
			m_jobs,
			[&rOwner](const SJob& rJob) -> bool
			{
				return rJob.m_pOwner == &rOwner;
			});
	}

	if (!m_constructionJobs.empty())
	{
		stl::find_and_erase_all_if(
			m_constructionJobs,
			[&rOwner](const SJob& rJob) -> bool
			{
				return rJob.m_pOwner == &rOwner;
			});
	}
}

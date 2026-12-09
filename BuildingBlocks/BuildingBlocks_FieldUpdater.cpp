#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_FieldUpdater.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksTimingFunctions_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryMath/Cry_Math.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <algorithm>
#include <cmath>

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::SetAnimation(
	const SBuildingBlocks_Animation& rAnimation,
	const std::vector<SBuildingBlocks_FieldAnimationKeyframeData<T>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<T>*>>& rKeyframes)
{
	ClearAnimation();

	if (rKeyframes.empty())
	{
		return;
	}

	m_animationData.m_duration = rAnimation.m_duration;
	const float randomDelay = rAnimation.m_delayRandomRange > 0.0f ? (cry_frand() * rAnimation.m_delayRandomRange) : 0.0f;
	m_animationData.m_delay = rAnimation.m_delay + randomDelay;
	m_animationData.m_direction = rAnimation.m_direction;
	m_animationData.m_fillMode = rAnimation.m_fillMode;
	m_animationData.m_iterationCount = rAnimation.m_iterationCount;
	m_animationData.m_loopIndefinitely = rAnimation.m_loopIndefinitely;
	m_animationData.m_timeSync = rAnimation.m_timeSync;
	m_animationData.m_elapsedTime = 0.0f;
	m_animationData.m_animationUID = rAnimation.GetUID();
	m_animationData.m_timescaleIndependent = rAnimation.m_timescaleIndependent;

	CacheCurrentValues();

	m_animationData.m_keyframeData.reserve(rKeyframes.size());
	m_animationData.m_keyframeData.insert(
		m_animationData.m_keyframeData.end(),
		rKeyframes.begin(),
		rKeyframes.end());

	std::sort(
		m_animationData.m_keyframeData.begin(),
		m_animationData.m_keyframeData.end(),
		[](const SBuildingBlocks_FieldAnimationKeyframeData<T>* pLeft, const SBuildingBlocks_FieldAnimationKeyframeData<T>* pRight) -> bool
		{
			return pLeft->m_percent < pRight->m_percent;
		});

	if (m_animationData.m_timeSync)
	{
		GetLocalTimeSync(m_animationData.m_syncTimeOffset);
	}

	const CTimeValue currentFrameTime = gEnv->pTimer->GetFrameStartTime(m_animationData.m_timescaleIndependent);
	m_animationData.m_startTime = currentFrameTime;
	m_currentTime = currentFrameTime;

	if (m_pSceneNode != nullptr)
	{
		m_pSceneNode->EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(2));
	}
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::ResetAnimation()
{
	const float timeStepSeconds = static_cast<float>(gEnv->pTimer->GetTimeStep(m_animationData.m_timescaleIndependent).GetSecondsAsDouble());
	const CTimeValue frameTime(timeStepSeconds);
	ResetAnimationImpl(frameTime);
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::ResetAnimation(const CTimeValue& rStartTime)
{
	if (!m_animationData.m_keyframeData.empty())
	{
		ResetAnimationImpl(rStartTime);
	}
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::ResetAnimationImpl(const CTimeValue& rStartTime)
{
	if (m_animationData.m_keyframeData.empty())
	{
		return;
	}

	CacheCurrentValues();
	ForceKeyframeUpdate(-1);

	if (m_animationData.m_timeSync)
	{
		GetLocalTimeSync(m_animationData.m_syncTimeOffset);
	}

	m_animationData.m_startTime = rStartTime;
	m_currentTime = rStartTime;

	const float initialElapsedSeconds = static_cast<float>((m_currentTime - m_animationData.m_startTime).GetSecondsAsDouble());
	m_currentTime = gEnv->pTimer->GetFrameStartTime(m_animationData.m_timescaleIndependent);
	const float syncOffsetSeconds = static_cast<float>(m_animationData.m_syncTimeOffset.GetSecondsAsDouble());
	m_animationData.m_elapsedTime = (initialElapsedSeconds - m_animationData.m_delay) + syncOffsetSeconds;

	if (m_pSceneNode != nullptr)
	{
		m_pSceneNode->EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(2));
	}

	IncrementValue();
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::SetTransition(
	float duration,
	float delayTime,
	bool timescaleIndependent,
	const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction)
{
	m_transitionData.m_timescaleIndependent = timescaleIndependent;

	const CTimeValue currTime = gEnv->pTimer->GetFrameStartTime(timescaleIndependent);
	const float elapsedSeconds = static_cast<float>((currTime - m_transitionData.m_startTime).GetSecondsAsDouble());
	const float oldTotalTime = m_transitionData.m_transitionDelay + m_transitionData.m_transitionDuration;
	const float newTotalTime = duration + delayTime;

	float adjustedElapsed = newTotalTime;
	if (m_transitionData.m_isInitialized)
	{
		if (oldTotalTime > 0.0f && oldTotalTime > elapsedSeconds)
		{
			adjustedElapsed = (elapsedSeconds / oldTotalTime) * newTotalTime;
		}
	}
	else
	{
		CacheCurrentValues();
	}

	if (m_pSceneNode != nullptr)
	{
		const CTimeValue elapsedOffset(adjustedElapsed);
		m_transitionData.m_startTime = currTime - elapsedOffset;
	}

	m_transitionData.m_transitionDuration = duration;
	m_transitionData.m_transitionDelay = delayTime;
	m_transitionData.m_timingFunction = pTimingFunction;
	m_transitionData.m_clearAfterTransition = false;
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::InitializeTransition()
{
	if (!m_transitionData.m_isInitialized)
	{
		CacheCurrentValues();
	}
	m_transitionData.m_isInitialized = true;
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::ClearTransition()
{
	if (m_transitionData.m_transitionDuration > 0.0f)
	{
		const float elapsedSeconds = static_cast<float>((m_currentTime - m_transitionData.m_startTime).GetSecondsAsDouble());
		if ((m_transitionData.m_transitionDelay + m_transitionData.m_transitionDuration) <= elapsedSeconds)
		{
			m_transitionData.m_transitionDuration = 0.0f;
			m_transitionData.m_transitionDelay = 0.0f;
			m_transitionData.m_timingFunction = nullptr;
		}
		else
		{
			m_transitionData.m_clearAfterTransition = true;
		}
	}
	else
	{
		m_transitionData.m_transitionDuration = 0.0f;
		m_transitionData.m_transitionDelay = 0.0f;
		m_transitionData.m_timingFunction = nullptr;
	}
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::ClearAnimation()
{
	for (SBuildingBlocks_FieldAnimationKeyframeData<T>* pKeyframe : m_animationData.m_keyframeData)
	{
		delete pKeyframe;
	}

	if (m_animationData.m_duration > 0.0f && !m_animationData.m_keyframeData.empty())
	{
		if (m_animationData.m_loopIndefinitely
			|| static_cast<float>(m_animationData.m_iterationCount) > std::floor(m_animationData.m_elapsedTime / m_animationData.m_duration))
		{
			ForceKeyframeUpdate(-1);
		}
	}

	m_animationData.m_keyframeData.clear();
	m_animationData.m_iterationCount = 1;
	m_animationData.m_duration = 0.0f;
	m_animationData.m_delay = 0.0f;
	m_animationData.m_elapsedTime = 0.0f;
	m_animationData.m_loopIndefinitely = false;
	m_animationData.m_timeSync = false;
	m_animationData.m_timescaleIndependent = false;
	m_animationData.m_syncTimeOffset = CTimeValue(0LL);
	m_animationData.m_animationUID = 0;
}

template <typename T>
bool CBuildingBlocksFieldUpdaterBase<T>::IncrementValue()
{
	if (m_pSceneNode == nullptr)
	{
		return false;
	}

	const bool isAnimationActive = m_animationData.m_duration > 0.0f
		&& !m_animationData.m_keyframeData.empty()
		&& (m_animationData.m_loopIndefinitely
			|| static_cast<float>(m_animationData.m_iterationCount) > std::floor(m_animationData.m_elapsedTime / m_animationData.m_duration));

	if (m_transitionData.m_timescaleIndependent || m_animationData.m_timescaleIndependent)
	{
		const float frameTimeSeconds = static_cast<float>(gEnv->pTimer->GetFrameTime(ITimer::ETIMER_UI).GetSecondsAsDouble());
		const float timescale = gEnv->pTimer->GetTimeScale();
		CTimeValue step;
		if (timescale > 0.0f)
		{
			step = CTimeValue(frameTimeSeconds / timescale);
		}
		else
		{
			step = CTimeValue(1.0f / gEnv->pTimer->GetFrameRate());
		}
		m_currentTime += step;
	}
	else
	{
		m_currentTime = gEnv->pTimer->GetFrameStartTime(false);
	}

	const float totalTransitionTime = m_transitionData.m_transitionDelay + m_transitionData.m_transitionDuration;
	const float transitionElapsedSeconds = static_cast<float>((m_currentTime - m_transitionData.m_startTime).GetSecondsAsDouble());
	const float clampedTransitionElapsed = std::min(totalTransitionTime, transitionElapsedSeconds);

	if (m_transitionData.m_transitionDuration > 0.0f && !m_transitionData.m_done)
	{
		if (!isAnimationActive)
		{
			if (clampedTransitionElapsed > m_transitionData.m_transitionDelay)
			{
				const float progress = (clampedTransitionElapsed - m_transitionData.m_transitionDelay) / m_transitionData.m_transitionDuration;
				DoIncrementalUpdate(progress);
			}

			if (m_transitionData.m_clearAfterTransition && clampedTransitionElapsed >= totalTransitionTime)
			{
				ClearTransition();
				m_transitionData.m_clearAfterTransition = false;
			}

			m_transitionData.m_done = (transitionElapsedSeconds >= totalTransitionTime);
			return !m_transitionData.m_done;
		}
	}

	if (!isAnimationActive)
	{
		return false;
	}

	const float sinceStartSeconds = static_cast<float>((m_currentTime - m_animationData.m_startTime).GetSecondsAsDouble());
	const float syncSeconds = static_cast<float>(m_animationData.m_syncTimeOffset.GetSecondsAsDouble());
	const float animTime = (sinceStartSeconds - m_animationData.m_delay) + syncSeconds;

	if (!m_animationData.m_loopIndefinitely && std::floor(animTime / m_animationData.m_duration) >= static_cast<float>(m_animationData.m_iterationCount))
	{
		m_animationData.m_elapsedTime = animTime;
		const int keyframeCount = static_cast<int>(m_animationData.m_keyframeData.size());
		const int fillMode = static_cast<int>(m_animationData.m_fillMode);
		if (keyframeCount > 0 && (fillMode == 1 || fillMode == 3))
		{
			switch (m_animationData.m_direction)
			{
			case EBuildingBlocks_AnimationDirection::Normal:
				ForceKeyframeUpdate(keyframeCount - 1);
				break;
			case EBuildingBlocks_AnimationDirection::Reverse:
				ForceKeyframeUpdate(0);
				break;
			case EBuildingBlocks_AnimationDirection::Alternate:
			case EBuildingBlocks_AnimationDirection::AlternateReverse:
			{
				const float parity = std::fmod(std::floor(animTime / m_animationData.m_duration), 2.0f);
				const float expectedParity = (m_animationData.m_direction == EBuildingBlocks_AnimationDirection::Alternate) ? 1.0f : 0.0f;
				if (parity == expectedParity)
				{
					ForceKeyframeUpdate(keyframeCount - 1);
				}
				else
				{
					ForceKeyframeUpdate(0);
				}
				break;
			}
			default:
				ForceKeyframeUpdate(-1);
				break;
			}
		}
		else
		{
			ForceKeyframeUpdate(-1);
		}
		return true;
	}

	if ((sinceStartSeconds - m_animationData.m_delay) < 0.0f)
	{
		if (m_animationData.m_timeSync)
		{
			GetLocalTimeSync(m_animationData.m_syncTimeOffset);
		}

		const int keyframeCount = static_cast<int>(m_animationData.m_keyframeData.size());
		const int fillMode = static_cast<int>(m_animationData.m_fillMode);
		if (keyframeCount > 0 && (fillMode == 2 || fillMode == 3))
		{
			switch (m_animationData.m_direction)
			{
			case EBuildingBlocks_AnimationDirection::Normal:
			case EBuildingBlocks_AnimationDirection::Alternate:
				ForceKeyframeUpdate(0);
				break;
			case EBuildingBlocks_AnimationDirection::Reverse:
			case EBuildingBlocks_AnimationDirection::AlternateReverse:
				if (keyframeCount - 1 > -1)
				{
					ForceKeyframeUpdate(keyframeCount - 1);
				}
				break;
			default:
				break;
			}
		}
		return true;
	}

	m_animationData.m_elapsedTime = animTime;
	float timelineProg = std::fmod(animTime, m_animationData.m_duration) / m_animationData.m_duration;

	switch (m_animationData.m_direction)
	{
	case EBuildingBlocks_AnimationDirection::Reverse:
		timelineProg = 1.0f - timelineProg;
		break;
	case EBuildingBlocks_AnimationDirection::Alternate:
	case EBuildingBlocks_AnimationDirection::AlternateReverse:
	{
		const float parity = std::fmod(std::floor(animTime / m_animationData.m_duration), 2.0f);
		const float reverseParity = (m_animationData.m_direction == EBuildingBlocks_AnimationDirection::Alternate) ? 1.0f : 0.0f;
		if (parity == reverseParity)
		{
			timelineProg = 1.0f - timelineProg;
		}
		break;
	}
	default:
		break;
	}

	int originIndex = -1;
	int targetIndex = -1;
	const int keyframeCount = static_cast<int>(m_animationData.m_keyframeData.size());
	for (int i = 0; i < keyframeCount; ++i)
	{
		const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pKeyframe = m_animationData.m_keyframeData[i];
		if (pKeyframe != nullptr)
		{
			if (timelineProg > pKeyframe->m_percent)
			{
				originIndex = i;
			}
			else if (pKeyframe->m_percent >= timelineProg)
			{
				targetIndex = i;
				break;
			}
		}
	}

	DoAnimationUpdate(timelineProg, originIndex, targetIndex);
	return true;
}

template <typename T>
bool CBuildingBlocksFieldUpdaterBase<T>::HasAnimationUID(uint32 animationUID) const
{
	return m_animationData.m_animationUID == animationUID;
}

template <typename T>
CTimeValue CBuildingBlocksFieldUpdaterBase<T>::GetAnimationStartTime() const
{
	return m_animationData.m_startTime;
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::SetAnimationStartTime(const CTimeValue& rStartTime)
{
	m_animationData.m_startTime = rStartTime;
	if (!m_animationData.m_keyframeData.empty())
	{
		const float syncOffsetSeconds = static_cast<float>(m_animationData.m_syncTimeOffset.GetSecondsAsDouble());
		const float initialElapsedSeconds = static_cast<float>((m_currentTime - m_animationData.m_startTime).GetSecondsAsDouble());
		m_animationData.m_elapsedTime = (initialElapsedSeconds - m_animationData.m_delay) + syncOffsetSeconds;
	}
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::RestoreAnimationFillValue()
{
	if (m_pSceneNode == nullptr)
	{
		return;
	}

	if (m_animationData.m_duration > 0.0f && !m_animationData.m_keyframeData.empty() && !m_animationData.m_loopIndefinitely)
	{
		const int keyframeCount = static_cast<int>(m_animationData.m_keyframeData.size());
		const int fillMode = static_cast<int>(m_animationData.m_fillMode);
		if (fillMode == 1 || fillMode == 3)
		{
			switch (m_animationData.m_direction)
			{
			case EBuildingBlocks_AnimationDirection::Normal:
				if (keyframeCount - 1 > -1)
				{
					ForceKeyframeUpdate(keyframeCount - 1);
				}
				break;
			case EBuildingBlocks_AnimationDirection::Reverse:
				ForceKeyframeUpdate(0);
				break;
			case EBuildingBlocks_AnimationDirection::Alternate:
			case EBuildingBlocks_AnimationDirection::AlternateReverse:
			{
				const float parity = std::fmod(std::floor(m_animationData.m_elapsedTime / m_animationData.m_duration), 2.0f);
				const float expectedParity = (m_animationData.m_direction == EBuildingBlocks_AnimationDirection::Alternate) ? 1.0f : 0.0f;
				if (parity == expectedParity)
				{
					if (keyframeCount - 1 > -1)
					{
						ForceKeyframeUpdate(keyframeCount - 1);
					}
				}
				else
				{
					ForceKeyframeUpdate(0);
				}
				break;
			}
			default:
				break;
			}
		}
	}
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::CacheCurrentValues()
{
	m_transitionData.m_oldValue = m_updateVariable;
	m_transitionData.m_newValue = m_updateVariable;
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::PostUpdate()
{
	if (m_processPreparePhaseFlags != 0)
	{
		m_pSceneNode->m_processPrepareFlags |= m_processPreparePhaseFlags;
		if ((m_pSceneNode->m_updatePhaseEnabledFlags & 1) == 0)
		{
			m_pSceneNode->m_updatePhaseEnabledFlags |= 1;
			m_pSceneNode->m_pEnvironment->RegisterForProcess(static_cast<ESceneNodeProcessPhaseId>(0), m_pSceneNode);
		}
	}

	if (m_localDirtyFlags != 0)
	{
		m_pSceneNode->SetDirty(m_localDirtyFlags, false);
	}

	if (m_recursiveDirtyFlags != 0)
	{
		m_pSceneNode->SetDirty(m_recursiveDirtyFlags, true);
	}

	if (m_postUpdateCommandFlags != 0)
	{
		const uint32 widthBehavior = static_cast<uint32>(m_pSceneNode->GetWidthBehaviorAsEnum());
		const uint32 heightBehavior = static_cast<uint32>(m_pSceneNode->GetHeightBehaviorAsEnum());

		const bool bForceReflowParent = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eForceReflowParent) != 0;
		const bool bReflowWidth = ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentWidth) != 0
			&& m_pSceneNode->GetField(EBuildingBlocksBooleanField::AffectsAutosize))
			|| bForceReflowParent;
		const bool bReflowHeight = ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentHeight) != 0
			&& m_pSceneNode->GetField(EBuildingBlocksBooleanField::AffectsLayout))
			|| bForceReflowParent;

		if (bReflowWidth || bReflowHeight)
		{
			bool bConditionMet = true;
			if (!bForceReflowParent)
			{
				bool bHasAutoCheck = false;
				bConditionMet = false;

				if ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentIfWidthAuto) != 0)
				{
					bHasAutoCheck = true;
					bConditionMet = (widthBehavior == 5);
				}
				if ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentIfHeightAuto) != 0)
				{
					bHasAutoCheck = true;
					if (heightBehavior == 5)
					{
						bConditionMet = true;
					}
				}
				if ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentIfParentWidthAuto) != 0)
				{
					bHasAutoCheck = true;
					if (m_pSceneNode->m_parentNode != nullptr
						&& static_cast<uint32>(m_pSceneNode->m_parentNode->GetWidthBehaviorAsEnum()) == 5)
					{
						bConditionMet = true;
					}
				}
				if ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentIfParentHeightAuto) != 0)
				{
					bHasAutoCheck = true;
					if (m_pSceneNode->m_parentNode != nullptr
						&& static_cast<uint32>(m_pSceneNode->m_parentNode->GetHeightBehaviorAsEnum()) == 5)
					{
						bConditionMet = true;
					}
				}
				if ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentIfWidthNotAuto) != 0)
				{
					bHasAutoCheck = true;
					if (widthBehavior != 5)
					{
						bConditionMet = true;
					}
				}
				if ((m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowParentIfHeightNotAuto) != 0)
				{
					bHasAutoCheck = true;
					if (heightBehavior != 5)
					{
						bConditionMet = true;
					}
				}

				if (!bHasAutoCheck)
				{
					bConditionMet = true;
				}
			}

			if (bConditionMet)
			{
				m_pSceneNode->ReflowParent(bReflowWidth, bReflowHeight);
			}
		}

		const bool bReflowSelfWidth = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowSelfIfWidthNotAuto) != 0 && widthBehavior != 5;
		const bool bReflowSelfHeight = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eReflowSelfIfHeightNotAuto) != 0 && heightBehavior != 5;
		if (bReflowSelfWidth || bReflowSelfHeight)
		{
			m_pSceneNode->ReflowSelf();
		}

		const bool bDirtyWidthAuto = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eDirtyWidthIfAuto) != 0 && widthBehavior == 5;
		const bool bDirtyHeightAuto = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eDirtyHeightIfAuto) != 0 && heightBehavior == 5;
		const bool bDirtyWidthNotAuto = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eDirtyWidthIfNotAuto) != 0 && widthBehavior != 5;
		const bool bDirtyHeightNotAuto = (m_postUpdateCommandFlags & CBuildingBlocks_SceneNode::eDirtyHeightIfNotAuto) != 0 && heightBehavior != 5;
		if (bDirtyWidthAuto || bDirtyHeightAuto || bDirtyWidthNotAuto || bDirtyHeightNotAuto)
		{
			m_pSceneNode->SetDirty(0xCu, true);
		}
	}

	if (m_postUpdateFunctionId != 0)
	{
		m_pSceneNode->OnCallFunction(m_postUpdateFunctionId);
	}
}

template <typename T>
void CBuildingBlocksFieldUpdaterBase<T>::GetLocalTimeSync(CTimeValue& rSyncTime)
{
	const bool bIsAlternating = m_animationData.m_direction == EBuildingBlocks_AnimationDirection::Alternate
		|| m_animationData.m_direction == EBuildingBlocks_AnimationDirection::AlternateReverse;

	const CTimeValue currentTime = gEnv->pTimer->GetFrameStartTime(m_transitionData.m_timescaleIndependent);
	const float effectiveDuration = bIsAlternating ? (m_animationData.m_duration * 2.0f) : m_animationData.m_duration;

	const int64 syncWrapTicks = static_cast<int64>(86400000000.0);
	const CTimeValue wrappedTime(currentTime.GetValue() % syncWrapTicks);
	const float wrappedSeconds = static_cast<float>(wrappedTime.GetSecondsAsDouble());
	const float modSeconds = std::fmod(wrappedSeconds, effectiveDuration);

	rSyncTime = CTimeValue(modSeconds);
}

template <typename T>
void CBuildingBlocksFieldValueUpdater<T>::UpdateValue(T value)
{
	const T transformedValue = GetTransformedValue(value);

	const bool isAnimationActive = this->m_animationData.m_duration > 0.0f
		&& !this->m_animationData.m_keyframeData.empty()
		&& (this->m_animationData.m_loopIndefinitely
			|| static_cast<float>(this->m_animationData.m_iterationCount) > std::floor(this->m_animationData.m_elapsedTime / this->m_animationData.m_duration));

	if (isAnimationActive)
	{
		this->m_transitionData.m_oldValue = transformedValue;
		this->m_transitionData.m_newValue = transformedValue;
	}

	if (this->m_transitionData.m_transitionDuration > 0.0f && this->m_transitionData.m_isInitialized)
	{
		const CTimeValue currTime = gEnv->pTimer->GetFrameStartTime(this->m_transitionData.m_timescaleIndependent);
		const float elapsedSeconds = static_cast<float>((currTime - this->m_transitionData.m_startTime).GetSecondsAsDouble());
		const float totalTransitionTime = this->m_transitionData.m_transitionDelay + this->m_transitionData.m_transitionDuration;

		const bool bShouldStartTransition = (elapsedSeconds < totalTransitionTime)
			? (transformedValue != this->m_transitionData.m_newValue)
			: (transformedValue != this->m_updateVariable);

		if (bShouldStartTransition && this->m_pSceneNode != nullptr)
		{
			this->m_transitionData.m_oldValue = this->m_updateVariable;
			this->m_transitionData.m_startTime = currTime;
			this->m_currentTime = currTime;
			this->m_transitionData.m_newValue = transformedValue;
			this->m_transitionData.m_done = false;
			this->m_pSceneNode->EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(2));
		}
		return;
	}

	if (!isAnimationActive && transformedValue != this->m_updateVariable)
	{
		DoUpdate(transformedValue);
	}
}

template <typename T>
void CBuildingBlocksFieldValueUpdater<T>::DoAnimationUpdate(float timelineProg, int originIndex, int targetIndex)
{
	if (originIndex <= -1)
	{
		if (targetIndex > -1)
		{
			const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pTargetKeyframe = this->m_animationData.m_keyframeData[targetIndex];
			if (pTargetKeyframe != nullptr && pTargetKeyframe->m_pTimingFunction != nullptr)
			{
				const float localProgress = timelineProg / pTargetKeyframe->m_percent;
				const T targetValue = this->RequiresPreTransform()
					? GetTransformedValue(pTargetKeyframe->m_value)
					: pTargetKeyframe->m_value;
				InterpolateValue(
					this->m_transitionData.m_oldValue,
					targetValue,
					localProgress,
					pTargetKeyframe->m_pTimingFunction);
			}
		}
		return;
	}

	const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pOriginKeyframe = this->m_animationData.m_keyframeData[originIndex];
	if (targetIndex <= -1)
	{
		if (pOriginKeyframe != nullptr)
		{
			const T originValue = GetTransformedValue(pOriginKeyframe->m_value);
			if (originValue != this->m_updateVariable)
			{
				DoUpdate(originValue);
			}
		}
		return;
	}

	const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pTargetKeyframe = this->m_animationData.m_keyframeData[targetIndex];
	if (pOriginKeyframe != nullptr && pTargetKeyframe != nullptr && pTargetKeyframe->m_pTimingFunction != nullptr)
	{
		const float segmentSpan = pTargetKeyframe->m_percent - pOriginKeyframe->m_percent;
		const float localProgress = (segmentSpan > 0.0f) ? ((timelineProg - pOriginKeyframe->m_percent) / segmentSpan) : 1.0f;
		const T originValue = this->RequiresPreTransform()
			? GetTransformedValue(pOriginKeyframe->m_value)
			: pOriginKeyframe->m_value;
		const T targetValue = this->RequiresPreTransform()
			? GetTransformedValue(pTargetKeyframe->m_value)
			: pTargetKeyframe->m_value;
		InterpolateValue(
			originValue,
			targetValue,
			localProgress,
			pTargetKeyframe->m_pTimingFunction);
	}
}

template <typename T>
void CBuildingBlocksFieldValueUpdater<T>::DoIncrementalUpdate(float progress)
{
	if (this->m_transitionData.m_timingFunction != nullptr)
	{
		InterpolateValue(
			this->m_transitionData.m_oldValue,
			this->m_transitionData.m_newValue,
			progress,
			this->m_transitionData.m_timingFunction);
	}
}

template <typename T>
void CBuildingBlocksFieldValueUpdater<T>::ForceKeyframeUpdate(int keyframeIndex)
{
	if (keyframeIndex > -1)
	{
		const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pKeyframe = this->m_animationData.m_keyframeData[keyframeIndex];
		if (pKeyframe != nullptr)
		{
			const T keyframeValue = GetTransformedValue(pKeyframe->m_value);
			if (keyframeValue != this->m_updateVariable)
			{
				DoUpdate(keyframeValue);
			}
			return;
		}
	}

	if (this->m_transitionData.m_newValue != this->m_updateVariable)
	{
		DoUpdate(this->m_transitionData.m_newValue);
	}
}

template <typename T>
void CBuildingBlocksFieldValueUpdater<T>::DoUpdate(T value)
{
	this->m_updateVariable = value;
	if (!this->m_isPostUpdateSuspended)
	{
		this->PostUpdate();
	}
}

template <typename T>
void CBuildingBlocksFieldReferenceUpdater<T>::UpdateValue(const T& rValue)
{
	const bool isAnimationActive = this->m_animationData.m_duration > 0.0f
		&& !this->m_animationData.m_keyframeData.empty()
		&& (this->m_animationData.m_loopIndefinitely
			|| static_cast<float>(this->m_animationData.m_iterationCount) > std::floor(this->m_animationData.m_elapsedTime / this->m_animationData.m_duration));

	T transformedStorage;
	const bool bRequiresPreTransform = this->RequiresPreTransform();
	if (bRequiresPreTransform)
	{
		transformedStorage = GetTransformedValue(rValue);
	}
	const T& rTransformedValue = bRequiresPreTransform ? transformedStorage : rValue;

	if (isAnimationActive)
	{
		this->m_transitionData.m_oldValue = rTransformedValue;
		this->m_transitionData.m_newValue = rTransformedValue;
	}

	if (this->m_transitionData.m_transitionDuration > 0.0f && this->m_transitionData.m_isInitialized)
	{
		const CTimeValue currTime = gEnv->pTimer->GetFrameStartTime(this->m_transitionData.m_timescaleIndependent);
		const float elapsedSeconds = static_cast<float>((currTime - this->m_transitionData.m_startTime).GetSecondsAsDouble());
		const float totalTransitionTime = this->m_transitionData.m_transitionDelay + this->m_transitionData.m_transitionDuration;

		const bool bShouldStartTransition = (elapsedSeconds < totalTransitionTime)
			? (rTransformedValue != this->m_transitionData.m_newValue)
			: (rTransformedValue != this->m_updateVariable);

		if (bShouldStartTransition && this->m_pSceneNode != nullptr)
		{
			this->m_transitionData.m_oldValue = this->m_updateVariable;
			this->m_transitionData.m_startTime = currTime;
			this->m_currentTime = currTime;
			this->m_transitionData.m_newValue = rTransformedValue;
			this->m_transitionData.m_done = false;
			this->m_pSceneNode->EnableUpdatePhase(static_cast<ESceneNodeProcessPhaseId>(2));
		}
		return;
	}

	if (!isAnimationActive && rTransformedValue != this->m_updateVariable)
	{
		DoUpdate(rTransformedValue);
	}
}

template <typename T>
void CBuildingBlocksFieldReferenceUpdater<T>::DoAnimationUpdate(float timelineProg, int originIndex, int targetIndex)
{
	if (originIndex <= -1)
	{
		if (targetIndex > -1)
		{
			const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pTargetKeyframe = this->m_animationData.m_keyframeData[targetIndex];
			if (pTargetKeyframe != nullptr && pTargetKeyframe->m_pTimingFunction != nullptr)
			{
				const float localProgress = timelineProg / pTargetKeyframe->m_percent;
				if (this->RequiresPreTransform())
				{
					const T transformedTarget = GetTransformedValue(pTargetKeyframe->m_value);
					InterpolateValue(
						this->m_transitionData.m_oldValue,
						transformedTarget,
						localProgress,
						pTargetKeyframe->m_pTimingFunction);
				}
				else
				{
					InterpolateValue(
						this->m_transitionData.m_oldValue,
						pTargetKeyframe->m_value,
						localProgress,
						pTargetKeyframe->m_pTimingFunction);
				}
			}
		}
		return;
	}

	const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pOriginKeyframe = this->m_animationData.m_keyframeData[originIndex];
	if (targetIndex <= -1)
	{
		if (pOriginKeyframe != nullptr)
		{
			if (this->RequiresPreTransform())
			{
				const T transformedOrigin = GetTransformedValue(pOriginKeyframe->m_value);
				if (transformedOrigin != this->m_updateVariable)
				{
					DoUpdate(transformedOrigin);
				}
			}
			else if (pOriginKeyframe->m_value != this->m_updateVariable)
			{
				DoUpdate(pOriginKeyframe->m_value);
			}
		}
		return;
	}

	const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pTargetKeyframe = this->m_animationData.m_keyframeData[targetIndex];
	if (pOriginKeyframe != nullptr && pTargetKeyframe != nullptr && pTargetKeyframe->m_pTimingFunction != nullptr)
	{
		const float segmentSpan = pTargetKeyframe->m_percent - pOriginKeyframe->m_percent;
		const float localProgress = (segmentSpan > 0.0f) ? ((timelineProg - pOriginKeyframe->m_percent) / segmentSpan) : 1.0f;

		if (this->RequiresPreTransform())
		{
			const T transformedOrigin = GetTransformedValue(pOriginKeyframe->m_value);
			const T transformedTarget = GetTransformedValue(pTargetKeyframe->m_value);
			InterpolateValue(
				transformedOrigin,
				transformedTarget,
				localProgress,
				pTargetKeyframe->m_pTimingFunction);
		}
		else
		{
			InterpolateValue(
				pOriginKeyframe->m_value,
				pTargetKeyframe->m_value,
				localProgress,
				pTargetKeyframe->m_pTimingFunction);
		}
	}
}

template <typename T>
void CBuildingBlocksFieldReferenceUpdater<T>::DoIncrementalUpdate(float progress)
{
	if (this->m_transitionData.m_timingFunction != nullptr)
	{
		InterpolateValue(
			this->m_transitionData.m_oldValue,
			this->m_transitionData.m_newValue,
			progress,
			this->m_transitionData.m_timingFunction);
	}
}

template <typename T>
void CBuildingBlocksFieldReferenceUpdater<T>::ForceKeyframeUpdate(int keyframeIndex)
{
	if (keyframeIndex > -1)
	{
		const SBuildingBlocks_FieldAnimationKeyframeData<T>* const pKeyframe = this->m_animationData.m_keyframeData[keyframeIndex];
		if (pKeyframe != nullptr)
		{
			if (this->RequiresPreTransform())
			{
				const T transformedValue = GetTransformedValue(pKeyframe->m_value);
				if (transformedValue != this->m_updateVariable)
				{
					DoUpdate(transformedValue);
				}
			}
			else if (pKeyframe->m_value != this->m_updateVariable)
			{
				DoUpdate(pKeyframe->m_value);
			}
			return;
		}
	}

	if (this->m_transitionData.m_newValue != this->m_updateVariable)
	{
		DoUpdate(this->m_transitionData.m_newValue);
	}
}

template <typename T>
void CBuildingBlocksFieldReferenceUpdater<T>::DoUpdate(const T& rValue)
{
	this->m_updateVariable = rValue;
	if (!this->m_isPostUpdateSuspended)
	{
		this->PostUpdate();
	}
}

template <typename T>
void CBuildingBlocksUninterpolatedFieldValueUpdater<T>::InterpolateValue(
	T oldValue,
	T newValue,
	float progress,
	const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction)
{
	if (progress >= 1.0f)
	{
		this->DoUpdate(newValue);
	}
	else if (oldValue != this->m_updateVariable)
	{
		this->DoUpdate(oldValue);
	}
}

template <typename T>
void CBuildingBlocksUninterpolatedFieldReferenceUpdater<T>::InterpolateValue(
	const T& rOldValue,
	const T& rNewValue,
	float progress,
	const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction)
{
	const T& rTargetValue = (progress >= 1.0f) ? rNewValue : rOldValue;
	if (rTargetValue != this->m_updateVariable)
	{
		this->DoUpdate(rTargetValue);
	}
}

bool CBuildingBlocksIntegerFieldUpdater::RequiresPreTransform() const
{
	return (m_preTransformFlags & 0xCu) != 0;
}

int64 CBuildingBlocksIntegerFieldUpdater::GetTransformedValue(int64 value) const
{
	int64 result = value;
	if ((m_preTransformFlags & 4u) != 0 && result < 0)
	{
		result = 0;
	}
	if ((m_preTransformFlags & 8u) != 0 && result < 1)
	{
		result = 1;
	}
	return result;
}

void CBuildingBlocksIntegerFieldUpdater::InterpolateValue(
	int64 oldValue,
	int64 newValue,
	float progress,
	const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction)
{
	const float interpolated = pTimingFunction->GetValue(
		static_cast<float>(oldValue),
		static_cast<float>(newValue),
		progress);
	m_updateVariable = static_cast<int64>(std::floor(interpolated));
	if (!m_isPostUpdateSuspended)
	{
		PostUpdate();
	}
}

bool CBuildingBlocksNumberFieldUpdater::RequiresPreTransform() const
{
	return (m_preTransformFlags & 0xDu) != 0;
}

float CBuildingBlocksNumberFieldUpdater::GetTransformedValue(float value) const
{
	float result = value;
	if ((m_preTransformFlags & 4u) != 0)
	{
		result = std::max(0.0f, result);
	}
	if ((m_preTransformFlags & 8u) != 0)
	{
		result = std::max(1.0f, result);
	}
	if ((m_preTransformFlags & 1u) != 0)
	{
		result = DEG2RAD(result);
	}
	return result;
}

void CBuildingBlocksNumberFieldUpdater::InterpolateValue(
	float oldValue,
	float newValue,
	float progress,
	const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction)
{
	m_updateVariable = pTimingFunction->GetValue(oldValue, newValue, progress);
	if (!m_isPostUpdateSuspended)
	{
		PostUpdate();
	}
}

bool CBuildingBlocksStringFieldUpdater::RequiresPreTransform() const
{
	return (m_preTransformFlags & 2u) != 0;
}

CryStringT<char> CBuildingBlocksStringFieldUpdater::GetTransformedValue(const CryStringT<char>& rValue) const
{
	if ((m_preTransformFlags & 2u) != 0)
	{
		CryStringT<char> result("/");
		result.append(rValue.c_str());
		return result;
	}
	return rValue;
}

void CBuildingBlocksColorFieldUpdater::InterpolateValue(
	const ColorB& rOldValue,
	const ColorB& rNewValue,
	float progress,
	const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction)
{
	const float oldR = static_cast<float>(rOldValue.r);
	const float oldG = static_cast<float>(rOldValue.g);
	const float oldB = static_cast<float>(rOldValue.b);
	const float oldA = static_cast<float>(rOldValue.a);

	const float r = (rOldValue.r != rNewValue.r)
		? pTimingFunction->GetValue(oldR, static_cast<float>(rNewValue.r), progress)
		: oldR;
	const float g = (rOldValue.g != rNewValue.g)
		? pTimingFunction->GetValue(oldG, static_cast<float>(rNewValue.g), progress)
		: oldG;
	const float b = (rOldValue.b != rNewValue.b)
		? pTimingFunction->GetValue(oldB, static_cast<float>(rNewValue.b), progress)
		: oldB;
	const float a = (rOldValue.a != rNewValue.a)
		? pTimingFunction->GetValue(oldA, static_cast<float>(rNewValue.a), progress)
		: oldA;

	m_updateVariable = ColorB(ColorF(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f));
	if (!m_isPostUpdateSuspended)
	{
		PostUpdate();
	}
}

template class CBuildingBlocksFieldUpdaterBase<float>;
template class CBuildingBlocksFieldUpdaterBase<int64>;
template class CBuildingBlocksFieldUpdaterBase<bool>;
template class CBuildingBlocksFieldUpdaterBase<ColorB>;
template class CBuildingBlocksFieldUpdaterBase<CryStringT<char>>;
template class CBuildingBlocksFieldUpdaterBase<CLocString>;

template class CBuildingBlocksFieldValueUpdater<float>;
template class CBuildingBlocksFieldValueUpdater<int64>;
template class CBuildingBlocksFieldValueUpdater<bool>;

template class CBuildingBlocksFieldReferenceUpdater<ColorB>;
template class CBuildingBlocksFieldReferenceUpdater<CryStringT<char>>;
template class CBuildingBlocksFieldReferenceUpdater<CLocString>;

template class CBuildingBlocksUninterpolatedFieldValueUpdater<bool>;
template class CBuildingBlocksUninterpolatedFieldReferenceUpdater<CryStringT<char>>;
template class CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>;

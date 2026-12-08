#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/Memory/TempAllocator.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Color.h>
#include <CryString/CryString.h>
#include <CrySystem/TimeValue.h>
#include <vector>

class CBuildingBlocks_SceneNode;
struct SBuildingBlocks_Animation;
struct SBuildingBlocks_TimingFunctionBaseDef;

template <typename T>
struct SBuildingBlocks_FieldAnimationKeyframeData
{
	const SBuildingBlocks_TimingFunctionBaseDef* m_pTimingFunction = nullptr;
	T m_value;
	float m_percent = 0.0f;
};

template <typename T>
struct SBuildingBlocks_FieldAnimationData
{
	std::vector<SBuildingBlocks_FieldAnimationKeyframeData<T>*> m_keyframeData;
	CTimeValue m_startTime;
	CTimeValue m_syncTimeOffset;
	EBuildingBlocks_AnimationDirection::Enum m_direction = EBuildingBlocks_AnimationDirection::Normal;
	EBuildingBlocks_AnimationFillMode::Enum m_fillMode = EBuildingBlocks_AnimationFillMode::None;
	uint32 m_animationUID = 0;
	uint8 m_iterationCount = 1;
	float m_duration = 0.0f;
	float m_delay = 0.0f;
	float m_elapsedTime = 0.0f;
	bool m_loopIndefinitely = false;
	bool m_timeSync = false;
	bool m_timescaleIndependent = false;
};

template <typename T>
struct SBuildingBlocks_FieldTransitionData
{
	T m_oldValue = T();
	T m_newValue = T();
	CTimeValue m_startTime;
	const SBuildingBlocks_TimingFunctionBaseDef* m_timingFunction = nullptr;
	float m_transitionDuration = 0.0f;
	float m_transitionDelay = 0.0f;
	bool m_clearAfterTransition = false;
	bool m_done = false;
	bool m_isInitialized = false;
	bool m_timescaleIndependent = false;
};

template <typename T>
class CBuildingBlocksFieldUpdaterBase : public IBuildingBlocksAnimationUpdater
{
public:
	CBuildingBlocksFieldUpdaterBase(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		const T& rInitialValue)
		: m_pSceneNode(&rSceneNode)
		, m_postUpdateFunctionId(rSettings.m_postUpdateFuncId)
		, m_processPreparePhaseFlags(rSettings.m_processPreparePhaseFlags)
		, m_localDirtyFlags(rSettings.m_localDirtyFlags)
		, m_recursiveDirtyFlags(rSettings.m_recursiveDirtyFlags)
		, m_postUpdateCommandFlags(rSettings.m_postUpdateCommandFlags)
		, m_preTransformFlags(rSettings.m_preTransformFlags)
		, m_isPostUpdateSuspended(false)
		, m_updateVariable(rInitialValue)
		, m_defaultValue(rInitialValue)
	{
	}

	virtual ~CBuildingBlocksFieldUpdaterBase() override
	{
		ClearAnimation();
	}

	virtual void SetTransition(
		float duration,
		float delayTime,
		bool timescaleIndependent,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) override;
	virtual void ResetAnimation() override;
	virtual void ResetAnimation(const CTimeValue& rStartTime) override;
	virtual void ResetAnimationImpl(const CTimeValue& rStartTime) override;
	virtual void InitializeTransition() override;
	virtual void ClearTransition() override;
	virtual void ClearAnimation() override;
	virtual bool IncrementValue() override;
	virtual bool HasAnimationUID(uint32 animationUID) const override;
	virtual CTimeValue GetAnimationStartTime() const override;
	virtual void SetAnimationStartTime(const CTimeValue& rStartTime) override;
	virtual void RestoreAnimationFillValue() override;
	virtual void DoIncrementalUpdate(float progress) = 0;
	virtual void DoAnimationUpdate(float timelineProg, int originIndex, int targetIndex) = 0;
	virtual void ForceKeyframeUpdate(int keyframeIndex) = 0;
	virtual void CacheCurrentValues();
	virtual bool RequiresPreTransform() const
	{
		return false;
	}

	void SetAnimation(
		const SBuildingBlocks_Animation& rAnimation,
		const std::vector<SBuildingBlocks_FieldAnimationKeyframeData<T>*, TempAllocator<SBuildingBlocks_FieldAnimationKeyframeData<T>*>>& rKeyframes);

	const T& GetValue() const
	{
		return m_updateVariable;
	}

	const T& GetDefaultValue() const
	{
		return m_defaultValue;
	}

	bool GetHasTransition() const
	{
		return m_transitionData.m_transitionDuration > 0.0f;
	}

	bool GetHasAnimation() const
	{
		return !m_animationData.m_keyframeData.empty();
	}

	void SetIsPostUpdateSuspended(bool suspended)
	{
		m_isPostUpdateSuspended = suspended;
	}

protected:
	void PostUpdate();
	void GetLocalTimeSync(CTimeValue& rSyncTime);

public:
	CBuildingBlocks_SceneNode* m_pSceneNode = nullptr;
	uint8 m_postUpdateFunctionId = 0;
	uint16 m_processPreparePhaseFlags = 0;
	uint64 m_localDirtyFlags = 0;
	uint64 m_recursiveDirtyFlags = 0;
	uint16 m_postUpdateCommandFlags = 0;
	uint8 m_preTransformFlags = 0;
	bool m_isPostUpdateSuspended = false;
	T m_updateVariable;
	T m_defaultValue;
	SBuildingBlocks_FieldTransitionData<T> m_transitionData;
	SBuildingBlocks_FieldAnimationData<T> m_animationData;
	CTimeValue m_currentTime;
};

template <typename T>
class CBuildingBlocksFieldValueUpdater : public CBuildingBlocksFieldUpdaterBase<T>
{
public:
	CBuildingBlocksFieldValueUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		T initialValue)
		: CBuildingBlocksFieldUpdaterBase<T>(rSceneNode, rSettings, initialValue)
	{
	}

	void UpdateValue(T value);

protected:
	virtual void DoIncrementalUpdate(float progress) override;
	virtual void DoAnimationUpdate(float timelineProg, int originIndex, int targetIndex) override;
	virtual void ForceKeyframeUpdate(int keyframeIndex) override;
	virtual T GetTransformedValue(T value) const
	{
		return value;
	}
	virtual void DoUpdate(T value);
	virtual void InterpolateValue(
		T oldValue,
		T newValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) = 0;
};

template <typename T>
class CBuildingBlocksFieldReferenceUpdater : public CBuildingBlocksFieldUpdaterBase<T>
{
public:
	CBuildingBlocksFieldReferenceUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		const T& rInitialValue)
		: CBuildingBlocksFieldUpdaterBase<T>(rSceneNode, rSettings, rInitialValue)
	{
	}

	void UpdateValue(const T& rValue);

protected:
	virtual void DoIncrementalUpdate(float progress) override;
	virtual void DoAnimationUpdate(float timelineProg, int originIndex, int targetIndex) override;
	virtual void ForceKeyframeUpdate(int keyframeIndex) override;
	virtual T GetTransformedValue(const T& rValue) const
	{
		return rValue;
	}
	virtual void DoUpdate(const T& rValue);
	virtual void InterpolateValue(
		const T& rOldValue,
		const T& rNewValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) = 0;
};

template <typename T>
class CBuildingBlocksUninterpolatedFieldValueUpdater : public CBuildingBlocksFieldValueUpdater<T>
{
public:
	CBuildingBlocksUninterpolatedFieldValueUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		T initialValue)
		: CBuildingBlocksFieldValueUpdater<T>(rSceneNode, rSettings, initialValue)
	{
	}

protected:
	virtual void DoIncrementalUpdate(float progress) override
	{
		if (progress >= 1.0f)
		{
			this->DoUpdate(this->m_transitionData.m_newValue);
		}
	}

	virtual void InterpolateValue(
		T oldValue,
		T newValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) override;
};

template <typename T>
class CBuildingBlocksUninterpolatedFieldReferenceUpdater : public CBuildingBlocksFieldReferenceUpdater<T>
{
public:
	CBuildingBlocksUninterpolatedFieldReferenceUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		const T& rInitialValue)
		: CBuildingBlocksFieldReferenceUpdater<T>(rSceneNode, rSettings, rInitialValue)
	{
	}

protected:
	virtual void DoIncrementalUpdate(float progress) override
	{
		if (progress >= 1.0f)
		{
			this->DoUpdate(this->m_transitionData.m_newValue);
		}
	}

	virtual void InterpolateValue(
		const T& rOldValue,
		const T& rNewValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) override;
};

class CBuildingBlocksIntegerFieldUpdater : public CBuildingBlocksFieldValueUpdater<int64>
{
public:
	CBuildingBlocksIntegerFieldUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		int64 initialValue)
		: CBuildingBlocksFieldValueUpdater<int64>(rSceneNode, rSettings, initialValue)
	{
	}

protected:
	virtual bool RequiresPreTransform() const override;
	virtual int64 GetTransformedValue(int64 value) const override;
	virtual void InterpolateValue(
		int64 oldValue,
		int64 newValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) override;
};

class CBuildingBlocksNumberFieldUpdater : public CBuildingBlocksFieldValueUpdater<float>
{
public:
	CBuildingBlocksNumberFieldUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		float initialValue)
		: CBuildingBlocksFieldValueUpdater<float>(rSceneNode, rSettings, initialValue)
	{
	}

protected:
	virtual bool RequiresPreTransform() const override;
	virtual float GetTransformedValue(float value) const override;
	virtual void InterpolateValue(
		float oldValue,
		float newValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) override;
};

class CBuildingBlocksStringFieldUpdater : public CBuildingBlocksUninterpolatedFieldReferenceUpdater<CryStringT<char>>
{
public:
	CBuildingBlocksStringFieldUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		const CryStringT<char>& rInitialValue)
		: CBuildingBlocksUninterpolatedFieldReferenceUpdater<CryStringT<char>>(rSceneNode, rSettings, rInitialValue)
	{
	}

protected:
	virtual bool RequiresPreTransform() const override;
	virtual CryStringT<char> GetTransformedValue(const CryStringT<char>& rValue) const override;
};

class CBuildingBlocksColorFieldUpdater : public CBuildingBlocksFieldReferenceUpdater<ColorB>
{
public:
	CBuildingBlocksColorFieldUpdater(
		CBuildingBlocks_SceneNode& rSceneNode,
		const SStaticFieldUpdaterSettings& rSettings,
		const ColorB& rInitialValue)
		: CBuildingBlocksFieldReferenceUpdater<ColorB>(rSceneNode, rSettings, rInitialValue)
	{
	}

protected:
	virtual void InterpolateValue(
		const ColorB& rOldValue,
		const ColorB& rNewValue,
		float progress,
		const SBuildingBlocks_TimingFunctionBaseDef* pTimingFunction) override;
};

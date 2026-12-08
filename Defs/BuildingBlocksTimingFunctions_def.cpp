#include "StdAfx.h"
#include "Defs/BuildingBlocksTimingFunctions_def.inl"

#include <CryDataCore/IDataCore.h>
#include <cmath>

float SBuildingBlocks_TimingFunctionBaseDef::GetValue(float startValue, float endValue, float progress) const
{
	return startValue + (endValue - startValue) * progress;
}

float SBuildingBlocks_TimingFunctionPresetDef::GetValue(float startValue, float endValue, float progress) const
{
	return UIAnimation::DoEaseFunction<float>(m_preset, startValue, endValue, progress);
}

float SBuildingBlocks_TimingFunctionCurveRecordDef::GetValue(float startValue, float endValue, float progress) const
{
	const SBezierCurveRecord* pCurveRecord = m_curveRecord.GetRootStruct();
	if (pCurveRecord != nullptr)
	{
		const float curveValue = pCurveRecord->m_curve.GetY(progress);
		return startValue + curveValue * (endValue - startValue);
	}
	return endValue;
}

float SBuildingBlocks_TimingFunctionCustomCurveDef::GetValue(float startValue, float endValue, float progress) const
{
	const float curveValue = m_curve.GetY(progress);
	return startValue + curveValue * (endValue - startValue);
}

float SBuildingBlocks_TimingFunctionStepsDef::GetValue(float startValue, float endValue, float progress) const
{
	if (m_numSteps == 0)
	{
		return endValue;
	}

	const float stepSize = 1.0f / static_cast<float>(m_numSteps);
	const float rawSteps = progress / stepSize;
	const float roundedSteps = (static_cast<int>(m_jumpTerm) == 1) ? std::floor(rawSteps) : std::ceil(rawSteps);
	return startValue + (roundedSteps * stepSize) * (endValue - startValue);
}

DC_DECLARE_AUTO_REGISTER(BuildingBlocksTimingFunctions_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_TimingFunctionBase", SBuildingBlocks_TimingFunctionBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TimingFunctionPreset", SBuildingBlocks_TimingFunctionPresetDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TimingFunctionCurveRecord", SBuildingBlocks_TimingFunctionCurveRecordDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TimingFunctionCustomCurve", SBuildingBlocks_TimingFunctionCustomCurveDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TimingFunctionSteps", SBuildingBlocks_TimingFunctionStepsDef);
}

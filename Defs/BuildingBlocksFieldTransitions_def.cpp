#include "StdAfx.h"
#include "Defs/BuildingBlocksFieldTransitions_def.inl"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksTimingFunctions_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>

namespace
{
	template<size_t Count, typename EnumType>
	void AddTransitionToStyleDataArray(
		std::array<SBuildingBlocks_FieldStyleData, Count>& rFieldArray,
		EnumType field,
		const SBuildingBlocks_FieldTransitionBaseDef* pTransition,
		uint16 priority,
		const char* assertMessage)
	{
		if (static_cast<uint32>(field) >= static_cast<uint32>(Count))
		{
			cigHandleCodeAssertStaticMessage(assertMessage);
			return;
		}

		SBuildingBlocks_FieldStyleData& rStyleData = rFieldArray[field];
		if (rStyleData.m_pTransition == nullptr || priority >= rStyleData.m_transitionPriority)
		{
			rStyleData.m_pTransition = pTransition;
			rStyleData.m_transitionPriority = priority;
		}
	}
}

void SBuildingBlocks_FieldTransitionNumberDef::ApplyTransition(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_timingFunction.HasValue())
	{
		rSceneNode.AddNumberTransition(m_field, m_duration, m_delay + (cry_frand() * m_delayRandomRange), m_tscaleIndependent, &m_timingFunction.Get());
	}
}

void SBuildingBlocks_FieldTransitionNumberDef::InitializeTransition(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_timingFunction.HasValue())
	{
		rSceneNode.InitializeNumberTransition(m_field);
	}
}

void SBuildingBlocks_FieldTransitionNumberDef::AddToNumberFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 147>& rFieldArray, uint16 priority) const
{
	AddTransitionToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldTransitions_def.cpp:55;EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldTransitionColorDef::ApplyTransition(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_timingFunction.HasValue())
	{
		rSceneNode.AddColorTransition(m_field, m_duration, m_delay + (cry_frand() * m_delayRandomRange), m_tscaleIndependent, &m_timingFunction.Get());
	}
}

void SBuildingBlocks_FieldTransitionColorDef::InitializeTransition(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_timingFunction.HasValue())
	{
		rSceneNode.InitializeColorTransition(m_field);
	}
}

void SBuildingBlocks_FieldTransitionColorDef::AddToColorFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 27>& rFieldArray, uint16 priority) const
{
	AddTransitionToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldTransitions_def.cpp:85;EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
}

class BuildingBlocksFieldTransitions_def_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (!pSystem || !pSystem->GetIDataCore())
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_FieldTransitionBaseDef::Register("BuildingBlocks_FieldTransitionBase", pDC, false);
		SBuildingBlocks_FieldTransitionNumberDef::Register("BuildingBlocks_FieldTransitionNumber", pDC, false);
		SBuildingBlocks_FieldTransitionColorDef::Register("BuildingBlocks_FieldTransitionColor", pDC, false);
	}
};

static BuildingBlocksFieldTransitions_def_AutoRegister s__BuildingBlocksFieldTransitions_def_AutoRegister;

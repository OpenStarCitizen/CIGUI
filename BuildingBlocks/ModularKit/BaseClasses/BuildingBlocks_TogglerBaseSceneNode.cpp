#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/BaseClasses/BuildingBlocks_TogglerBaseSceneNode.h"

#include "CIGUICVars.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_TogglerBaseSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_TogglerBaseSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_TogglerBaseSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_TogglerBaseSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_TogglerBaseSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_TogglerBaseSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_TogglerBaseSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_TogglerBaseSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VariableInput0] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_TogglerBaseSceneNode, m_localVariableName),
				0,
				0,
				0,
				0,
				31,
				0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_TogglerBaseDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_TogglerBaseDef, m_variableName)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ActivationButtonAction::Enum>("toggleActivationEvent", offsetof(SBuildingBlocks_TogglerBaseDef, m_toggleActivationEvent)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_TogglerBase",
			&creator,
			defs,
			2u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_TogglerBaseDef));
	}
};

static _CBuildingBlocks_TogglerBaseSceneNode_AutoRegister s___CBuildingBlocks_TogglerBaseSceneNode_AutoRegister;

CBuildingBlocks_TogglerBaseSceneNode::CBuildingBlocks_TogglerBaseSceneNode(
	const SBuildingBlocks_TogglerBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
{
	m_localVariableName = m_rComponentDef->m_variableName.c_str();
}

void CBuildingBlocks_TogglerBaseSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 31)
	{
		UpdateToggleVariable();
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_TogglerBaseSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	UpdateToggleVariable();
}

void CBuildingBlocks_TogglerBaseSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	SetField(EBuildingBlocksBooleanField::Selected, rVariable.AsBoolean(), static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_TogglerBaseSceneNode::OnButtonDown(
	int buttonId,
	const Vec3_tpl<float>& cursorPos,
	IEntityPtr userPtr)
{
	if (static_cast<int>(m_rComponentDef->m_toggleActivationEvent) == 1)
	{
		ModifyToggleVariable(userPtr);
	}
}

void CBuildingBlocks_TogglerBaseSceneNode::OnButtonUp(
	int buttonId,
	const Vec3_tpl<float>& cursorPos,
	IEntityPtr userPtr)
{
	if (static_cast<int>(m_rComponentDef->m_toggleActivationEvent) == 0)
	{
		ModifyToggleVariable(userPtr);
	}
}

void CBuildingBlocks_TogglerBaseSceneNode::ModifyToggleVariable(IEntityPtr userPtr)
{
	if (m_variableURL.IsValid() && HasBoolFlag(1u) && GetIsLeftClicked())
	{
		IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService();
		if (pVariableService != nullptr)
		{
			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] TogglerBase : '%s' requested flip '%s'",
					m_rDef->m_name.c_str(),
					m_variableURL.GetDebugString());
			}

			if (const IBindingsVariable* const pVariable = pVariableService->FindVariable(m_variableURL))
			{
				pVariableService->RequestModifyVariable(m_variableURL, userPtr, !pVariable->AsBoolean());
			}
			else
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] TogglerBase : '%s' failed to find variable '%s'",
					m_rDef->m_name.c_str(),
					m_variableURL.GetDebugString());
			}
		}
	}
}

void CBuildingBlocks_TogglerBaseSceneNode::UpdateToggleVariable()
{
	AddAsListener(m_localVariableName, m_variableURL);
}

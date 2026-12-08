#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentLinearRangeSliderSceneNode.h"
#include "CIGUI.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "InputFocusManager.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryGame/IGame.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <vector>

SStaticFieldUpdaterSettings CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_LinearRangeSliderComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kIntegerFieldUpdaterSettings[static_cast<EBuildingBlocksIntegerField::Enum>(52)] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_LinearRangeSliderComponentSceneNode, m_localIncrementProportion),
				0,
				0,
				0,
				0,
				0,
				0);
		CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VariableInput0] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_LinearRangeSliderComponentSceneNode, m_localVariableName),
				0,
				0,
				0,
				0,
				19,
				0);
		CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LinearSliderMinValue] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_LinearRangeSliderComponentSceneNode, m_localMinValue),
				0,
				0,
				0,
				0,
				19,
				0);
		CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LinearSliderMaxValue] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_LinearRangeSliderComponentSceneNode, m_localMaxValue),
				0,
				0,
				0,
				0,
				19,
				0);
		CBuildingBlocks_LinearRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SliderStepSize] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_LinearRangeSliderComponentSceneNode, m_localStepSize),
				0,
				0,
				0,
				0,
				0,
				0);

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
		SBuildingBlocks_ComponentLinearRangeSliderDef::Register("BuildingBlocks_ComponentLinearRangeSlider", pDC, false);
	}
};

static _CBuildingBlocks_LinearRangeSliderComponentSceneNode_AutoRegister s___CBuildingBlocks_LinearRangeSliderComponentSceneNode_AutoRegister;

void SBuildingBlocks_ComponentLinearRangeSliderDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_ComponentLinearRangeSliderDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_variableName)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_AxisDirection::Enum>("direction", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_direction)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_ProgressMeterState::Enum>("meterState", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_meterState)),
		SDataCoreFieldDesc::Create<uint16>("incrementProportion", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_incrementProportion)),
		SDataCoreFieldDesc::Create<float>("minValue", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_minValue)),
		SDataCoreFieldDesc::Create<float>("maxValue", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_maxValue)),
		SDataCoreFieldDesc::Create<bool>("selectedOnHighlight", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_selectedOnHighlight)),
		SDataCoreFieldDesc::Create<float>("stepSize", offsetof(SBuildingBlocks_ComponentLinearRangeSliderDef, m_stepSize)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentLinearRangeSliderDef));
}

CBuildingBlocks_CanvasSceneNode* SBuildingBlocks_ComponentLinearRangeSliderDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LinearRangeSliderComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentLinearRangeSliderDef::DebugGUI_GetTypeName() const
{
	return "Component - Linear Slider";
}

const char* SBuildingBlocks_ComponentLinearRangeSliderDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentLinearRangeSlider";
}

const CStringHash SBuildingBlocks_ComponentLinearRangeSliderDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_ComponentLinearRangeSliderDef::Development_GetURLDescriptor(uint64 index) const
{
	if (index != 0)
	{
		return nullptr;
	}
	return m_variableName.c_str();
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 19)
	{
		UpdateSliderVariable();
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	SetupNodes();
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::SetupNodes()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodes;
	const STag mouseAreaProxyTag = gEnv->pTagDatabase->GetTagFromGUID("ab840bec-d3f0-4804-bf7b-c3b7dc39cf05");
	const STag handleTag = gEnv->pTagDatabase->GetTagFromGUID("dc5a063f-8d98-4e12-803d-9363adbfb7bd");

	GetTaggedNodes(mouseAreaProxyTag, nodes);
	if (nodes.empty())
	{
		m_pMouseAreaProxy = (m_pRootNode != nullptr) ? m_pRootNode : this;
	}
	else
	{
		m_pMouseAreaProxy = nodes.front();
		nodes.clear();
	}

	GetTaggedNodes(handleTag, nodes);
	if (!nodes.empty())
	{
		m_pHandleNode = nodes.front();
	}

	UpdateSliderVariable();
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	if (rStaticURL.GetID() != m_variableURL.GetID())
	{
		return;
	}

	const float incomingValue = rVariable.AsNumber();
	const float maxVal = GetField(EBuildingBlocksNumberField::LinearSliderMaxValue);
	const float minVal = GetField(EBuildingBlocksNumberField::LinearSliderMinValue);
	m_currentValue = std::clamp(incomingValue, minVal, maxVal);
	if (fabsf(m_currentValue - incomingValue) > FLT_EPSILON)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_variableURL, IEntityPtr(), m_currentValue);
		}
	}
	SetField(static_cast<EBuildingBlocksNumberField::Enum>(138), m_currentValue, static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_pMouseAreaProxy != nullptr
		&& HasBoolFlag(4u)
		&& m_pMouseAreaProxy->HasBoolFlag(4u)
		&& m_pMouseAreaProxy->HasBoolFlag(2u)
		&& m_variableURL.GetID() != 0xFFFFFFFF)
	{
		if (GetIsLeftClicked() || (m_pHandleNode != nullptr && m_pHandleNode->GetIsLeftClicked()))
		{
			SendVariableRequest(GetValueFromCursorPos(), userPtr);
		}
	}
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	m_handleOffset = GetHandleOffset();
	UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(75), true);
	if (m_handleOffset == 0.0f)
	{
		SendVariableRequest(GetValueFromCursorPos(), userPtr);
	}
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	OnButtonDown(buttonId, cursorPos, userPtr);
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	m_handleOffset = 0.0f;
	UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(75), false);
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnPreCullChildrenNodes();
	m_pMouseAreaProxy = nullptr;
	m_pHandleNode = nullptr;
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnUncullChildrenNodes();
	if (m_pMouseAreaProxy == nullptr && m_pHandleNode == nullptr)
	{
		SetupNodes();
	}
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, false);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_meterState);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, 1.0f);
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::UpdateSliderVariable()
{
	if (m_variableURL.GetID() != 0xFFFFFFFF)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RemoveVariableListener(m_variableURL, this, true);
		}
		m_variableURL = CBindingsURL();
	}

	const CryStringT<char>& variableName = GetField(EBuildingBlocksStringField::VariableInput0);
	AddAsListener(variableName, m_variableURL);
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::SendVariableRequest(float newValue, IEntityPtr userPtr)
{
	if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
	{
		pVariableService->RequestModifyVariable(m_variableURL, userPtr, newValue);
		RequestMovementStartAudio();
	}
}

float CBuildingBlocks_LinearRangeSliderComponentSceneNode::GetValueFromCursorPos() const
{
	if (m_pMouseAreaProxy == nullptr)
	{
		return 1.0f;
	}

	const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
	const float rawAxis = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical) ? (1.0f - normalizedPos.y) : normalizedPos.x;
	const float rawValue = rawAxis + m_handleOffset;
	const float maxVal = GetField(EBuildingBlocksNumberField::LinearSliderMaxValue);
	const float minVal = GetField(EBuildingBlocksNumberField::LinearSliderMinValue);
	float clampedValue = std::clamp(rawValue, minVal, maxVal);

	const float incrementProportion = static_cast<float>(GetField(static_cast<EBuildingBlocksIntegerField::Enum>(52)));
	if (incrementProportion > FLT_EPSILON)
	{
		const float increment = 1.0f / incrementProportion;
		if (increment > FLT_EPSILON)
		{
			clampedValue = std::max(0.0f, std::round(clampedValue / increment) * increment);
		}
	}

	return clampedValue;
}

float CBuildingBlocks_LinearRangeSliderComponentSceneNode::GetHandleOffset() const
{
	if (m_pHandleNode != nullptr && m_pMouseAreaProxy != nullptr && m_pHandleNode->HasBoolFlag(1u))
	{
		const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
		const Vec3_tpl<float> handleAnchor = m_pHandleNode->GetAnchor();
		if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
		{
			const float cursorValue = 1.0f - normalizedPos.y;
			const float handleValue = 1.0f - handleAnchor.y;
			return handleValue - cursorValue;
		}
		return handleAnchor.x - normalizedPos.x;
	}
	return 0.0f;
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnSetFocused(bool focused)
{
	if (m_isActivated != focused && m_rComponentDef->m_selectedOnHighlight)
	{
		Activate(focused);
	}
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::Activate(bool activate)
{
	m_isActivated = activate;
	g_pCIGUI->GetInputFocusManager()->SetDpadNavigationEnabled(!activate, GetName());
}

void CBuildingBlocks_LinearRangeSliderComponentSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (!HasBoolFlag(0x200u))
	{
		return;
	}

	if (actionId == EGameActions::ui_select)
	{
		if (m_isActivated)
		{
			Activate(false);
			m_pEnvironment->SetFocus(nullptr);
		}
		else
		{
			Activate(true);
		}
		return;
	}

	if (actionId == EGameActions::ui_back && m_isActivated)
	{
		Activate(false);
		return;
	}

	const int action = static_cast<int>(actionId);
	float delta = 0.0f;
	if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
	{
		if (action == 0x389 || action == 0x38A)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		if (action == 0x387)
		{
			delta = -GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else if (action == 0x388)
		{
			delta = GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else
		{
			return;
		}
	}
	else if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Horizontal)
	{
		if (action == 0x387 || action == 0x388)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		if (action == 0x389)
		{
			delta = -GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else if (action == 0x38A)
		{
			delta = GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else
		{
			return;
		}
	}
	else
	{
		if (action == 0x389)
		{
			delta = -GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else if (action == 0x38A)
		{
			delta = GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else
		{
			return;
		}
	}

	SendVariableRequest(m_currentValue + delta, gEnv->pGame->GetClientActor());
}

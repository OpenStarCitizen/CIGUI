#include "StdAfx.h"
#include "InputEventObjects/InputEventObjectBuildingBlocks.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUICVars.h"
#include "Instances/BuildingBlocksInstance.h"
#include <IInput.h>

CInputEventObjectBuildingBlocksSceneNode::CInputEventObjectBuildingBlocksSceneNode(CBuildingBlocks_SceneNode* rSceneNode)
	: m_timeKeyDown(-2.0)
	, m_timeLastInput(-1.0)
	, m_rSceneNode(rSceneNode)
{
}

bool CInputEventObjectBuildingBlocksSceneNode::GetIsActive() const
{
	return m_rSceneNode->HasBoolFlag(2u);
}

void CInputEventObjectBuildingBlocksSceneNode::SendInputEvent(const SInputEvent& inputEvent)
{
	IBuildingBlocksCanvasEnvironment* pEnvironment = m_rSceneNode->GetEnvironment();
	IEntityPtr userPtr = pEnvironment->GetUserPtr();
	if (!userPtr)
	{
		return;
	}

	switch (inputEvent.state)
	{
	case eIS_Pressed:
	{
		m_rSceneNode->KeyDown(inputEvent, userPtr);
		const CTimeValue serverTime(Bindings_GetServerTime());
		m_timeKeyDown = serverTime.GetSecondsAsDouble();
		break;
	}
	case eIS_Released:
	{
		m_rSceneNode->KeyUp(inputEvent, userPtr);
		m_timeKeyDown = 0.0;
		break;
	}
	case eIS_Down:
	{
		const CTimeValue serverTime(Bindings_GetServerTime());
		const double currentTime = serverTime.GetSecondsAsDouble();
		if (m_timeKeyDown > 0.0)
		{
			if ((currentTime - m_timeKeyDown) > static_cast<double>(g_pCIGUICVars->ui_textinput.inputRepeatDelay))
			{
				m_rSceneNode->KeyHeld(inputEvent, userPtr);
				m_timeKeyDown = -1.0;
				m_timeLastInput = currentTime;
			}
		}
		else if (m_timeKeyDown < 0.0)
		{
			if ((currentTime - m_timeLastInput) > static_cast<double>(1.0f / g_pCIGUICVars->ui_textinput.inputRepeatRate))
			{
				m_rSceneNode->KeyHeld(inputEvent, userPtr);
				m_timeLastInput = currentTime;
			}
		}
		break;
	}
	default:
	{
		if (inputEvent.state == eIS_Changed && (inputEvent.deviceDef == eIDT_Gamepad || inputEvent.deviceDef == eIDT_Joystick))
		{
			m_rSceneNode->AnalogChange(inputEvent, userPtr);
		}
		break;
	}
	}
}

void CInputEventObjectBuildingBlocksSceneNode::SendUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	m_rSceneNode->SendUIAction(actionId, activationMode, value);
}

void CInputEventObjectBuildingBlocksSceneNode::DisableFocus()
{
	m_rSceneNode->SetFocused(false);
}

void CInputEventObjectBuildingBlocksSceneNode::DebugGUI_FetchInfo(DebugGuiUser::SInputEventObject_Info& rResult) const
{
	rResult.m_type = "SceneNode";
	rResult.m_name = m_rSceneNode->GetName();
}

CInputEventObjectBuildingBlocksInstance::CInputEventObjectBuildingBlocksInstance(CBuildingBlocksInstance* rInstance)
	: m_rInstance(rInstance)
{
}

void CInputEventObjectBuildingBlocksInstance::SendUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	m_rInstance->SendUIAction(actionId, activationMode, value);
	CInputEventObjectBase::SendUIAction(actionId, activationMode, value);
}

void CInputEventObjectBuildingBlocksInstance::EnableFocusChain(bool enabled)
{
	m_rInstance->EnableFocusChain(enabled);
}

void CInputEventObjectBuildingBlocksInstance::DebugGUI_FetchInfo(DebugGuiUser::SInputEventObject_Info& rResult) const
{
	rResult.m_type = "Instance";
	DebugGuiUser::SBuildingBlocks_InstanceInfo info;
	static_cast<const IDebugGUI_BuildingBlocksInstance*>(m_rInstance)->DebugGUI_FetchInfo(info);
	rResult.m_name = info.m_pViewName;
}

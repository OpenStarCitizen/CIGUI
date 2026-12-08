#include "StdAfx.h"
#include "Defs/BuildingBlocksTrigger_def.inl"

#include "BindingsHelpers.h"
#include "EntityComponentUIBindingsSubsumption.h"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryDataCore/IDataCore.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksContextMenuEnvironment.h>
#include <ICIGUI/ICIGUI.h>
#include <cstring>

const char* SBuildingBlocks_TriggerBaseDef::GetTargetName() const
{
	return "<unknown>";
}

void SBuildingBlocks_TriggerBaseDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->CallTrigger(rTargetURL, userPtr, GetParameter(), 0);
	}
}

void SBuildingBlocks_TriggerModifyIntDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(rTargetURL, userPtr, m_value, true);
	}
}

void SBuildingBlocks_TriggerModifyNumberDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(rTargetURL, userPtr, m_value);
	}
}

void SBuildingBlocks_TriggerModifyBoolDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(rTargetURL, userPtr, m_value);
	}
}

void SBuildingBlocks_TriggerModifyStringDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(rTargetURL, userPtr, CryStringT<char>(m_value.c_str()));
	}
}

void SBuildingBlocks_TriggerDirectHyperLinkDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	CallImpl(m_link.c_str());
}

void SBuildingBlocks_TriggerBindingsHyperLinkDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		const CBindingsURL resolvedURL = Bindings_CreateRelativePathURL(rTargetURL, m_url.c_str());
		const IBindingsVariable* pVariable = pVariableService->FindVariable(resolvedURL);
		if (pVariable != nullptr)
		{
			CallImpl(pVariable->AsString().c_str());
		}
	}
}

void SBuildingBlocks_TriggerHyperLinkBaseDef::CallImpl(const char* charPath) const
{
	CryStringT<char> path(charPath);
	if (!path.empty())
	{
		if (path.Left(8u).compare("https://") != 0)
		{
			path.insert(0, "https://");
		}
		gEnv->pCIGUI->CallSystemFunction(CryStringT<char>("open"), path);
	}
}

void SBuildingBlocks_TriggerURLDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rTargetURL,
	IEntityPtr userPtr) const
{
	IBindingsVariableService* pVariableService = rEnvironment.GetVariableService();
	if (pVariableService != nullptr)
	{
		pVariableService->CallTrigger(rTargetURL, userPtr, "", 0);
	}
}

void SBuildingBlocks_TriggerNavigationDef::PostLoad()
{
	const char* pTypeSuffix = nullptr;
	switch (static_cast<int>(m_type))
	{
	case 0:
		pTypeSuffix = "Back";
		break;
	case 1:
		pTypeSuffix = "Close";
		break;
	default:
		pTypeSuffix = "UNDEFINED";
		break;
	}

	const size_t typeLength = std::strlen(pTypeSuffix);
	const size_t layerLength = m_layerName.length();
	m_triggerName.reserve(typeLength + layerLength + 1);
	m_triggerName = m_layerName.c_str();
	m_triggerName += ".";
	m_triggerName += pTypeSuffix;
}

void SBuildingBlocks_TriggerSubsumptionBroadcastDef::PostLoad()
{
	const char* pPrefix = SCEvtControl_BuildingBlocksTriggerSubsumptionBroadcastEvent::GetPrefix();
	const size_t prefixLength = std::strlen(pPrefix);
	const size_t nameLength = m_name.length();
	m_triggerName.reserve(prefixLength + nameLength + 1);
	m_triggerName = pPrefix;
	m_triggerName += ".";
	m_triggerName += m_name.c_str();
}

const char* SBuildingBlocks_TriggerSubsumptionCallbackDef::GetTargetName() const
{
	return SCEvtControl_BuildingBlocksTriggerSubsumptionCallback::GetURLName();
}

const char* SBuildingBlocks_TriggerSubsumptionCallbackDef::GetParameter() const
{
	return m_interactionName.c_str();
}

void SBuildingBlocks_TriggerCloseContextMenuDef::Call(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespace,
	IEntityPtr userPtr) const
{
	IBuildingBlocksContextMenuEnvironment* pContextMenuEnvironment = rEnvironment.GetContextMenuEnvironment();
	if (pContextMenuEnvironment != nullptr)
	{
		pContextMenuEnvironment->QueueCloseContextMenu();
	}
}

DC_DECLARE_AUTO_REGISTER(BuildingBlocksTrigger_def)
{
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerBase", SBuildingBlocks_TriggerBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerModifyBool", SBuildingBlocks_TriggerModifyBoolDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerModifyInt", SBuildingBlocks_TriggerModifyIntDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerModifyNumber", SBuildingBlocks_TriggerModifyNumberDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerModifyString", SBuildingBlocks_TriggerModifyStringDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerHyperLink", SBuildingBlocks_TriggerHyperLinkBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerBindingsHyperLink", SBuildingBlocks_TriggerBindingsHyperLinkDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerDirectHyperLink", SBuildingBlocks_TriggerDirectHyperLinkDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerURL", SBuildingBlocks_TriggerURLDef);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_TriggerNavigation", SBuildingBlocks_TriggerNavigationDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_TriggerSubsumptionBroadcast", SBuildingBlocks_TriggerSubsumptionBroadcastDef, true);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerSubsumptionCallback", SBuildingBlocks_TriggerSubsumptionCallbackDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TriggerCloseContextMenu", SBuildingBlocks_TriggerCloseContextMenuDef);
}

#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_DropTargetPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/CryString.h>
#include <CrySystem/ISystem.h>
#include <CryTags/ITagDatabase.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksLayoutPolicy.h>

CBuildingBlocks_DropTargetPolicy::CBuildingBlocks_DropTargetPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_pStampDef(nullptr)
	, m_dropTargetId(0xFFFFu)
	, m_active(false)
	, m_suspended(false)
{
}

CBuildingBlocks_DropTargetPolicy::CBuildingBlocks_DropTargetPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_DropTarget& rWidgetDef)
	: CBuildingBlocks_PolicyBase(rSceneNode, rEnvironment)
	, m_pStampDef(rWidgetDef.m_dragStamp.get())
	, m_dropTargetId(0xFFFFu)
	, m_active(false)
	, m_suspended(false)
{
	if (!rWidgetDef.m_idVariable.m_bindingName.empty())
	{
		CBindingsDynamicURL dynamicURL;
		m_dropTargetIdURL = m_rSceneNode.ProcessDynamicURL(CryStringT<char>(rWidgetDef.m_idVariable.m_bindingName.c_str()), dynamicURL);
		if (IBindingsVariableService* pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->AddVariableListener(dynamicURL, this);
		}
	}
}

void CBuildingBlocks_DropTargetPolicy::OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	if (rStaticURL == m_dropTargetIdURL)
	{
		m_dropTargetId = static_cast<uint16>(rVariable.AsInteger());
	}
}

uint16 CBuildingBlocks_DropTargetPolicy::GetDropTargetId() const
{
	return m_dropTargetId;
}

uint16 CBuildingBlocks_DropTargetPolicy::GetOrderIndex() const
{
	if (m_pStampDef != nullptr)
	{
		if (const IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode.GetLayoutPolicy())
		{
			return pLayoutPolicy->GetStampOrderIndex();
		}
	}
	return 0xFFFFu;
}

bool CBuildingBlocks_DropTargetPolicy::GetIsSuspended() const
{
	return m_suspended;
}

void CBuildingBlocks_DropTargetPolicy::Drag(const Vec3& cursorPos, const CBindingsURL& rNamespace)
{
	if (!m_suspended)
	{
		if (!m_active)
		{
			m_rSceneNode.AddTag(gEnv->pTagDatabase->GetTagFromGUID("812d6710-6d30-4d6f-a87b-562d900cfa1b"));
			m_active = true;
			if (m_pStampDef != nullptr)
			{
				if (IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode.GetLayoutPolicy())
				{
					pLayoutPolicy->CreateDragStamp(*m_pStampDef, rNamespace);
				}
			}
		}
		if (m_active && m_pStampDef != nullptr)
		{
			if (IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode.GetLayoutPolicy())
			{
				pLayoutPolicy->MoveDragStamp(cursorPos);
			}
		}
	}
}

void CBuildingBlocks_DropTargetPolicy::Undrag()
{
	if (m_active)
	{
		m_rSceneNode.RemoveTag(gEnv->pTagDatabase->GetTagFromGUID("812d6710-6d30-4d6f-a87b-562d900cfa1b"));
		m_active = false;
		if (m_pStampDef != nullptr)
		{
			if (IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode.GetLayoutPolicy())
			{
				pLayoutPolicy->RemoveDragStamp();
			}
		}
	}
}

void CBuildingBlocks_DropTargetPolicy::Suspend()
{
	m_suspended = true;
	if (m_active)
	{
		m_rSceneNode.RemoveTag(gEnv->pTagDatabase->GetTagFromGUID("812d6710-6d30-4d6f-a87b-562d900cfa1b"));
		m_active = false;
		if (m_pStampDef != nullptr)
		{
			if (IBuildingBlocksLayoutPolicy* pLayoutPolicy = m_rSceneNode.GetLayoutPolicy())
			{
				pLayoutPolicy->RemoveDragStamp();
			}
		}
	}
}

void CBuildingBlocks_DropTargetPolicy::Unsuspend()
{
	m_suspended = false;
}

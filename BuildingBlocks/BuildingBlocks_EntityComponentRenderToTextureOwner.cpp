#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_EntityComponentRenderToTextureOwner.h"

#include <Cry3DEngine/IMaterial.h>
#include <CryEntitySystem/IEntity.h>
#include <CryRenderer/IRenderNode.h>
#include <CryRenderer/IRenderToTexture.h>
#include <ICIGUI/IEntityComponentUIRenderToTexture.h>

CBuildingBlocks_EntityComponentRenderToTextureOwner::CBuildingBlocks_EntityComponentRenderToTextureOwner(
	const TComponentPtr<IEntityComponentUIRenderToTexture>& componentPtr,
	UIRenderToTextureTarget::Enum targetId)
	: CBuildingBlocks_RenderToTextureOwnerBase()
	, m_renderDestination(targetId)
	, m_componentPtr(componentPtr)
{
	if (IRenderToTextureObject* const pRTTO = m_componentPtr->GetRTTObject(static_cast<UIRenderToTextureTarget::Enum>(0)))
	{
		pRTTO->MT_Lock();
		m_initializedRenderType = pRTTO->MT_GetRenderType();
		pRTTO->MT_Unlock();
	}

	m_isGrabCameraGrabbableOutOfBounds = m_componentPtr->IsGrabCameraGrabbableOutOfBounds();
	m_grabRotationMode = m_componentPtr->GetGrabRotationMode();
}

void CBuildingBlocks_EntityComponentRenderToTextureOwner::AddRenderNode(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial,
	bool isLight)
{
	if (!m_componentPtr)
	{
		return;
	}

	IRenderToTextureObject::SOverrideParams overrideParams;
	if (overrideMaterial != nullptr)
	{
		overrideParams.pMaterial = overrideMaterial;
	}

	m_componentPtr->AddToIncludeList(rRenderNode, overrideParams);
	rRenderNode.SetRndFlags(rRenderNode.GetRndFlags() | 0x110u);

	if (isLight)
	{
		if (IRenderToTextureObject* const pRTTO = m_componentPtr->GetRTTObject(static_cast<UIRenderToTextureTarget::Enum>(0)))
		{
			pRTTO->MT_Lock();
			AddLight(pRTTO);
			pRTTO->MT_Unlock();
		}
	}
}

void CBuildingBlocks_EntityComponentRenderToTextureOwner::RemoveRenderNode(
	IRenderNode& rRenderNode,
	bool isLight)
{
	if (!m_componentPtr)
	{
		return;
	}

	m_componentPtr->RemoveFromIncludeList(rRenderNode);

	if (isLight)
	{
		if (IRenderToTextureObject* const pRTTO = m_componentPtr->GetRTTObject(static_cast<UIRenderToTextureTarget::Enum>(0)))
		{
			pRTTO->MT_Lock();
			RemoveLight(pRTTO);
			pRTTO->MT_Unlock();
		}
	}
}

void CBuildingBlocks_EntityComponentRenderToTextureOwner::UpdateMaterial(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial)
{
	if (!m_componentPtr)
	{
		return;
	}

	IRenderToTextureObject::SOverrideParams overrideParams;
	if (overrideMaterial != nullptr)
	{
		overrideParams.pMaterial = overrideMaterial;
	}

	m_componentPtr->UpdateIncludeList(rRenderNode, overrideParams);
}

CCamera* CBuildingBlocks_EntityComponentRenderToTextureOwner::GetRenderCamera() const
{
	if (!m_componentPtr)
	{
		return nullptr;
	}
	return &m_componentPtr->GetCamera();
}

float CBuildingBlocks_EntityComponentRenderToTextureOwner::GetRenderAspectRatio() const
{
	if (!m_componentPtr)
	{
		return 1.0f;
	}
	return m_componentPtr->GetHostAspectRatio(m_renderDestination);
}

IRenderToTextureObject::ERenderType CBuildingBlocks_EntityComponentRenderToTextureOwner::GetRenderType() const
{
	if (!m_componentPtr)
	{
		return m_initializedRenderType;
	}

	IRenderToTextureObject* const pRTTO = m_componentPtr->GetRTTObject(static_cast<UIRenderToTextureTarget::Enum>(0));
	if (pRTTO == nullptr)
	{
		return m_initializedRenderType;
	}

	pRTTO->MT_Lock();
	const IRenderToTextureObject::ERenderType renderType = pRTTO->MT_GetRenderType();
	pRTTO->MT_Unlock();
	return renderType;
}

IPickableObject* CBuildingBlocks_EntityComponentRenderToTextureOwner::QueryOrCreatePickableObject()
{
	if (!m_componentPtr)
	{
		return nullptr;
	}
	return m_componentPtr->GetRenderToTextureOwnerPickableObject();
}

const IRenderToTextureObject* CBuildingBlocks_EntityComponentRenderToTextureOwner::GetRenderToTextureObject() const
{
	if (!m_componentPtr)
	{
		return nullptr;
	}
	return m_componentPtr->GetRTTObject(static_cast<UIRenderToTextureTarget::Enum>(0));
}

const char* CBuildingBlocks_EntityComponentRenderToTextureOwner::DebugGUI_GetRTTOName() const
{
	if (!m_componentPtr)
	{
		return "<none>";
	}
	if (const IEntity* const pEntity = m_componentPtr->GetEntity())
	{
		return pEntity->GetName();
	}
	return "<none>";
}

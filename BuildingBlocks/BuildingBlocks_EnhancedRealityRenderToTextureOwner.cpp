#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_EnhancedRealityRenderToTextureOwner.h"

#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryRenderer/IRenderNode.h>
#include <CryRenderer/IRenderToTexture.h>
#include <ICIGUI/IEntityComponentUIRenderToTexture.h>

CBuildingBlocks_EnhancedRealityRenderToTextureOwner::CBuildingBlocks_EnhancedRealityRenderToTextureOwner(
	const TComponentPtr<IEntityComponentUIRenderToTexture>& componentPtr)
	: CBuildingBlocks_AugmentedRealityRenderToTextureOwner()
	, m_componentPtr(componentPtr)
{
}

void CBuildingBlocks_EnhancedRealityRenderToTextureOwner::AddRenderNode(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial,
	bool isLight)
{
	if (m_componentPtr)
	{
		m_componentPtr->EnhancedReality_AddToList(rRenderNode, overrideMaterial, isLight);
	}
}

void CBuildingBlocks_EnhancedRealityRenderToTextureOwner::RemoveRenderNode(
	IRenderNode& rRenderNode,
	bool isLight)
{
	if (m_componentPtr)
	{
		m_componentPtr->EnhancedReality_RemoveFromList(rRenderNode, isLight);
	}
}

const IRenderToTextureObject* CBuildingBlocks_EnhancedRealityRenderToTextureOwner::GetRenderToTextureObject() const
{
	if (!m_componentPtr || !m_componentPtr->EnhancedReality_IsEnabled())
	{
		return nullptr;
	}
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	return pARRTTO.get();
}

const char* CBuildingBlocks_EnhancedRealityRenderToTextureOwner::DebugGUI_GetRTTOName() const
{
	return "EnhancedReality";
}

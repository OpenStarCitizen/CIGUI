#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_AugmentedRealityRenderToTextureOwner.h"

#include "CIGUI.h"
#include "InputFocusManager.h"
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/IMaterial.h>
#include <CryRenderer/IRenderNode.h>
#include <CryRenderer/IRenderToTexture.h>
#include <ICIGUI/ICIGUI.h>

CBuildingBlocks_AugmentedRealityRenderToTextureOwner CBuildingBlocks_AugmentedRealityRenderToTextureOwner::s_instance;

void CBuildingBlocks_AugmentedRealityRenderToTextureOwner::AddRenderNode(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial,
	bool isLight)
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO != nullptr)
	{
		IRenderToTextureObject::SOverrideParams overrideParams;
		if (overrideMaterial != nullptr)
		{
			overrideParams.pMaterial = overrideMaterial;
		}
		pARRTTO->MT_AddToIncludeList(&rRenderNode, &overrideParams);
		rRenderNode.SetRndFlags(rRenderNode.GetRndFlags() | 0x110u);
		if (isLight)
		{
			CryAutoLock<CIGCriticalSection> lock(m_lock);
			AddLight(pARRTTO.get());
		}
	}
}

void CBuildingBlocks_AugmentedRealityRenderToTextureOwner::RemoveRenderNode(
	IRenderNode& rRenderNode,
	bool isLight)
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO != nullptr)
	{
		pARRTTO->MT_RemoveFromIncludeList(&rRenderNode, nullptr);
		if (isLight)
		{
			CryAutoLock<CIGCriticalSection> lock(m_lock);
			RemoveLight(pARRTTO.get());
		}
	}
}

void CBuildingBlocks_AugmentedRealityRenderToTextureOwner::UpdateMaterial(
	IRenderNode& rRenderNode,
	const _smart_ptr<IMaterial>& overrideMaterial)
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO != nullptr)
	{
		IRenderToTextureObject::SOverrideParams overrideParams;
		if (overrideMaterial != nullptr)
		{
			overrideParams.pMaterial = overrideMaterial;
		}
		pARRTTO->MT_AddToIncludeList(&rRenderNode, &overrideParams);
	}
}

CCamera* CBuildingBlocks_AugmentedRealityRenderToTextureOwner::GetRenderCamera() const
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO == nullptr)
	{
		return nullptr;
	}
	return pARRTTO->MT_GetCamera();
}

float CBuildingBlocks_AugmentedRealityRenderToTextureOwner::GetRenderAspectRatio() const
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO != nullptr)
	{
		return pARRTTO->MT_GetCameraAspectRatio();
	}
	return 1.0f;
}

IPickableObject* CBuildingBlocks_AugmentedRealityRenderToTextureOwner::QueryOrCreatePickableObject()
{
	return gEnv->pCIGUI->GetInputFocusManager()->GetRootPickableObject();
}

const IRenderToTextureObject* CBuildingBlocks_AugmentedRealityRenderToTextureOwner::GetRenderToTextureObject() const
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	return pARRTTO.get();
}

bool CBuildingBlocks_AugmentedRealityRenderToTextureOwner::GetPickableIsActive() const
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO == nullptr)
	{
		return false;
	}
	return (pARRTTO->MT_GetFlags() & 4) != 0;
}

const CCamera* CBuildingBlocks_AugmentedRealityRenderToTextureOwner::GetPickableCamera() const
{
	return GetRenderCamera();
}

float CBuildingBlocks_AugmentedRealityRenderToTextureOwner::GetPickableAspectRatio() const
{
	return GetRenderAspectRatio();
}

const char* CBuildingBlocks_AugmentedRealityRenderToTextureOwner::DebugGUI_GetRTTOName() const
{
	const _smart_ptr<IRenderToTextureObject> pARRTTO = gEnv->p3DEngine->GetUIAugmentedRealityRTT();
	if (pARRTTO == nullptr)
	{
		return "<none>";
	}
	return pARRTTO->MT_GetName();
}

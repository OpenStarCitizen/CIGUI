#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"

#include <CryCore/Assert/CigAssert.h>

void CBuildingBlocks_RenderToTextureOwnerBase::AddLight(IRenderToTextureObject* pRTTO)
{
	IRenderToTextureObject::ERenderType renderType = m_initializedRenderType;
	const int newCount = m_numberOfActiveLights + 1;
	m_numberOfActiveLights = newCount;

	if (m_initializedRenderType == static_cast<IRenderToTextureObject::ERenderType>(0))
	{
		renderType = IRenderToTextureObject::eTiledForward;
	}

	const IRenderToTextureObject::ERenderType targetType = (newCount == 0) ? m_initializedRenderType : renderType;
	pRTTO->MT_UpdateRenderType(targetType);
}

void CBuildingBlocks_RenderToTextureOwnerBase::RemoveLight(IRenderToTextureObject* pRTTO)
{
	if (--m_numberOfActiveLights < 0)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_numberOfActiveLights >= 0;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.cpp:32;[BuildingBlocks] %s : Number of active lights is below zero",
			"CBuildingBlocks_RenderToTextureOwnerBase::RemoveLight");
	}

	if (m_numberOfActiveLights == 0)
	{
		pRTTO->MT_UpdateRenderType(m_initializedRenderType);
	}
}

const char* CBuildingBlocks_RenderToTextureOwnerBase::DebugGUI_GetRTTOName() const
{
	return "<none>";
}

#pragma once

#include <CryRenderer/IRenderToTexture.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>

class CBuildingBlocks_RenderToTextureOwnerBase : public IBuildingBlocksRenderToTextureOwner
{
public:
	CBuildingBlocks_RenderToTextureOwnerBase() = default;
	virtual ~CBuildingBlocks_RenderToTextureOwnerBase() override = default;

	virtual bool IsHolographic() const override
	{
		return false;
	}

	virtual bool InheritHostTransform() const override
	{
		return false;
	}

	virtual void AddLight(IRenderToTextureObject* pRTTO) override;
	virtual void RemoveLight(IRenderToTextureObject* pRTTO) override;
	virtual const char* DebugGUI_GetRTTOName() const override;

protected:
	IRenderToTextureObject::ERenderType m_initializedRenderType = static_cast<IRenderToTextureObject::ERenderType>(0);
	int m_numberOfActiveLights = 0;
};

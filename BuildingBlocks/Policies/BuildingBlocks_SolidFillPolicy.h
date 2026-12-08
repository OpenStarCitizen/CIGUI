#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

struct SBuildingBlocks_Background;

class CBuildingBlocks_SolidFillPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_SolidFillPolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_SolidFillPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_Background& rBackground);
	virtual ~CBuildingBlocks_SolidFillPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 0x464C4F53u;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual const Color_tpl<uint8>& GetColorField(EBuildingBlocksColorField::Enum field) const override;

private:
	const Color_tpl<uint8> m_topLeftColor;
	const Color_tpl<uint8> m_topRightColor;
	const Color_tpl<uint8> m_bottomLeftColor;
	const Color_tpl<uint8> m_bottomRightColor;
	const Color_tpl<uint8> m_color;
};

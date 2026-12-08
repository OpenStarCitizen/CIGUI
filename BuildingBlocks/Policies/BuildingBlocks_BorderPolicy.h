#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Geo.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_Border;

class CBuildingBlocks_BorderPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_BorderPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_Border& rDef);
	virtual ~CBuildingBlocks_BorderPolicy() override = default;

	void ValidateBorders();
	Vec4 GetBorderWidths() const;
	Vec4 GetLocalBorderWidths() const;
	const SBuildingBlocks_CalculatedBorderData& GetCalculatedBorderData() const;

	virtual uint32 GetType() const override
	{
		return 1380209218u;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
	virtual const ColorB& GetColorField(EBuildingBlocksColorField::Enum field) const override;

private:
	SBuildingBlocks_CalculatedBorderData m_data;
	ColorB m_topColor;
	ColorB m_rightColor;
	ColorB m_bottomColor;
	ColorB m_leftColor;
};

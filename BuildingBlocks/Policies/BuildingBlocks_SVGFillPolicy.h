#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>

class CBuildingBlocks_CustomShapeSceneNode;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

class CBuildingBlocks_SvgFillPolicy : public CBuildingBlocks_PolicyBase
{
public:
	CBuildingBlocks_SvgFillPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment);
	virtual ~CBuildingBlocks_SvgFillPolicy() override = default;

	virtual uint32 GetType() const override { return 1196839747u; }

	void SetCustomShapeNode(const CBuildingBlocks_CustomShapeSceneNode* pCustomShapeNode);

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override;
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override;
	virtual const CryStringT<char>& GetStringField(EBuildingBlocksStringField::Enum field) const override;
	virtual const Color_tpl<uint8>& GetColorField(EBuildingBlocksColorField::Enum field) const override;

private:
	const CryStringT<char> m_svgPath;
	const Color_tpl<uint8> m_color;
	const CBuildingBlocks_CustomShapeSceneNode* m_pCustomShapeNode;
};

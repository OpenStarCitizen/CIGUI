#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryLocalization/ILocalizationManager.h>

class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct IBuildingBlocksPolicyBase
{
	virtual ~IBuildingBlocksPolicyBase() = default;
	virtual bool PrepareUpdate() = 0;
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const = 0;
	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const = 0;
	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const = 0;
	virtual const CryStringT<char>& GetStringField(EBuildingBlocksStringField::Enum field) const = 0;
	virtual const CLocString& GetLocalizationField(EBuildingBlocksLocalizationField::Enum field) const = 0;
	virtual const Color_tpl<uint8>& GetColorField(EBuildingBlocksColorField::Enum field) const = 0;
	virtual void UpdateEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment) = 0;
	virtual uint32 GetType() const = 0;
};

class CBuildingBlocks_PolicyBase : public IBuildingBlocksPolicyBase
{
public:
	CBuildingBlocks_PolicyBase(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment)
		: m_pEnvironment(&rEnvironment)
		, m_rSceneNode(rSceneNode)
	{
	}

	virtual ~CBuildingBlocks_PolicyBase() override = default;

	virtual bool PrepareUpdate() override
	{
		return false;
	}

	virtual const CryStringT<char>& GetStringField(EBuildingBlocksStringField::Enum field) const override;
	virtual const CLocString& GetLocalizationField(EBuildingBlocksLocalizationField::Enum field) const override;
	virtual const Color_tpl<uint8>& GetColorField(EBuildingBlocksColorField::Enum field) const override;
	virtual void UpdateEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment) override;

	virtual uint32 GetType() const override
	{
		return 0x4C4F5042u;
	}

	CBuildingBlocks_SceneNode& GetSceneNode() const
	{
		return m_rSceneNode;
	}

protected:
	virtual bool GetBooleanField(EBuildingBlocksBooleanField::Enum field) const override
	{
		return false;
	}

	virtual int64 GetIntegerField(EBuildingBlocksIntegerField::Enum field) const override
	{
		return 0;
	}

	virtual float GetNumberField(EBuildingBlocksNumberField::Enum field) const override
	{
		return 0.0f;
	}

	IBuildingBlocksCanvasEnvironment* m_pEnvironment;
	CBuildingBlocks_SceneNode& m_rSceneNode;
};

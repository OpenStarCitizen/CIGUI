#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"

#include <Bindings/BindingsHelpers.h>

const CryStringT<char>& CBuildingBlocks_PolicyBase::GetStringField(EBuildingBlocksStringField::Enum field) const
{
	return Bindings_GetInvalidString();
}

const CLocString& CBuildingBlocks_PolicyBase::GetLocalizationField(EBuildingBlocksLocalizationField::Enum field) const
{
	return Bindings_GetInvalidLocalization();
}

const Color_tpl<uint8>& CBuildingBlocks_PolicyBase::GetColorField(EBuildingBlocksColorField::Enum field) const
{
	return Bindings_GetInvalidColor();
}

void CBuildingBlocks_PolicyBase::UpdateEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment)
{
	if (&rEnvironment != m_pEnvironment)
	{
		m_pEnvironment = &rEnvironment;
	}
}

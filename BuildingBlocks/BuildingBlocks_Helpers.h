#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryMath/Cry_Color.h>
#include <CryString/CryFixedString.h>
#include <cmath>

struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_ColorBaseDef;

float BuildingBlocks_WrapDegrees(float degrees);
void SetRGBFromHexString(ColorF& rColor, const char* hexCode);
ColorB BuildingBlocks_GammaToLinear(const ColorB& rColor);

inline float BuildingBlocks_SRGBChannelToLinear(float channel)
{
	if (channel > 0.04045f)
	{
		return std::pow((channel + 0.055f) / 1.055f, 2.4f);
	}
	return channel / 12.92f;
}

inline ColorF BuildingBlocks_GammaToLinear(const ColorF& rColor)
{
	return ColorF(
		BuildingBlocks_SRGBChannelToLinear(rColor.r),
		BuildingBlocks_SRGBChannelToLinear(rColor.g),
		BuildingBlocks_SRGBChannelToLinear(rColor.b),
		rColor.a);
}

void Clamp1To1(float& w, float& h);
void OverflowToProportions(float& w1, float& w2, float total);

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksBooleanField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksStringField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksLocalizationField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksColorField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksVectorField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksRotationField::Enum field);
uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksTransformField::Enum field);

const char* BuildingBlocks_GetNameFromSequentialField(uint16 field);

ColorB BuildingBlocks_GetColorFromDef(
	const DataCoreOptional<SBuildingBlocks_ColorBaseDef>& rColDef,
	const IBuildingBlocksCanvasEnvironment& rEnvironment);

namespace BuildingBlocksImageHelper
{
	CryStackStringT<char, 512> MakeValidImagePath(const char* szPath);
}

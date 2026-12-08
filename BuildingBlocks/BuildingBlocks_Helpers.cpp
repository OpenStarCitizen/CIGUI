#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/File/ICryPak.h>
#include <CrySystem/ISystem.h>
#include <CryString/CryPath.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>

float BuildingBlocks_WrapDegrees(float degrees)
{
	const float wrapped = std::fmod(degrees, 360.0f);
	if (degrees < 0.0f)
	{
		return wrapped + 360.0f;
	}
	return wrapped;
}

void SetRGBFromHexString(ColorF& rColor, const char* hexCode)
{
	if (hexCode == nullptr || hexCode[0] != '#')
	{
		return;
	}

	const size_t len = strlen(hexCode);
	if (len != 7 && len != 4)
	{
		return;
	}

	const uint32 rgb = static_cast<uint32>(strtoul(hexCode + 1, nullptr, 16));
	if (len == 7)
	{
		rColor.r = static_cast<float>((rgb >> 16) & 0xFFu) / 255.0f;
		rColor.g = static_cast<float>((rgb >> 8) & 0xFFu) / 255.0f;
		rColor.b = static_cast<float>(rgb & 0xFFu) / 255.0f;
	}
	else
	{
		const uint32 rNibble = (rgb >> 8) & 0xFu;
		const uint32 gNibble = (rgb >> 4) & 0xFu;
		const uint32 bNibble = rgb & 0xFu;
		rColor.r = static_cast<float>((rNibble << 4) | rNibble) / 255.0f;
		rColor.g = static_cast<float>((gNibble << 4) | gNibble) / 255.0f;
		rColor.b = static_cast<float>((bNibble << 4) | bNibble) / 255.0f;
	}
}

ColorB BuildingBlocks_GammaToLinear(const ColorB& rColor)
{
	std::array<uint8, 3> components = { rColor.r, rColor.g, rColor.b };
	for (uint8& rComponent : components)
	{
		const double normalized = static_cast<double>(rComponent) * (1.0 / 255.0);
		double linear = 0.0;
		if (normalized > 0.04045)
		{
			linear = std::pow((normalized + 0.055) / 1.055, 2.4);
		}
		else
		{
			linear = normalized / 12.92;
		}
		const float scaled = static_cast<float>(linear) * 255.0f;
		rComponent = (scaled >= 255.0f) ? 255u : static_cast<uint8>(scaled);
	}
	return ColorB(components[0], components[1], components[2], rColor.a);
}

void Clamp1To1(float& w, float& h)
{
	if (w > h)
	{
		w = h;
	}
	else if (h > w)
	{
		h = w;
	}
}

void OverflowToProportions(float& w1, float& w2, float total)
{
	const float sum = w1 + w2;
	if (sum > total && sum > FLT_EPSILON)
	{
		w1 = (w1 / sum) * total;
		w2 = (w2 / sum) * total;
	}
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksBooleanField::Enum field)
{
	return static_cast<uint16>(field);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::Enum field)
{
	return static_cast<uint16>(field + 84);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::Enum field)
{
	return static_cast<uint16>(field + 150);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksStringField::Enum field)
{
	return static_cast<uint16>(field + 297);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksLocalizationField::Enum field)
{
	return static_cast<uint16>(field + 354);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksColorField::Enum field)
{
	return static_cast<uint16>(field + 366);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksVectorField::Enum field)
{
	return static_cast<uint16>(field + 374);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksRotationField::Enum field)
{
	return static_cast<uint16>(field + 376);
}

uint16 BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksTransformField::Enum field)
{
	return static_cast<uint16>(field + 378);
}

const char* BuildingBlocks_GetNameFromSequentialField(uint16 field)
{
	if (field < 84u)
	{
		return EBuildingBlocksBooleanField::FromEnum(static_cast<EBuildingBlocksBooleanField::Enum>(field), "UNDEFINED");
	}
	if (field < 150u)
	{
		return EBuildingBlocksIntegerField::FromEnum(static_cast<EBuildingBlocksIntegerField::Enum>(field - 84u), "UNDEFINED");
	}
	if (field < 297u)
	{
		return EBuildingBlocksNumberField::FromEnum(static_cast<EBuildingBlocksNumberField::Enum>(field - 150u), "UNDEFINED");
	}
	if (field < 354u)
	{
		return EBuildingBlocksStringField::FromEnum(static_cast<EBuildingBlocksStringField::Enum>(field - 297u), "UNDEFINED");
	}
	if (field < 366u)
	{
		return EBuildingBlocksLocalizationField::FromEnum(static_cast<EBuildingBlocksLocalizationField::Enum>(field - 354u), "UNDEFINED");
	}
	if (field < 374u)
	{
		return EBuildingBlocksColorField::FromEnum(static_cast<EBuildingBlocksColorField::Enum>(field - 366u), "UNDEFINED");
	}
	if (field < 376u)
	{
		switch (field)
		{
		case 374u:
			return "Position";
		case 375u:
			return "PositionOffset";
		default:
			return "UNDEFINED";
		}
	}
	if (field < 378u)
	{
		if (field == 376u)
		{
			return "Orientation";
		}
		if (field == 377u)
		{
			return "OrientationOffset";
		}
		return "UNDEFINED";
	}

	if (field == 378u)
	{
		return "PositionOrientation";
	}
	if (field == 379u)
	{
		return "PositionOrientationOffset";
	}
	return "UNDEFINED";
}

ColorB BuildingBlocks_GetColorFromDef(
	const DataCoreOptional<SBuildingBlocks_ColorBaseDef>& rColDef,
	const IBuildingBlocksCanvasEnvironment& rEnvironment)
{
	if (const SBuildingBlocks_ColorBaseDef* const pColorDef = rColDef.get())
	{
		return pColorDef->AsSolidColor(rEnvironment, 0);
	}
	return ColorB(255u, 255u, 255u, 255u);
}

namespace BuildingBlocksImageHelper
{
	CryStackStringT<char, 512> MakeValidImagePath(const char* szPath)
	{
		CryStackStringT<char, 512> outPath;
		if (szPath == nullptr || szPath[0] == '\0')
		{
			return outPath;
		}

		const char* szTrimmedPath = szPath;
		if (strncmp(szPath, "img://", 6) == 0)
		{
			szTrimmedPath = szPath + 6;
			if (gEnv->pCryPak->IsFileExist(szTrimmedPath))
			{
				return CryStackStringT<char, 512>(szPath);
			}
		}

		CryStackStringT<char, 512> validPath(szTrimmedPath);
		PathUtil::ToUnixPath(validPath);
		if (validPath[0] != '/')
		{
			CryStackStringT<char, 512> prefixedPath;
			prefixedPath.reserve(validPath.length() + 1);
			prefixedPath.append("/");
			prefixedPath.append(validPath.c_str());
			validPath = prefixedPath;
		}

		const char* const szExt = PathUtil::GetExt(validPath.c_str());
		if (szExt == nullptr)
		{
			return outPath;
		}

		CryStackStringT<char, 512> fileExt(szExt);
		if (fileExt.empty())
		{
			return outPath;
		}

		for (size_t i = 0; i < fileExt.length(); ++i)
		{
			const char ch = fileExt[i];
			if (ch >= 'A' && ch <= 'Z')
			{
				fileExt[i] = static_cast<char>(ch + ('a' - 'A'));
			}
		}

		bool prependImgPrefix = false;
		if (strcmp(fileExt.c_str(), "tif") == 0)
		{
			PathUtil::RemoveExtension(validPath);
			validPath.append(".");
			validPath.append("dds");
			prependImgPrefix = true;
		}
		else if (strcmp(fileExt.c_str(), "dds") == 0 || strcmp(fileExt.c_str(), "png") == 0)
		{
			prependImgPrefix = true;
		}
		else if (strcmp(fileExt.c_str(), "gfx") != 0 && strcmp(fileExt.c_str(), "swf") != 0)
		{
			return outPath;
		}

		CryStackStringT<char, 512> nonRootFileChecker(validPath);
		if (!nonRootFileChecker.empty() && nonRootFileChecker[0] == '/')
		{
			nonRootFileChecker.erase(0, 1);
		}

		const bool exists = gEnv->pCryPak->IsFileExist(nonRootFileChecker.c_str())
			|| ((strcmp(fileExt.c_str(), "dds") == 0 || strcmp(fileExt.c_str(), "tif") == 0)
				&& (PathUtil::RemoveExtension(nonRootFileChecker),
					nonRootFileChecker.append("."),
					nonRootFileChecker.append("tif"),
					gEnv->pCryPak->IsFileExist(nonRootFileChecker.c_str())));

		if (exists)
		{
			if (prependImgPrefix)
			{
				validPath.insert(0, "img:/");
			}
			outPath = validPath;
			return outPath;
		}

		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] MakeValidImagePath : Invalid image path (%s)",
			validPath.c_str());
		return CryStackStringT<char, 512>();
	}
}

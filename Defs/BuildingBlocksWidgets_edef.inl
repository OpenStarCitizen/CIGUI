#pragma once

#include <cstring>

namespace EBuildingBlocks_ColorStyle
{
enum Enum : int
{
	Base = 0,
	Positive = 1,
	Moderate = 2,
	Critical = 3,
	Accent1 = 4,
	Accent2 = 5,
	Bright = 6,
	Selected = 7,
	Disabled = 8,
	Background = 9,
	ContactNeutral = 10,
	ContactParty = 11,
	ContactPositiveRep = 12,
	ContactNegativeRep = 13,
	ContactAgressive = 14,
	ContactUnknown = 15,
	MissionObjectives = 16
};

inline Enum FromString(const char* szValue, Enum defaultValue)
{
	if (_stricmp(szValue, "Base") == 0)
	{
		return Base;
	}
	if (_stricmp(szValue, "Positive") == 0)
	{
		return Positive;
	}
	if (_stricmp(szValue, "Moderate") == 0)
	{
		return Moderate;
	}
	if (_stricmp(szValue, "Critical") == 0)
	{
		return Critical;
	}
	if (_stricmp(szValue, "Accent1") == 0)
	{
		return Accent1;
	}
	if (_stricmp(szValue, "Accent2") == 0)
	{
		return Accent2;
	}
	if (_stricmp(szValue, "Bright") == 0)
	{
		return Bright;
	}
	if (_stricmp(szValue, "Selected") == 0)
	{
		return Selected;
	}
	if (_stricmp(szValue, "Disabled") == 0)
	{
		return Disabled;
	}
	if (_stricmp(szValue, "Background") == 0)
	{
		return Background;
	}
	if (_stricmp(szValue, "ContactNeutral") == 0)
	{
		return ContactNeutral;
	}
	if (_stricmp(szValue, "ContactParty") == 0)
	{
		return ContactParty;
	}
	if (_stricmp(szValue, "ContactPositiveRep") == 0)
	{
		return ContactPositiveRep;
	}
	if (_stricmp(szValue, "ContactNegativeRep") == 0)
	{
		return ContactNegativeRep;
	}
	if (_stricmp(szValue, "ContactAgressive") == 0)
	{
		return ContactAgressive;
	}
	if (_stricmp(szValue, "ContactUnknown") == 0)
	{
		return ContactUnknown;
	}
	if (_stricmp(szValue, "MissionObjectives") == 0)
	{
		return MissionObjectives;
	}
	return defaultValue;
}
}

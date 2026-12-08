#pragma once

namespace EBuildingBlocksComponentParameter
{
	enum Enum : int
	{
		ParamInput0 = 0,
		ParamInput1 = 1,
		ParamInput2 = 2,
		ParamInput3 = 3,
		ParamInput4 = 4,
		ParamInput5 = 5,
		ParamInput6 = 6,
		ParamInput7 = 7,
		ParamInput8 = 8,
		UNDEFINED = 9,
		COUNT = 9
	};

	inline const char* FromEnum(int value, const char* defaultValue = "")
	{
		switch (value)
		{
		case 0:
			return "ParamInput0";
		case 1:
			return "ParamInput1";
		case 2:
			return "ParamInput2";
		case 3:
			return "ParamInput3";
		case 4:
			return "ParamInput4";
		case 5:
			return "ParamInput5";
		case 6:
			return "ParamInput6";
		case 7:
			return "ParamInput7";
		case 8:
			return "ParamInput8";
		default:
			return defaultValue;
		}
	}
}

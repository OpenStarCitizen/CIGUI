#pragma once

#include <CryMath/Cry_Geo.h>

struct SBuildingBlocks_PaintClippingData
{
	Vec3_tpl<float> offset;
	Vec3_tpl<float> clipOffset;
	Vec4_tpl<float> clipRect;
	bool tlClipped;
	bool trClipped;
	bool blClipped;
	bool brClipped;
};

#pragma once

#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryMath/Cry_Geo.h>
#include <memory>
#include <vector>

struct SBuildingBlocks_PaintClippingData;
struct SPrimitiveDrawEnvironment;
struct SVF_SLUG;
template <typename T> class TempAllocator;

namespace DebugGuiUser
{
	struct SPaint_Info;
}

namespace EBuildingBlocks_PaintObjectType
{
	enum Enum : uint8
	{
		BASE = 0,
		TEXT = 1,
		SHAPE = 2,
		STROKE = 3,
		FILL = 4,
		SVG = 5,
		IMAGE = 6,
		MOVIE = 7
	};
}

struct IPaintRenderObject
{
	virtual ~IPaintRenderObject() = default;
	virtual void AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& vertices, std::vector<uint16, TempAllocator<uint16>>& indices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& data) const = 0;
	virtual bool IsHidden() const = 0;
	virtual void SetHiddenFlag(uint8 flag, bool set) = 0;
	virtual uint8 GetHiddenFlags() const = 0;
	virtual void ResetBBox() = 0;
	virtual void UpdateBBox() = 0;
	virtual AABB_tpl<float> GetBBox(const SPrimitiveDrawEnvironment& drawEnv) const = 0;
	virtual bool IntersectRay(const SPrimitiveDrawEnvironment& drawEnv, const Vec3_tpl<double>& rayOrigin, const Vec3_tpl<double>& rayDir, Vec3_tpl<double>& outHitPos, Vec2_tpl<float>& outUV, float maxDist) const = 0;
	virtual Color_tpl<uint8> GetColor(uint8 index) const = 0;
	virtual uint8 GetColorIndexCount() const = 0;
	virtual Vec2_tpl<float> GetUVStart() const = 0;
	virtual Vec2_tpl<float> GetUVSize() const = 0;
	virtual uint32 GetHashID() const = 0;
	virtual const Matrix34_tpl<float>& GetMatrix() const = 0;
	virtual const CryStringT<char>& GetFilename() const = 0;
	virtual EBuildingBlocks_PaintObjectType::Enum GetType() const = 0;
	virtual bool IsType(EBuildingBlocks_PaintObjectType::Enum type) const = 0;
	virtual void SetHashID(const uint32 hashID) = 0;
	virtual const CryStringT<char>& GetName() const = 0;
	virtual void SetName(CryStringT<char> name) = 0;
	virtual void SetSortValue(float sortValue) = 0;
	virtual float GetSortValue() const = 0;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPaint_Info& info) const = 0;
	virtual void SetTransform(const Matrix34_tpl<float>& tm, const Matrix34_tpl<float>& localTM, const Quat_tpl<float>& rot, const Vec3_tpl<float> scale) = 0;
	virtual void SetAlpha(float alpha) = 0;
	virtual void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& size) = 0;
};

using IPaintRenderObjectPtr = std::unique_ptr<IPaintRenderObject>;

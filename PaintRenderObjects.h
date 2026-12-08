#pragma once

#include "Interfaces/IPaintRenderObject.h"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryMath/Cry_Geo.h>
#include <CryVideo/IBinkVideo.h>
#include <vector>

struct SBuildingBlocks_PaintClippingData;
struct SPaintTextFormatDirective;
struct SPrimitiveDrawEnvironment;
struct SVF_SLUG;
struct SlugFillSegmentData;
struct SlugShapeData;
struct SlugStrokeSegmentData;
struct SlugVertexData;
template <typename T> class TempAllocator;

namespace DebugGuiUser
{
	struct SPaint_Info;
}

namespace EBuildingBlocks_PaintLineSettings
{
	enum ELineCap : uint8;
	enum ELineJoins : uint8;
}

namespace Terathon
{
	namespace Slug
	{
		struct AlbumHeader;
		struct FontHeader;
		struct LayoutData;
	}
}

struct SPaintBaseRenderObject : public IPaintRenderObject
{
	SPaintBaseRenderObject()
		: m_type(EBuildingBlocks_PaintObjectType::BASE)
		, m_matrix(IDENTITY)
		, m_rotation(IDENTITY)
		, m_centre(ZERO)
		, m_bBox(Vec3_tpl<float>(9.9999999e14f, 9.9999999e14f, 9.9999999e14f), Vec3_tpl<float>(-9.9999999e14f, -9.9999999e14f, -9.9999999e14f))
		, m_hashID(0)
		, m_name("unknown")
		, m_filename("")
		, m_uHiddenBits(0)
		, m_alpha(1.0f)
		, m_sortValue(0.0f)
		, m_data(nullptr)
		, m_vertexCount(0)
		, m_triangleCount(0)
	{
	}

	~SPaintBaseRenderObject() override;

	void AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& outVertices, std::vector<uint16, TempAllocator<uint16>>& outIndices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& outAACoords) const override;
	bool IsHidden() const override;
	void SetHiddenFlag(uint8 uFlag, bool bSet) override;
	uint8 GetHiddenFlags() const override;
	void ResetBBox() override;
	void UpdateBBox() override;
	AABB_tpl<float> GetBBox(const SPrimitiveDrawEnvironment& rEnv) const override;
	bool IntersectRay(const SPrimitiveDrawEnvironment& drawEnv, const Vec3_tpl<double>& rayOrigin, const Vec3_tpl<double>& rayDir, Vec3_tpl<double>& outHitPos, Vec2_tpl<float>& outUV, float maxDist) const override { return false; }
	Color_tpl<uint8> GetColor(uint8 index) const override;
	uint8 GetColorIndexCount() const override;
	Vec2_tpl<float> GetUVStart() const override { return Vec2_tpl<float>(0.0f, 0.0f); }
	Vec2_tpl<float> GetUVSize() const override;
	uint32 GetHashID() const override;
	const Matrix34_tpl<float>& GetMatrix() const override;
	const CryStringT<char>& GetFilename() const override;
	EBuildingBlocks_PaintObjectType::Enum GetType() const override;
	bool IsType(EBuildingBlocks_PaintObjectType::Enum type) const override;
	void SetHashID(const uint32 hashID) override;
	const CryStringT<char>& GetName() const override;
	void SetName(CryStringT<char> newName) override;
	void SetSortValue(float value) override;
	float GetSortValue() const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;
	void SetTransform(const Matrix34_tpl<float>& rPreviewSceneTransform, const Matrix34_tpl<float>& rSceneNodeTransform, const Quat_tpl<float>& rRotation, const Vec3_tpl<float> sceneNodeCentre) override;
	void SetAlpha(float alpha) override;
	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;

	virtual void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const = 0;

protected:
	virtual Vec4_tpl<float> CalculateVerts(uint32 vertexIndex, float x, float y, float z, float w) const;
	virtual UCol CalculateColor(uint32 vertexIndex, uint8 r, uint8 g, uint8 b, uint8 a) const;

	void ResizeDataIfGreater(uint32 vertexCount, uint32 triangleCount);

public:
	EBuildingBlocks_PaintObjectType::Enum m_type;
	Matrix34_tpl<float> m_matrix;
	Quat_tpl<float> m_rotation;
	Vec3_tpl<float> m_centre;
	AABB_tpl<float> m_bBox;
	uint32 m_hashID;
	CryStringT<char> m_name;
	CryStringT<char> m_filename;
	uint8 m_uHiddenBits;
	float m_alpha;
	float m_sortValue;
	SlugVertexData* m_data;
	uint32 m_vertexCount;
	uint32 m_triangleCount;
};

struct SPaintClippableShape
{
	void SetupShape(SlugShapeData* data, const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rRotation, const Vec3_tpl<float>& rCentre, uint32& rVertexCount, uint32& rTriangleCount);

private:
	void ClipCurveArray(SlugShapeData* data, const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre);
	void ClipHorizontal(SlugShapeData* data, float x, bool left);
	void ClipVertical(SlugShapeData* data, float y, bool top);

public:
	Vec2_tpl<float> m_quadStart;
	Vec2_tpl<float> m_quadSize;
};

struct SPaintShapeRenderObject : public SPaintBaseRenderObject
{
	SPaintShapeRenderObject();
	~SPaintShapeRenderObject() override;

	virtual void BeginDraw() = 0;
	virtual void EndDraw(const SBuildingBlocks_PaintClippingData& rClippingData) = 0;
	virtual void MoveTo(float x, float y, bool newSegment);
	virtual void MoveTo(const Vec2_tpl<float>& p, bool newSegment);
	virtual void LineTo(float x, float y);
	virtual void LineTo(const Vec2_tpl<float>& p);
	virtual void CurveTo(float cx, float cy, float ax, float ay);
	virtual void CurveTo(const Vec2_tpl<float>& cp, const Vec2_tpl<float>& ap);
	virtual void ReverseShapeSegment(size_t index, size_t offset) = 0;
	virtual void ClipCurveArray(const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre) = 0;

	Vec2_tpl<float> m_currentPoint;
};

struct SPaintFillRenderObject : public SPaintShapeRenderObject
{
	SPaintFillRenderObject();
	~SPaintFillRenderObject() override;

	bool IsType(EBuildingBlocks_PaintObjectType::Enum type) const override;
	void SetName(CryStringT<char> newName) override;
	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;
	void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;
	void BeginDraw() override;
	void EndDraw(const SBuildingBlocks_PaintClippingData& rClippingData) override;
	void MoveTo(float x, float y, bool newSegment) override;
	void MoveTo(const Vec2_tpl<float>& p, bool newSegment) override;
	void ReverseShapeSegment(size_t index, size_t offset) override;
	void ClipCurveArray(const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre) override;

	void SetFillColor(const Color_tpl<uint8>& colour);
	void SetFillLineGradient(const Color_tpl<uint8>& baseColour, const Color_tpl<uint8>& colourA, const Color_tpl<uint8>& colourB, const Vec2_tpl<float>& line);
	void SetFillCircleGradient(const Color_tpl<uint8>& baseColour, const Color_tpl<uint8>& colourA, const Color_tpl<uint8>& colourB, const Vec2_tpl<float>& centre, float radius);

private:
	void ClipHorizontal(float x, uint32 segmentIndex, uint32 segmentCount, bool left);
	void ClipVertical(float y, const uint32 segmentIndex, const uint32 segmentCount, bool top);

public:
	SlugFillSegmentData* m_fillData;
};

struct SPaintStrokeRenderObject : public SPaintShapeRenderObject
{
	enum ClipCollideFlag : uint8
	{
		CollideLeft = 1,
		CollideTop = 2,
		CollideRight = 4,
		CollideBottom = 8
	};

	SPaintStrokeRenderObject();
	~SPaintStrokeRenderObject() override;

	bool IsType(EBuildingBlocks_PaintObjectType::Enum type) const override;
	void SetName(CryStringT<char> newName) override;
	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;
	void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;
	void BeginDraw() override;
	void EndDraw(const SBuildingBlocks_PaintClippingData& rClippingData) override;
	void MoveTo(float x, float y, bool newSegment) override;
	void MoveTo(const Vec2_tpl<float>& p, bool newSegment) override;
	void ReverseShapeSegment(size_t index, size_t offset) override;
	void ClipCurveArray(const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre) override;

	void SetLineStyle(bool closedPath, float lineWidth, const Color_tpl<uint8>& colour, EBuildingBlocks_PaintLineSettings::ELineJoins lineJoins, EBuildingBlocks_PaintLineSettings::ELineCap lineCap, float miterLimit, const std::vector<float>& dashArray, float dashOffset);

private:
	size_t RemoveCurve(uint32 segmentIndex, uint32 i);
	void ApplyStrokeExtents();

public:
	SlugStrokeSegmentData* m_strokeData;
	float m_strokeExtent;
};

struct SPaintImageRenderObject
	: public SPaintBaseRenderObject
	, public SPaintClippableShape
{
	SPaintImageRenderObject();
	~SPaintImageRenderObject() override;

	void AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& outVertices, std::vector<uint16, TempAllocator<uint16>>& outIndices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& outAACoords) const override;
	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;
	void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;

	void SetFilename(const CryStringT<char>& filename);

	bool m_flipHorizontal;
	bool m_flipVertical;
	Vec2_tpl<float> m_posOffset;
	Color_tpl<uint8> m_fillColor;
};

struct SPaintMovieRenderObject
	: public SPaintBaseRenderObject
	, public SPaintClippableShape
{
	SPaintMovieRenderObject();
	~SPaintMovieRenderObject() override;

	void AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& outVertices, std::vector<uint16, TempAllocator<uint16>>& outIndices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& outAACoords) const override;
	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;
	void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;

	void SetFilename(const CryStringT<char>& filename);

	TBinkVideoHandle m_videoHandle;
};

struct SPaintSVGRenderObject : public SPaintBaseRenderObject
{
	SPaintSVGRenderObject();
	~SPaintSVGRenderObject() override = default;

	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;
	void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;

	bool LoadPaintAlbumFile(const CryStringT<char>& filename);
	uint32 GetPictureIndexCount() const;
	bool HasEvenOddRule() const;
	bool HasGradients() const;
	bool HasStrokes() const;
	Vec4_tpl<float> GetViewBox(int32 pictureIndex = -1) const;

protected:
	UCol CalculateColor(uint32 vertexIndex, uint8 r, uint8 g, uint8 b, uint8 a) const override;

public:
	const Terathon::Slug::AlbumHeader* m_albumHeader;
	Color_tpl<uint8> m_colorOverride;
	bool m_colorOverridden;
	uint32 m_pictureIndex;
	Vec4_tpl<float> m_viewBoxScaler;
	Vec4_tpl<float> m_mirrorVector;
};

struct SPaintTextRenderObject : public SPaintBaseRenderObject
{
	SPaintTextRenderObject();
	~SPaintTextRenderObject() override;

	void SetTransform(const Matrix34_tpl<float>& rPreviewSceneTransform, const Matrix34_tpl<float>& rSceneNodeTransform, const Quat_tpl<float>& rRotation, const Vec3_tpl<float> sceneNodeCentre) override;
	void UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize) override;
	void DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const override;

	bool LoadPaintFontFile(const CryStringT<char>& filename);
	const Vec2_tpl<float>& CalculateTextDimensions(float maxWidth);
	void GetPlaceholderInfo(uint32 tagIndex, uint32 placeholderIndex, Vec2_tpl<float>& rOut_placeholderPos, Vec2_tpl<float>& rOut_placeholderSize) const;
	void ApplyFormatDirectives(std::vector<SPaintTextFormatDirective> directives);
	size_t GetMaxStringLength() const;
	void ApplyAutoFontSize(const Vec3_tpl<float>& contentSize, float lineSpacing, float fontLeadingModifier);
	void SetTextLeading(float lineSpacing, float fontLeadingModifier, float fontSize);
	void SetupPlaceholders(uint32 placeholderBase, const std::vector<Vec2_tpl<float>>& textureSizes);

protected:
	Vec4_tpl<float> CalculateVerts(uint32 vertexIndex, float x, float y, float z, float w) const override;

public:
	Vec2_tpl<float> m_boundingBox;
	Vec2_tpl<float> m_offset;
	Vec2_tpl<float> m_scale;
	bool m_isMultiline;
	bool m_hasDirectives;
	int m_maxStringLength;
	float m_dirtySpan;
	std::vector<float> m_placeholderWidths;
	int m_verticalAlignment;
	Terathon::Slug::LayoutData* m_pLayoutData;
	const Terathon::Slug::FontHeader* m_fontHeader;
	CryStringT<wchar_t> m_str;
};

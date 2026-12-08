#include "StdAfx.h"
#include "PaintRenderObjects.h"
#include "PaintManager.h"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/VertexFormats.h>
#include <CryString/StringUtils.h>
#include <CrySystem/ISystem.h>
#include <CryThreading/CigConcurrentAccessCheck.h>
#include <CryThreading/IJobManager.h>
#include <Slug/TSSlug.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace ShapeClippingHelper
{
	void RotateCurve(Terathon::QuadraticBezier2D& curve, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre)
	{
		for (int i = 0; i < 3; ++i)
		{
			const Vec3_tpl<float> localPoint(curve.p[i].x - centre.x, curve.p[i].y - centre.y, -centre.z);
			const Vec3_tpl<float> rotatedPoint = rotation * localPoint + centre;
			curve.p[i].x = rotatedPoint.x;
			curve.p[i].y = rotatedPoint.y;
		}
	}

	Terathon::Box2D CalculateFillBoundingBox(int curveCount, const Terathon::QuadraticBezier2D* curves)
	{
		if (curveCount <= 0)
		{
			return Terathon::Box2D(Terathon::Origin2D::origin, Terathon::Origin2D::origin);
		}
		Terathon::Box2D box = curves[0].CalculateBoundingBox();
		for (int i = 1; i < curveCount; ++i)
		{
			const Terathon::Box2D curveBox = curves[i].CalculateBoundingBox();
			box.Union(curveBox);
		}
		return box;
	}
}

namespace FillClippingHelper
{
	void UpdateCurveArrayWithTemp(
		std::vector<Terathon::QuadraticBezier2D, TempAllocator<Terathon::QuadraticBezier2D>>& tempSegment,
		std::vector<Terathon::QuadraticBezier2D>& curveArray,
		std::vector<std::tuple<int, int, Terathon::Slug::FillData>>& segmentArray,
		const uint32 curveCount,
		uint32 segmentIndex,
		uint32 segmentCount)
	{
		const int segmentStart = std::get<0>(segmentArray[segmentIndex]);
		for (size_t i = 0; i < tempSegment.size(); ++i)
		{
			const size_t nextIndex = (i + 1) % tempSegment.size();
			if (tempSegment[i].p[2].x != tempSegment[nextIndex].p[0].x || tempSegment[i].p[2].y != tempSegment[nextIndex].p[0].y)
			{
				const Terathon::QuadraticBezier2D newCurve(tempSegment[i].p[2], tempSegment[nextIndex].p[0], tempSegment[nextIndex].p[0]);
				tempSegment.insert(tempSegment.begin() + static_cast<ptrdiff_t>(i + 1), newCurve);
			}
		}

		const int curveDelta = static_cast<int>(tempSegment.size()) - static_cast<int>(curveCount);
		std::get<1>(segmentArray[segmentIndex]) += curveDelta;
		if (curveDelta > 0)
		{
			for (int i = 0; i < curveDelta; ++i)
			{
				curveArray.insert(curveArray.begin() + static_cast<ptrdiff_t>(segmentStart + i), Terathon::QuadraticBezier2D());
			}
			for (uint32 s = segmentIndex + 1; s < segmentCount; ++s)
			{
				std::get<0>(segmentArray[s]) += curveDelta;
				std::get<1>(segmentArray[s]) += curveDelta;
			}
		}

		const int segmentEnd = std::get<1>(segmentArray[segmentIndex]);
		for (int idx = segmentStart; idx < segmentEnd; ++idx)
		{
			curveArray[static_cast<size_t>(idx)] = tempSegment[static_cast<size_t>(idx - segmentStart)];
		}
	}
}

SPaintBaseRenderObject::~SPaintBaseRenderObject()
{
	if (m_data != nullptr)
	{
		delete m_data;
		m_data = nullptr;
	}
}

bool SPaintBaseRenderObject::IsHidden() const
{
	return GetHiddenFlags() != 0;
}

void SPaintBaseRenderObject::SetHiddenFlag(uint8 uFlag, bool bSet)
{
	if (bSet)
	{
		m_uHiddenBits |= static_cast<uint8>(1u << uFlag);
	}
	else
	{
		m_uHiddenBits &= static_cast<uint8>(~(1u << uFlag));
	}
}

uint8 SPaintBaseRenderObject::GetHiddenFlags() const
{
	return m_uHiddenBits;
}

void SPaintBaseRenderObject::ResetBBox()
{
	m_bBox.min.x = 9.9999999e14f;
	m_bBox.min.y = 9.9999999e14f;
	m_bBox.min.z = 9.9999999e14f;
	m_bBox.max.x = -9.9999999e14f;
	m_bBox.max.y = -9.9999999e14f;
	m_bBox.max.z = -9.9999999e14f;
}

void SPaintBaseRenderObject::UpdateBBox()
{
	for (uint32 i = 0; i < m_vertexCount; ++i)
	{
		const Terathon::Slug::Vertex4U& vertex = m_data->m_vertices[i];
		const Vec4_tpl<float> pos = CalculateVerts(i, vertex.position.x, vertex.position.y, 0.0f, 0.0f);
		m_bBox.min.x = std::min(m_bBox.min.x, pos.x);
		m_bBox.min.y = std::min(m_bBox.min.y, pos.y);
		m_bBox.min.z = std::min(m_bBox.min.z, pos.z);
		m_bBox.max.x = std::max(m_bBox.max.x, pos.x);
		m_bBox.max.y = std::max(m_bBox.max.y, pos.y);
		m_bBox.max.z = std::max(m_bBox.max.z, pos.z);
	}
}

AABB_tpl<float> SPaintBaseRenderObject::GetBBox(const SPrimitiveDrawEnvironment& rEnv) const
{
	return AABB_tpl<float>(m_bBox.min - rEnv.m_cameraOffset, m_bBox.max - rEnv.m_cameraOffset);
}

Color_tpl<uint8> SPaintBaseRenderObject::GetColor(uint8 index) const
{
	if (m_data->m_vertices.empty() || index >= m_vertexCount)
	{
		CRY_ASSERT_MESSAGE(false, "Getting colour from Paint object '%s' from index %d when it either has not enough vertices or none at all!", m_name.c_str(), index);
		return Color_tpl<uint8>(0, 0, 0, 255);
	}
	const Terathon::Slug::Vertex4U& vertex = m_data->m_vertices[index];
	const UCol color = CalculateColor(index, vertex.color.blue, vertex.color.green, vertex.color.red, vertex.color.alpha);
	return Color_tpl<uint8>(color.bcolor[2], color.bcolor[1], color.bcolor[0], color.bcolor[3]);
}

uint8 SPaintBaseRenderObject::GetColorIndexCount() const
{
	return static_cast<uint8>(m_vertexCount);
}

Vec2_tpl<float> SPaintBaseRenderObject::GetUVSize() const
{
	return Vec2_tpl<float>(1.0f, 1.0f);
}

uint32 SPaintBaseRenderObject::GetHashID() const
{
	return m_hashID;
}

void SPaintBaseRenderObject::SetHashID(const uint32 hashID)
{
	m_hashID = hashID;
}

void SPaintBaseRenderObject::SetSortValue(float value)
{
	m_sortValue = value;
}

float SPaintBaseRenderObject::GetSortValue() const
{
	return m_sortValue;
}

const CryStringT<char>& SPaintBaseRenderObject::GetName() const
{
	return m_name;
}

const CryStringT<char>& SPaintBaseRenderObject::GetFilename() const
{
	return m_filename;
}

EBuildingBlocks_PaintObjectType::Enum SPaintBaseRenderObject::GetType() const
{
	return m_type;
}

bool SPaintBaseRenderObject::IsType(EBuildingBlocks_PaintObjectType::Enum type) const
{
	return type == GetType();
}

void SPaintBaseRenderObject::SetName(CryStringT<char> newName)
{
	m_name = newName;
}

void SPaintBaseRenderObject::DebugGUI_FetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	DebugGUI_OnFetchInfo(rResult);
}

void SPaintBaseRenderObject::SetAlpha(float alpha)
{
	m_alpha = alpha;
}

void SPaintBaseRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] PaintObject '%s' is calling UpdateRenderInfo in a class where it's not implemented", GetName().c_str());
}

void SPaintBaseRenderObject::ResizeDataIfGreater(uint32 vertexCount, uint32 triangleCount)
{
	if (vertexCount > m_data->m_vertices.size())
	{
		m_data->m_vertices.resize(vertexCount);
	}
	if (triangleCount > m_data->m_triangles.size())
	{
		m_data->m_triangles.resize(triangleCount);
	}
}

Vec4_tpl<float> SPaintBaseRenderObject::CalculateVerts(uint32 vertexIndex, float x, float y, float z, float w) const
{
	return Vec4_tpl<float>(x, y, z, w);
}

UCol SPaintBaseRenderObject::CalculateColor(uint32 vertexIndex, uint8 r, uint8 g, uint8 b, uint8 a) const
{
	UCol result;
	result.bcolor[0] = r;
	result.bcolor[1] = g;
	result.bcolor[2] = b;
	result.bcolor[3] = static_cast<uint8>(std::min(255.0f, static_cast<float>(a) * m_alpha));
	return result;
}

void SPaintBaseRenderObject::AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& outVertices, std::vector<uint16, TempAllocator<uint16>>& outIndices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& outAACoords) const
{
	if (m_data->m_vertices.empty() || m_data->m_triangles.empty() || m_vertexCount == 0 || m_triangleCount == 0)
	{
		return;
	}

	const uint16 baseVertexIndex = static_cast<uint16>(outVertices.size());
	for (uint32 i = 0; i < m_vertexCount; ++i)
	{
		const Terathon::Slug::Vertex4U& srcVert = m_data->m_vertices[i];
		SVF_SLUG vertex;
		vertex.position = CalculateVerts(i, srcVert.position.x, srcVert.position.y, srcVert.position.z, srcVert.position.w);
		vertex.texcoord = srcVert.texcoord;
		vertex.jacobian = srcVert.jacobian;
		vertex.banding = srcVert.banding;
		vertex.color = CalculateColor(i, srcVert.color.blue, srcVert.color.green, srcVert.color.red, srcVert.color.alpha);
		outVertices.push_back(vertex);
		outAACoords.emplace_back(0.0f, 0.0f, 0.0f, 0.0f);
	}

	for (uint32 i = 0; i < m_triangleCount; ++i)
	{
		const Terathon::Slug::Triangle16& tri = m_data->m_triangles[i];
		if (tri.index[0] < m_vertexCount && tri.index[1] < m_vertexCount && tri.index[2] < m_vertexCount)
		{
			outIndices.push_back(static_cast<uint16>(tri.index[0] + baseVertexIndex));
			outIndices.push_back(static_cast<uint16>(tri.index[1] + baseVertexIndex));
			outIndices.push_back(static_cast<uint16>(tri.index[2] + baseVertexIndex));
		}
	}
}

void SPaintBaseRenderObject::SetTransform(const Matrix34_tpl<float>& rPreviewSceneTransform, const Matrix34_tpl<float>& rSceneNodeTransform, const Quat_tpl<float>& rRotation, const Vec3_tpl<float> sceneNodeCentre)
{
	m_matrix = rPreviewSceneTransform * rSceneNodeTransform;
	m_rotation = rRotation;
	m_centre = sceneNodeCentre;
}

const Matrix34_tpl<float>& SPaintBaseRenderObject::GetMatrix() const
{
	return m_matrix;
}

SPaintTextRenderObject::SPaintTextRenderObject()
	: m_boundingBox(0.0f, 0.0f)
	, m_offset(0.0f, 0.0f)
	, m_scale(1.0f, 1.0f)
	, m_isMultiline(false)
	, m_hasDirectives(false)
	, m_maxStringLength(-1)
	, m_dirtySpan(-1.0f)
	, m_verticalAlignment(0)
	, m_pLayoutData(nullptr)
	, m_fontHeader(nullptr)
{
	m_type = EBuildingBlocks_PaintObjectType::TEXT;
	m_data = new SlugTextData();
	m_pLayoutData = new Terathon::Slug::LayoutData();
	memset(m_pLayoutData, 0, sizeof(Terathon::Slug::LayoutData));
	Terathon::Slug::SetDefaultLayoutData(m_pLayoutData);
	m_pLayoutData->layoutFlags |= 1u;
}

SPaintTextRenderObject::~SPaintTextRenderObject()
{
	if (m_pLayoutData != nullptr)
	{
		delete m_pLayoutData;
		m_pLayoutData = nullptr;
	}
	if (m_data != nullptr)
	{
		delete static_cast<SlugTextData*>(m_data);
		m_data = nullptr;
	}
}

void SPaintTextRenderObject::DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	rResult.m_type = "SPaintTextRenderObject";
	rResult.m_description = "SLUG Text Renderer";
}

bool SPaintTextRenderObject::LoadPaintFontFile(const CryStringT<char>& filename)
{
	if (m_fontHeader != nullptr && m_filename.compareNoCase(filename) == 0)
	{
		return true;
	}
	CPaintManager::ref().ReleaseSlugFile(m_filename);
	m_filename = filename;
	m_fontHeader = CPaintManager::ref().GetFontHeader(m_filename);
	return m_fontHeader != nullptr;
}

const Vec2_tpl<float>& SPaintTextRenderObject::CalculateTextDimensions(float maxWidth)
{
	if (m_fontHeader == nullptr)
	{
		return m_boundingBox;
	}

	m_dirtySpan = maxWidth;
	const float* pMetrics = static_cast<const float*>(Terathon::Slug::GetFontKeyData(m_fontHeader, 0x4D545243));
	float fontSize = m_pLayoutData->fontSize;
	float tracking = m_pLayoutData->textTracking;
	const float leading = m_pLayoutData->textLeading;
	float scaleX = m_pLayoutData->textScaleX;

	m_boundingBox.x = 0.0f;
	m_boundingBox.y = (pMetrics[0] - pMetrics[1]) * fontSize;

	bool hasBreakPoint = false;
	uint32 prevGlyph = 0;
	float lastBreakWidth = 0.0f;
	float lineMaxFontSize = fontSize;
	bool kerning = (m_pLayoutData->layoutFlags & 0x10u) == 0;
	float currentLineWidth = 0.0f;
	const size_t strLen = m_str.length();
	const float padding = 4.0f;

	for (size_t i = 0; i < strLen; ++i)
	{
		if (m_str[i] == L'{' && m_str[i + 1] == L'#')
		{
			const size_t endPos = m_str.find(L'}', i);
			if (endPos != CryStringT<wchar_t>::npos)
			{
				if (m_str.find(L"reset", i) >= endPos)
				{
					const size_t kernPos = m_str.find(L"kern(", i);
					const size_t scalePos = m_str.find(L"scale(", i);
					const size_t trackPos = m_str.find(L"track(", i);
					const size_t sizePos = m_str.find(L"size(", i);
					if (kernPos < endPos)
					{
						kerning = m_str.find(L"(true)", kernPos) < 11;
					}
					if (scalePos < endPos)
					{
						const size_t commaPos = m_str.find(L',', scalePos);
						scaleX = static_cast<float>(_wtof(m_str.substr(scalePos + 6, commaPos + 6 - scalePos).c_str()));
					}
					if (trackPos < endPos)
					{
						const size_t closeParen = m_str.find(L')', trackPos);
						tracking = static_cast<float>(_wtof(m_str.substr(trackPos + 6, closeParen + 6 - trackPos).c_str()));
					}
					if (sizePos < endPos)
					{
						const size_t closeParen = m_str.find(L')', sizePos);
						fontSize = static_cast<float>(_wtof(m_str.substr(sizePos + 6, closeParen + 6 - sizePos).c_str()));
						lineMaxFontSize = fmaxf(lineMaxFontSize, fontSize);
					}
				}
				else
				{
					tracking = m_pLayoutData->textTracking;
					fontSize = m_pLayoutData->fontSize;
					scaleX = m_pLayoutData->textScaleX;
					kerning = (m_pLayoutData->layoutFlags & 0x10u) == 0;
				}
				i = endPos;
				continue;
			}
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_WARNING, "[BuildingBlocks] The text set up in object '%s' has an incomplete SLUG format directive tag.", m_name.c_str());
		}

		if (m_isMultiline && m_str[i] == L'\n')
		{
			m_boundingBox.x = std::max(currentLineWidth + padding, m_boundingBox.x);
			m_boundingBox.y += (pMetrics[2] + pMetrics[0]) * leading * lineMaxFontSize;
			prevGlyph = 0;
			currentLineWidth = 0.0f;
			lineMaxFontSize = fontSize;
			continue;
		}

		const Terathon::Slug::GlyphData* pGlyphData = m_fontHeader->GetGlyphData(Terathon::Slug::GetGlyphIndex(m_fontHeader, m_str[i]));
		float advance = tracking;
		if (pGlyphData != nullptr)
		{
			advance = (tracking + pGlyphData->advanceOffset) + pGlyphData->advanceWidth;
			if (kerning)
			{
				advance += Terathon::Slug::GetKernValue(m_fontHeader, pGlyphData, prevGlyph);
			}
		}

		const float scaledAdvance = advance * scaleX;
		const wchar_t ch = m_str[i];
		if (m_isMultiline && (ch == L' ' || ch == L'-' || ch == L'/'))
		{
			lastBreakWidth = scaledAdvance * fontSize + currentLineWidth;
			hasBreakPoint = true;
		}
		else if (m_isMultiline && (scaledAdvance * fontSize + currentLineWidth) > maxWidth)
		{
			if (hasBreakPoint)
			{
				m_boundingBox.x = std::max(padding + lastBreakWidth, m_boundingBox.x);
				currentLineWidth -= lastBreakWidth;
				m_boundingBox.y += (pMetrics[2] + pMetrics[0]) * leading * lineMaxFontSize;
				lineMaxFontSize = fontSize;
			}
			else
			{
				m_boundingBox.x = std::max(currentLineWidth + padding, m_boundingBox.x);
				m_boundingBox.y += (pMetrics[2] + pMetrics[0]) * leading * lineMaxFontSize;
				currentLineWidth = 0.0f;
			}
		}

		currentLineWidth += scaledAdvance * fontSize;
		prevGlyph = static_cast<uint32>(Terathon::Slug::GetGlyphIndex(m_fontHeader, m_str[i])) & 0xFFFFFFu;
	}

	m_boundingBox.x = std::max(currentLineWidth + padding, m_boundingBox.x);
	m_boundingBox.y += padding;
	return m_boundingBox;
}

void SPaintTextRenderObject::GetPlaceholderInfo(uint32 tagIndex, uint32 placeholderIndex, Vec2_tpl<float>& rOut_placeholderPos, Vec2_tpl<float>& rOut_placeholderSize) const
{
	rOut_placeholderPos.x = 2.0f + m_offset.x;
	rOut_placeholderPos.y = 2.0f + m_offset.y;
	if (m_placeholderWidths.empty())
	{
		CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] GetPlaceholderInfo: PlaceholderIndex is greater than amount of placeholder widths.");
	}
	else
	{
		rOut_placeholderSize.y = (rOut_placeholderSize.y / rOut_placeholderSize.x) * m_placeholderWidths[placeholderIndex];
		rOut_placeholderSize.x = m_placeholderWidths[placeholderIndex];
		const SlugTextData* pTextData = static_cast<const SlugTextData*>(m_data);
		if (!pTextData->m_placeholder.empty() && tagIndex < pTextData->m_placeholder.size())
		{
			const Terathon::Slug::PlaceholderData& placeholder = pTextData->m_placeholder[tagIndex];
			CRY_ASSERT_MESSAGE(placeholderIndex == placeholder.placeholderIndex, "[BuildingBlocks] GetPlaceholderInfo: Placeholder Index Mismatch.");
			rOut_placeholderPos.x += placeholder.position.x;
			rOut_placeholderPos.y += placeholder.position.y - rOut_placeholderSize.y;
		}
	}
}

void SPaintTextRenderObject::SetTransform(const Matrix34_tpl<float>& rPreviewSceneTransform, const Matrix34_tpl<float>& rSceneNodeTransform, const Quat_tpl<float>& rRotation, const Vec3_tpl<float> sceneNodeCentre)
{
	m_matrix = (rPreviewSceneTransform * rSceneNodeTransform) * Matrix34_tpl<float>::CreateScale(Vec3_tpl<float>(m_scale.x, m_scale.y, 1.0f));
	m_rotation = rRotation;
	m_centre = sceneNodeCentre;
}

void SPaintTextRenderObject::ApplyFormatDirectives(std::vector<SPaintTextFormatDirective> directives)
{
	if (!directives.empty() && directives.back().m_sectionEnd <= m_str.length())
	{
		for (std::vector<SPaintTextFormatDirective>::const_reverse_iterator it = directives.rbegin(); it != directives.rend(); ++it)
		{
			const SPaintTextFormatDirective& directive = *it;
			m_str.insert(directive.m_sectionEnd, L"{#reset()}");
			m_hasDirectives = true;

			if (directive.m_openTag.find(L"alpha(") == CryStringT<wchar_t>::npos && directive.m_openTag.find(L"bold(") == CryStringT<wchar_t>::npos)
			{
				m_str.insert(directive.m_sectionStart, directive.m_openTag.c_str());
			}
			else
			{
				CryStringT<wchar_t> newOpenTag(directive.m_openTag);
				CryStringT<wchar_t> colorVal;
				const size_t colorPos = newOpenTag.find(L"color(", 0);
				if (colorPos == CryStringT<wchar_t>::npos || newOpenTag[colorPos - 1] == L'_')
				{
					colorVal = cig::FormatString(
						L"(%i,%1,%i,",
						static_cast<int>(m_pLayoutData->textColor.color[0].red.value),
						static_cast<int>(m_pLayoutData->textColor.color[0].green.value),
						static_cast<int>(m_pLayoutData->textColor.color[0].blue.value));
				}
				else
				{
					const size_t endParen = newOpenTag.find(L")", colorPos);
					colorVal = newOpenTag.substr(colorPos + 5, newOpenTag.length() - endParen);
					const size_t lastComma = colorVal.find_last_of(L',');
					colorVal.resize(lastComma + 1, L' ');
				}

				uint8 alphaVal = static_cast<uint8>(static_cast<int>(m_pLayoutData->textColor.color[0].alpha.value));
				const size_t alphaPos = directive.m_openTag.find(L"alpha(", 0);
				if (alphaPos != CryStringT<wchar_t>::npos)
				{
					const size_t alphaEnd = newOpenTag.find(L')', alphaPos);
					const CryStringT<wchar_t> alphaString = newOpenTag.substr(alphaPos, alphaEnd + 1 - alphaPos);
					alphaVal = static_cast<uint8>(wcstol(alphaString.substr(6, alphaString.length() - 2).c_str(), nullptr, 10));
					newOpenTag.replace(alphaString.c_str(), L"");
					const size_t cPos = newOpenTag.find(L"color(", 0);
					if (cPos == CryStringT<wchar_t>::npos || newOpenTag[cPos - 1] == L'_')
					{
						newOpenTag.insert(alphaPos, cig::FormatString(L"color%s%i);outline_color%s", colorVal.c_str(), alphaVal, colorVal.c_str()).c_str());
					}
					else
					{
						const size_t replaceStart = cPos + colorVal.length() + 5;
						const size_t replaceEnd = newOpenTag.find(L')', cPos);
						newOpenTag.replace(replaceStart, replaceEnd + 1 - replaceStart, cig::FormatString(L"%i);outline_color%s%i)", alphaVal, colorVal.c_str(), alphaVal).c_str());
					}
				}

				const size_t boldPos = newOpenTag.find(L"bold(", 0);
				if (boldPos != CryStringT<wchar_t>::npos)
				{
					if (newOpenTag.find(L"true", boldPos) < boldPos + 11)
					{
						newOpenTag.replace(L"bold(true)", cig::FormatString(L"outline_color%s%i)", colorVal.c_str(), alphaVal).c_str());
					}
					else
					{
						newOpenTag.replace(L"bold(false)", cig::FormatString(L"outline_color%s0)", colorVal.c_str()).c_str());
					}
				}

				m_str.insert(directive.m_sectionStart, newOpenTag.c_str());
			}
		}
	}
	m_dirtySpan = -1.0f;
}

size_t SPaintTextRenderObject::GetMaxStringLength() const
{
	int maxLength = m_maxStringLength;
	if (maxLength < 0)
	{
		return m_str.length();
	}
	if (m_hasDirectives)
	{
		size_t openPos = m_str.find(L'{', 0);
		m_str.find(L'}', 0);
		while (openPos < static_cast<size_t>(m_maxStringLength))
		{
			const size_t closePos = m_str.find(L'}', openPos);
			maxLength += static_cast<int>(openPos - closePos - 1);
			openPos = m_str.find(L'{', closePos);
		}
	}
	return static_cast<uint32>(maxLength);
}

void SPaintTextRenderObject::ApplyAutoFontSize(const Vec3_tpl<float>& contentSize, float lineSpacing, float fontLeadingModifier)
{
	if (m_fontHeader == nullptr)
	{
		return;
	}

	uint32 prevGlyph = 0;
	float totalWidth = 0.0f;
	float scaleX = m_pLayoutData->textScaleX * m_pLayoutData->fontScale;
	float tracking = m_pLayoutData->textTracking;
	const size_t strLen = m_str.length();

	for (size_t i = 0; i < strLen; ++i)
	{
		if (m_hasDirectives && m_str[i] == L'{' && m_str[i + 1] == L'#')
		{
			const size_t endPos = m_str.find(L'}', i);
			if (endPos != CryStringT<wchar_t>::npos)
			{
				if (m_str.find(L"reset", i) >= endPos)
				{
					const size_t kernPos = m_str.find(L"kern(", i);
					const size_t scalePos = m_str.find(L"scale(", i);
					const size_t trackPos = m_str.find(L"track(", i);
					if (kernPos < endPos)
					{
						m_str.find(L"(true)", kernPos);
					}
					if (scalePos < endPos)
					{
						const size_t commaPos = m_str.find(L',', scalePos);
						scaleX = wcstof(m_str.substr(scalePos + 6, commaPos + 6 - scalePos).c_str(), nullptr) * m_pLayoutData->fontScale;
					}
					if (trackPos < endPos)
					{
						const size_t closeParen = m_str.find(L')', trackPos);
						tracking = wcstof(m_str.substr(trackPos + 6, closeParen + 6 - trackPos).c_str(), nullptr);
					}
				}
				else
				{
					tracking = m_pLayoutData->textTracking;
					scaleX = m_pLayoutData->textScaleX;
				}
				i = endPos;
				continue;
			}
		}

		const int glyphIndex = Terathon::Slug::GetGlyphIndex(m_fontHeader, m_str[i]);
		const Terathon::Slug::GlyphData* pGlyphData = m_fontHeader->GetGlyphData(glyphIndex);
		float advance = tracking;
		if (pGlyphData != nullptr)
		{
			advance = (tracking + pGlyphData->advanceOffset) + pGlyphData->advanceWidth;
			advance += Terathon::Slug::GetKernValue(m_fontHeader, pGlyphData, prevGlyph);
		}
		totalWidth += advance * scaleX;
		prevGlyph = static_cast<uint32>(Terathon::Slug::GetGlyphIndex(m_fontHeader, m_str[i])) & 0xFFFFFFu;
	}

	m_pLayoutData->fontSize = std::floorf(contentSize.x / totalWidth);
	SetTextLeading(lineSpacing, fontLeadingModifier, m_pLayoutData->fontSize);
	m_boundingBox.x = contentSize.x;
	m_boundingBox.y = m_pLayoutData->fontSize;
}

void SPaintTextRenderObject::SetTextLeading(float lineSpacing, float fontLeadingModifier, float fontSize)
{
	m_pLayoutData->textLeading = 1.0f;
	if (fontSize > 0.0f)
	{
		const float scaled = (lineSpacing + fontLeadingModifier) * m_pLayoutData->fontSize;
		m_pLayoutData->textLeading += (std::roundf(scaled) / m_pLayoutData->fontSize) / m_pLayoutData->fontSize;
	}
	m_pLayoutData->textLeading /= 0.97f;
	m_dirtySpan = -1.0f;
}

void SPaintTextRenderObject::SetupPlaceholders(uint32 placeholderBase, const std::vector<Vec2_tpl<float>>& textureSizes)
{
	m_placeholderWidths.clear();
	m_placeholderWidths.reserve(textureSizes.size());

	const float* pMetrics = static_cast<const float*>(Terathon::Slug::GetFontKeyData(m_fontHeader, 0x4D545243));
	const int glyphIndex = Terathon::Slug::GetGlyphIndex(m_fontHeader, 'H');
	const Terathon::Slug::GlyphData* pGlyphData = m_fontHeader->GetGlyphData(glyphIndex);
	float capHeight = pMetrics[0];
	if (glyphIndex != 0 && pGlyphData->boundingBox.max.y > capHeight)
	{
		capHeight *= 1.03f;
	}

	const float height = fmaxf(4.0f, capHeight * m_pLayoutData->textScaleY * m_pLayoutData->fontSize);
	const float width = fmaxf(4.0f, (m_pLayoutData->textTracking + 1.0f) * pGlyphData->advanceOffset * m_pLayoutData->textScaleX * m_pLayoutData->fontSize);

	for (const Vec2_tpl<float>& texSize : textureSizes)
	{
		if (texSize.y <= texSize.x)
		{
			m_placeholderWidths.push_back(width);
		}
		else
		{
			m_placeholderWidths.push_back((height / texSize.y) * texSize.x);
		}
	}

	if (m_placeholderWidths.empty())
	{
		m_pLayoutData->placeholderBase = 0;
		m_pLayoutData->placeholderCount = 0;
		m_pLayoutData->placeholderWidthArray = nullptr;
	}
	else
	{
		m_pLayoutData->placeholderBase = placeholderBase;
		m_pLayoutData->placeholderCount = static_cast<int>(m_placeholderWidths.size());
		m_pLayoutData->placeholderWidthArray = m_placeholderWidths.data();
	}
}

void SPaintTextRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	if (m_fontHeader == nullptr)
	{
		return;
	}

	float lineBreakWidth = m_isMultiline ? contentSize.x : m_boundingBox.x;
	if ((m_pLayoutData->layoutFlags & 0x1000u) != 0)
	{
		lineBreakWidth -= 6.0f;
	}

	m_pLayoutData->layoutFlags &= ~2u;
	m_pLayoutData->clipLeft = 0.0f;
	m_pLayoutData->clipRight = 0.0f;
	m_pLayoutData->clipTop = 0.0f;
	m_pLayoutData->clipBottom = 0.0f;

	if (pClippingData != nullptr && (pClippingData->tlClipped || pClippingData->trClipped || pClippingData->blClipped || pClippingData->brClipped))
	{
		m_pLayoutData->layoutFlags |= 2u;
		m_pLayoutData->clipLeft = pClippingData->clipRect.x;
		m_pLayoutData->clipRight = pClippingData->clipRect.z;
		m_pLayoutData->clipTop = pClippingData->clipRect.y;
		m_pLayoutData->clipBottom = pClippingData->clipRect.w - 4.0f;
	}
	else if (!m_isMultiline)
	{
		m_pLayoutData->clipLeft = 0.0f;
		m_pLayoutData->clipRight = contentSize.x;
		m_pLayoutData->clipTop = 0.0f;
		m_pLayoutData->clipBottom = contentSize.y - 4.0f;

		if (lineBreakWidth > contentSize.x)
		{
			const float overflowX = lineBreakWidth - contentSize.x;
			m_pLayoutData->layoutFlags |= 2u;
			if (m_pLayoutData->textAlignment == 0x43454E54)
			{
				m_pLayoutData->clipLeft = overflowX * 0.5f;
				m_pLayoutData->clipRight = m_boundingBox.x - overflowX * 0.5f;
			}
			else if (m_pLayoutData->textAlignment == 0x52474854)
			{
				m_pLayoutData->clipLeft = overflowX;
				m_pLayoutData->clipRight = m_boundingBox.x;
			}
		}

		if (m_boundingBox.y > contentSize.y)
		{
			const float overflowY = m_boundingBox.y - contentSize.y;
			m_pLayoutData->layoutFlags |= 2u;
			if (m_verticalAlignment == 1)
			{
				m_pLayoutData->clipTop = overflowY * 0.5f;
				m_pLayoutData->clipBottom = m_boundingBox.y - overflowY * 0.5f;
			}
			else if (m_verticalAlignment == 2)
			{
				m_pLayoutData->clipTop = overflowY;
				m_pLayoutData->clipBottom = m_boundingBox.y;
			}
		}
	}

	CPaintManager& paintManager = CPaintManager::ref();
	const JobManager::EWorkerId workerId = gEnv->pJobManager->GetCurrentBatchWorkerId();
	CPaintManager::SCompiledStorage* pStorage = nullptr;
	if (static_cast<uint8>(workerId - 1) <= 0xFDu)
	{
		const size_t workerIndex = static_cast<uint8>(workerId - 1);
		pStorage = &paintManager.m_compiledStorageArray[workerIndex];
		if (pStorage->m_pWorkspace == nullptr)
		{
			pStorage->m_pWorkspace = new Terathon::Slug::LayoutWorkspace();
			pStorage->m_startFrameId = gEnv->pRenderer->GetFrameID();
		}
	}

	CAutoExclusiveAccessCheck accessCheck(pStorage != nullptr ? pStorage->m_accessCheck : paintManager.m_accessCheck, false);

	CryStringT<char> inputString;
	CryStringUtils::WStrToUTF8(m_str.c_str(), inputString);

	Terathon::Slug::LayoutWorkspace* pWorkspace = pStorage != nullptr ? pStorage->m_pWorkspace : nullptr;
	const Terathon::Slug::FontDesc fontDesc(m_fontHeader, 1.0f, 0.0f);
	const Terathon::Slug::CompiledText* pCompiledText = Terathon::Slug::CompileStringEx(1, &fontDesc, nullptr, m_pLayoutData, inputString.c_str(), m_maxStringLength, 0, pWorkspace);

	int totalVertexCount = 0;
	int totalTriangleCount = 0;
	int totalPlaceholderCount = 0;
	Terathon::Slug::LineData lineData[256];
	int lineCount = 1;

	if (!m_isMultiline)
	{
		Terathon::Slug::CountSlugEx(pCompiledText, nullptr, 1, &fontDesc, &totalVertexCount, &totalTriangleCount, &totalPlaceholderCount, nullptr);
	}
	else
	{
		const char* softBreakArray = " ";
		const char* hardBreakArray = "\n";
		const char* trimArray = " ";
		lineCount = Terathon::Slug::BreakMultiLineTextEx(pCompiledText, nullptr, 1, &fontDesc, lineBreakWidth, 3, softBreakArray, 1, hardBreakArray, 1, trimArray, 256, lineData, nullptr);
		Terathon::Slug::CountMultiLineTextEx(pCompiledText, nullptr, 1, &fontDesc, lineCount, lineData, &totalVertexCount, &totalTriangleCount, &totalPlaceholderCount, nullptr);
	}

	m_vertexCount = 0;
	m_triangleCount = 0;

	if (totalVertexCount > 0 || totalPlaceholderCount > 0)
	{
		const float* pMetrics = static_cast<const float*>(Terathon::Slug::GetFontKeyData(m_fontHeader, 0x4D545243));
		float capHeight = pMetrics[0];
		const int glyphIndex = Terathon::Slug::GetGlyphIndex(m_fontHeader, '0');
		const Terathon::Slug::GlyphData* pGlyphData = m_fontHeader->GetGlyphData(glyphIndex);
		if (glyphIndex != 0 && pGlyphData->boundingBox.max.y > capHeight)
		{
			capHeight *= 1.03f;
		}

		const Terathon::Point2D renderOffset(
			2.0f * m_offset.x,
			2.0f * m_offset.y + capHeight * m_pLayoutData->fontSize * m_pLayoutData->textScaleY);

		ResizeDataIfGreater(static_cast<uint32>(totalVertexCount), static_cast<uint32>(totalTriangleCount));
		SlugTextData* pTextData = static_cast<SlugTextData*>(m_data);
		pTextData->m_placeholder.resize(static_cast<size_t>(totalPlaceholderCount));

		Terathon::Slug::GeometryBuffer geometryBuffer;
		geometryBuffer.vertexType = 0;
		geometryBuffer.vertexIndex = 0;
		geometryBuffer.vertexPtr = pTextData->m_vertices.data();
		geometryBuffer.trianglePtr = pTextData->m_triangles.data();

		Terathon::Slug::PlaceholderBuffer placeholderBuffer;
		placeholderBuffer.placeholderData = pTextData->m_placeholder.data();

		if (m_isMultiline)
		{
			Terathon::Slug::BuildMultiLineTextEx(pCompiledText, nullptr, 1, &fontDesc, lineBreakWidth, lineCount, lineData, &renderOffset, &geometryBuffer, &placeholderBuffer, nullptr, nullptr);
		}
		else
		{
			Terathon::Slug::BuildSlugEx(pCompiledText, nullptr, 1, &fontDesc, &renderOffset, &geometryBuffer, &placeholderBuffer, nullptr, nullptr, nullptr);
		}

		m_vertexCount = static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - pTextData->m_vertices.data());
		m_triangleCount = static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - pTextData->m_triangles.data());
	}
}

Vec4_tpl<float> SPaintTextRenderObject::CalculateVerts(uint32 vertexIndex, float x, float y, float z, float w) const
{
	return Vec4_tpl<float>(x + m_offset.x, y + m_offset.y, z, w);
}

SPaintImageRenderObject::SPaintImageRenderObject()
	: m_flipHorizontal(false)
	, m_flipVertical(false)
	, m_posOffset(0.0f, 0.0f)
	, m_fillColor(255, 255, 255, 255)
{
	m_quadStart = Vec2_tpl<float>(0.0f, 0.0f);
	m_quadSize = Vec2_tpl<float>(0.0f, 0.0f);
	m_type = EBuildingBlocks_PaintObjectType::IMAGE;
	m_data = new SlugShapeData();
}

SPaintImageRenderObject::~SPaintImageRenderObject()
{
	if (m_data != nullptr)
	{
		delete static_cast<SlugShapeData*>(m_data);
		m_data = nullptr;
	}
}

void SPaintImageRenderObject::SetFilename(const CryStringT<char>& filename)
{
	m_filename = filename;
}

void SPaintImageRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	SPaintClippableShape::SetupShape(static_cast<SlugShapeData*>(m_data), *pClippingData, m_rotation, m_centre, m_vertexCount, m_triangleCount);
}

void SPaintImageRenderObject::AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& outVertices, std::vector<uint16, TempAllocator<uint16>>& outIndices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& outAACoords) const
{
	if (fabsf(m_quadSize.x) + fabsf(m_quadSize.y) <= 0.0003f)
	{
		return;
	}
	if (m_data->m_vertices.empty() || m_data->m_triangles.empty() || m_vertexCount == 0 || m_triangleCount == 0)
	{
		return;
	}

	const uint16 baseVertexIndex = static_cast<uint16>(outVertices.size());
	for (uint32 i = 0; i < m_vertexCount; ++i)
	{
		const Terathon::Slug::Vertex4U& srcVert = m_data->m_vertices[i];
		SVF_SLUG vertex;
		vertex.position = CalculateVerts(i, srcVert.position.x + m_posOffset.x, srcVert.position.y + m_posOffset.y, srcVert.position.z, srcVert.position.w);
		vertex.texcoord = srcVert.texcoord;
		if (m_flipHorizontal)
		{
			vertex.texcoord.x = 1.0f - vertex.texcoord.x;
		}
		if (m_flipVertical)
		{
			vertex.texcoord.y = 1.0f - vertex.texcoord.y;
		}
		vertex.jacobian = srcVert.jacobian;
		vertex.banding = srcVert.banding;
		vertex.color = CalculateColor(i, m_fillColor.b, m_fillColor.g, m_fillColor.r, m_fillColor.a);
		outVertices.push_back(vertex);
		outAACoords.emplace_back(0.0f, 0.0f, 0.0f, 0.0f);
	}

	for (uint32 i = 0; i < m_triangleCount; ++i)
	{
		const Terathon::Slug::Triangle16& tri = m_data->m_triangles[i];
		if (tri.index[0] < m_vertexCount && tri.index[1] < m_vertexCount && tri.index[2] < m_vertexCount)
		{
			outIndices.push_back(static_cast<uint16>(tri.index[0] + baseVertexIndex));
			outIndices.push_back(static_cast<uint16>(tri.index[1] + baseVertexIndex));
			outIndices.push_back(static_cast<uint16>(tri.index[2] + baseVertexIndex));
		}
	}
}

void SPaintImageRenderObject::DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	rResult.m_type = "SPaintImageRenderObject";
	rResult.m_description = "Paint Image Renderer";
}

SPaintSVGRenderObject::SPaintSVGRenderObject()
	: m_albumHeader(nullptr)
	, m_colorOverride(255, 255, 255, 255)
	, m_colorOverridden(false)
	, m_pictureIndex(0)
	, m_viewBoxScaler(0.0f, 0.0f, 1.0f, 1.0f)
	, m_mirrorVector(0.0f, 0.0f, 1.0f, 1.0f)
{
	m_type = EBuildingBlocks_PaintObjectType::SVG;
	m_data = new SlugVertexData();
}

bool SPaintSVGRenderObject::LoadPaintAlbumFile(const CryStringT<char>& filename)
{
	if (m_albumHeader != nullptr && m_filename.compareNoCase(filename) == 0)
	{
		return true;
	}
	CPaintManager::ref().ReleaseSlugFile(m_filename);
	m_filename = filename;
	m_albumHeader = CPaintManager::ref().GetAlbumHeader(m_filename);
	return m_albumHeader != nullptr;
}

void SPaintSVGRenderObject::DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	rResult.m_type = "SPaintSVGRenderObject";
	rResult.m_description = "SLUG SVG Renderer";
}

uint32 SPaintSVGRenderObject::GetPictureIndexCount() const
{
	return m_albumHeader != nullptr ? m_albumHeader->pictureCount : 0u;
}

bool SPaintSVGRenderObject::HasEvenOddRule() const
{
	return m_albumHeader != nullptr && (m_albumHeader->GetPictureData(0)->pictureFlags & 8u) != 0;
}

bool SPaintSVGRenderObject::HasGradients() const
{
	return m_albumHeader != nullptr && (m_albumHeader->GetPictureData(0)->pictureFlags & 4u) != 0;
}

bool SPaintSVGRenderObject::HasStrokes() const
{
	return m_albumHeader != nullptr && (m_albumHeader->GetPictureData(0)->pictureFlags & 2u) != 0;
}

Vec4_tpl<float> SPaintSVGRenderObject::GetViewBox(int32 pictureIndex) const
{
	if (m_albumHeader != nullptr)
	{
		if (pictureIndex < 0)
		{
			pictureIndex = static_cast<int32>(m_pictureIndex);
		}
		const Terathon::Slug::PictureData* pPictureData = m_albumHeader->GetPictureData(pictureIndex);
		return Vec4_tpl<float>(pPictureData->viewBox.min.x, pPictureData->viewBox.min.y, pPictureData->viewBox.max.x, pPictureData->viewBox.max.y);
	}
	return Vec4_tpl<float>(0.0f, 0.0f, 0.0f, 0.0f);
}

void SPaintSVGRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	if (m_albumHeader == nullptr)
	{
		return;
	}

	int totalVertexCount = 0;
	int totalTriangleCount = 0;
	Terathon::Slug::CountPicture(m_albumHeader, static_cast<int>(m_pictureIndex), 0x50504E49, &totalVertexCount, &totalTriangleCount, nullptr);
	if (totalTriangleCount == 0)
	{
		return;
	}

	ResizeDataIfGreater(static_cast<uint32>(totalVertexCount), static_cast<uint32>(totalTriangleCount));

	const Terathon::Vector2D renderScale(m_mirrorVector.z * m_viewBoxScaler.z, m_mirrorVector.w * m_viewBoxScaler.w);
	const Terathon::Point2D renderOffset(m_mirrorVector.x + m_viewBoxScaler.x, m_viewBoxScaler.y - m_mirrorVector.y);

	Terathon::Slug::GeometryBuffer geometryBuffer;
	geometryBuffer.vertexType = 0;
	geometryBuffer.vertexIndex = 0;
	geometryBuffer.vertexPtr = m_data->m_vertices.data();
	geometryBuffer.trianglePtr = m_data->m_triangles.data();

	Terathon::Slug::BuildPicture(m_albumHeader, static_cast<int>(m_pictureIndex), &renderOffset, &renderScale, 0x50504E49, &geometryBuffer, nullptr);

	m_vertexCount = static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - m_data->m_vertices.data());
	m_triangleCount = static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - m_data->m_triangles.data());

	for (uint32 i = 0; i < m_vertexCount; ++i)
	{
		Terathon::Slug::Vertex4U& vertex = m_data->m_vertices[i];
		const Color_tpl<uint8> srgbColor(vertex.color.red, vertex.color.green, vertex.color.blue, vertex.color.alpha);
		const Color_tpl<uint8> linearColor = BuildingBlocks_GammaToLinear(srgbColor);
		vertex.color.red = linearColor.r;
		vertex.color.green = linearColor.g;
		vertex.color.blue = linearColor.b;
		vertex.color.alpha = linearColor.a;
	}
}

UCol SPaintSVGRenderObject::CalculateColor(uint32 vertexIndex, uint8 r, uint8 g, uint8 b, uint8 a) const
{
	UCol result;
	if (m_colorOverridden)
	{
		result.bcolor[0] = m_colorOverride.r;
		result.bcolor[1] = m_colorOverride.g;
		result.bcolor[2] = m_colorOverride.b;
		result.bcolor[3] = static_cast<uint8>(std::min(255.0f, static_cast<float>(m_colorOverride.a) * (static_cast<float>(a) / 255.0f) * m_alpha));
	}
	else
	{
		result.bcolor[0] = r;
		result.bcolor[1] = g;
		result.bcolor[2] = b;
		result.bcolor[3] = static_cast<uint8>(std::min(255.0f, static_cast<float>(a) * m_alpha));
	}
	return result;
}

SPaintShapeRenderObject::SPaintShapeRenderObject()
	: m_currentPoint(0.0f, 0.0f)
{
	m_type = EBuildingBlocks_PaintObjectType::SHAPE;
	m_data = new SlugShapeData();
}

SPaintShapeRenderObject::~SPaintShapeRenderObject()
{
	if (m_data != nullptr)
	{
		delete static_cast<SlugShapeData*>(m_data);
		m_data = nullptr;
	}
}

void SPaintShapeRenderObject::MoveTo(float x, float y, bool newSegment)
{
	m_currentPoint.x = x;
	m_currentPoint.y = y;
}

void SPaintShapeRenderObject::MoveTo(const Vec2_tpl<float>& p, bool newSegment)
{
	MoveTo(p.x, p.y, newSegment);
}

void SPaintShapeRenderObject::LineTo(float x, float y)
{
	const float clampedX = std::isinf(x) ? 0.0f : x;
	const float clampedY = std::isinf(y) ? 0.0f : y;
	if (m_currentPoint.x == clampedX && m_currentPoint.y == clampedY)
	{
		return;
	}

	const Terathon::QuadraticBezier2D curve(
		Terathon::Point2D(m_currentPoint.x, m_currentPoint.y),
		Terathon::Point2D(clampedX, clampedY),
		Terathon::Point2D(clampedX, clampedY));
	m_currentPoint.x = clampedX;
	m_currentPoint.y = clampedY;
	static_cast<SlugShapeData*>(m_data)->m_curve.push_back(curve);
}

void SPaintShapeRenderObject::LineTo(const Vec2_tpl<float>& p)
{
	LineTo(p.x, p.y);
}

void SPaintShapeRenderObject::CurveTo(float cx, float cy, float ax, float ay)
{
	if (cx == m_currentPoint.x && cy == m_currentPoint.y && ax == m_currentPoint.x && ay == m_currentPoint.y)
	{
		return;
	}

	Terathon::QuadraticBezier2D curve(
		Terathon::Point2D(m_currentPoint.x, m_currentPoint.y),
		Terathon::Point2D(cx, cy),
		Terathon::Point2D(ax, ay));
	if (curve.CalculateCurveLength(0.0f, 1.0f) < 2.5f)
	{
		curve.p[1] = curve.p[2];
	}
	m_currentPoint.x = ax;
	m_currentPoint.y = ay;
	static_cast<SlugShapeData*>(m_data)->m_curve.push_back(curve);
}

void SPaintShapeRenderObject::CurveTo(const Vec2_tpl<float>& cp, const Vec2_tpl<float>& ap)
{
	CurveTo(cp.x, cp.y, ap.x, ap.y);
}

SPaintFillRenderObject::SPaintFillRenderObject()
	: m_fillData(nullptr)
{
	m_type = EBuildingBlocks_PaintObjectType::FILL;
	m_fillData = new SlugFillSegmentData();
}

SPaintFillRenderObject::~SPaintFillRenderObject()
{
	if (m_fillData != nullptr)
	{
		delete m_fillData;
		m_fillData = nullptr;
	}
}

void SPaintFillRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	EndDraw(*pClippingData);
}

bool SPaintFillRenderObject::IsType(EBuildingBlocks_PaintObjectType::Enum type) const
{
	return type == m_type || type == EBuildingBlocks_PaintObjectType::SHAPE;
}

void SPaintFillRenderObject::BeginDraw()
{
	static_cast<SlugShapeData*>(m_data)->m_curve.clear();
	m_currentPoint = Vec2_tpl<float>(0.0f, 0.0f);
	m_fillData->m_segmentArray.resize(1);
	Terathon::Slug::SetDefaultFillData(&std::get<2>(m_fillData->m_segmentArray[0]));
}

void SPaintFillRenderObject::EndDraw(const SBuildingBlocks_PaintClippingData& rClippingData)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	if (m_fillData->m_segmentArray.empty() || pShapeData->m_curve.empty())
	{
		pShapeData->m_vertices.clear();
		pShapeData->m_triangles.clear();
		m_vertexCount = 0;
		m_triangleCount = 0;
		return;
	}

	std::get<1>(m_fillData->m_segmentArray.back()) = static_cast<int>(pShapeData->m_curve.size());
	if (rClippingData.tlClipped || rClippingData.trClipped || rClippingData.blClipped || rClippingData.brClipped)
	{
		ClipCurveArray(rClippingData, m_rotation, m_centre);
	}

	const uint32 segmentCount = static_cast<uint32>(m_fillData->m_segmentArray.size());
	if (pShapeData->m_curve.size() < 2 || segmentCount == 0)
	{
		pShapeData->m_vertices.clear();
		pShapeData->m_triangles.clear();
		m_vertexCount = 0;
		m_triangleCount = 0;
		return;
	}

	if (!rClippingData.tlClipped && !rClippingData.trClipped && !rClippingData.blClipped && !rClippingData.brClipped)
	{
		for (uint32 i = 0; i < segmentCount; ++i)
		{
			std::tuple<int, int, Terathon::Slug::FillData>& segment = m_fillData->m_segmentArray[i];
			const int startIdx = std::get<0>(segment);
			const int endIdx = std::get<1>(segment);
			const Terathon::Box2D boundingBox = ShapeClippingHelper::CalculateFillBoundingBox(endIdx - startIdx, &pShapeData->m_curve[static_cast<size_t>(startIdx)]);
			if ((boundingBox.max.x - boundingBox.min.x) == 0.0f || (boundingBox.max.y - boundingBox.min.y) == 0.0f)
			{
				std::get<0>(segment) = std::get<1>(segment);
			}
		}
	}

	Terathon::Slug::Texel16 curveTextureData[4096];
	Terathon::Slug::Texel16 bandTextureData[4096];

	Terathon::Slug::TextureBuffer curveTextureBuffer;
	curveTextureBuffer.textureData = curveTextureData;
	curveTextureBuffer.textureType = 0x484C4634;
	curveTextureBuffer.textureSize = Terathon::Integer2D(4096, 1);
	curveTextureBuffer.writeLocation = Terathon::Integer2D(0, 0);

	Terathon::Slug::TextureBuffer bandTextureBuffer;
	bandTextureBuffer.textureData = bandTextureData;
	bandTextureBuffer.textureType = 0x484C4634;
	bandTextureBuffer.textureSize = Terathon::Integer2D(4096, 1);
	bandTextureBuffer.writeLocation = Terathon::Integer2D(0, 0);

	Terathon::Slug::GeometryBuffer geometryBuffer;
	geometryBuffer.vertexType = 0;

	if (segmentCount == 1)
	{
		std::tuple<int, int, Terathon::Slug::FillData>& segment = m_fillData->m_segmentArray[0];
		const int startIdx = std::get<0>(segment);
		const int endIdx = std::get<1>(segment);
		if (startIdx != endIdx)
		{
			int totalVertexCount = 0;
			int totalTriangleCount = 0;
			Terathon::Integer2D curveWriteLocation;
			Terathon::Integer2D bandWriteLocation;
			Terathon::Slug::CountFill(
				&std::get<2>(segment),
				static_cast<uint32>(endIdx - startIdx),
				&pShapeData->m_curve[static_cast<size_t>(startIdx)],
				curveTextureBuffer.textureSize,
				&curveWriteLocation,
				bandTextureBuffer.textureSize,
				&bandWriteLocation,
				&totalVertexCount,
				&totalTriangleCount,
				nullptr,
				nullptr);

			ResizeDataIfGreater(static_cast<uint32>(totalVertexCount), static_cast<uint32>(totalTriangleCount));
			geometryBuffer.vertexIndex = 0;
			geometryBuffer.vertexPtr = pShapeData->m_vertices.data();
			geometryBuffer.trianglePtr = pShapeData->m_triangles.data();

			Terathon::Slug::CreateFill(
				&std::get<2>(segment),
				static_cast<uint32>(endIdx - startIdx),
				&pShapeData->m_curve[static_cast<size_t>(startIdx)],
				&curveTextureBuffer,
				&bandTextureBuffer,
				&geometryBuffer,
				nullptr,
				nullptr,
				nullptr);

			m_vertexCount = static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - pShapeData->m_vertices.data());
			m_triangleCount = static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - pShapeData->m_triangles.data());
		}
	}
	else
	{
		m_vertexCount = 0;
		m_triangleCount = 0;
		for (uint32 i = 0; i < segmentCount; ++i)
		{
			std::tuple<int, int, Terathon::Slug::FillData>& segment = m_fillData->m_segmentArray[i];
			const int startIdx = std::get<0>(segment);
			const uint32 curveCount = static_cast<uint32>(std::get<1>(segment) - startIdx);
			CRY_ASSERT_MESSAGE(curveCount <= pShapeData->m_curve.size(), "[Building Blocks] Curve-Segment Mismatch. The total number of curves in a Paint fill segment should not exceed the total number of curves inputted!");
			if (curveCount >= 2)
			{
				int segVertexCount = 0;
				int segTriangleCount = 0;
				Terathon::Integer2D curveWriteLocation;
				Terathon::Integer2D bandWriteLocation;
				Terathon::Slug::CountFill(
					&std::get<2>(segment),
					curveCount,
					&pShapeData->m_curve[static_cast<size_t>(startIdx)],
					curveTextureBuffer.textureSize,
					&curveWriteLocation,
					bandTextureBuffer.textureSize,
					&bandWriteLocation,
					&segVertexCount,
					&segTriangleCount,
					nullptr,
					nullptr);

				if (segVertexCount != 0 && segTriangleCount != 0)
				{
					ResizeDataIfGreater(m_vertexCount + static_cast<uint32>(segVertexCount), m_triangleCount + static_cast<uint32>(segTriangleCount));
					geometryBuffer.vertexIndex = static_cast<int>(m_vertexCount);
					geometryBuffer.vertexPtr = &pShapeData->m_vertices[m_vertexCount];
					geometryBuffer.trianglePtr = &pShapeData->m_triangles[m_triangleCount];

					Terathon::Slug::CreateFill(
						&std::get<2>(segment),
						curveCount,
						&pShapeData->m_curve[static_cast<size_t>(startIdx)],
						&curveTextureBuffer,
						&bandTextureBuffer,
						&geometryBuffer,
						nullptr,
						nullptr,
						nullptr);

					m_vertexCount = static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - pShapeData->m_vertices.data());
					m_triangleCount = static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - pShapeData->m_triangles.data());
				}
			}
		}
	}

	m_fillData->m_segmentArray.clear();
	m_fillData->m_segmentArray.shrink_to_fit();
	pShapeData->m_curve.clear();
	pShapeData->m_curve.shrink_to_fit();

	if (curveTextureBuffer.writeLocation.x > 0)
	{
		const bool textureUpdated = CPaintManager::ref().UpdateTextureData(
			m_filename,
			static_cast<uint32>(curveTextureBuffer.writeLocation.x),
			1u,
			curveTextureData,
			true,
			static_cast<uint32>(bandTextureBuffer.writeLocation.x),
			1u,
			bandTextureData);
		CRY_ASSERT_MESSAGE(textureUpdated, "[BuildingBlocks] Texture Data does not exist for file '%s' in object '%s'", m_filename.c_str(), m_name.c_str());
	}
}

void SPaintFillRenderObject::MoveTo(float x, float y, bool newSegment)
{
	m_currentPoint.x = x;
	m_currentPoint.y = y;
	if (newSegment)
	{
		const int curveCount = static_cast<int>(static_cast<SlugShapeData*>(m_data)->m_curve.size());
		if (std::get<0>(m_fillData->m_segmentArray.back()) != curveCount)
		{
			std::get<1>(m_fillData->m_segmentArray.back()) = curveCount;
			std::tuple<int, int, Terathon::Slug::FillData> newSegmentData;
			memset(&std::get<2>(newSegmentData), 0, sizeof(Terathon::Slug::FillData));
			std::get<0>(newSegmentData) = curveCount;
			std::get<1>(newSegmentData) = 0;
			std::get<2>(newSegmentData) = std::get<2>(m_fillData->m_segmentArray.back());
			m_fillData->m_segmentArray.push_back(newSegmentData);
		}
	}
}

void SPaintFillRenderObject::MoveTo(const Vec2_tpl<float>& p, bool newSegment)
{
	MoveTo(p.x, p.y, newSegment);
}

void SPaintFillRenderObject::ClipCurveArray(const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre)
{
	const bool checkLeft = rClippingData.tlClipped && rClippingData.blClipped;
	const bool checkTop = rClippingData.tlClipped && rClippingData.trClipped;
	const bool checkRight = rClippingData.trClipped && rClippingData.brClipped;
	const bool checkBottom = rClippingData.blClipped && rClippingData.brClipped;
	const Terathon::Box2D clippingBox(
		Terathon::Point2D(rClippingData.clipRect.x, rClippingData.clipRect.y),
		Terathon::Point2D(rClippingData.clipRect.z, rClippingData.clipRect.w));

	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const bool hasRotation = rotation.w != 1.0f || rotation.v.x != 0.0f || rotation.v.y != 0.0f || rotation.v.z != 0.0f;
	if (hasRotation)
	{
		for (Terathon::QuadraticBezier2D& curve : pShapeData->m_curve)
		{
			ShapeClippingHelper::RotateCurve(curve, rotation, centre);
			for (int i = 0; i < 3; ++i)
			{
				curve.p[i].x += rClippingData.offset.x;
				curve.p[i].y += rClippingData.offset.y;
			}
		}
	}

	bool anyVisible = false;
	const uint32 segmentCount = static_cast<uint32>(m_fillData->m_segmentArray.size());
	for (uint32 i = 0; i < segmentCount; ++i)
	{
		std::tuple<int, int, Terathon::Slug::FillData>& segment = m_fillData->m_segmentArray[i];
		const int startIdx = std::get<0>(segment);
		const int endIdx = std::get<1>(segment);
		const Terathon::Box2D boundingBox = ShapeClippingHelper::CalculateFillBoundingBox(endIdx - startIdx, &pShapeData->m_curve[static_cast<size_t>(startIdx)]);

		if ((boundingBox.max.x - boundingBox.min.x) == 0.0f || (boundingBox.max.y - boundingBox.min.y) == 0.0f || !clippingBox.Intersection(boundingBox))
		{
			std::get<0>(segment) = std::get<1>(segment);
			continue;
		}

		anyVisible = true;
		if (!clippingBox.Contains(boundingBox))
		{
			if (checkLeft)
			{
				ClipHorizontal(rClippingData.clipRect.x, i, segmentCount, true);
			}
			if (checkRight)
			{
				ClipHorizontal(rClippingData.clipRect.z, i, segmentCount, false);
			}
			if (checkTop)
			{
				ClipVertical(rClippingData.clipRect.y, i, segmentCount, true);
			}
			if (checkBottom)
			{
				ClipVertical(rClippingData.clipRect.w, i, segmentCount, false);
			}
		}
	}

	if (!anyVisible)
	{
		pShapeData->m_curve.clear();
		return;
	}

	if (hasRotation)
	{
		const Quat_tpl<float> invRotation(-rotation.v.x, -rotation.v.y, -rotation.v.z, rotation.w);
		for (Terathon::QuadraticBezier2D& curve : pShapeData->m_curve)
		{
			for (int i = 0; i < 3; ++i)
			{
				curve.p[i].x -= rClippingData.offset.x;
				curve.p[i].y -= rClippingData.offset.y;
			}
			ShapeClippingHelper::RotateCurve(curve, invRotation, centre);
		}
	}
}

void SPaintFillRenderObject::SetFillColor(const Color_tpl<uint8>& colour)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const float r = static_cast<float>(colour.r) / 255.0f;
	const float g = static_cast<float>(colour.g) / 255.0f;
	const float b = static_cast<float>(colour.b) / 255.0f;
	const float a = static_cast<float>(colour.a) / 255.0f;

	if (pShapeData->m_curve.empty())
	{
		Terathon::Slug::FillData& fillData = std::get<2>(m_fillData->m_segmentArray[0]);
		fillData.fillColor = Terathon::ColorRGBA(r, g, b, a);
		fillData.gradientColor[0] = Terathon::ColorRGBA(r, g, b, a);
		fillData.gradientColor[1] = Terathon::ColorRGBA(r, g, b, a);
		fillData.gradientType = 0;
		return;
	}

	std::tuple<int, int, Terathon::Slug::FillData> newSegment;
	std::get<0>(newSegment) = static_cast<int>(pShapeData->m_curve.size());
	std::get<1>(newSegment) = 0;
	memset(&std::get<2>(newSegment), 0, sizeof(Terathon::Slug::FillData));
	Terathon::Slug::SetDefaultFillData(&std::get<2>(newSegment));

	Terathon::Slug::FillData& fillData = std::get<2>(newSegment);
	fillData.fillColor = Terathon::ColorRGBA(r, g, b, a);
	fillData.gradientColor[0] = Terathon::ColorRGBA(r, g, b, a);
	fillData.gradientColor[1] = Terathon::ColorRGBA(r, g, b, a);
	fillData.gradientType = 0;

	const Terathon::Slug::FillData& prevFill = std::get<2>(m_fillData->m_segmentArray.back());
	if (fillData.fillColor != prevFill.fillColor ||
		fillData.gradientType != prevFill.gradientType ||
		fillData.gradientColor[0] != prevFill.gradientColor[0] ||
		fillData.gradientColor[1] != prevFill.gradientColor[1])
	{
		std::get<1>(m_fillData->m_segmentArray.back()) = static_cast<int>(pShapeData->m_curve.size());
		m_fillData->m_segmentArray.push_back(newSegment);
	}
}

void SPaintFillRenderObject::SetFillLineGradient(const Color_tpl<uint8>& baseColour, const Color_tpl<uint8>& colourA, const Color_tpl<uint8>& colourB, const Vec2_tpl<float>& line)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const float br = static_cast<float>(baseColour.r) / 255.0f;
	const float bg = static_cast<float>(baseColour.g) / 255.0f;
	const float bb = static_cast<float>(baseColour.b) / 255.0f;
	const float ba = static_cast<float>(baseColour.a) / 255.0f;

	const float ar = static_cast<float>(colourA.r) / 255.0f;
	const float ag = static_cast<float>(colourA.g) / 255.0f;
	const float ab = static_cast<float>(colourA.b) / 255.0f;
	const float aa = static_cast<float>(colourA.a) / 255.0f;

	const float cr = static_cast<float>(colourB.r) / 255.0f;
	const float cg = static_cast<float>(colourB.g) / 255.0f;
	const float cb = static_cast<float>(colourB.b) / 255.0f;
	const float ca = static_cast<float>(colourB.a) / 255.0f;

	if (pShapeData->m_curve.empty())
	{
		Terathon::Slug::FillData& fillData = std::get<2>(m_fillData->m_segmentArray[0]);
		fillData.fillColor = Terathon::ColorRGBA(br, bg, bb, ba);
		fillData.gradientColor[0] = Terathon::ColorRGBA(ar, ag, ab, aa);
		fillData.gradientColor[1] = Terathon::ColorRGBA(cr, cg, cb, ca);
		fillData.gradientLine.x = line.x;
		fillData.gradientLine.y = line.y;
		fillData.gradientCircle.radius = 0.0f;
		fillData.gradientType = 0x4C494E52;
		return;
	}

	std::tuple<int, int, Terathon::Slug::FillData> newSegment;
	std::get<0>(newSegment) = static_cast<int>(pShapeData->m_curve.size());
	std::get<1>(newSegment) = 0;
	memset(&std::get<2>(newSegment), 0, sizeof(Terathon::Slug::FillData));
	Terathon::Slug::SetDefaultFillData(&std::get<2>(newSegment));

	Terathon::Slug::FillData& fillData = std::get<2>(newSegment);
	fillData.fillColor = Terathon::ColorRGBA(br, bg, bb, ba);
	fillData.gradientColor[0] = Terathon::ColorRGBA(ar, ag, ab, aa);
	fillData.gradientColor[1] = Terathon::ColorRGBA(cr, cg, cb, ca);
	fillData.gradientLine.x = line.x;
	fillData.gradientLine.y = line.y;
	fillData.gradientCircle.radius = 0.0f;
	fillData.gradientType = 0x4C494E52;

	const Terathon::Slug::FillData& prevFill = std::get<2>(m_fillData->m_segmentArray.back());
	if (fillData.fillColor != prevFill.fillColor ||
		fillData.gradientType != prevFill.gradientType ||
		fillData.gradientColor[0] != prevFill.gradientColor[0] ||
		fillData.gradientColor[1] != prevFill.gradientColor[1])
	{
		std::get<1>(m_fillData->m_segmentArray.back()) = static_cast<int>(pShapeData->m_curve.size());
		m_fillData->m_segmentArray.push_back(newSegment);
	}
}

void SPaintFillRenderObject::SetFillCircleGradient(const Color_tpl<uint8>& baseColour, const Color_tpl<uint8>& colourA, const Color_tpl<uint8>& colourB, const Vec2_tpl<float>& centre, float radius)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const float br = static_cast<float>(baseColour.r) / 255.0f;
	const float bg = static_cast<float>(baseColour.g) / 255.0f;
	const float bb = static_cast<float>(baseColour.b) / 255.0f;
	const float ba = static_cast<float>(baseColour.a) / 255.0f;

	const float ar = static_cast<float>(colourA.r) / 255.0f;
	const float ag = static_cast<float>(colourA.g) / 255.0f;
	const float ab = static_cast<float>(colourA.b) / 255.0f;
	const float aa = static_cast<float>(colourA.a) / 255.0f;

	const float cr = static_cast<float>(colourB.r) / 255.0f;
	const float cg = static_cast<float>(colourB.g) / 255.0f;
	const float cb = static_cast<float>(colourB.b) / 255.0f;
	const float ca = static_cast<float>(colourB.a) / 255.0f;

	if (pShapeData->m_curve.empty())
	{
		Terathon::Slug::FillData& fillData = std::get<2>(m_fillData->m_segmentArray[0]);
		fillData.fillColor = Terathon::ColorRGBA(br, bg, bb, ba);
		fillData.gradientColor[0] = Terathon::ColorRGBA(ar, ag, ab, aa);
		fillData.gradientColor[1] = Terathon::ColorRGBA(cr, cg, cb, ca);
		fillData.gradientCircle.center.x = centre.x;
		fillData.gradientCircle.center.y = centre.y;
		fillData.gradientCircle.radius = radius;
		fillData.gradientType = 0x5241444C;
		return;
	}

	std::tuple<int, int, Terathon::Slug::FillData> newSegment;
	std::get<0>(newSegment) = static_cast<int>(pShapeData->m_curve.size());
	std::get<1>(newSegment) = 0;
	memset(&std::get<2>(newSegment), 0, sizeof(Terathon::Slug::FillData));
	Terathon::Slug::SetDefaultFillData(&std::get<2>(newSegment));

	Terathon::Slug::FillData& fillData = std::get<2>(newSegment);
	fillData.fillColor = Terathon::ColorRGBA(br, bg, bb, ba);
	fillData.gradientColor[0] = Terathon::ColorRGBA(ar, ag, ab, aa);
	fillData.gradientColor[1] = Terathon::ColorRGBA(cr, cg, cb, ca);
	fillData.gradientCircle.center.x = centre.x;
	fillData.gradientCircle.center.y = centre.y;
	fillData.gradientCircle.radius = radius;
	fillData.gradientType = 0x5241444C;

	const Terathon::Slug::FillData& prevFill = std::get<2>(m_fillData->m_segmentArray.back());
	if (fillData.fillColor != prevFill.fillColor ||
		fillData.gradientType != prevFill.gradientType ||
		fillData.gradientColor[0] != prevFill.gradientColor[0] ||
		fillData.gradientColor[1] != prevFill.gradientColor[1])
	{
		std::get<1>(m_fillData->m_segmentArray.back()) = static_cast<int>(pShapeData->m_curve.size());
		m_fillData->m_segmentArray.push_back(newSegment);
	}
}

void SPaintFillRenderObject::DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	rResult.m_type = "PaintFillRenderObject";
	rResult.m_description = "SLUG Fill Shape Render Object";
}

void SPaintFillRenderObject::SetName(CryStringT<char> newName)
{
	m_name = newName;
	m_filename = m_name + "_Mat_Fill";
}

void SPaintFillRenderObject::ReverseShapeSegment(size_t index, size_t offset)
{
	CRY_ASSERT_MESSAGE(index < m_fillData->m_segmentArray.size(), "[Building Blocks] Segment does not exist!");
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	CRY_ASSERT_MESSAGE(std::get<0>(m_fillData->m_segmentArray[index]) + offset < pShapeData->m_curve.size(), "[Building Blocks] Vertex offset exceeds bounds of the curve array!");

	const size_t startIdx = static_cast<size_t>(std::get<0>(m_fillData->m_segmentArray[index])) + offset;
	const size_t endIdx = std::get<1>(m_fillData->m_segmentArray[index]) <= 0 ? pShapeData->m_curve.size() : static_cast<size_t>(std::get<1>(m_fillData->m_segmentArray[index]));
	std::reverse(pShapeData->m_curve.begin() + static_cast<ptrdiff_t>(startIdx), pShapeData->m_curve.begin() + static_cast<ptrdiff_t>(endIdx));

	for (size_t i = startIdx; i < endIdx; ++i)
	{
		std::swap(pShapeData->m_curve[i].p[0], pShapeData->m_curve[i].p[2]);
	}
}

void SPaintFillRenderObject::ClipHorizontal(float x, uint32 segmentIndex, uint32 segmentCount, bool left)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const uint32 startIdx = static_cast<uint32>(std::get<0>(m_fillData->m_segmentArray[segmentIndex]));
	const uint32 endIdx = static_cast<uint32>(std::get<1>(m_fillData->m_segmentArray[segmentIndex]));
	const uint32 curveCount = endIdx - startIdx;

	std::vector<Terathon::QuadraticBezier2D, TempAllocator<Terathon::QuadraticBezier2D>> tempSegment;
	tempSegment.reserve(curveCount);

	const float stepSize = 1.0f / 1024.0f;
	const float halfStep = 1.0f / 2048.0f;

	for (uint32 i = startIdx; i < endIdx; ++i)
	{
		const Terathon::QuadraticBezier2D& curve = pShapeData->m_curve[i];
		const Terathon::Box2D curveBox = curve.CalculateBoundingBox();
		const bool allInside = left ? (curveBox.min.x >= x) : (curveBox.max.x <= x);
		const bool allOutside = left ? (curveBox.max.x <= x) : (curveBox.min.x >= x);

		if (allInside)
		{
			tempSegment.push_back(curve);
		}
		else if (!allOutside)
		{
			bool wasInside = left ? (curve.p[0].x >= x) : (curve.p[0].x <= x);
			float entryT = 0.0f;
			for (uint32 step = 1; step <= 1024; ++step)
			{
				const float t = static_cast<float>(step) * stepSize;
				const float oneMinusT = 1.0f - t;
				const float px = oneMinusT * oneMinusT * curve.p[0].x + 2.0f * oneMinusT * t * curve.p[1].x + t * t * curve.p[2].x;
				const bool isInside = left ? (px >= x) : (px <= x);
				if (wasInside && !isInside)
				{
					const float exitT = t - halfStep;
					tempSegment.push_back(curve.CalculateSubcurve(entryT, exitT));
					wasInside = false;
				}
				else if (!wasInside && isInside)
				{
					entryT = t - halfStep;
					wasInside = true;
				}
			}
			if (wasInside)
			{
				tempSegment.push_back(curve.CalculateSubcurve(entryT, 1.0f));
			}
		}
	}

	FillClippingHelper::UpdateCurveArrayWithTemp(tempSegment, pShapeData->m_curve, m_fillData->m_segmentArray, curveCount, segmentIndex, segmentCount);
}

void SPaintFillRenderObject::ClipVertical(float y, const uint32 segmentIndex, const uint32 segmentCount, bool top)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const uint32 startIdx = static_cast<uint32>(std::get<0>(m_fillData->m_segmentArray[segmentIndex]));
	const uint32 endIdx = static_cast<uint32>(std::get<1>(m_fillData->m_segmentArray[segmentIndex]));
	const uint32 curveCount = endIdx - startIdx;

	std::vector<Terathon::QuadraticBezier2D, TempAllocator<Terathon::QuadraticBezier2D>> tempSegment;
	tempSegment.reserve(curveCount);

	const float stepSize = 1.0f / 1024.0f;
	const float halfStep = 1.0f / 2048.0f;

	for (uint32 i = startIdx; i < endIdx; ++i)
	{
		const Terathon::QuadraticBezier2D& curve = pShapeData->m_curve[i];
		const Terathon::Box2D curveBox = curve.CalculateBoundingBox();
		const bool allInside = top ? (curveBox.min.y >= y) : (curveBox.max.y <= y);
		const bool allOutside = top ? (curveBox.max.y <= y) : (curveBox.min.y >= y);

		if (allInside)
		{
			tempSegment.push_back(curve);
		}
		else if (!allOutside)
		{
			bool wasInside = top ? (curve.p[0].y >= y) : (curve.p[0].y <= y);
			float entryT = 0.0f;
			for (uint32 step = 1; step <= 1024; ++step)
			{
				const float t = static_cast<float>(step) * stepSize;
				const float oneMinusT = 1.0f - t;
				const float py = oneMinusT * oneMinusT * curve.p[0].y + 2.0f * oneMinusT * t * curve.p[1].y + t * t * curve.p[2].y;
				const bool isInside = top ? (py >= y) : (py <= y);
				if (wasInside && !isInside)
				{
					const float exitT = t - halfStep;
					tempSegment.push_back(curve.CalculateSubcurve(entryT, exitT));
					wasInside = false;
				}
				else if (!wasInside && isInside)
				{
					entryT = t - halfStep;
					wasInside = true;
				}
			}
			if (wasInside)
			{
				tempSegment.push_back(curve.CalculateSubcurve(entryT, 1.0f));
			}
		}
	}

	FillClippingHelper::UpdateCurveArrayWithTemp(tempSegment, pShapeData->m_curve, m_fillData->m_segmentArray, curveCount, segmentIndex, segmentCount);
}

SPaintStrokeRenderObject::SPaintStrokeRenderObject()
	: m_strokeData(nullptr)
	, m_strokeExtent(1.0f)
{
	m_type = EBuildingBlocks_PaintObjectType::STROKE;
	m_strokeData = new SlugStrokeSegmentData();
}

SPaintStrokeRenderObject::~SPaintStrokeRenderObject()
{
	if (m_strokeData != nullptr)
	{
		for (std::tuple<int, int, bool, Terathon::Slug::StrokeData>& segment : m_strokeData->m_segmentArray)
		{
			Terathon::Slug::StrokeData& strokeData = std::get<3>(segment);
			if (strokeData.dashArray != nullptr)
			{
				delete[] strokeData.dashArray;
				strokeData.dashArray = nullptr;
			}
		}
		delete m_strokeData;
		m_strokeData = nullptr;
	}
}

void SPaintStrokeRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	EndDraw(*pClippingData);
}

void SPaintStrokeRenderObject::BeginDraw()
{
	static_cast<SlugShapeData*>(m_data)->m_curve.clear();
	for (std::tuple<int, int, bool, Terathon::Slug::StrokeData>& segment : m_strokeData->m_segmentArray)
	{
		Terathon::Slug::StrokeData& strokeData = std::get<3>(segment);
		if (strokeData.dashArray != nullptr)
		{
			delete[] strokeData.dashArray;
			strokeData.dashArray = nullptr;
		}
	}
	m_strokeData->m_segmentArray.clear();
	m_currentPoint = Vec2_tpl<float>(0.0f, 0.0f);
	m_strokeExtent = 1.0f;
	m_strokeData->m_segmentArray.resize(1);
	Terathon::Slug::SetDefaultStrokeData(&std::get<3>(m_strokeData->m_segmentArray[0]));
}

void SPaintStrokeRenderObject::EndDraw(const SBuildingBlocks_PaintClippingData& rClippingData)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	if (m_strokeData->m_segmentArray.empty() || pShapeData->m_curve.empty() || fabsf(m_strokeExtent) < FLT_EPSILON)
	{
		m_strokeData->m_segmentArray.clear();
		m_strokeData->m_segmentArray.shrink_to_fit();
		pShapeData->m_curve.clear();
		pShapeData->m_curve.shrink_to_fit();
		pShapeData->m_vertices.clear();
		pShapeData->m_triangles.clear();
		m_vertexCount = 0;
		m_triangleCount = 0;
		return;
	}

	std::get<1>(m_strokeData->m_segmentArray.back()) = static_cast<int>(pShapeData->m_curve.size());
	if (m_strokeExtent != -1.0f && m_strokeExtent != 1.0f)
	{
		ApplyStrokeExtents();
	}

	ClipCurveArray(rClippingData, m_rotation, m_centre);

	if (pShapeData->m_curve.empty())
	{
		m_strokeData->m_segmentArray.clear();
		m_strokeData->m_segmentArray.shrink_to_fit();
		pShapeData->m_curve.clear();
		pShapeData->m_curve.shrink_to_fit();
		pShapeData->m_vertices.clear();
		pShapeData->m_triangles.clear();
		m_vertexCount = 0;
		m_triangleCount = 0;
		return;
	}

	Terathon::Slug::Texel32 textureData[1024];
	Terathon::Slug::TextureBuffer textureBuffer;
	textureBuffer.textureData = textureData;
	textureBuffer.textureType = 0x464C5434;
	textureBuffer.textureSize = Terathon::Integer2D(1024, 1);
	textureBuffer.writeLocation = Terathon::Integer2D(0, 0);

	Terathon::Slug::GeometryBuffer geometryBuffer;
	geometryBuffer.vertexType = 0;

	const uint32 segmentCount = static_cast<uint32>(m_strokeData->m_segmentArray.size());
	if (segmentCount == 1)
	{
		std::tuple<int, int, bool, Terathon::Slug::StrokeData>& segment = m_strokeData->m_segmentArray[0];
		const int startIdx = std::get<0>(segment);
		const int endIdx = std::get<1>(segment);
		if (startIdx != endIdx)
		{
			const uint32 curveCount = static_cast<uint32>(endIdx - startIdx);
			const bool closed = std::get<2>(segment);
			int totalVertexCount = 0;
			int totalTriangleCount = 0;
			Terathon::Integer2D writeLocation;

			Terathon::Slug::CountStroke(
				&std::get<3>(segment),
				closed,
				curveCount,
				&pShapeData->m_curve[static_cast<size_t>(startIdx)],
				textureBuffer.textureSize,
				&writeLocation,
				&totalVertexCount,
				&totalTriangleCount,
				nullptr);

			ResizeDataIfGreater(static_cast<uint32>(totalVertexCount), static_cast<uint32>(totalTriangleCount));
			geometryBuffer.vertexIndex = 0;
			geometryBuffer.vertexPtr = pShapeData->m_vertices.data();
			geometryBuffer.trianglePtr = pShapeData->m_triangles.data();

			Terathon::Slug::CreateStroke(
				&std::get<3>(segment),
				closed,
				curveCount,
				&pShapeData->m_curve[static_cast<size_t>(startIdx)],
				&textureBuffer,
				&geometryBuffer,
				nullptr,
				nullptr);

			m_vertexCount = static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - pShapeData->m_vertices.data());
			m_triangleCount = static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - pShapeData->m_triangles.data());
		}
	}
	else if (segmentCount > 1)
	{
		m_vertexCount = 0;
		m_triangleCount = 0;
		for (uint32 i = 0; i < segmentCount; ++i)
		{
			std::tuple<int, int, bool, Terathon::Slug::StrokeData>& segment = m_strokeData->m_segmentArray[i];
			const uint32 startIdx = static_cast<uint32>(std::get<0>(segment));
			const uint32 curveCount = static_cast<uint32>(std::get<1>(segment)) - startIdx;
			CRY_ASSERT_MESSAGE(curveCount <= pShapeData->m_curve.size(), "[Building Blocks] Curve-Segment Mismatch. The total number of curves in a Paint stroke segment should not exceed the total number of curves inputted!");
			if (curveCount != 0)
			{
				const bool closed = std::get<2>(segment);
				int segVertexCount = 0;
				int segTriangleCount = 0;
				Terathon::Integer2D writeLocation;

				Terathon::Slug::CountStroke(
					&std::get<3>(segment),
					closed,
					curveCount,
					&pShapeData->m_curve[startIdx],
					textureBuffer.textureSize,
					&writeLocation,
					&segVertexCount,
					&segTriangleCount,
					nullptr);

				ResizeDataIfGreater(m_vertexCount + static_cast<uint32>(segVertexCount), m_triangleCount + static_cast<uint32>(segTriangleCount));
				geometryBuffer.vertexIndex = static_cast<int>(m_vertexCount);
				geometryBuffer.vertexPtr = &pShapeData->m_vertices[m_vertexCount];
				geometryBuffer.trianglePtr = &pShapeData->m_triangles[m_triangleCount];

				Terathon::Slug::CreateStroke(
					&std::get<3>(segment),
					closed,
					curveCount,
					&pShapeData->m_curve[startIdx],
					&textureBuffer,
					&geometryBuffer,
					nullptr,
					nullptr);

				m_vertexCount += static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - &pShapeData->m_vertices[m_vertexCount]);
				m_triangleCount += static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - &pShapeData->m_triangles[m_triangleCount]);
			}
		}
	}

	m_strokeData->m_segmentArray.clear();
	m_strokeData->m_segmentArray.shrink_to_fit();
	pShapeData->m_curve.clear();
	pShapeData->m_curve.shrink_to_fit();

	if (textureBuffer.writeLocation.x > 0)
	{
		const bool textureUpdated = CPaintManager::ref().UpdateTextureData(
			m_filename,
			static_cast<uint32>(textureBuffer.writeLocation.x),
			1u,
			textureData,
			false,
			1u,
			1u,
			textureData);
		CRY_ASSERT_MESSAGE(textureUpdated, "[BuildingBlocks] Texture Data does not exist for %s", m_name.c_str());
	}
}

void SPaintStrokeRenderObject::MoveTo(float x, float y, bool newSegment)
{
	m_currentPoint.x = x;
	m_currentPoint.y = y;
	if (newSegment)
	{
		const int curveCount = static_cast<int>(static_cast<SlugShapeData*>(m_data)->m_curve.size());
		if (std::get<0>(m_strokeData->m_segmentArray.back()) != curveCount)
		{
			std::get<1>(m_strokeData->m_segmentArray.back()) = curveCount;
			std::tuple<int, int, bool, Terathon::Slug::StrokeData> newSegmentData;
			std::get<0>(newSegmentData) = curveCount;
			std::get<1>(newSegmentData) = 0;
			std::get<2>(newSegmentData) = std::get<2>(m_strokeData->m_segmentArray.back());
			std::get<3>(newSegmentData) = std::get<3>(m_strokeData->m_segmentArray.back());
			m_strokeData->m_segmentArray.push_back(newSegmentData);
		}
	}
}

void SPaintStrokeRenderObject::MoveTo(const Vec2_tpl<float>& p, bool newSegment)
{
	MoveTo(p.x, p.y, newSegment);
}

void SPaintStrokeRenderObject::ClipCurveArray(const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre)
{
	if (!rClippingData.tlClipped && !rClippingData.trClipped && !rClippingData.blClipped && !rClippingData.brClipped)
	{
		return;
	}

	const bool checkLeft = rClippingData.tlClipped && rClippingData.blClipped;
	const bool checkTop = rClippingData.tlClipped && rClippingData.trClipped;
	const bool checkRight = rClippingData.trClipped && rClippingData.brClipped;
	const bool checkBottom = rClippingData.blClipped && rClippingData.brClipped;
	const Terathon::Box2D clippingBox(
		Terathon::Point2D(rClippingData.clipRect.x, rClippingData.clipRect.y),
		Terathon::Point2D(rClippingData.clipRect.z, rClippingData.clipRect.w));

	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const bool hasRotation = rotation.w != 1.0f || rotation.v.x != 0.0f || rotation.v.y != 0.0f || rotation.v.z != 0.0f;
	if (hasRotation)
	{
		for (Terathon::QuadraticBezier2D& curve : pShapeData->m_curve)
		{
			ShapeClippingHelper::RotateCurve(curve, rotation, centre);
			for (int i = 0; i < 3; ++i)
			{
				curve.p[i].x += rClippingData.offset.x;
				curve.p[i].y += rClippingData.offset.y;
			}
		}
	}

	const Terathon::Box2D boundingBox = ShapeClippingHelper::CalculateFillBoundingBox(static_cast<int>(pShapeData->m_curve.size()), pShapeData->m_curve.data());
	if (!clippingBox.Intersection(boundingBox))
	{
		pShapeData->m_curve.clear();
		return;
	}

	if (!clippingBox.Contains(boundingBox))
	{
		uint32 segmentIndex = 0;
		uint32 segmentCount = static_cast<uint32>(m_strokeData->m_segmentArray.size());
		for (uint32 i = 0; i < pShapeData->m_curve.size(); ++i)
		{
			while (segmentIndex + 1 < segmentCount && static_cast<uint32>(std::get<1>(m_strokeData->m_segmentArray[segmentIndex])) <= i)
			{
				++segmentIndex;
			}

			Terathon::QuadraticBezier2D& curve = pShapeData->m_curve[i];
			const Terathon::Box2D curveBox = curve.CalculateBoundingBox();
			if (clippingBox.Contains(curveBox))
			{
				continue;
			}

			uint8 startFlags = 0;
			if (!clippingBox.Contains(curve.p[0]))
			{
				if (checkLeft && curve.p[0].x <= rClippingData.clipRect.x)
				{
					startFlags |= CollideLeft;
				}
				if (checkTop && curve.p[0].y <= rClippingData.clipRect.y)
				{
					startFlags |= CollideTop;
				}
				if (checkRight && curve.p[0].x >= rClippingData.clipRect.z)
				{
					startFlags |= CollideRight;
				}
				if (checkBottom && curve.p[0].y >= rClippingData.clipRect.w)
				{
					startFlags |= CollideBottom;
				}
			}

			if (!clippingBox.Intersection(curve.CalculateBoundingBox()))
			{
				segmentCount = static_cast<uint32>(RemoveCurve(segmentIndex, i));
				continue;
			}

			const float stepSize = 1.0f / 1024.0f;
			for (uint32 step = 1; step <= 1024; ++step)
			{
				const float t = static_cast<float>(step) * stepSize;
				const float oneMinusT = 1.0f - t;
				const float oneMinusT2 = oneMinusT * oneMinusT;
				const float twoOneMinusTT = 2.0f * oneMinusT * t;
				const float t2 = t * t;
				const float px = oneMinusT2 * curve.p[0].x + twoOneMinusTT * curve.p[1].x + t2 * curve.p[2].x;
				const float py = oneMinusT2 * curve.p[0].y + twoOneMinusTT * curve.p[1].y + t2 * curve.p[2].y;

				uint8 currFlags = 0;
				if (checkLeft && px <= rClippingData.clipRect.x)
				{
					currFlags |= CollideLeft;
				}
				if (checkTop && py <= rClippingData.clipRect.y)
				{
					currFlags |= CollideTop;
				}
				if (checkRight && px >= rClippingData.clipRect.z)
				{
					currFlags |= CollideRight;
				}
				if (checkBottom && py >= rClippingData.clipRect.w)
				{
					currFlags |= CollideBottom;
				}

				if (currFlags != startFlags)
				{
					const Terathon::QuadraticBezier2D newCurve = curve.CalculateSubcurve(0.0f, t);
					if (step == 1024)
					{
						segmentCount = static_cast<uint32>(RemoveCurve(segmentIndex, i));
						startFlags = currFlags;
					}
					else
					{
						const Terathon::QuadraticBezier2D nextCurve = curve.CalculateSubcurve(t, 1.0f);
						pShapeData->m_curve.insert(pShapeData->m_curve.begin() + static_cast<ptrdiff_t>(i + 1), nextCurve);
						std::get<1>(m_strokeData->m_segmentArray[segmentIndex]) += 1;
						for (uint32 s = segmentIndex + 1; s < segmentCount; ++s)
						{
							std::get<0>(m_strokeData->m_segmentArray[s]) += 1;
							std::get<1>(m_strokeData->m_segmentArray[s]) += 1;
						}
						pShapeData->m_curve[i] = newCurve;
					}
					break;
				}
			}

			if (startFlags != 0)
			{
				segmentCount = static_cast<uint32>(RemoveCurve(segmentIndex, i));
			}
		}
	}

	if (hasRotation && !pShapeData->m_curve.empty())
	{
		const Quat_tpl<float> invRotation(-rotation.v.x, -rotation.v.y, -rotation.v.z, rotation.w);
		for (Terathon::QuadraticBezier2D& curve : pShapeData->m_curve)
		{
			for (int i = 0; i < 3; ++i)
			{
				curve.p[i].x -= rClippingData.offset.x;
				curve.p[i].y -= rClippingData.offset.y;
			}
			ShapeClippingHelper::RotateCurve(curve, invRotation, centre);
		}
	}
}

void SPaintStrokeRenderObject::SetLineStyle(bool closedPath, float lineWidth, const Color_tpl<uint8>& colour, EBuildingBlocks_PaintLineSettings::ELineJoins lineJoins, EBuildingBlocks_PaintLineSettings::ELineCap lineCap, float miterLimit, const std::vector<float>& dashArray, float dashOffset)
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const bool isEmpty = pShapeData->m_curve.empty();

	Terathon::Slug::StrokeData localStrokeData;
	memset(&localStrokeData, 0, sizeof(localStrokeData));
	Terathon::Slug::SetDefaultStrokeData(&localStrokeData);

	Terathon::Slug::StrokeData* pStrokeData = &localStrokeData;
	if (isEmpty)
	{
		std::get<2>(m_strokeData->m_segmentArray[0]) = closedPath;
		pStrokeData = &std::get<3>(m_strokeData->m_segmentArray[0]);
	}

	pStrokeData->strokeWidth = lineWidth;
	pStrokeData->strokeColor = Terathon::ColorRGBA(
		static_cast<float>(colour.r) / 255.0f,
		static_cast<float>(colour.g) / 255.0f,
		static_cast<float>(colour.b) / 255.0f,
		static_cast<float>(colour.a) / 255.0f);
	pStrokeData->miterLimit = 0.0f;

	if (lineJoins == EBuildingBlocks_PaintLineSettings::LineJoin_Round)
	{
		pStrokeData->strokeJoinType = 0x524F4E44;
	}
	else if (lineJoins == EBuildingBlocks_PaintLineSettings::LineJoin_Bevel)
	{
		pStrokeData->strokeJoinType = 0x4245564C;
	}
	else if (lineJoins == EBuildingBlocks_PaintLineSettings::LineJoin_Miter)
	{
		pStrokeData->miterLimit = miterLimit;
		pStrokeData->strokeJoinType = 0;
	}

	if (lineCap == EBuildingBlocks_PaintLineSettings::LineCap_Round)
	{
		pStrokeData->strokeCapType = 0x524F4E44;
	}
	else
	{
		switch (lineCap)
		{
		case EBuildingBlocks_PaintLineSettings::LineCap_None:
			pStrokeData->strokeCapType = 0x464C4154;
			break;
		case EBuildingBlocks_PaintLineSettings::LineCap_Square:
			pStrokeData->strokeCapType = 0x53515541;
			break;
		case EBuildingBlocks_PaintLineSettings::LineCap_Triangle:
			pStrokeData->strokeCapType = 0x54524941;
			break;
		default:
			break;
		}
	}

	pStrokeData->dashOffset = dashOffset;
	if (dashArray.empty())
	{
		pStrokeData->dashCount = 0;
		if (pStrokeData->dashArray != nullptr)
		{
			delete[] pStrokeData->dashArray;
			pStrokeData->dashArray = nullptr;
		}
	}
	else
	{
		pStrokeData->dashCount = static_cast<int>(dashArray.size());
		pStrokeData->dashArray = dashArray.data();
	}

	if (!isEmpty)
	{
		std::tuple<int, int, bool, Terathon::Slug::StrokeData>& prevSegment = m_strokeData->m_segmentArray.back();
		const Terathon::Slug::StrokeData& prevStroke = std::get<3>(prevSegment);
		if (std::get<2>(prevSegment) != closedPath ||
			pStrokeData->dashCount != prevStroke.dashCount ||
			pStrokeData->dashArray != nullptr ||
			pStrokeData->dashOffset != prevStroke.dashOffset ||
			pStrokeData->miterLimit != prevStroke.miterLimit ||
			pStrokeData->strokeCapType != prevStroke.strokeCapType ||
			pStrokeData->strokeJoinType != prevStroke.strokeJoinType ||
			pStrokeData->strokeColor != prevStroke.strokeColor ||
			pStrokeData->strokeWidth != prevStroke.strokeWidth)
		{
			const int curveCount = static_cast<int>(pShapeData->m_curve.size());
			std::get<1>(prevSegment) = curveCount;
			std::tuple<int, int, bool, Terathon::Slug::StrokeData> newSegment;
			std::get<0>(newSegment) = curveCount;
			std::get<1>(newSegment) = 0;
			std::get<2>(newSegment) = closedPath;
			std::get<3>(newSegment) = localStrokeData;
			m_strokeData->m_segmentArray.push_back(newSegment);
		}
	}
}

void SPaintStrokeRenderObject::DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	rResult.m_type = "PaintLineRenderObject";
	rResult.m_description = "SLUG Line Shape Render Object";
}

void SPaintStrokeRenderObject::SetName(CryStringT<char> newName)
{
	m_name = newName;
	m_filename = m_name + "_Mat_Line";
}

void SPaintStrokeRenderObject::ReverseShapeSegment(size_t index, size_t offset)
{
	CRY_ASSERT_MESSAGE(index < m_strokeData->m_segmentArray.size(), "[Building Blocks] Segment does not exist!");
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	CRY_ASSERT_MESSAGE(std::get<0>(m_strokeData->m_segmentArray[index]) + offset < pShapeData->m_curve.size(), "[Building Blocks] Vertex offset exceeds bounds of the curve array!");

	const size_t startIdx = static_cast<size_t>(std::get<0>(m_strokeData->m_segmentArray[index])) + offset;
	const size_t endIdx = static_cast<size_t>(std::get<1>(m_strokeData->m_segmentArray[index]));
	std::reverse(pShapeData->m_curve.begin() + static_cast<ptrdiff_t>(startIdx), pShapeData->m_curve.begin() + static_cast<ptrdiff_t>(endIdx));

	for (size_t i = startIdx; i < endIdx; ++i)
	{
		std::swap(pShapeData->m_curve[i].p[0], pShapeData->m_curve[i].p[2]);
	}
}

size_t SPaintStrokeRenderObject::RemoveCurve(uint32 segmentIndex, uint32 i)
{
	std::get<2>(m_strokeData->m_segmentArray[segmentIndex]) = false;
	if (static_cast<int>(i) == std::get<0>(m_strokeData->m_segmentArray[segmentIndex]))
	{
		++std::get<0>(m_strokeData->m_segmentArray[segmentIndex]);
	}
	else if (static_cast<int>(i) == std::get<1>(m_strokeData->m_segmentArray[segmentIndex]))
	{
		--std::get<1>(m_strokeData->m_segmentArray[segmentIndex]);
	}
	else
	{
		std::get<1>(m_strokeData->m_segmentArray[segmentIndex]) = static_cast<int>(i);
		std::tuple<int, int, bool, Terathon::Slug::StrokeData> newSegment;
		std::get<0>(newSegment) = static_cast<int>(i + 1);
		std::get<2>(newSegment) = false;
		std::get<3>(newSegment) = std::get<3>(m_strokeData->m_segmentArray[segmentIndex]);

		const uint32 nextSegmentIndex = segmentIndex + 1;
		if (nextSegmentIndex >= m_strokeData->m_segmentArray.size())
		{
			std::get<1>(newSegment) = static_cast<int>(static_cast<SlugShapeData*>(m_data)->m_curve.size());
			m_strokeData->m_segmentArray.push_back(newSegment);
		}
		else
		{
			std::get<1>(newSegment) = std::get<0>(m_strokeData->m_segmentArray[nextSegmentIndex]);
			m_strokeData->m_segmentArray.emplace(m_strokeData->m_segmentArray.begin() + static_cast<ptrdiff_t>(nextSegmentIndex), newSegment);
		}
	}
	return m_strokeData->m_segmentArray.size();
}

void SPaintStrokeRenderObject::ApplyStrokeExtents()
{
	SlugShapeData* pShapeData = static_cast<SlugShapeData*>(m_data);
	const bool isNegative = m_strokeExtent < 0.0f;
	const uint32 segmentCount = static_cast<uint32>(m_strokeData->m_segmentArray.size());

	for (uint32 i = 0; i < segmentCount; ++i)
	{
		std::tuple<int, int, bool, Terathon::Slug::StrokeData>& segment = m_strokeData->m_segmentArray[i];
		const uint32 curveStart = static_cast<uint32>(std::get<0>(segment));
		const uint32 curveEnd = static_cast<uint32>(std::get<1>(segment));
		CRY_ASSERT_MESSAGE(curveEnd - curveStart <= pShapeData->m_curve.size(), "[Building Blocks] Curve-Segment Mismatch. The total number of curves in a Paint stroke segment should not exceed the total number of curves inputted!");

		float totalLength = 0.0f;
		for (uint32 idx = curveStart; idx < curveEnd; ++idx)
		{
			totalLength += pShapeData->m_curve[idx].CalculateCurveLength(0.0f, 1.0f);
		}

		if (isNegative)
		{
			const float targetLength = -m_strokeExtent * totalLength;
			float accumLength = 0.0f;
			for (int idx = static_cast<int>(curveEnd) - 1; idx >= static_cast<int>(curveStart); --idx)
			{
				const float curveLength = pShapeData->m_curve[static_cast<size_t>(idx)].CalculateCurveLength(0.0f, 1.0f);
				accumLength += curveLength;
				if (accumLength > targetLength)
				{
					const float t = 1.0f - ((curveLength - (accumLength - targetLength)) / curveLength);
					pShapeData->m_curve[static_cast<size_t>(idx)] = pShapeData->m_curve[static_cast<size_t>(idx)].CalculateSubcurve(t, 1.0f);
					std::get<0>(segment) = idx;
					break;
				}
			}
		}
		else
		{
			const float targetLength = m_strokeExtent * totalLength;
			float accumLength = 0.0f;
			for (uint32 idx = curveStart; idx < curveEnd; ++idx)
			{
				const float curveLength = pShapeData->m_curve[idx].CalculateCurveLength(0.0f, 1.0f);
				accumLength += curveLength;
				if (accumLength > targetLength)
				{
					const float t = (curveLength - (accumLength - targetLength)) / curveLength;
					pShapeData->m_curve[idx] = pShapeData->m_curve[idx].CalculateSubcurve(0.0f, t);
					std::get<1>(segment) = static_cast<int>(idx + 1);
					break;
				}
			}
		}
	}
}

SPaintMovieRenderObject::SPaintMovieRenderObject()
	: m_videoHandle()
{
	m_quadStart = Vec2_tpl<float>(0.0f, 0.0f);
	m_quadSize = Vec2_tpl<float>(0.0f, 0.0f);
	m_type = EBuildingBlocks_PaintObjectType::MOVIE;
	m_videoHandle.value = 0;
	m_data = new SlugShapeData();
}

SPaintMovieRenderObject::~SPaintMovieRenderObject()
{
	if (m_data != nullptr)
	{
		delete static_cast<SlugShapeData*>(m_data);
		m_data = nullptr;
	}
}

void SPaintMovieRenderObject::SetFilename(const CryStringT<char>& filename)
{
	m_filename = filename;
}

void SPaintMovieRenderObject::UpdateRenderInfo(const SBuildingBlocks_PaintClippingData* pClippingData, const Vec3_tpl<float>& contentSize)
{
	SPaintClippableShape::SetupShape(static_cast<SlugShapeData*>(m_data), *pClippingData, m_rotation, m_centre, m_vertexCount, m_triangleCount);
}

void SPaintMovieRenderObject::AddTriangles(std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& outVertices, std::vector<uint16, TempAllocator<uint16>>& outIndices, std::vector<Vec4f16, TempAllocator<Vec4f16>>& outAACoords) const
{
	if (m_videoHandle.value == 0)
	{
		return;
	}
	if (fabsf(m_quadSize.x) + fabsf(m_quadSize.y) <= 0.0003f)
	{
		return;
	}
	if (m_data->m_vertices.empty() || m_data->m_triangles.empty() || m_vertexCount == 0 || m_triangleCount == 0)
	{
		return;
	}

	const uint16 baseVertexIndex = static_cast<uint16>(outVertices.size());
	for (uint32 i = 0; i < m_vertexCount; ++i)
	{
		const Terathon::Slug::Vertex4U& srcVert = m_data->m_vertices[i];
		SVF_SLUG vertex;
		vertex.position = CalculateVerts(i, srcVert.position.x, srcVert.position.y, srcVert.position.z, srcVert.position.w);
		vertex.texcoord = srcVert.texcoord;
		vertex.jacobian = srcVert.jacobian;
		vertex.banding = srcVert.banding;
		vertex.color = CalculateColor(i, srcVert.color.blue, srcVert.color.green, srcVert.color.red, srcVert.color.alpha);
		outVertices.push_back(vertex);
		outAACoords.emplace_back(0.0f, 0.0f, 0.0f, 0.0f);
	}

	for (uint32 i = 0; i < m_triangleCount; ++i)
	{
		const Terathon::Slug::Triangle16& tri = m_data->m_triangles[i];
		if (tri.index[0] < m_vertexCount && tri.index[1] < m_vertexCount && tri.index[2] < m_vertexCount)
		{
			outIndices.push_back(static_cast<uint16>(tri.index[0] + baseVertexIndex));
			outIndices.push_back(static_cast<uint16>(tri.index[1] + baseVertexIndex));
			outIndices.push_back(static_cast<uint16>(tri.index[2] + baseVertexIndex));
		}
	}
}

void SPaintMovieRenderObject::DebugGUI_OnFetchInfo(DebugGuiUser::SPaint_Info& rResult) const
{
	rResult.m_type = "SPaintMovieRenderObject";
	rResult.m_description = "Paint Movie Renderer";
}

void SPaintClippableShape::SetupShape(SlugShapeData* data, const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rRotation, const Vec3_tpl<float>& rCentre, uint32& rVertexCount, uint32& rTriangleCount)
{
	Terathon::Slug::Texel16 curveTextureData[4096];
	Terathon::Slug::Texel16 bandTextureData[4096];

	Terathon::Slug::TextureBuffer curveTextureBuffer;
	curveTextureBuffer.textureData = curveTextureData;
	curveTextureBuffer.textureType = 0x484C4634;
	curveTextureBuffer.textureSize = Terathon::Integer2D(4096, 1);
	curveTextureBuffer.writeLocation = Terathon::Integer2D(0, 0);

	Terathon::Slug::TextureBuffer bandTextureBuffer;
	bandTextureBuffer.textureData = bandTextureData;
	bandTextureBuffer.textureType = 0x484C4634;
	bandTextureBuffer.textureSize = Terathon::Integer2D(4096, 1);
	bandTextureBuffer.writeLocation = Terathon::Integer2D(0, 0);

	Terathon::Slug::FillData fillData;
	memset(&fillData, 0, sizeof(fillData));
	Terathon::Slug::SetDefaultFillData(&fillData);
	fillData.fillColor.SetHexString("#FFFFFFFF");

	data->m_curve.clear();
	if (data->m_curve.capacity() < 4)
	{
		data->m_curve.reserve(4);
	}

	const Terathon::Point2D topLeft(m_quadStart.x, m_quadStart.y);
	const Terathon::Point2D topRight(m_quadStart.x + m_quadSize.x, m_quadStart.y);
	const Terathon::Point2D bottomRight(m_quadStart.x + m_quadSize.x, m_quadStart.y + m_quadSize.y);
	const Terathon::Point2D bottomLeft(m_quadStart.x, m_quadStart.y + m_quadSize.y);

	data->m_curve.emplace_back(topLeft, topRight, topRight);
	data->m_curve.emplace_back(topRight, bottomRight, bottomRight);
	data->m_curve.emplace_back(bottomRight, bottomLeft, bottomLeft);
	data->m_curve.emplace_back(bottomLeft, topLeft, topLeft);

	ClipCurveArray(data, rClippingData, rRotation, rCentre);

	int totalVertexCount = 0;
	int totalTriangleCount = 0;
	Terathon::Integer2D curveWriteLocation;
	Terathon::Integer2D bandWriteLocation;
	Terathon::Slug::CountFill(
		&fillData,
		static_cast<uint32>(data->m_curve.size()),
		data->m_curve.data(),
		curveTextureBuffer.textureSize,
		&curveWriteLocation,
		bandTextureBuffer.textureSize,
		&bandWriteLocation,
		&totalVertexCount,
		&totalTriangleCount,
		nullptr,
		nullptr);

	if (data->m_vertices.size() < static_cast<size_t>(totalVertexCount))
	{
		data->m_vertices.resize(static_cast<size_t>(totalVertexCount));
	}
	if (data->m_triangles.size() < static_cast<size_t>(totalTriangleCount))
	{
		data->m_triangles.resize(static_cast<size_t>(totalTriangleCount));
	}

	Terathon::Slug::GeometryBuffer geometryBuffer;
	geometryBuffer.vertexType = 0;
	geometryBuffer.vertexIndex = 0;
	geometryBuffer.vertexPtr = data->m_vertices.data();
	geometryBuffer.trianglePtr = data->m_triangles.data();

	Terathon::Slug::CreateFill(
		&fillData,
		static_cast<uint32>(data->m_curve.size()),
		data->m_curve.data(),
		&curveTextureBuffer,
		&bandTextureBuffer,
		&geometryBuffer,
		nullptr,
		nullptr,
		nullptr);

	rVertexCount = static_cast<uint32>(static_cast<Terathon::Slug::Vertex4U*>(geometryBuffer.vertexPtr) - data->m_vertices.data());
	rTriangleCount = static_cast<uint32>(static_cast<Terathon::Slug::Triangle16*>(geometryBuffer.trianglePtr) - data->m_triangles.data());

	for (Terathon::Slug::Vertex4U& vertex : data->m_vertices)
	{
		vertex.texcoord.x = (vertex.position.x - m_quadStart.x) / m_quadSize.x;
		vertex.texcoord.y = (vertex.position.y - m_quadStart.y) / m_quadSize.y;
		vertex.texcoord.z = 0.0f;
		vertex.texcoord.w = 0.0f;
	}
}

void SPaintClippableShape::ClipCurveArray(SlugShapeData* data, const SBuildingBlocks_PaintClippingData& rClippingData, const Quat_tpl<float>& rotation, const Vec3_tpl<float>& centre)
{
	const Terathon::Box2D clippingBox(
		Terathon::Point2D(rClippingData.clipRect.x, rClippingData.clipRect.y),
		Terathon::Point2D(rClippingData.clipRect.z, rClippingData.clipRect.w));

	const bool hasRotation = rotation.w != 1.0f || rotation.v.x != 0.0f || rotation.v.y != 0.0f || rotation.v.z != 0.0f;
	if (hasRotation)
	{
		for (Terathon::QuadraticBezier2D& curve : data->m_curve)
		{
			ShapeClippingHelper::RotateCurve(curve, rotation, centre);
			for (int i = 0; i < 3; ++i)
			{
				curve.p[i].x += rClippingData.offset.x;
				curve.p[i].y += rClippingData.offset.y;
			}
		}
	}

	const Terathon::Box2D boundingBox = ShapeClippingHelper::CalculateFillBoundingBox(static_cast<int>(data->m_curve.size()), data->m_curve.data());
	if ((boundingBox.max.x - boundingBox.min.x) == 0.0f || (boundingBox.max.y - boundingBox.min.y) == 0.0f || !clippingBox.Intersection(boundingBox))
	{
		data->m_curve.clear();
		return;
	}

	if (!clippingBox.Contains(boundingBox))
	{
		const bool checkLeft = rClippingData.tlClipped && rClippingData.blClipped;
		const bool checkTop = (rClippingData.tlClipped && rClippingData.trClipped) || boundingBox.max.x > clippingBox.max.x;
		const bool checkRight = rClippingData.trClipped && rClippingData.brClipped;
		const bool checkBottom = (rClippingData.blClipped && rClippingData.brClipped) || boundingBox.max.y > clippingBox.max.y;

		if (checkLeft)
		{
			ClipHorizontal(data, rClippingData.clipRect.x, true);
		}
		if (checkRight)
		{
			ClipHorizontal(data, rClippingData.clipRect.z, false);
		}
		if (checkTop)
		{
			ClipVertical(data, rClippingData.clipRect.y, true);
		}
		if (checkBottom)
		{
			ClipVertical(data, rClippingData.clipRect.w, false);
		}
	}

	if (hasRotation && !data->m_curve.empty())
	{
		const Quat_tpl<float> invRotation(-rotation.v.x, -rotation.v.y, -rotation.v.z, rotation.w);
		for (Terathon::QuadraticBezier2D& curve : data->m_curve)
		{
			for (int i = 0; i < 3; ++i)
			{
				curve.p[i].x -= rClippingData.offset.x;
				curve.p[i].y -= rClippingData.offset.y;
			}
			ShapeClippingHelper::RotateCurve(curve, invRotation, centre);
		}
	}
}

void SPaintClippableShape::ClipHorizontal(SlugShapeData* data, float x, bool left)
{
	const size_t curveCount = data->m_curve.size();
	std::vector<Terathon::QuadraticBezier2D, TempAllocator<Terathon::QuadraticBezier2D>> tempSegment;
	tempSegment.reserve(curveCount);

	const float stepSize = 1.0f / 1024.0f;
	const float halfStep = 1.0f / 2048.0f;

	for (size_t i = 0; i < curveCount; ++i)
	{
		const Terathon::QuadraticBezier2D& curve = data->m_curve[i];
		const Terathon::Box2D curveBox = curve.CalculateBoundingBox();
		const bool allInside = left ? (curveBox.min.x >= x) : (curveBox.max.x <= x);
		const bool allOutside = left ? (curveBox.max.x <= x) : (curveBox.min.x >= x);

		if (allInside)
		{
			tempSegment.push_back(curve);
		}
		else if (!allOutside)
		{
			bool wasInside = left ? (curve.p[0].x >= x) : (curve.p[0].x <= x);
			float entryT = 0.0f;
			for (uint32 step = 1; step <= 1024; ++step)
			{
				const float t = static_cast<float>(step) * stepSize;
				const float oneMinusT = 1.0f - t;
				const float px = oneMinusT * oneMinusT * curve.p[0].x + 2.0f * oneMinusT * t * curve.p[1].x + t * t * curve.p[2].x;
				const bool isInside = left ? (px >= x) : (px <= x);
				if (wasInside && !isInside)
				{
					const float exitT = t - halfStep;
					tempSegment.push_back(curve.CalculateSubcurve(entryT, exitT));
					wasInside = false;
				}
				else if (!wasInside && isInside)
				{
					entryT = t - halfStep;
					wasInside = true;
				}
			}
			if (wasInside)
			{
				tempSegment.push_back(curve.CalculateSubcurve(entryT, 1.0f));
			}
		}
	}

	data->m_curve.resize(tempSegment.size());
	for (size_t i = 0; i < tempSegment.size(); ++i)
	{
		data->m_curve[i] = tempSegment[i];
	}
}

void SPaintClippableShape::ClipVertical(SlugShapeData* data, float y, bool top)
{
	const size_t curveCount = data->m_curve.size();
	std::vector<Terathon::QuadraticBezier2D, TempAllocator<Terathon::QuadraticBezier2D>> tempSegment;
	tempSegment.reserve(curveCount);

	const float stepSize = 1.0f / 1024.0f;
	const float halfStep = 1.0f / 2048.0f;

	for (size_t i = 0; i < curveCount; ++i)
	{
		const Terathon::QuadraticBezier2D& curve = data->m_curve[i];
		const Terathon::Box2D curveBox = curve.CalculateBoundingBox();
		const bool allInside = top ? (curveBox.min.y >= y) : (curveBox.max.y <= y);
		const bool allOutside = top ? (curveBox.max.y <= y) : (curveBox.min.y >= y);

		if (allInside)
		{
			tempSegment.push_back(curve);
		}
		else if (!allOutside)
		{
			bool wasInside = top ? (curve.p[0].y >= y) : (curve.p[0].y <= y);
			float entryT = 0.0f;
			for (uint32 step = 1; step <= 1024; ++step)
			{
				const float t = static_cast<float>(step) * stepSize;
				const float oneMinusT = 1.0f - t;
				const float py = oneMinusT * oneMinusT * curve.p[0].y + 2.0f * oneMinusT * t * curve.p[1].y + t * t * curve.p[2].y;
				const bool isInside = top ? (py >= y) : (py <= y);
				if (wasInside && !isInside)
				{
					const float exitT = t - halfStep;
					tempSegment.push_back(curve.CalculateSubcurve(entryT, exitT));
					wasInside = false;
				}
				else if (!wasInside && isInside)
				{
					entryT = t - halfStep;
					wasInside = true;
				}
			}
			if (wasInside)
			{
				tempSegment.push_back(curve.CalculateSubcurve(entryT, 1.0f));
			}
		}
	}

	data->m_curve.resize(tempSegment.size());
	for (size_t i = 0; i < tempSegment.size(); ++i)
	{
		data->m_curve[i] = tempSegment[i];
	}
}

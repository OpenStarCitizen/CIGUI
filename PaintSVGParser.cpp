#include "StdAfx.h"
#include "PaintSVGParser.h"

#include "BuildingBlocks/BuildingBlocks_CustomShapePaintRenderer.h"

#include <CryCore/Crc32.h>
#include <CryGame/BuildingBlocks/PaintDrawCommands.h>
#include <CrySystem/XML/IXml.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksSVGUpdateListener.h>
#include <ICIGUI/IEntityComponentUIPaintRenderNode.h>

#include <cctype>
#include <cfloat>
#include <cmath>
#include <cstdlib>
#include <cstring>

CPaintSVGParser* CPaintSVGParser::s_svgParserInstance = nullptr;

namespace
{
	ColorB GammaToLinearColor(const ColorB& color)
	{
		return BuildingBlocks_GammaToLinear(color);
	}

	bool Matrix33IsNotIdentity(const Matrix33& mat)
	{
		const float l1Diff =
			fabsf(1.0f - mat.m00) + fabsf(mat.m01) + fabsf(mat.m02) +
			fabsf(mat.m10) + fabsf(1.0f - mat.m11) + fabsf(mat.m12) +
			fabsf(mat.m20) + fabsf(mat.m21) + fabsf(1.0f - mat.m22);
		return l1Diff != 0.0f;
	}

	Vec2 TransformPoint2D(const Matrix33& mat, const Vec2& point)
	{
		return Vec2(
			mat.m00 * point.x + mat.m01 * point.y + mat.m02,
			mat.m10 * point.x + mat.m11 * point.y + mat.m12);
	}

	void ExtractNumbers(const stack_string& str, size_t startOffset, char delimiter, std::vector<float, TempAllocator<float>>& outValues)
	{
		const size_t length = str.length();
		size_t cursor = startOffset;
		while (cursor < length)
		{
			const size_t nextDelim = str.find(delimiter, cursor);
			if (nextDelim == stack_string::npos)
			{
				const stack_string token = str.substr(cursor, length - cursor);
				if (!token.empty())
				{
					outValues.push_back(static_cast<float>(strtod(token.c_str(), nullptr)));
				}
				break;
			}
			const stack_string token = str.substr(cursor, nextDelim - cursor);
			if (!token.empty())
			{
				outValues.push_back(static_cast<float>(strtod(token.c_str(), nullptr)));
			}
			cursor = nextDelim + 1;
		}
	}
}

void SPaintSVGCommandBatch::PushSetFillColorCommand(const ColorB& color, EBuildingBlocks_ColorStyle::Enum colorStyle)
{
	SFillColorCommand& fillCmd = m_cmdSetFillColorList.emplace_back();
	fillCmd.m_mainColour = color;
	fillCmd.m_colorStyle = colorStyle;

	m_drawCommandInput.reserve(m_drawCommandInput.size() + 1);
	m_drawCommandInput.emplace_back(SPaintSVGDrawCommandInput::FILL, Vec2(ZERO), Vec2(ZERO));
}

void SPaintSVGCommandBatch::PushStrokeLineStyleCommand(
	float lineWidth,
	const ColorB& color,
	EBuildingBlocks_ColorStyle::Enum colorStyle,
	EBuildingBlocks_PaintLineSettings::ELineJoins lineJoins,
	EBuildingBlocks_PaintLineSettings::ELineCap lineCap,
	float miterLimit)
{
	SLineStyleCommand& strokeCmd = m_cmdSetLineStyleList.emplace_back();
	strokeCmd.m_lineWidth = lineWidth;
	strokeCmd.m_mainColour = color;
	strokeCmd.m_colorStyle = colorStyle;
	strokeCmd.m_lineJoins = lineJoins;
	strokeCmd.m_lineCap = lineCap;
	strokeCmd.m_miterLimit = miterLimit;

	m_drawCommandInput.reserve(m_drawCommandInput.size() + 1);
	m_drawCommandInput.emplace_back(SPaintSVGDrawCommandInput::STROKE, Vec2(ZERO), Vec2(ZERO));
}

void SPaintSVGCommandBatch::ApplyDrawCommands(
	const TPaintObjectHandle& fillHandle,
	const TPaintObjectHandle& strokeHandle,
	IEntityComponentUIPaintRenderNode& rService,
	const IBuildingBlocksCanvasEnvironment& rEnv,
	const SBuildingBlocks_StyleDef* pStyleDef,
	const Matrix33& viewBoxScaler,
	const Vec2& viewBoxDimensions,
	const Matrix33& mirrorTransform,
	const Vec3& contentSize,
	EBuildingBlocks_SVGScalingBehavior::Enum scalingBehavior,
	bool calculateNineSlice,
	float nineSliceScale,
	float nineSliceLeft,
	float nineSliceRight,
	float nineSliceTop,
	float nineSliceBottom,
	bool overrideColor,
	const ColorB& newColor) const
{
	if (m_drawCommandInput.empty())
	{
		return;
	}

	bool isXStretch = false;
	if (scalingBehavior == EBuildingBlocks_SVGScalingBehavior::StretchXY ||
		scalingBehavior == EBuildingBlocks_SVGScalingBehavior::StretchX)
	{
		isXStretch = nineSliceLeft < nineSliceRight;
	}

	bool isYStretch = false;
	if (scalingBehavior == EBuildingBlocks_SVGScalingBehavior::StretchXY ||
		scalingBehavior == EBuildingBlocks_SVGScalingBehavior::StretchY)
	{
		isYStretch = nineSliceTop < nineSliceBottom;
	}

	const bool calcNineSlice = calculateNineSlice && (isXStretch || isYStretch);
	const float lX = nineSliceLeft * viewBoxDimensions.x;
	const float rX = nineSliceRight * viewBoxDimensions.x;
	const float tY = nineSliceTop * viewBoxDimensions.y;
	const float bY = nineSliceBottom * viewBoxDimensions.y;

	SPaintSVGDrawCommandInput transformedInput;
	int32 currentFillColorCmd = -1;
	int32 currentLineStyleCmd = -1;
	bool bDoFill = false;
	bool bDoStroke = false;
	bool bFirstMove = true;

	for (const SPaintSVGDrawCommandInput& cmdInput : m_drawCommandInput)
	{
		switch (cmdInput.m_type)
		{
		case SPaintSVGDrawCommandInput::NEXT:
		{
			bDoFill = false;
			bDoStroke = false;
			bFirstMove = true;
			break;
		}
		case SPaintSVGDrawCommandInput::FILL:
		{
			const int32 prevFillIdx = currentFillColorCmd;
			++currentFillColorCmd;
			bDoFill = true;

			if (overrideColor)
			{
				const uint8 cmdAlpha = m_cmdSetFillColorList[currentFillColorCmd].m_mainColour.a;
				if (prevFillIdx == -1 || cmdAlpha != m_cmdSetFillColorList[prevFillIdx].m_mainColour.a)
				{
					ColorB fillColor = newColor;
					fillColor.a = static_cast<uint8>((static_cast<float>(newColor.a) / 255.0f) * static_cast<float>(cmdAlpha));
					const SBuildingBlocks_PaintSetFillColorCommand cmd(GammaToLinearColor(fillColor));
					rService.AddPaintCommand(fillHandle, cmd);
				}
			}
			else
			{
				const SFillColorCommand& fillData = m_cmdSetFillColorList[currentFillColorCmd];
				ColorB resolvedColor = fillData.m_mainColour;
				if (pStyleDef && fillData.m_colorStyle != EBuildingBlocks_ColorStyle::LAST)
				{
					if (const SBuildingBlocks_ColorStyleDef* pColorStyleDef = pStyleDef->m_colorStyles[fillData.m_colorStyle])
					{
						resolvedColor = pColorStyleDef->GetColor(rEnv, 0);
						resolvedColor.a = fillData.m_mainColour.a;
					}
				}
				const SBuildingBlocks_PaintSetFillColorCommand cmd(GammaToLinearColor(resolvedColor));
				rService.AddPaintCommand(fillHandle, cmd);
			}
			break;
		}
		case SPaintSVGDrawCommandInput::STROKE:
		{
			++currentLineStyleCmd;
			bDoStroke = true;

			const SLineStyleCommand& strokeData = m_cmdSetLineStyleList[currentLineStyleCmd];
			ColorB resolvedColor = strokeData.m_mainColour;
			if (overrideColor)
			{
				resolvedColor = newColor;
				resolvedColor.a = static_cast<uint8>((static_cast<float>(newColor.a) / 255.0f) * static_cast<float>(strokeData.m_mainColour.a));
			}
			else if (pStyleDef && strokeData.m_colorStyle != EBuildingBlocks_ColorStyle::LAST)
			{
				if (const SBuildingBlocks_ColorStyleDef* pColorStyleDef = pStyleDef->m_colorStyles[strokeData.m_colorStyle])
				{
					resolvedColor = pColorStyleDef->GetColor(rEnv, 0);
					resolvedColor.a = strokeData.m_mainColour.a;
				}
			}

			const SBuildingBlocks_PaintSetLineStyleCommand cmd(
				strokeData.m_lineWidth,
				GammaToLinearColor(resolvedColor),
				strokeData.m_lineJoins,
				strokeData.m_lineCap,
				strokeData.m_miterLimit);
			rService.AddPaintCommand(strokeHandle, cmd);
			break;
		}
		case SPaintSVGDrawCommandInput::MOVE:
		{
			ApplyTransforms(
				cmdInput,
				transformedInput,
				viewBoxScaler,
				mirrorTransform,
				isXStretch,
				isYStretch,
				contentSize,
				viewBoxDimensions,
				calcNineSlice,
				nineSliceScale,
				lX,
				rX,
				tY,
				bY);

			const SBuildingBlocks_PaintMoveToCommand cmd(transformedInput.m_pos, bFirstMove);
			if (bDoFill)
			{
				rService.AddPaintCommand(fillHandle, cmd);
			}
			if (bDoStroke)
			{
				rService.AddPaintCommand(strokeHandle, cmd);
			}
			bFirstMove = false;
			break;
		}
		case SPaintSVGDrawCommandInput::LINE:
		{
			ApplyTransforms(
				cmdInput,
				transformedInput,
				viewBoxScaler,
				mirrorTransform,
				isXStretch,
				isYStretch,
				contentSize,
				viewBoxDimensions,
				calcNineSlice,
				nineSliceScale,
				lX,
				rX,
				tY,
				bY);

			const SBuildingBlocks_PaintLineToCommand cmd(transformedInput.m_pos);
			if (bDoFill)
			{
				rService.AddPaintCommand(fillHandle, cmd);
			}
			if (bDoStroke)
			{
				rService.AddPaintCommand(strokeHandle, cmd);
			}
			break;
		}
		case SPaintSVGDrawCommandInput::CURVE:
		{
			ApplyTransforms(
				cmdInput,
				transformedInput,
				viewBoxScaler,
				mirrorTransform,
				isXStretch,
				isYStretch,
				contentSize,
				viewBoxDimensions,
				calcNineSlice,
				nineSliceScale,
				lX,
				rX,
				tY,
				bY);

			const SBuildingBlocks_PaintCurveToCommand cmd(transformedInput.m_pos, transformedInput.m_cpos);
			if (bDoFill)
			{
				rService.AddPaintCommand(fillHandle, cmd);
			}
			if (bDoStroke)
			{
				rService.AddPaintCommand(strokeHandle, cmd);
			}
			break;
		}
		default:
			break;
		}
	}
}

void SPaintSVGCommandBatch::ApplyTransforms(
	const SPaintSVGDrawCommandInput& rCommandInput,
	SPaintSVGDrawCommandInput& transformedInput,
	const Matrix33& viewBoxScaler,
	const Matrix33& mirrorTransform,
	const bool& isXStretch,
	const bool& isYStretch,
	const Vec3& contentSize,
	const Vec2& viewBoxDimensions,
	const bool& calcNineSlice,
	const float& nineSliceScale,
	const float& lX,
	const float& rX,
	const float& tY,
	const float& bY) const
{
	float scale = 1.0f;
	if (calcNineSlice && nineSliceScale > FLT_EPSILON)
	{
		scale = nineSliceScale;
	}

	Matrix33 viewScaler = viewBoxScaler;
	const float scaledViewX = viewBoxDimensions.x * scale;
	const float scaledViewY = viewBoxDimensions.y * scale;
	const float diffX = contentSize.x - scaledViewX;
	const float diffY = contentSize.y - scaledViewY;

	if (calcNineSlice)
	{
		viewScaler.m00 *= scale;
		if (isXStretch || scale != 1.0f)
		{
			if (rCommandInput.m_pos.x < lX)
			{
				viewScaler.m00 = scale;
			}
			else if (rCommandInput.m_pos.x < rX)
			{
				if (scale != 1.0f && viewBoxDimensions.x > FLT_EPSILON)
				{
					const float targetX = (isXStretch ? contentSize.x : viewBoxDimensions.x) - viewScaler.m00 * viewBoxDimensions.x + scaledViewX;
					const float offsetX = (viewBoxDimensions.x - scaledViewX) * 0.5f + viewScaler.m02 - rCommandInput.m_pos.x;
					viewScaler.m02 = (rCommandInput.m_pos.x * targetX / viewBoxDimensions.x) + offsetX;
				}
			}
			else
			{
				viewScaler.m00 = scale;
				viewScaler.m02 += isXStretch ? diffX : (viewBoxDimensions.x - scaledViewX);
			}
		}

		viewScaler.m11 *= scale;
		if (isYStretch || scale != 1.0f)
		{
			if (rCommandInput.m_pos.y < tY)
			{
				viewScaler.m11 = scale;
			}
			else if (rCommandInput.m_pos.y < bY)
			{
				if (scale != 1.0f && viewBoxDimensions.y > FLT_EPSILON)
				{
					const float targetY = (isYStretch ? contentSize.y : viewBoxDimensions.y) - viewScaler.m11 * viewBoxDimensions.y + scaledViewY;
					const float offsetY = (viewBoxDimensions.y - scaledViewY) * 0.5f + viewScaler.m12 - rCommandInput.m_pos.y;
					viewScaler.m12 = (rCommandInput.m_pos.y * targetY / viewBoxDimensions.y) + offsetY;
				}
			}
			else
			{
				viewScaler.m11 = scale;
				viewScaler.m12 += isYStretch ? diffY : (viewBoxDimensions.y - scaledViewY);
			}
		}
	}

	transformedInput.m_type = rCommandInput.m_type;
	transformedInput.m_pos = rCommandInput.m_pos;
	transformedInput.m_cpos = rCommandInput.m_cpos;

	if (Matrix33IsNotIdentity(viewScaler))
	{
		transformedInput.m_pos = TransformPoint2D(viewScaler, transformedInput.m_pos);
		transformedInput.m_cpos = TransformPoint2D(viewScaler, transformedInput.m_cpos);
	}

	if (Matrix33IsNotIdentity(mirrorTransform))
	{
		transformedInput.m_pos = TransformPoint2D(mirrorTransform, transformedInput.m_pos);
		transformedInput.m_cpos = TransformPoint2D(mirrorTransform, transformedInput.m_cpos);
	}
}

const SPaintSVGCommandBatch* SPaintAnimatedSVGElementData::GetDrawCommands(float playhead) const
{
	if (m_drawCommandFrames.empty())
	{
		return nullptr;
	}

	float clampedPlayhead = playhead;
	if (clampedPlayhead < 0.0f)
	{
		clampedPlayhead = 0.0f;
	}
	else if (clampedPlayhead > 1.0f)
	{
		clampedPlayhead = 1.0f;
	}

	const size_t maxIndex = m_drawCommandFrames.size() - 1;
	const size_t frameIndex = static_cast<size_t>(std::round(static_cast<double>(clampedPlayhead) * static_cast<double>(maxIndex)));
	if (frameIndex < m_drawCommandFrames.size())
	{
		return m_drawCommandFrames[frameIndex];
	}
	return nullptr;
}

void CPaintSVGParser::Initialize()
{
	if (gEnv && gEnv->pSystem)
	{
		if (ISystemEventDispatcher* pDispatcher = gEnv->pSystem->GetISystemEventDispatcher())
		{
			pDispatcher->RegisterListener(this, "CPaintSVGParser::Initialize");
		}
	}
}

void CPaintSVGParser::ShutDown()
{
	if (s_svgParserInstance)
	{
		delete s_svgParserInstance;
		s_svgParserInstance = nullptr;
	}
}

CPaintSVGParser* CPaintSVGParser::GetInstance()
{
	if (!s_svgParserInstance)
	{
		s_svgParserInstance = new CPaintSVGParser();
		s_svgParserInstance->Initialize();
	}
	return s_svgParserInstance;
}

void CPaintSVGParser::OnFileChange(const SFileChangeInfo& fileInfo)
{
	CRY_ASSERT(m_initJobState.IsJobDone());

	const uint32 hash = MakeHash(fileInfo.filename.c_str());
	const EFileChangeType changeType = fileInfo.changeType;

	if (changeType == IFileChangeListener::eChangeType_Modified ||
		changeType == IFileChangeListener::eChangeType_Deleted ||
		changeType == IFileChangeListener::eChangeType_Created ||
		changeType == IFileChangeListener::eChangeType_RenamedOldName ||
		changeType == IFileChangeListener::eChangeType_RenamedNewName)
	{
		const std::unordered_map<uint32, SPaintSVGElementDataBase*>::iterator it = m_SVGElements.find(hash);
		if (it != m_SVGElements.end())
		{
			delete it->second;
			m_SVGElements.erase(it);
		}
	}

	if (changeType == IFileChangeListener::eChangeType_Modified ||
		changeType == IFileChangeListener::eChangeType_Created ||
		changeType == IFileChangeListener::eChangeType_RenamedNewName)
	{
		ParseSVGData(fileInfo.filename.c_str());
		m_svgUpdateListeners.Notify(&IBuildingBlocksSVGUpdateListener::OnSVGUpdateEvent);
	}
}

const SPaintSVGElementDataBase* CPaintSVGParser::ParseSVGData(const char* filename)
{
	if (!filename || filename[0] == '\0')
	{
		return nullptr;
	}

	const char* ext = PathUtil::GetExt(filename);
	if (!ext || _stricmp(ext, "svg") != 0)
	{
		return nullptr;
	}

	const uint32 hashId = MakeHash(filename);
	const std::unordered_map<uint32, SPaintSVGElementDataBase*>::iterator existingIt = m_SVGElements.find(hashId);
	if (existingIt != m_SVGElements.end())
	{
		return existingIt->second;
	}

	const XmlNodeRef svgData = gEnv->pSystem->LoadXmlFromFile(filename);
	if (!svgData)
	{
		return nullptr;
	}

	const stack_string viewBoxStr = svgData->getAttr("viewBox");
	const Vec4 viewBox = ParseViewBoxVector(viewBoxStr);

	TTempPaintBatchCommands commandFrames;
	bool inserted = false;

	const char* idAttr = svgData->getAttr("id");
	if (idAttr && _stricmp(idAttr, "animated") == 0)
	{
		const int childCount = svgData->getChildCount();
		for (int i = 0; i < childCount; ++i)
		{
			const XmlNodeRef childNode = svgData->getChild(i);
			ParseCommandFrame(childNode, commandFrames, true);
		}

		if (!commandFrames.empty())
		{
			std::vector<SPaintSVGCommandBatch*> frames(commandFrames.begin(), commandFrames.end());
			SPaintAnimatedSVGElementData* pAnimData = new SPaintAnimatedSVGElementData(viewBox, filename, frames);
			m_SVGElements.emplace(hashId, pAnimData);
			inserted = true;
		}
	}
	else
	{
		ParseCommandFrame(svgData, commandFrames, false);
		if (!commandFrames.empty())
		{
			SPaintStaticSVGElementData* pStaticData = new SPaintStaticSVGElementData(viewBox, filename, commandFrames[0]);
			m_SVGElements.emplace(hashId, pStaticData);
			inserted = true;
		}
	}

	if (!inserted)
	{
		SPaintSVGElementDataBase* pBaseData = new SPaintSVGElementDataBase(viewBox, filename);
		m_SVGElements.emplace(hashId, pBaseData);
	}

	return m_SVGElements.at(hashId);
}

const SPaintSVGElementDataBase* CPaintSVGParser::GetSVGData(const char* filename) const
{
	if (!filename || filename[0] == '\0')
	{
		return nullptr;
	}

	const uint32 hash = MakeHash(filename);
	const std::unordered_map<uint32, SPaintSVGElementDataBase*>::const_iterator it = m_SVGElements.find(hash);
	if (it != m_SVGElements.end())
	{
		return it->second;
	}
	return nullptr;
}

void CPaintSVGParser::LoadData(const char* filename, IPaintSVGEntry* pEntry)
{
	const SPaintSVGElementDataBase* const pData = ParseSVGData(filename);
	if (pData != nullptr && pEntry != nullptr)
	{
		++const_cast<SPaintSVGElementDataBase*>(pData)->m_refCount;
		pEntry->OnSVGElementLoaded(pData);
	}
}

void CPaintSVGParser::ParseCommandFrame(const XmlNodeRef& root, TTempPaintBatchCommands& commandFrames, bool parseEmpty)
{
	SPaintSVGCommandBatch* pBatch = new SPaintSVGCommandBatch();
	if (!pBatch)
	{
		return;
	}

	TTempPaintDrawCommandInputs commandInputs;
	SNodeUserData defaultUserData;
	defaultUserData.m_alpha = 1.0f;
	defaultUserData.m_colorStyle = EBuildingBlocks_ColorStyle::LAST;

	EvaluateNode(root, pBatch, commandInputs, defaultUserData);

	if (pBatch->HasCommands() || parseEmpty)
	{
		commandFrames.push_back(pBatch);
	}
	else
	{
		delete pBatch;
	}
}

void CPaintSVGParser::EvaluateNode(
	const XmlNodeRef& nodeData,
	SPaintSVGCommandBatch* pCommandBatch,
	TTempPaintDrawCommandInputs& commandInputs,
	const SNodeUserData& parentUserData)
{
	const int childCount = nodeData->getChildCount();
	for (int i = 0; i < childCount; ++i)
	{
		const XmlNodeRef childNode = nodeData->getChild(i);
		const char* displayAttr = childNode->getAttr("display");
		if (displayAttr && _stricmp(displayAttr, "none") == 0)
		{
			continue;
		}

		SNodeUserData userData = parentUserData;
		const char* opacityAttr = childNode->getAttr("opacity");
		if (opacityAttr && opacityAttr[0] != '\0')
		{
			const float opacityVal = static_cast<float>(strtod(opacityAttr, nullptr));
			if (std::isfinite(opacityVal))
			{
				const float clamped = std::min(1.0f, std::max(0.0f, opacityVal));
				userData.m_alpha *= clamped;
			}
		}

		const char* idAttr = childNode->getAttr("id");
		if (idAttr && idAttr[0] != '\0')
		{
			const stack_string layerName(idAttr);
			ParseNodeUserData(layerName, userData);
		}

		const char* tag = childNode->getTag();
		if (!tag)
		{
			continue;
		}

		if (_stricmp(tag, "g") == 0)
		{
			EvaluateNode(childNode, pCommandBatch, commandInputs, userData);
			continue;
		}

		commandInputs.clear();
		if (_stricmp(tag, "path") == 0)
		{
			DrawPath(childNode, commandInputs);
		}
		else if (_stricmp(tag, "polygon") == 0 || _stricmp(tag, "polyline") == 0)
		{
			DrawPolygon(childNode, commandInputs);
		}
		else if (_stricmp(tag, "circle") == 0 || _stricmp(tag, "ellipse") == 0)
		{
			DrawCircle(childNode, commandInputs);
		}
		else if (_stricmp(tag, "rect") == 0)
		{
			DrawRect(childNode, commandInputs);
		}
		else if (_stricmp(tag, "line") == 0)
		{
			DrawLine(childNode, commandInputs);
		}

		if (!commandInputs.empty())
		{
			if (IsFillCommand(childNode, userData))
			{
				ParseFillCommand(childNode, userData, pCommandBatch);
			}
			if (IsStrokeCommand(childNode, userData))
			{
				ParseStrokeCommand(childNode, userData, pCommandBatch);
			}

			pCommandBatch->m_drawCommandInput.reserve(pCommandBatch->m_drawCommandInput.size() + commandInputs.size() + 1);
			for (const SPaintSVGDrawCommandInput& input : commandInputs)
			{
				pCommandBatch->m_drawCommandInput.push_back(input);
			}
			pCommandBatch->m_drawCommandInput.emplace_back(SPaintSVGDrawCommandInput::NEXT, Vec2(ZERO), Vec2(ZERO));
		}
	}
}

void CPaintSVGParser::DrawPath(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput)
{
	stack_string pathStr = nodeData->getAttr("d");
	if (pathStr.empty())
	{
		return;
	}

	const stack_string xform = nodeData->getAttr("transform");
	const size_t initialCount = commandInput.size();

	if (pathStr[pathStr.length() - 1] != 'z' && pathStr[pathStr.length() - 1] != 'Z')
	{
		pathStr.append("z");
	}

	Vec2 originPoint(ZERO);
	Vec2 prevPoint(ZERO);
	Vec2 prevControlPoint(ZERO);
	TCustomShapePointData commandPoints;
	TCustomShapeFlatPointData extractedPoints;

	int currentCommand = 0;
	const size_t len = pathStr.length();
	size_t cursor = 0;

	while (cursor < len)
	{
		const char ch = pathStr[cursor];
		if (IsPathCommand(ch))
		{
			if (currentCommand != 0)
			{
				const bool isRelative = IsRelativeCommand(currentCommand);
				const int upperCmd = std::toupper(currentCommand);
				if (IsHCommand(upperCmd))
				{
					FlatXToPoint(commandPoints, extractedPoints);
					if (isRelative)
					{
						RelativeToAbsolute(commandPoints, prevPoint, true, false);
					}
					PathCommandHLine(commandPoints, commandInput, prevPoint, prevControlPoint);
				}
				else if (IsVCommand(upperCmd))
				{
					FlatYToPoint(commandPoints, extractedPoints);
					if (isRelative)
					{
						RelativeToAbsolute(commandPoints, prevPoint, false, true);
					}
					PathCommandVLine(commandPoints, commandInput, prevPoint, prevControlPoint);
				}
				else
				{
					FlatToPoint(commandPoints, extractedPoints);
					if (isRelative)
					{
						RelativeToAbsolute(commandPoints, prevPoint, false, false);
					}

					switch (upperCmd)
					{
					case 'M':
						PathCommandMove(commandPoints, commandInput, originPoint, prevPoint, prevControlPoint);
						break;
					case 'L':
						PathCommandLine(commandPoints, commandInput, prevPoint, prevControlPoint);
						break;
					case 'C':
						PathCommandCubicBezier(commandPoints, commandInput, prevPoint, prevControlPoint);
						break;
					case 'S':
						PathCommandCubicBezierShort(commandPoints, commandInput, prevPoint, prevControlPoint);
						break;
					case 'Q':
						PathCommandQuadraticBezier(commandPoints, commandInput, prevPoint, prevControlPoint);
						break;
					case 'T':
						PathCommandQuadraticBezierShort(commandPoints, commandInput, prevPoint, prevControlPoint);
						break;
					case 'Z':
						if (prevPoint != originPoint)
						{
							commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, originPoint, Vec2(ZERO));
						}
						prevPoint = originPoint;
						prevControlPoint = Vec2(ZERO);
						break;
					default:
						break;
					}
				}
				extractedPoints.clear();
				commandPoints.clear();
			}

			currentCommand = ch;
			++cursor;
		}
		else if (ch == ' ' || ch == ',' || ch == '\t' || ch == '\n' || ch == '\r')
		{
			++cursor;
		}
		else
		{
			char* pEnd = nullptr;
			const double val = strtod(&pathStr[cursor], &pEnd);
			if (pEnd && pEnd != &pathStr[cursor])
			{
				extractedPoints.push_back(static_cast<float>(val));
				cursor = static_cast<size_t>(pEnd - pathStr.c_str());
			}
			else
			{
				++cursor;
			}
		}
	}

	if (IsZCommand(currentCommand))
	{
		if (prevPoint != originPoint)
		{
			commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, originPoint, Vec2(ZERO));
		}
	}

	ApplyNodeTransform(commandInput, xform, commandInput.size() - initialCount);
}

void CPaintSVGParser::DrawPolygon(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput)
{
	const stack_string pointsStr = nodeData->getAttr("points");
	if (pointsStr.empty())
	{
		return;
	}

	const stack_string xform = nodeData->getAttr("transform");
	TCustomShapeFlatPointData flatPoints;

	const size_t length = pointsStr.length();
	size_t cursor = 0;
	while (cursor < length)
	{
		size_t delimPos = pointsStr.find_first_of(" ,", cursor);
		if (delimPos == stack_string::npos)
		{
			delimPos = length;
		}
		const stack_string token = pointsStr.substr(cursor, delimPos - cursor);
		if (!token.empty())
		{
			flatPoints.push_back(static_cast<float>(strtod(token.c_str(), nullptr)));
		}
		cursor = delimPos + 1;
	}

	TCustomShapePointData points;
	FlatToPoint(points, flatPoints);
	if (points.empty())
	{
		return;
	}

	const bool isPolyline = nodeData->getTag() && _stricmp(nodeData->getTag(), "polyline") == 0;
	const size_t initialCount = commandInput.size();

	commandInput.reserve(initialCount + points.size() + (isPolyline ? 0 : 1));
	commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, points[0], Vec2(ZERO));
	for (size_t i = 1; i < points.size(); ++i)
	{
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, points[i], Vec2(ZERO));
	}
	if (!isPolyline)
	{
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, points[0], Vec2(ZERO));
	}

	ApplyNodeTransform(commandInput, xform, commandInput.size() - initialCount);
}

void CPaintSVGParser::DrawRect(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput)
{
	const stack_string wStr = nodeData->getAttr("width");
	const stack_string hStr = nodeData->getAttr("height");

	const float width = wStr.empty() ? 0.0f : static_cast<float>(strtod(wStr.c_str(), nullptr));
	const float height = hStr.empty() ? 0.0f : static_cast<float>(strtod(hStr.c_str(), nullptr));
	if (width <= 0.0f || height <= 0.0f)
	{
		return;
	}

	const stack_string xform = nodeData->getAttr("transform");
	const stack_string xStr = nodeData->getAttr("x");
	const stack_string yStr = nodeData->getAttr("y");
	const stack_string rxAttr = nodeData->getAttr("rx");
	const stack_string ryAttr = nodeData->getAttr("ry");

	const float x = xStr.empty() ? 0.0f : static_cast<float>(strtod(xStr.c_str(), nullptr));
	const float y = yStr.empty() ? 0.0f : static_cast<float>(strtod(yStr.c_str(), nullptr));

	const float rx = rxAttr.empty() ? 0.0f : static_cast<float>(strtod(rxAttr.c_str(), nullptr));
	const float ry = ryAttr.empty() ? 0.0f : static_cast<float>(strtod(ryAttr.c_str(), nullptr));

	const size_t initialCount = commandInput.size();
	if (!rxAttr.empty() || !ryAttr.empty())
	{
		const float kappa = 0.551915f;
		const float kx = rx * kappa;
		const float ky = ry * kappa;

		struct SCornerCurvatureValues
		{
			Vec2 edge;
			Vec2 startOffset;
			Vec2 endOffset;
			Vec2 startControlOffset;
			Vec2 endControlOffset;
		};

		const Vec2 topLeft(x, y);
		const Vec2 topRight(x + width, y);
		const Vec2 bottomRight(x + width, y + height);
		const Vec2 bottomLeft(x, y + height);

		SCornerCurvatureValues corners[4];
		corners[0] = { topRight, Vec2(-rx, 0.0f), Vec2(0.0f, ry), Vec2(kx, 0.0f), Vec2(0.0f, -ky) };
		corners[1] = { bottomRight, Vec2(0.0f, -ry), Vec2(-rx, 0.0f), Vec2(0.0f, ky), Vec2(kx, 0.0f) };
		corners[2] = { bottomLeft, Vec2(rx, 0.0f), Vec2(0.0f, -ry), Vec2(-kx, 0.0f), Vec2(0.0f, ky) };
		corners[3] = { topLeft, Vec2(0.0f, ry), Vec2(rx, 0.0f), Vec2(0.0f, -ky), Vec2(-kx, 0.0f) };

		commandInput.reserve(initialCount + 10);
		commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, Vec2(x + rx, y), Vec2(ZERO));

		for (int i = 0; i < 4; ++i)
		{
			const Vec2 startPt = corners[i].edge + corners[i].startOffset;
			const Vec2 endPt = corners[i].edge + corners[i].endOffset;
			const Vec2 c0 = startPt + corners[i].startControlOffset;
			const Vec2 c1 = endPt + corners[i].endControlOffset;

			commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, startPt, Vec2(ZERO));
			CurveToCubic(startPt.x, startPt.y, c0.x, c0.y, c1.x, c1.y, endPt.x, endPt.y, 1.0f, commandInput);
		}
	}
	else
	{
		commandInput.reserve(initialCount + 5);
		commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, Vec2(x, y), Vec2(ZERO));
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x + width, y), Vec2(ZERO));
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x + width, y + height), Vec2(ZERO));
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x, y + height), Vec2(ZERO));
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x, y), Vec2(ZERO));
	}

	ApplyNodeTransform(commandInput, xform, commandInput.size() - initialCount);
}

void CPaintSVGParser::DrawCircle(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput)
{
	const stack_string rStr = nodeData->getAttr("r");
	const stack_string rxStr = nodeData->getAttr("rx");
	const stack_string ryStr = nodeData->getAttr("ry");

	float rx = 0.0f;
	float ry = 0.0f;
	if (!rStr.empty())
	{
		rx = static_cast<float>(strtod(rStr.c_str(), nullptr));
		ry = rx;
	}
	else
	{
		if (!rxStr.empty())
		{
			rx = static_cast<float>(strtod(rxStr.c_str(), nullptr));
		}
		if (!ryStr.empty())
		{
			ry = static_cast<float>(strtod(ryStr.c_str(), nullptr));
		}
	}

	if (rx <= 0.0f || ry <= 0.0f)
	{
		return;
	}

	const stack_string xform = nodeData->getAttr("transform");
	const stack_string cxStr = nodeData->getAttr("cx");
	const stack_string cyStr = nodeData->getAttr("cy");
	const float cx = cxStr.empty() ? 0.0f : static_cast<float>(strtod(cxStr.c_str(), nullptr));
	const float cy = cyStr.empty() ? 0.0f : static_cast<float>(strtod(cyStr.c_str(), nullptr));

	commandInput.reserve(commandInput.size() + 9);
	commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, Vec2(cx + rx, cy), Vec2(ZERO));

	const float invCosPiDiv8 = 1.0f / 0.9238795f;
	const Vec2 controlRadius(rx * invCosPiDiv8, ry * invCosPiDiv8);
	const Vec2 center(cx, cy);

	for (int i = 1; i <= 8; ++i)
	{
		const float angleRad = (45.0f * static_cast<float>(i)) * (gf_PI / 180.0f);
		const float controlAngleRad = (45.0f * static_cast<float>(i) - 22.5f) * (gf_PI / 180.0f);

		const Vec2 endPt(cx + rx * std::cos(angleRad), cy + ry * std::sin(angleRad));
		const Vec2 ctrlPt(center.x + controlRadius.x * std::cos(controlAngleRad), center.y + controlRadius.y * std::sin(controlAngleRad));
		commandInput.emplace_back(SPaintSVGDrawCommandInput::CURVE, endPt, ctrlPt);
	}

	ApplyNodeTransform(commandInput, xform, 9);
}

void CPaintSVGParser::DrawLine(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput)
{
	const stack_string xform = nodeData->getAttr("transform");
	const stack_string x1Str = nodeData->getAttr("x1");
	const stack_string y1Str = nodeData->getAttr("y1");
	const stack_string x2Str = nodeData->getAttr("x2");
	const stack_string y2Str = nodeData->getAttr("y2");

	const float x1 = x1Str.empty() ? 0.0f : static_cast<float>(strtod(x1Str.c_str(), nullptr));
	const float y1 = y1Str.empty() ? 0.0f : static_cast<float>(strtod(y1Str.c_str(), nullptr));
	const float x2 = x2Str.empty() ? 0.0f : static_cast<float>(strtod(x2Str.c_str(), nullptr));
	const float y2 = y2Str.empty() ? 0.0f : static_cast<float>(strtod(y2Str.c_str(), nullptr));

	commandInput.reserve(commandInput.size() + 2);
	commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, Vec2(x1, y1), Vec2(ZERO));
	commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x2, y2), Vec2(ZERO));

	ApplyNodeTransform(commandInput, xform, 2);
}

void CPaintSVGParser::ParseStrokeCommand(
	const XmlNodeRef& nodeData,
	const SNodeUserData& userData,
	SPaintSVGCommandBatch* pCommandBatch)
{
	stack_string strokeColorStr = nodeData->getAttr("stroke");
	ColorF strokeColor(0.0f, 0.0f, 0.0f, userData.m_alpha);
	if (!strokeColorStr.empty())
	{
		strokeColorStr.MakeUpper();
		SetRGBFromHexString(strokeColor, strokeColorStr.c_str());
	}

	const stack_string strokeWidthStr = nodeData->getAttr("stroke-width");
	const stack_string miterLimitStr = nodeData->getAttr("stroke-miterlimit");
	const stack_string lineCapStr = nodeData->getAttr("stroke-linecap");
	const stack_string lineJoinStr = nodeData->getAttr("stroke-linejoin");

	const float strokeMiterLimit = miterLimitStr.empty() ? 4.0f : static_cast<float>(strtod(miterLimitStr.c_str(), nullptr));
	const float strokeWidth = strokeWidthStr.empty() ? 0.5f : (static_cast<float>(strtod(strokeWidthStr.c_str(), nullptr)) * 0.5f);

	EBuildingBlocks_PaintLineSettings::ELineCap lineCap = EBuildingBlocks_PaintLineSettings::LineCap_Butt;
	if (strcmp(lineCapStr.c_str(), "round") == 0)
	{
		lineCap = EBuildingBlocks_PaintLineSettings::LineCap_Round;
	}
	else if (strcmp(lineCapStr.c_str(), "square") == 0)
	{
		lineCap = EBuildingBlocks_PaintLineSettings::LineCap_Square;
	}

	EBuildingBlocks_PaintLineSettings::ELineJoins lineJoin = EBuildingBlocks_PaintLineSettings::LineJoin_Miter;
	if (strcmp(lineJoinStr.c_str(), "round") == 0)
	{
		lineJoin = EBuildingBlocks_PaintLineSettings::LineJoin_Round;
	}
	else if (strcmp(lineJoinStr.c_str(), "bevel") == 0)
	{
		lineJoin = EBuildingBlocks_PaintLineSettings::LineJoin_Bevel;
	}

	const ColorB colorB(
		static_cast<uint8>(strokeColor.r * 255.0f),
		static_cast<uint8>(strokeColor.g * 255.0f),
		static_cast<uint8>(strokeColor.b * 255.0f),
		static_cast<uint8>(strokeColor.a * 255.0f));

	pCommandBatch->PushStrokeLineStyleCommand(
		strokeWidth,
		colorB,
		userData.m_colorStyle,
		lineJoin,
		lineCap,
		strokeMiterLimit);
}

void CPaintSVGParser::PathCommandMove(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& originPoint,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	commandInput.reserve(commandInput.size() + commandPoints.size());
	for (size_t i = 0; i < commandPoints.size(); ++i)
	{
		if (i == 0)
		{
			commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, commandPoints[i], Vec2(ZERO));
			originPoint = commandPoints[i];
		}
		else
		{
			commandInput.emplace_back(SPaintSVGDrawCommandInput::MOVE, commandPoints[i], Vec2(ZERO));
		}
		prevPoint = commandPoints[i];
	}
	prevControlPoint = Vec2(ZERO);
}

void CPaintSVGParser::PathCommandCubicBezier(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	const size_t count = commandPoints.size();
	if (count >= 3 && (count % 3) == 0)
	{
		for (size_t i = 0; i < count; i += 3)
		{
			CurveToCubic(
				prevPoint.x,
				prevPoint.y,
				commandPoints[i].x,
				commandPoints[i].y,
				commandPoints[i + 1].x,
				commandPoints[i + 1].y,
				commandPoints[i + 2].x,
				commandPoints[i + 2].y,
				1.0f,
				commandInput);

			prevControlPoint = commandPoints[i + 1];
			prevPoint = commandPoints[i + 2];
		}
	}
}

void CPaintSVGParser::PathCommandCubicBezierShort(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	const size_t count = commandPoints.size();
	if (count >= 2 && (count % 2) == 0)
	{
		const Vec2 reflectedControl = prevPoint * 2.0f - prevControlPoint;
		for (size_t i = 0; i < count; i += 2)
		{
			CurveToCubic(
				prevPoint.x,
				prevPoint.y,
				reflectedControl.x,
				reflectedControl.y,
				commandPoints[i].x,
				commandPoints[i].y,
				commandPoints[i + 1].x,
				commandPoints[i + 1].y,
				1.0f,
				commandInput);

			prevControlPoint = commandPoints[i];
			prevPoint = commandPoints[i + 1];
		}
	}
}

void CPaintSVGParser::PathCommandQuadraticBezier(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	const size_t count = commandPoints.size();
	if (count >= 2 && (count % 2) == 0)
	{
		commandInput.reserve(commandInput.size() + (count / 2));
		for (size_t i = 0; i < count; i += 2)
		{
			commandInput.emplace_back(SPaintSVGDrawCommandInput::CURVE, commandPoints[i], commandPoints[i + 1]);
			prevControlPoint = commandPoints[i];
			prevPoint = commandPoints[i + 1];
		}
	}
}

void CPaintSVGParser::CurveToCubic(
	float x0,
	float y0,
	float c0x,
	float c0y,
	float c1x,
	float c1y,
	float x1,
	float y1,
	float tolerance,
	TTempPaintDrawCommandInputs& commandInput)
{
	const float dx0 = c0x - x0;
	const float dx1 = c1x - x1;

	float cx = 0.0f;
	float cy = 0.0f;

	if (dx0 == 0.0f)
	{
		if (dx1 == 0.0f)
		{
			commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x1, y1), Vec2(ZERO));
			return;
		}
		const float m1 = (c1y - y1) / dx1;
		cx = x0;
		cy = m1 * (x0 - x1) + y1;
	}
	else
	{
		const float m0 = (c0y - y0) / dx0;
		if (dx1 == 0.0f)
		{
			cx = x1;
			cy = m0 * (x1 - x0) + y0;
		}
		else
		{
			const float m1 = (c1y - y1) / dx1;
			if (m0 - m1 == 0.0f)
			{
				commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, Vec2(x1, y1), Vec2(ZERO));
				return;
			}
			cx = (m0 * x0 - m1 * x1 + y1 - y0) / (m0 - m1);
			cy = m0 * (cx - x0) + y0;
		}
	}

	const float errX = (x0 + x1 + 4.0f * cx - 3.0f * (c0x + c1x)) * 0.125f;
	const float errY = (y0 + y1 + 4.0f * cy - 3.0f * (c0y + c1y)) * 0.125f;
	const float errSq = errX * errX + errY * errY;

	if (errSq <= tolerance)
	{
		commandInput.emplace_back(SPaintSVGDrawCommandInput::CURVE, Vec2(x1, y1), Vec2(cx, cy));
		return;
	}

	const float x01 = (x0 + c0x) * 0.5f;
	const float y01 = (y0 + c0y) * 0.5f;
	const float x12 = (c0x + c1x) * 0.5f;
	const float y12 = (c0y + c1y) * 0.5f;
	const float x23 = (c1x + x1) * 0.5f;
	const float y23 = (c1y + y1) * 0.5f;
	const float x012 = (x01 + x12) * 0.5f;
	const float y012 = (y01 + y12) * 0.5f;
	const float x123 = (x12 + x23) * 0.5f;
	const float y123 = (y12 + y23) * 0.5f;
	const float x0123 = (x012 + x123) * 0.5f;
	const float y0123 = (y012 + y123) * 0.5f;

	CurveToCubic(x0, y0, x01, y01, x012, y012, x0123, y0123, tolerance, commandInput);
	CurveToCubic(x0123, y0123, x123, y123, x23, y23, x1, y1, tolerance, commandInput);
}

void CPaintSVGParser::ApplyNodeTransform(
	TTempPaintDrawCommandInputs& drawCommands,
	const stack_string& xformStr,
	size_t newCount)
{
	if (drawCommands.empty() || xformStr.empty() || newCount == 0)
	{
		return;
	}

	Matrix33 mtx(IDENTITY);
	if (xformStr.find("matrix(") != stack_string::npos)
	{
		mtx = ParseMatrixVector(xformStr);
	}
	else if (xformStr.find("translate(") != stack_string::npos)
	{
		mtx = ParseTranslationVector(xformStr);
	}
	else if (xformStr.find("scale(") != stack_string::npos)
	{
		mtx = ParseScaleVector(xformStr);
	}

	if (Matrix33IsNotIdentity(mtx))
	{
		MatrixTransform(drawCommands, mtx, newCount);
	}
}

void CPaintSVGParser::MatrixTransform(
	TTempPaintDrawCommandInputs& drawCommands,
	const Matrix33& xformVec,
	size_t newCount)
{
	if (newCount == 0 || drawCommands.size() < newCount)
	{
		return;
	}

	const size_t startIndex = drawCommands.size() - newCount;
	for (size_t i = startIndex; i < drawCommands.size(); ++i)
	{
		SPaintSVGDrawCommandInput& cmd = drawCommands[i];
		if (cmd.m_type == SPaintSVGDrawCommandInput::MOVE || cmd.m_type == SPaintSVGDrawCommandInput::LINE)
		{
			cmd.m_pos = TransformPoint2D(xformVec, cmd.m_pos);
		}
		else if (cmd.m_type == SPaintSVGDrawCommandInput::CURVE)
		{
			cmd.m_cpos = TransformPoint2D(xformVec, cmd.m_cpos);
			cmd.m_pos = TransformPoint2D(xformVec, cmd.m_pos);
		}
	}
}

uint32 CPaintSVGParser::MakeHash(const char* pName)
{
	return CCrc32::ComputeLowercase(pName);
}

void CPaintSVGParser::ParseNodeUserData(const stack_string& userStr, SNodeUserData& rOUT_userData)
{
	const size_t length = userStr.length();
	size_t cursor = 0;
	while (cursor < length)
	{
		const size_t delimPos = userStr.find(';', cursor);
		if (delimPos == stack_string::npos)
		{
			const stack_string attributeStr = userStr.substr(cursor, length - cursor);
			ParseNodeUserDataAttribute(attributeStr, rOUT_userData);
			break;
		}
		const stack_string attributeStr = userStr.substr(cursor, delimPos - cursor);
		ParseNodeUserDataAttribute(attributeStr, rOUT_userData);
		cursor = delimPos + 1;
	}
}

void CPaintSVGParser::ParseNodeUserDataAttribute(const stack_string& attributeStr, SNodeUserData& rOUT_userData)
{
	if (attributeStr.empty())
	{
		return;
	}

	const size_t colonPos = attributeStr.find(':');
	if (colonPos == stack_string::npos || colonPos >= attributeStr.length())
	{
		return;
	}

	const stack_string attributeName = attributeStr.substr(0, colonPos);
	stack_string attributeValue = attributeStr.substr(colonPos + 1, attributeStr.length() - (colonPos + 1));
	if (attributeName.empty() || attributeValue.empty())
	{
		return;
	}

	const size_t dashPos = attributeValue.find('-');
	if (dashPos != stack_string::npos)
	{
		attributeValue = attributeValue.substr(0, dashPos);
	}
	if (attributeValue.empty())
	{
		return;
	}

	if (attributeName.find("opacity") != stack_string::npos)
	{
		float alphaVal = static_cast<float>(strtod(attributeValue.c_str(), nullptr));
		if (std::isfinite(alphaVal))
		{
			alphaVal = std::min(1.0f, std::max(0.0f, alphaVal * 0.01f));
		}
		else
		{
			alphaVal = 0.0f;
		}
		rOUT_userData.m_alpha = alphaVal;
	}
	else if (attributeName.find("colorstyle") != stack_string::npos)
	{
		rOUT_userData.m_colorStyle = EBuildingBlocks_ColorStyle::FromString(attributeValue.c_str(), EBuildingBlocks_ColorStyle::LAST);
	}
}

bool CPaintSVGParser::IsFillCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData)
{
	const stack_string fillColor = nodeData->getAttr("fill");
	if (fillColor.empty())
	{
		return true;
	}
	return strcmp(fillColor.c_str(), "none") != 0;
}

bool CPaintSVGParser::IsStrokeCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData)
{
	const stack_string strokeColor = nodeData->getAttr("stroke");
	if (strokeColor.empty())
	{
		return false;
	}
	if (strokeColor[0] == '#')
	{
		const size_t len = strokeColor.length();
		return len == 7 || len == 4;
	}
	return false;
}

void CPaintSVGParser::ParseFillCommand(
	const XmlNodeRef& nodeData,
	const SNodeUserData& userData,
	SPaintSVGCommandBatch* pCommandBatch)
{
	stack_string fillColorStr = nodeData->getAttr("fill");
	ColorF fillColor(0.0f, 0.0f, 0.0f, userData.m_alpha);
	if (!fillColorStr.empty())
	{
		fillColorStr.MakeUpper();
		SetRGBFromHexString(fillColor, fillColorStr.c_str());
	}

	const ColorB colorB(
		static_cast<uint8>(fillColor.r * 255.0f),
		static_cast<uint8>(fillColor.g * 255.0f),
		static_cast<uint8>(fillColor.b * 255.0f),
		static_cast<uint8>(fillColor.a * 255.0f));

	pCommandBatch->PushSetFillColorCommand(colorB, userData.m_colorStyle);
}

Vec4 CPaintSVGParser::ParseViewBoxVector(const stack_string& viewBoxStr)
{
	if (viewBoxStr.empty())
	{
		return Vec4(1.0f, 1.0f, 1.0f, 1.0f);
	}

	TCustomShapeFlatPointData extracted;
	ExtractNumbers(viewBoxStr, 0, ' ', extracted);
	if (extracted.size() == 4)
	{
		return Vec4(extracted[0], extracted[1], extracted[2], extracted[3]);
	}
	return Vec4(1.0f, 1.0f, 1.0f, 1.0f);
}

bool CPaintSVGParser::IsPathCommand(int asciiCode)
{
	const int upper = std::toupper(asciiCode);
	return upper == 'M' || upper == 'L' || upper == 'H' || upper == 'V' ||
		upper == 'C' || upper == 'S' || upper == 'Q' || upper == 'T' ||
		upper == 'A' || upper == 'Z';
}

bool CPaintSVGParser::IsZCommand(int asciiCode)
{
	return asciiCode == 'Z' || asciiCode == 'z';
}

bool CPaintSVGParser::IsHCommand(int asciiCode)
{
	return asciiCode == 'H' || asciiCode == 'h';
}

bool CPaintSVGParser::IsVCommand(int asciiCode)
{
	return asciiCode == 'V' || asciiCode == 'v';
}

bool CPaintSVGParser::IsRelativeCommand(int asciiCode)
{
	return asciiCode == 'm' || asciiCode == 'l' || asciiCode == 'h' || asciiCode == 'v' ||
		asciiCode == 'c' || asciiCode == 's' || asciiCode == 'q' || asciiCode == 't' ||
		asciiCode == 'a' || asciiCode == 'z';
}

void CPaintSVGParser::FlatToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints)
{
	points.clear();
	if ((flatPoints.size() % 2) == 0 && !flatPoints.empty())
	{
		for (size_t i = 0; i < flatPoints.size(); i += 2)
		{
			points.emplace_back(flatPoints[i], flatPoints[i + 1]);
		}
	}
}

void CPaintSVGParser::FlatXToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints)
{
	points.clear();
	for (size_t i = 0; i < flatPoints.size(); ++i)
	{
		points.emplace_back(flatPoints[i], 0.0f);
	}
}

void CPaintSVGParser::FlatYToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints)
{
	points.clear();
	for (size_t i = 0; i < flatPoints.size(); ++i)
	{
		points.emplace_back(0.0f, flatPoints[i]);
	}
}

void CPaintSVGParser::RelativeToAbsolute(TCustomShapePointData& points, const Vec2& offset, bool isH, bool isV)
{
	for (Vec2& pt : points)
	{
		if (isH)
		{
			pt.x += offset.x;
		}
		else if (isV)
		{
			pt.y += offset.y;
		}
		else
		{
			pt += offset;
		}
	}
}

void CPaintSVGParser::PathCommandLine(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	commandInput.reserve(commandInput.size() + commandPoints.size());
	for (const Vec2& pt : commandPoints)
	{
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, pt, Vec2(ZERO));
		prevPoint = pt;
	}
	prevControlPoint = Vec2(ZERO);
}

void CPaintSVGParser::PathCommandHLine(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	commandInput.reserve(commandInput.size() + commandPoints.size());
	for (const Vec2& pt : commandPoints)
	{
		const Vec2 linePt(pt.x, prevPoint.y);
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, linePt, Vec2(ZERO));
		prevPoint.x = pt.x;
	}
	prevControlPoint = Vec2(ZERO);
}

void CPaintSVGParser::PathCommandVLine(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	commandInput.reserve(commandInput.size() + commandPoints.size());
	for (const Vec2& pt : commandPoints)
	{
		const Vec2 linePt(prevPoint.x, pt.y);
		commandInput.emplace_back(SPaintSVGDrawCommandInput::LINE, linePt, Vec2(ZERO));
		prevPoint.y = pt.y;
	}
	prevControlPoint = Vec2(ZERO);
}

void CPaintSVGParser::PathCommandQuadraticBezierShort(
	const TCustomShapePointData& commandPoints,
	TTempPaintDrawCommandInputs& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	commandInput.reserve(commandInput.size() + commandPoints.size());
	for (const Vec2& pt : commandPoints)
	{
		const Vec2 reflectedControl = prevPoint * 2.0f - prevControlPoint;
		commandInput.emplace_back(SPaintSVGDrawCommandInput::CURVE, reflectedControl, pt);
		prevControlPoint = reflectedControl;
		prevPoint = pt;
	}
}

Matrix33 CPaintSVGParser::ParseMatrixVector(const stack_string& matStr)
{
	Matrix33 mat(IDENTITY);
	if (matStr.length() < 9)
	{
		return mat;
	}

	TCustomShapeFlatPointData extracted;
	ExtractNumbers(matStr, 7, ' ', extracted);
	if (extracted.size() == 6)
	{
		mat.m00 = extracted[0];
		mat.m10 = extracted[1];
		mat.m01 = extracted[2];
		mat.m11 = extracted[3];
		mat.m02 = extracted[4];
		mat.m12 = extracted[5];
	}
	return mat;
}

Matrix33 CPaintSVGParser::ParseTranslationVector(const stack_string& matStr)
{
	Matrix33 mat(IDENTITY);
	if (matStr.length() < 12)
	{
		return mat;
	}

	const size_t commaPos = matStr.find(',', 10);
	if (commaPos == stack_string::npos)
	{
		return mat;
	}

	const stack_string xToken = matStr.substr(10, commaPos - 10);
	const stack_string yToken = matStr.substr(commaPos + 1, matStr.length() - commaPos - 2);
	mat.m02 = static_cast<float>(strtod(xToken.c_str(), nullptr));
	mat.m12 = static_cast<float>(strtod(yToken.c_str(), nullptr));
	return mat;
}

Matrix33 CPaintSVGParser::ParseScaleVector(const stack_string& matStr)
{
	Matrix33 mat(IDENTITY);
	if (matStr.length() < 8)
	{
		return mat;
	}

	const size_t commaPos = matStr.find(',', 6);
	if (commaPos == stack_string::npos)
	{
		return mat;
	}

	const stack_string xToken = matStr.substr(6, commaPos - 6);
	const stack_string yToken = matStr.substr(commaPos + 1, matStr.length() - commaPos - 2);
	mat.m00 = static_cast<float>(strtod(xToken.c_str(), nullptr));
	mat.m11 = static_cast<float>(strtod(yToken.c_str(), nullptr));
	return mat;
}

void CPaintSVGParser::SetRGBFromHexString(ColorF& color, const char* hexCode)
{
	if (!hexCode || hexCode[0] != '#')
	{
		return;
	}

	const char* hex = hexCode + 1;
	const size_t len = strlen(hex);
	if (len == 6)
	{
		const uint32 rgb = static_cast<uint32>(strtoul(hex, nullptr, 16));
		color.r = static_cast<float>((rgb >> 16) & 0xFF) / 255.0f;
		color.g = static_cast<float>((rgb >> 8) & 0xFF) / 255.0f;
		color.b = static_cast<float>(rgb & 0xFF) / 255.0f;
	}
	else if (len == 3)
	{
		const uint32 rgb = static_cast<uint32>(strtoul(hex, nullptr, 16));
		const uint32 rNibble = (rgb >> 8) & 0xF;
		const uint32 gNibble = (rgb >> 4) & 0xF;
		const uint32 bNibble = rgb & 0xF;
		color.r = static_cast<float>((rNibble << 4) | rNibble) / 255.0f;
		color.g = static_cast<float>((gNibble << 4) | gNibble) / 255.0f;
		color.b = static_cast<float>((bNibble << 4) | bNibble) / 255.0f;
	}
}

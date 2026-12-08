#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_SVGParser.h"

#include <CryCore/Assert/CryAssert.h>
#include <CryCore/Crc32.h>
#include <CryCore/PathUtil.h>
#include <CrySystem/XML/IXml.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>

CBuildingBlocks_SVGParser* CBuildingBlocks_SVGParser::s_svgParserInstance = nullptr;

namespace
{
	bool Matrix33IsNotIdentity(const Matrix33& mat)
	{
		const float l1Diff =
			fabsf(1.0f - mat.m00) + fabsf(mat.m01) + fabsf(mat.m02) +
			fabsf(mat.m10) + fabsf(1.0f - mat.m11) + fabsf(mat.m12) +
			fabsf(mat.m20) + fabsf(mat.m21) + fabsf(1.0f - mat.m22);
		return l1Diff != 0.0f;
	}

	void ExtractNumbers(
		const stack_string& str,
		size_t startOffset,
		char delimiter,
		CBuildingBlocks_SVGParser::TCustomShapeFlatPointData& outValues)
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

	void SetRGBFromHexString(ColorF& color, const char* hexCode)
	{
		if (hexCode == nullptr || hexCode[0] != '#')
		{
			return;
		}

		const char* const hex = hexCode + 1;
		const size_t len = strlen(hex);
		if (len == 6)
		{
			const uint32 rgb = static_cast<uint32>(strtoul(hex, nullptr, 16));
			color.r = static_cast<float>((rgb >> 16) & 0xFFu) / 255.0f;
			color.g = static_cast<float>((rgb >> 8) & 0xFFu) / 255.0f;
			color.b = static_cast<float>(rgb & 0xFFu) / 255.0f;
		}
		else if (len == 3)
		{
			const uint32 rgb = static_cast<uint32>(strtoul(hex, nullptr, 16));
			const uint32 rNibble = (rgb >> 8) & 0xFu;
			const uint32 gNibble = (rgb >> 4) & 0xFu;
			const uint32 bNibble = rgb & 0xFu;
			color.r = static_cast<float>((rNibble << 4) | rNibble) / 255.0f;
			color.g = static_cast<float>((gNibble << 4) | gNibble) / 255.0f;
			color.b = static_cast<float>((bNibble << 4) | bNibble) / 255.0f;
		}
	}

	bool IsPathCommandChar(int asciiCode)
	{
		const int upper = std::toupper(asciiCode);
		return upper == 'M' || upper == 'L' || upper == 'H' || upper == 'V'
			|| upper == 'C' || upper == 'S' || upper == 'Q' || upper == 'T' || upper == 'Z';
	}

	void OffsetPointList(CBuildingBlocks_SVGParser::TCustomShapePointData& points, const Vec2& offset, bool isH, bool isV)
	{
		Vec2 running = offset;
		for (Vec2& pt : points)
		{
			if (isH)
			{
				pt.x += running.x;
				pt.y = running.y;
				running.x = pt.x;
			}
			else if (isV)
			{
				pt.x = running.x;
				pt.y += running.y;
				running.y = pt.y;
			}
			else
			{
				pt += running;
			}
		}
	}

	bool FillCommandsEqual(const SDrawCommand_BeginFill* pA, const SDrawCommand_BeginFill* pB)
	{
		if (pA == pB)
		{
			return true;
		}
		if (pA == nullptr || pB == nullptr)
		{
			return false;
		}
		return pA->m_fillColor == pB->m_fillColor && pA->m_fillColorStyle == pB->m_fillColorStyle;
	}

	bool StrokeCommandsEqual(const SDrawCommand_SetLineStyle* pA, const SDrawCommand_SetLineStyle* pB)
	{
		if (pA == pB)
		{
			return true;
		}
		if (pA == nullptr || pB == nullptr)
		{
			return false;
		}
		return pA->IsEqual(*pB);
	}
}

const SDrawCommand_Batch* SBuildingBlocks_AnimatedSVGElementData::GetDrawCommands(float playhead) const
{
	if (m_drawCommandFrames.empty())
	{
		return nullptr;
	}

	const float clampedPlayhead = std::min(1.0f, std::max(0.0f, playhead));
	const size_t maxIndex = m_drawCommandFrames.size() - 1;
	const size_t frameIndex = static_cast<size_t>(std::round(clampedPlayhead * static_cast<float>(maxIndex)));
	if (frameIndex < m_drawCommandFrames.size())
	{
		return m_drawCommandFrames[frameIndex];
	}
	return nullptr;
}

void CBuildingBlocks_SVGParser::Initialize()
{
	SBackgroundJob loadSVGData;
	loadSVGData.eSubSystem = PROFILE_UI;
	loadSVGData.sJobName = "LoadSVGData";
	loadSVGData.pWaitState = &m_initJobState;
	loadSVGData.ePriority = 1;
	loadSVGData.bRunAsBackgroundJob = true;
	loadSVGData.pFunctor = [this]()
	{
		if (gEnv && gEnv->pSystem)
		{
			if (ISystemEventDispatcher* const pDispatcher = gEnv->pSystem->GetISystemEventDispatcher())
			{
				pDispatcher->RegisterListener(this, "CBuildingBlocks_SVGParser::Initialize");
			}
		}
		m_isInitializing = false;
	};

	static SBackgroundJobRefillQueue* s_refillQueue = nullptr;
	if (s_refillQueue == nullptr)
	{
		gEnv->pJobManager->RegisterRefillQueue(&s_refillQueue);
	}
	loadSVGData.pFunctor.pRefillQueue = s_refillQueue;
	gEnv->pJobManager->SubmitBackgroundWork(loadSVGData);
}

const SBuildingBlocks_SVGElementDataBase* CBuildingBlocks_SVGParser::ParseSVGData(const char* xmlPath)
{
	if (xmlPath == nullptr || xmlPath[0] == '\0')
	{
		return nullptr;
	}

	const char* const ext = PathUtil::GetExt(xmlPath);
	if (ext == nullptr || _stricmp(ext, "svg") != 0)
	{
		return nullptr;
	}

	const uint32 hashId = MakeHash(xmlPath);
	const std::unordered_map<uint32, const SBuildingBlocks_SVGElementDataBase*>::iterator existingIt = m_SVGElements.find(hashId);
	if (existingIt != m_SVGElements.end())
	{
		return existingIt->second;
	}

	const XmlNodeRef svgData = gEnv->pSystem->LoadXmlFromFile(xmlPath);
	if (svgData == nullptr)
	{
		return nullptr;
	}

	Vec4 viewBoxVec(ZERO);
	const stack_string viewBox(svgData->getAttr("viewBox"));
	if (!viewBox.empty())
	{
		TCustomShapeFlatPointData extractedViewBox;
		ExtractNumbers(viewBox, 0, ' ', extractedViewBox);
		if (extractedViewBox.size() == 4)
		{
			viewBoxVec = Vec4(extractedViewBox[0], extractedViewBox[1], extractedViewBox[2], extractedViewBox[3]);
		}
	}

	TTempBatchCommands commandFrames;
	bool inserted = false;

	const char* const idAttr = svgData->getAttr("id");
	if (idAttr != nullptr && _stricmp(idAttr, "animated") == 0)
	{
		const int childCount = svgData->getChildCount();
		for (int i = 0; i < childCount; ++i)
		{
			const XmlNodeRef frameNode = svgData->getChild(i);
			if (frameNode != nullptr)
			{
				ParseCommandFrame(frameNode, commandFrames, true);
			}
		}

		if (!commandFrames.empty())
		{
			const std::vector<SDrawCommand_Batch*> frames(commandFrames.begin(), commandFrames.end());
			SBuildingBlocks_AnimatedSVGElementData* const pAnimData = new SBuildingBlocks_AnimatedSVGElementData(viewBoxVec, frames);
			m_SVGElements.emplace(hashId, pAnimData);
			inserted = true;
		}
	}
	else
	{
		ParseCommandFrame(svgData, commandFrames, false);
		if (!commandFrames.empty())
		{
			SBuildingBlocks_StaticSVGElementData* const pStaticData = new SBuildingBlocks_StaticSVGElementData(viewBoxVec, commandFrames[0]);
			m_SVGElements.emplace(hashId, pStaticData);
			inserted = true;
		}
	}

	if (!inserted)
	{
		SBuildingBlocks_SVGElementDataBase* const pBaseData = new SBuildingBlocks_SVGElementDataBase(viewBoxVec);
		m_SVGElements.emplace(hashId, pBaseData);
	}

	return m_SVGElements.at(hashId);
}

void CBuildingBlocks_SVGParser::Init()
{
	if (s_svgParserInstance == nullptr)
	{
		s_svgParserInstance = new CBuildingBlocks_SVGParser();
		s_svgParserInstance->Initialize();
	}
}

void CBuildingBlocks_SVGParser::ShutDown()
{
	if (s_svgParserInstance != nullptr)
	{
		delete s_svgParserInstance;
		s_svgParserInstance = nullptr;
	}
}

void CBuildingBlocks_SVGParser::OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam)
{
	if (event == ESYSTEM_EVENT_GAME_POST_INIT_DONE)
	{
		if (gEnv->bEditor && gEnv->pFileChangeMonitor != nullptr)
		{
			gEnv->pFileChangeMonitor->RegisterListener(this, "UI/Textures/Vector", "svg");
		}
		if (ISystemEventDispatcher* const pDispatcher = gEnv->pSystem->GetISystemEventDispatcher())
		{
			pDispatcher->RemoveListener(this);
		}
	}
}

void CBuildingBlocks_SVGParser::OnFileChange(const SFileChangeInfo& fileInfo)
{
	if (m_initJobState.m_pWorkItem != nullptr
		&& gEnv->pJobManager->IsBackgroundJobRunning(m_initJobState.m_pWorkItem, m_initJobState.m_nSalt))
	{
		cigHandleCodeAssertStaticMessage(
			"m_initJobState.IsJobDone();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SVGParser.cpp:287;");
	}

	const uint32 hashId = MakeHash(fileInfo.filename.c_str());
	const EFileChangeType changeType = fileInfo.changeType;

	if (changeType == IFileChangeListener::eChangeType_Modified
		|| changeType == IFileChangeListener::eChangeType_Deleted
		|| changeType == IFileChangeListener::eChangeType_Created
		|| changeType == IFileChangeListener::eChangeType_RenamedOldName
		|| changeType == IFileChangeListener::eChangeType_RenamedNewName)
	{
		const std::unordered_map<uint32, const SBuildingBlocks_SVGElementDataBase*>::iterator it = m_SVGElements.find(hashId);
		if (it != m_SVGElements.end())
		{
			delete it->second;
			m_SVGElements.erase(it);
		}
	}

	if (changeType == IFileChangeListener::eChangeType_Modified
		|| changeType == IFileChangeListener::eChangeType_Created
		|| changeType == IFileChangeListener::eChangeType_RenamedNewName)
	{
		ParseSVGData(fileInfo.filename.c_str());
		m_svgUpdateListeners.Notify(&IBuildingBlocksSVGUpdateListener::OnSVGUpdateEvent);
	}
}

void CBuildingBlocks_SVGParser::ParseCommandFrame(const XmlNodeRef& root, TTempBatchCommands& commandFrames, bool parseEmpty)
{
	if (root == nullptr)
	{
		return;
	}

	TTempBatchCommands commandInput;
	uint16 groupNum = 0;
	SNodeUserData defaultUserData;
	defaultUserData.m_alpha = 1.0f;
	defaultUserData.m_colorStyle = EBuildingBlocks_ColorStyle::LAST;

	EvaluateNode(root, commandInput, groupNum, defaultUserData);
	OptimizeBatchCommands(commandInput);

	TTempDrawCommands optimizedCommands;
	for (SDrawCommand_Batch* const pBatch : commandInput)
	{
		optimizedCommands.push_back(pBatch);
	}

	if (!optimizedCommands.empty() || parseEmpty)
	{
		SDrawCommand_Batch* const pFinalBatch = new SDrawCommand_Batch();
		if (pFinalBatch != nullptr)
		{
			pFinalBatch->SetDrawCommands(optimizedCommands, true);
			commandFrames.push_back(pFinalBatch);
		}
	}
}

void CBuildingBlocks_SVGParser::EvaluateNode(
	const XmlNodeRef& nodeData,
	TTempBatchCommands& commandInput,
	uint16& groupNum,
	const SNodeUserData& parentUserData)
{
	const int childCount = nodeData->getChildCount();
	for (int i = 0; i < childCount; ++i)
	{
		const XmlNodeRef vectorNode = nodeData->getChild(i);
		if (vectorNode == nullptr)
		{
			continue;
		}

		const char* const tagAttr = vectorNode->getTag();
		const stack_string nodeTag(tagAttr != nullptr ? tagAttr : "");
		const char* const displayAttr = vectorNode->getAttr("display");
		const stack_string displayMode(displayAttr != nullptr ? displayAttr : "");
		const char* const opacityAttr = vectorNode->getAttr("opacity");
		const stack_string opacityStr(opacityAttr != nullptr ? opacityAttr : "");

		if (!displayMode.empty() && displayMode.find("none") != stack_string::npos)
		{
			continue;
		}

		SNodeUserData userData = parentUserData;
		if (!opacityStr.empty())
		{
			const float opacityVal = static_cast<float>(atof(opacityStr.c_str()));
			if (std::isfinite(opacityVal))
			{
				userData.m_alpha *= std::min(1.0f, std::max(0.0f, opacityVal));
			}
			else
			{
				userData.m_alpha = 0.0f;
			}
		}

		if (nodeTag.find("g") != stack_string::npos && nodeTag.find("polygon") == stack_string::npos)
		{
			++groupNum;
			EvaluateNode(vectorNode, commandInput, groupNum, userData);
			continue;
		}

		TTempDrawCommands batchCommandInput;
		if (nodeTag.find("path") != stack_string::npos)
		{
			DrawPath(vectorNode, batchCommandInput);
		}
		else if (nodeTag.find("polygon") != stack_string::npos || nodeTag.find("polyline") != stack_string::npos)
		{
			DrawPolygon(vectorNode, batchCommandInput);
		}
		else if (nodeTag.find("circle") != stack_string::npos || nodeTag.find("ellipse") != stack_string::npos)
		{
			DrawCircle(vectorNode, batchCommandInput);
		}
		else if (nodeTag.find("rect") != stack_string::npos)
		{
			DrawRect(vectorNode, batchCommandInput);
		}
		else if (nodeTag.find("line") != stack_string::npos)
		{
			DrawLine(vectorNode, batchCommandInput);
		}

		if (!batchCommandInput.empty())
		{
			const char* const idAttr = vectorNode->getAttr("id");
			const stack_string layerName(idAttr != nullptr ? idAttr : "");
			ParseNodeUserData(layerName, userData);
			userData.m_alpha = parentUserData.m_alpha * userData.m_alpha;

			SDrawCommand_BeginFill* const pFillCommand = GetFillCommand(vectorNode, userData);
			SDrawCommand_SetLineStyle* const pStrokeCommand = GetStrokeCommand(vectorNode, userData);
			if (pFillCommand != nullptr || pStrokeCommand != nullptr)
			{
				SDrawCommand_Batch* const pBatchCommand = new SDrawCommand_Batch();
				if (pBatchCommand != nullptr)
				{
					pBatchCommand->SetDrawCommands(batchCommandInput, false);
				}

				if (pFillCommand != nullptr)
				{
					if (pStrokeCommand != nullptr)
					{
						SDrawCommand_Batch* const pBatchFillCommand = new SDrawCommand_Batch();
						TTempDrawCommands fillCommandInput;
						for (IDrawCommand* const pCmd : batchCommandInput)
						{
							if (pCmd != nullptr)
							{
								fillCommandInput.push_back(pCmd->Clone());
							}
						}
						if (pBatchFillCommand != nullptr)
						{
							pBatchFillCommand->SetDrawCommands(fillCommandInput, false);
							pBatchFillCommand->m_fillCommand = pFillCommand;
							pBatchFillCommand->m_groupId = ++groupNum;
							commandInput.push_back(pBatchFillCommand);
						}

						if (pBatchCommand != nullptr)
						{
							pBatchCommand->m_strokeCommand = pStrokeCommand;
							pBatchCommand->m_groupId = ++groupNum;
							commandInput.push_back(pBatchCommand);
						}
					}
					else if (pBatchCommand != nullptr)
					{
						pBatchCommand->m_fillCommand = pFillCommand;
						pBatchCommand->m_groupId = ++groupNum;
						commandInput.push_back(pBatchCommand);
					}
				}
				else if (pBatchCommand != nullptr)
				{
					pBatchCommand->m_strokeCommand = pStrokeCommand;
					pBatchCommand->m_groupId = ++groupNum;
					commandInput.push_back(pBatchCommand);
				}
			}
			else
			{
				for (IDrawCommand* const pCmd : batchCommandInput)
				{
					delete pCmd;
				}
			}
		}
	}
}

void CBuildingBlocks_SVGParser::DrawPath(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput)
{
	stack_string pathStr(nodeData->getAttr("d"));
	if (pathStr.empty())
	{
		return;
	}

	const stack_string xform(nodeData->getAttr("transform"));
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
		if (IsPathCommandChar(ch))
		{
			if (currentCommand != 0)
			{
				const bool isRelative = std::islower(currentCommand) != 0;
				const int upperCmd = std::toupper(currentCommand);
				if (upperCmd == 'H')
				{
					FlatXToPoint(commandPoints, extractedPoints);
					if (isRelative)
					{
						OffsetPointList(commandPoints, prevPoint, true, false);
					}
					for (const Vec2& pt : commandPoints)
					{
						commandInput.push_back(new SDrawCommand_LineTo(pt.x, pt.y));
						prevPoint = pt;
						prevControlPoint = pt;
					}
				}
				else if (upperCmd == 'V')
				{
					FlatYToPoint(commandPoints, extractedPoints);
					if (isRelative)
					{
						OffsetPointList(commandPoints, prevPoint, false, true);
					}
					for (const Vec2& pt : commandPoints)
					{
						commandInput.push_back(new SDrawCommand_LineTo(pt.x, pt.y));
						prevPoint = pt;
						prevControlPoint = pt;
					}
				}
				else
				{
					FlatToPoint(commandPoints, extractedPoints);
					if (isRelative)
					{
						OffsetPointList(commandPoints, prevPoint, false, false);
					}

					switch (upperCmd)
					{
					case 'M':
						for (size_t i = 0; i < commandPoints.size(); ++i)
						{
							const Vec2& pt = commandPoints[i];
							if (i == 0)
							{
								commandInput.push_back(new SDrawCommand_MoveTo(pt.x, pt.y));
								originPoint = pt;
							}
							else
							{
								commandInput.push_back(new SDrawCommand_LineTo(pt.x, pt.y));
							}
							prevPoint = pt;
							prevControlPoint = pt;
						}
						break;
					case 'L':
						for (const Vec2& pt : commandPoints)
						{
							commandInput.push_back(new SDrawCommand_LineTo(pt.x, pt.y));
							prevPoint = pt;
							prevControlPoint = pt;
						}
						break;
					case 'C':
						PathCommandCubicBezier(commandPoints, commandInput, prevPoint, prevControlPoint);
						break;
					case 'S':
						for (size_t i = 1; i < commandPoints.size(); i += 2)
						{
							const Vec2 reflectedControl = prevPoint + (prevPoint - prevControlPoint);
							const Vec2& c1 = commandPoints[i - 1];
							const Vec2& endPt = commandPoints[i];
							CurveToCubic(prevPoint.x, prevPoint.y, reflectedControl.x, reflectedControl.y, c1.x, c1.y, endPt.x, endPt.y, 1.0f, commandInput);
							prevControlPoint = c1;
							prevPoint = endPt;
						}
						break;
					case 'Q':
						for (size_t i = 1; i < commandPoints.size(); i += 2)
						{
							const Vec2& c = commandPoints[i - 1];
							const Vec2& endPt = commandPoints[i];
							commandInput.push_back(new SDrawCommand_CurveTo(c.x, c.y, endPt.x, endPt.y));
							prevControlPoint = c;
							prevPoint = endPt;
						}
						break;
					case 'T':
						for (const Vec2& pt : commandPoints)
						{
							const Vec2 reflectedControl = prevPoint + (prevPoint - prevControlPoint);
							commandInput.push_back(new SDrawCommand_CurveTo(reflectedControl.x, reflectedControl.y, pt.x, pt.y));
							prevControlPoint = reflectedControl;
							prevPoint = pt;
						}
						break;
					case 'Z':
						if (prevPoint != originPoint)
						{
							commandInput.push_back(new SDrawCommand_LineTo(originPoint.x, originPoint.y));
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
			if (pEnd != nullptr && pEnd != &pathStr[cursor])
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

	if (std::toupper(currentCommand) == 'Z' && prevPoint != originPoint)
	{
		commandInput.push_back(new SDrawCommand_LineTo(originPoint.x, originPoint.y));
	}

	ApplyNodeTransform(commandInput, xform, commandInput.size() - initialCount);
}

void CBuildingBlocks_SVGParser::DrawPolygon(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput)
{
	const stack_string pointsStr(nodeData->getAttr("points"));
	if (pointsStr.empty())
	{
		return;
	}

	const stack_string xform(nodeData->getAttr("transform"));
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

	const bool isPolyline = nodeData->getTag() != nullptr && _stricmp(nodeData->getTag(), "polyline") == 0;
	const size_t initialCount = commandInput.size();

	commandInput.reserve(initialCount + points.size() + (isPolyline ? 0 : 1));
	commandInput.push_back(new SDrawCommand_MoveTo(points[0].x, points[0].y));
	for (size_t i = 1; i < points.size(); ++i)
	{
		commandInput.push_back(new SDrawCommand_LineTo(points[i].x, points[i].y));
	}
	if (!isPolyline)
	{
		commandInput.push_back(new SDrawCommand_LineTo(points[0].x, points[0].y));
	}

	ApplyNodeTransform(commandInput, xform, commandInput.size() - initialCount);
}

void CBuildingBlocks_SVGParser::DrawRect(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput)
{
	const stack_string wStr(nodeData->getAttr("width"));
	const stack_string hStr(nodeData->getAttr("height"));

	const float width = wStr.empty() ? 0.0f : static_cast<float>(strtod(wStr.c_str(), nullptr));
	const float height = hStr.empty() ? 0.0f : static_cast<float>(strtod(hStr.c_str(), nullptr));
	if (width <= 0.0f || height <= 0.0f)
	{
		return;
	}

	const stack_string xform(nodeData->getAttr("transform"));
	const stack_string xStr(nodeData->getAttr("x"));
	const stack_string yStr(nodeData->getAttr("y"));
	const stack_string rxAttr(nodeData->getAttr("rx"));
	const stack_string ryAttr(nodeData->getAttr("ry"));

	const float x = xStr.empty() ? 0.0f : static_cast<float>(strtod(xStr.c_str(), nullptr));
	const float y = yStr.empty() ? 0.0f : static_cast<float>(strtod(yStr.c_str(), nullptr));

	float rx = rxAttr.empty() ? 0.0f : static_cast<float>(strtod(rxAttr.c_str(), nullptr));
	float ry = ryAttr.empty() ? 0.0f : static_cast<float>(strtod(ryAttr.c_str(), nullptr));
	if (rxAttr.empty() && !ryAttr.empty())
	{
		rx = ry;
	}
	else if (ryAttr.empty() && !rxAttr.empty())
	{
		ry = rx;
	}

	const size_t initialCount = commandInput.size();
	if (rx > 0.0f || ry > 0.0f)
	{
		const float halfW = width * 0.5f;
		const float halfH = height * 0.5f;
		rx = std::min(rx, halfW);
		ry = std::min(ry, halfH);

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
		commandInput.push_back(new SDrawCommand_MoveTo(x + rx, y));

		for (int i = 0; i < 4; ++i)
		{
			const Vec2 startPt = corners[i].edge + corners[i].startOffset;
			const Vec2 endPt = corners[i].edge + corners[i].endOffset;
			const Vec2 c0 = startPt + corners[i].startControlOffset;
			const Vec2 c1 = endPt + corners[i].endControlOffset;

			commandInput.push_back(new SDrawCommand_LineTo(startPt.x, startPt.y));
			CurveToCubic(startPt.x, startPt.y, c0.x, c0.y, c1.x, c1.y, endPt.x, endPt.y, 1.0f, commandInput);
		}
	}
	else
	{
		commandInput.reserve(initialCount + 5);
		commandInput.push_back(new SDrawCommand_MoveTo(x, y));
		commandInput.push_back(new SDrawCommand_LineTo(x + width, y));
		commandInput.push_back(new SDrawCommand_LineTo(x + width, y + height));
		commandInput.push_back(new SDrawCommand_LineTo(x, y + height));
		commandInput.push_back(new SDrawCommand_LineTo(x, y));
	}

	ApplyNodeTransform(commandInput, xform, commandInput.size() - initialCount);
}

void CBuildingBlocks_SVGParser::DrawCircle(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput)
{
	const stack_string rStr(nodeData->getAttr("r"));
	const stack_string rxStr(nodeData->getAttr("rx"));
	const stack_string ryStr(nodeData->getAttr("ry"));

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

	const stack_string xform(nodeData->getAttr("transform"));
	const stack_string cxStr(nodeData->getAttr("cx"));
	const stack_string cyStr(nodeData->getAttr("cy"));
	const float cx = cxStr.empty() ? 0.0f : static_cast<float>(strtod(cxStr.c_str(), nullptr));
	const float cy = cyStr.empty() ? 0.0f : static_cast<float>(strtod(cyStr.c_str(), nullptr));

	commandInput.reserve(commandInput.size() + 9);
	commandInput.push_back(new SDrawCommand_MoveTo(cx + rx, cy));

	const float invCosPiDiv8 = 1.0f / 0.9238795f;
	const Vec2 controlRadius(rx * invCosPiDiv8, ry * invCosPiDiv8);
	const Vec2 center(cx, cy);

	for (int i = 1; i <= 8; ++i)
	{
		const float angleRad = (45.0f * static_cast<float>(i)) * (gf_PI / 180.0f);
		const float controlAngleRad = (45.0f * static_cast<float>(i) - 22.5f) * (gf_PI / 180.0f);

		const Vec2 endPt(cx + rx * std::cos(angleRad), cy + ry * std::sin(angleRad));
		const Vec2 ctrlPt(center.x + controlRadius.x * std::cos(controlAngleRad), center.y + controlRadius.y * std::sin(controlAngleRad));
		commandInput.push_back(new SDrawCommand_CurveTo(ctrlPt.x, ctrlPt.y, endPt.x, endPt.y));
	}

	ApplyNodeTransform(commandInput, xform, 9);
}

void CBuildingBlocks_SVGParser::DrawLine(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput)
{
	const stack_string xform(nodeData->getAttr("transform"));
	const stack_string x1Str(nodeData->getAttr("x1"));
	const stack_string y1Str(nodeData->getAttr("y1"));
	const stack_string x2Str(nodeData->getAttr("x2"));
	const stack_string y2Str(nodeData->getAttr("y2"));

	const float x1 = x1Str.empty() ? 0.0f : static_cast<float>(atof(x1Str.c_str()));
	const float y1 = y1Str.empty() ? 0.0f : static_cast<float>(atof(y1Str.c_str()));
	const float x2 = x2Str.empty() ? 0.0f : static_cast<float>(atof(x2Str.c_str()));
	const float y2 = y2Str.empty() ? 0.0f : static_cast<float>(atof(y2Str.c_str()));

	commandInput.push_back(new SDrawCommand_MoveTo(x1, y1));
	commandInput.push_back(new SDrawCommand_LineTo(x2, y2));
	ApplyNodeTransform(commandInput, xform, 2);
}

SDrawCommand_BeginFill* CBuildingBlocks_SVGParser::GetFillCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData)
{
	stack_string fillColorStr(nodeData->getAttr("fill"));
	if (!fillColorStr.empty() && strcmp(fillColorStr.c_str(), "none") == 0)
	{
		return nullptr;
	}

	ColorF fillColor(0.0f, 0.0f, 0.0f, userData.m_alpha);
	if (!fillColorStr.empty())
	{
		for (size_t i = 0; i < fillColorStr.length(); ++i)
		{
			fillColorStr[i] = static_cast<char>(std::toupper(fillColorStr[i]));
		}
		SetRGBFromHexString(fillColor, fillColorStr.c_str());
	}

	const uint8 a = static_cast<uint8>(fillColor.a * 255.0f);
	const uint8 r = static_cast<uint8>(fillColor.r * 255.0f);
	const uint8 g = static_cast<uint8>(fillColor.g * 255.0f);
	const uint8 b = static_cast<uint8>(fillColor.b * 255.0f);
	const uint32 argbColor = (static_cast<uint32>(a) << 24)
		| (static_cast<uint32>(r) << 16)
		| (static_cast<uint32>(g) << 8)
		| static_cast<uint32>(b);
	return new SDrawCommand_BeginFill(argbColor, userData.m_colorStyle);
}

SDrawCommand_SetLineStyle* CBuildingBlocks_SVGParser::GetStrokeCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData)
{
	stack_string strokeColorStr(nodeData->getAttr("stroke"));
	if (strokeColorStr.empty() || strokeColorStr[0] != '#'
		|| (strokeColorStr.length() != 7 && strokeColorStr.length() != 4))
	{
		return nullptr;
	}

	ColorF strokeColor(0.0f, 0.0f, 0.0f, userData.m_alpha);
	for (size_t i = 0; i < strokeColorStr.length(); ++i)
	{
		strokeColorStr[i] = static_cast<char>(std::toupper(strokeColorStr[i]));
	}
	SetRGBFromHexString(strokeColor, strokeColorStr.c_str());

	const stack_string strokeWidthStr(nodeData->getAttr("stroke-width"));
	const stack_string strokeMiterLimitStr(nodeData->getAttr("stroke-miterlimit"));
	const stack_string strokeLineCapStr(nodeData->getAttr("stroke-linecap"));
	const stack_string strokeLineJoinStr(nodeData->getAttr("stroke-linejoin"));

	const float miterLimit = !strokeMiterLimitStr.empty() ? static_cast<float>(atof(strokeMiterLimitStr.c_str())) : 4.0f;
	const float lineWidth = !strokeWidthStr.empty() ? static_cast<float>(atof(strokeWidthStr.c_str())) : 1.0f;

	int capStyleInt = 2;
	if (strcmp(strokeLineCapStr.c_str(), "round") == 0)
	{
		capStyleInt = 0;
	}
	else if (strcmp(strokeLineCapStr.c_str(), "square") == 0)
	{
		capStyleInt = 1;
	}

	int jointStyleInt = 2;
	if (strcmp(strokeLineJoinStr.c_str(), "round") == 0)
	{
		jointStyleInt = 0;
	}
	else if (strcmp(strokeLineJoinStr.c_str(), "bevel") == 0)
	{
		jointStyleInt = 1;
	}

	const uint8 a = static_cast<uint8>(strokeColor.a * 255.0f);
	const uint8 r = static_cast<uint8>(strokeColor.r * 255.0f);
	const uint8 g = static_cast<uint8>(strokeColor.g * 255.0f);
	const uint8 b = static_cast<uint8>(strokeColor.b * 255.0f);
	const uint32 argbColor = (static_cast<uint32>(a) << 24)
		| (static_cast<uint32>(r) << 16)
		| (static_cast<uint32>(g) << 8)
		| static_cast<uint32>(b);

	return new SDrawCommand_SetLineStyle(
		lineWidth,
		argbColor,
		userData.m_colorStyle,
		false,
		static_cast<EBuildingBlocks_LineScaleStyle::Enum>(0),
		static_cast<EBuildingBlocks_StrokeCapStyle::Enum>(capStyleInt),
		static_cast<EBuildingBlocks_StrokeJointStyle::Enum>(jointStyleInt),
		miterLimit);
}

void CBuildingBlocks_SVGParser::PathCommandCubicBezier(
	const TCustomShapePointData& commandPoints,
	TTempDrawCommands& commandInput,
	Vec2& prevPoint,
	Vec2& prevControlPoint)
{
	const size_t count = commandPoints.size();
	if (count < 3 || (count % 3) != 0)
	{
		return;
	}

	for (size_t i = 2; i < count; i += 3)
	{
		const Vec2& c0 = commandPoints[i - 2];
		const Vec2& c1 = commandPoints[i - 1];
		const Vec2& endPt = commandPoints[i];
		CurveToCubic(prevPoint.x, prevPoint.y, c0.x, c0.y, c1.x, c1.y, endPt.x, endPt.y, 1.0f, commandInput);
		prevControlPoint = c1;
		prevPoint = endPt;
	}
}

void CBuildingBlocks_SVGParser::CurveToCubic(
	float x0,
	float y0,
	float c0x,
	float c0y,
	float c1x,
	float c1y,
	float x1,
	float y1,
	float tolerance,
	TTempDrawCommands& commandInput)
{
	const float dx0 = c0x - x0;
	const float dx1 = c1x - x1;

	float cx = 0.0f;
	float cy = 0.0f;

	if (dx0 == 0.0f)
	{
		if (dx1 == 0.0f)
		{
			commandInput.push_back(new SDrawCommand_LineTo(x1, y1));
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
				commandInput.push_back(new SDrawCommand_LineTo(x1, y1));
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
		commandInput.push_back(new SDrawCommand_CurveTo(cx, cy, x1, y1));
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

void CBuildingBlocks_SVGParser::FlatToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints)
{
	const size_t pairCount = flatPoints.size() / 2;
	points.reserve(points.size() + pairCount);
	for (size_t i = 0; i + 1 < flatPoints.size(); i += 2)
	{
		points.emplace_back(flatPoints[i], flatPoints[i + 1]);
	}
}

void CBuildingBlocks_SVGParser::FlatXToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints)
{
	points.reserve(points.size() + flatPoints.size());
	for (const float x : flatPoints)
	{
		points.emplace_back(x, 0.0f);
	}
}

void CBuildingBlocks_SVGParser::FlatYToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints)
{
	points.reserve(points.size() + flatPoints.size());
	for (const float y : flatPoints)
	{
		points.emplace_back(0.0f, y);
	}
}

void CBuildingBlocks_SVGParser::ApplyNodeTransform(TTempDrawCommands& drawCommands, const stack_string& xformStr, size_t newCount)
{
	if (drawCommands.empty() || newCount == 0)
	{
		return;
	}

	Matrix33 mtx(IDENTITY);
	if (!xformStr.empty())
	{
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
	}

	if (Matrix33IsNotIdentity(mtx) && drawCommands.size() >= newCount)
	{
		const size_t startIndex = drawCommands.size() - newCount;
		for (size_t i = startIndex; i < drawCommands.size(); ++i)
		{
			IDrawCommand* const pCmd = drawCommands[i];
			if (pCmd != nullptr && pCmd->IsPointCommand())
			{
				pCmd->ApplyMatrixTransform(mtx);
			}
		}
	}
}

void CBuildingBlocks_SVGParser::OptimizeBatchCommands(TTempBatchCommands& batches)
{
	TTempBatchCommands optimized;
	for (size_t i = 0; i < batches.size(); ++i)
	{
		SDrawCommand_Batch* const pBaseBatch = batches[i];
		if (pBaseBatch == nullptr)
		{
			continue;
		}

		SDrawCommand_BeginFill* const pFillCommand = pBaseBatch->m_fillCommand;
		SDrawCommand_SetLineStyle* const pStrokeCommand = pBaseBatch->m_strokeCommand;
		if (pFillCommand == nullptr && pStrokeCommand == nullptr)
		{
			delete pBaseBatch;
			batches[i] = nullptr;
			continue;
		}

		TTempDrawCommands optimizedPathCommands;
		TTempDrawCommands initialBatchCommands;

		SDrawCommand_Batch* const pFirstBatch = new SDrawCommand_Batch();
		pBaseBatch->AppendSelfToFlatList(initialBatchCommands, false, true);
		pFirstBatch->SetDrawCommands(initialBatchCommands, false);
		pFirstBatch->m_executeAlways = true;
		optimizedPathCommands.push_back(pFirstBatch);

		for (size_t j = i + 1; j < batches.size(); ++j)
		{
			SDrawCommand_Batch* const pCandidate = batches[j];
			if (pCandidate == nullptr)
			{
				continue;
			}

			const bool fillMatches = FillCommandsEqual(pFillCommand, pCandidate->m_fillCommand);
			const bool strokeMatches = StrokeCommandsEqual(pStrokeCommand, pCandidate->m_strokeCommand);
			if (!fillMatches || !strokeMatches)
			{
				continue;
			}

			TTempDrawCommands checkBatchCommands;
			SDrawCommand_Batch* const pChildBatch = new SDrawCommand_Batch();
			pCandidate->AppendSelfToFlatList(checkBatchCommands, false, true);
			pChildBatch->SetDrawCommands(checkBatchCommands, false);
			pChildBatch->m_executeAlways = true;
			optimizedPathCommands.push_back(pChildBatch);

			delete pCandidate;
			batches[j] = nullptr;
		}

		SDrawCommand_Batch* const pCombinedBatch = new SDrawCommand_Batch();
		pCombinedBatch->SetDrawCommands(optimizedPathCommands, true);

		if (pFillCommand != nullptr)
		{
			pCombinedBatch->m_fillCommand = new SDrawCommand_BeginFill(pFillCommand->m_fillColor, pFillCommand->m_fillColorStyle);
			if (pStrokeCommand == nullptr)
			{
				pCombinedBatch->m_drawFullAlways = true;
			}
		}

		if (pStrokeCommand != nullptr)
		{
			pCombinedBatch->m_strokeCommand = new SDrawCommand_SetLineStyle(*pStrokeCommand);
		}

		optimized.push_back(pCombinedBatch);

		delete pBaseBatch;
		batches[i] = nullptr;
	}

	batches.swap(optimized);
}

Matrix33 CBuildingBlocks_SVGParser::ParseMatrixVector(const stack_string& matStr)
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

Matrix33 CBuildingBlocks_SVGParser::ParseTranslationVector(const stack_string& matStr)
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

Matrix33 CBuildingBlocks_SVGParser::ParseScaleVector(const stack_string& matStr)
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

void CBuildingBlocks_SVGParser::ParseNodeUserData(const stack_string& userStr, SNodeUserData& rOUT_userData)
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

void CBuildingBlocks_SVGParser::ParseNodeUserDataAttribute(const stack_string& attributeStr, SNodeUserData& rOUT_userData)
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

uint32 CBuildingBlocks_SVGParser::MakeHash(const char* pName)
{
	return CCrc32::ComputeLowercase(pName);
}

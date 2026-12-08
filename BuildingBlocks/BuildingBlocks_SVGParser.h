#pragma once

#include "Defs/BuildingBlocksWidgets_edef.inl"
#include <CryCore/BaseTypes.h>
#include <CryCore/Containers/CryListenerSet.h>
#include <CryCore/Memory/TempAllocator.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryMath/Cry_Vector2.h>
#include <CryMath/Cry_Vector4.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/File/IFileChangeMonitor.h>
#include <CrySystem/ISystem.h>
#include <CryThreading/IJobManager.h>
#include <ICIGUI/IBuildingBlocksJobManager.h>
#include <ICIGUI/IBuildingBlocksSVGUpdateListener.h>
#include <unordered_map>
#include <vector>

class XmlNodeRef;
struct IDrawCommand;
struct SDrawCommand_Batch;
struct SDrawCommand_BeginFill;
struct SDrawCommand_SetLineStyle;

struct SBuildingBlocks_SVGElementDataBase
{
	SBuildingBlocks_SVGElementDataBase() = default;
	explicit SBuildingBlocks_SVGElementDataBase(const Vec4& viewBox)
		: m_viewBox(viewBox)
	{
	}

	virtual ~SBuildingBlocks_SVGElementDataBase() = default;
	virtual const SDrawCommand_Batch* GetDrawCommands(float playhead) const { return nullptr; }

	Vec4 m_viewBox = Vec4(ZERO);
};

struct SBuildingBlocks_StaticSVGElementData : public SBuildingBlocks_SVGElementDataBase
{
	SBuildingBlocks_StaticSVGElementData(const Vec4& viewBox, SDrawCommand_Batch* pDrawCommands)
		: SBuildingBlocks_SVGElementDataBase(viewBox)
		, m_drawCommands(pDrawCommands)
	{
	}

	virtual ~SBuildingBlocks_StaticSVGElementData() override
	{
		delete m_drawCommands;
		m_drawCommands = nullptr;
	}

	virtual const SDrawCommand_Batch* GetDrawCommands(float playhead) const override
	{
		return m_drawCommands;
	}

	SDrawCommand_Batch* m_drawCommands = nullptr;
};

struct SBuildingBlocks_AnimatedSVGElementData : public SBuildingBlocks_SVGElementDataBase
{
	SBuildingBlocks_AnimatedSVGElementData(const Vec4& viewBox, const std::vector<SDrawCommand_Batch*>& frames)
		: SBuildingBlocks_SVGElementDataBase(viewBox)
		, m_drawCommandFrames(frames)
	{
	}

	virtual ~SBuildingBlocks_AnimatedSVGElementData() override
	{
		for (SDrawCommand_Batch* pBatch : m_drawCommandFrames)
		{
			delete pBatch;
		}
		m_drawCommandFrames.clear();
	}

	virtual const SDrawCommand_Batch* GetDrawCommands(float playhead) const override;

	std::vector<SDrawCommand_Batch*> m_drawCommandFrames;
};

class CBuildingBlocks_SVGParser
	: public IFileChangeListener
	, public ISystemEventListener
{
public:
	using TCustomShapePointData = std::vector<Vec2, TempAllocator<Vec2>>;
	using TCustomShapeFlatPointData = std::vector<float, TempAllocator<float>>;
	using TTempDrawCommands = std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>>;
	using TTempBatchCommands = std::vector<SDrawCommand_Batch*, TempAllocator<SDrawCommand_Batch*>>;
	using THash = uint32;

	struct SNodeUserData
	{
		float m_alpha = 1.0f;
		EBuildingBlocks_ColorStyle::Enum m_colorStyle = EBuildingBlocks_ColorStyle::LAST;
	};

	static void Init();
	static void ShutDown();
	static CBuildingBlocks_SVGParser* GetInstance()
	{
		if (s_svgParserInstance == nullptr)
		{
			Init();
		}
		return s_svgParserInstance;
	}

	void Initialize();
	void AddSVGUpdateListener(IBuildingBlocksSVGUpdateListener* pListener) { m_svgUpdateListeners.Add(pListener, nullptr, false); }
	void RemoveSVGUpdateListener(IBuildingBlocksSVGUpdateListener* pListener) { m_svgUpdateListeners.Remove(pListener); }

	const SBuildingBlocks_SVGElementDataBase* ParseSVGData(const char* xmlPath);
	const SBuildingBlocks_SVGElementDataBase* GetSVGData(const char* xmlPath) const
	{
		if (xmlPath == nullptr || xmlPath[0] == '\0')
		{
			return nullptr;
		}
		const uint32 hashId = MakeHash(xmlPath);
		const std::unordered_map<uint32, const SBuildingBlocks_SVGElementDataBase*>::const_iterator it = m_SVGElements.find(hashId);
		return it != m_SVGElements.end() ? it->second : nullptr;
	}

private:
	CBuildingBlocks_SVGParser() = default;
	virtual ~CBuildingBlocks_SVGParser() override
	{
		for (std::pair<const uint32, const SBuildingBlocks_SVGElementDataBase*>& entry : m_SVGElements)
		{
			delete entry.second;
		}
		m_SVGElements.clear();

		if (gEnv && gEnv->pSystem)
		{
			if (ISystemEventDispatcher* const pDispatcher = gEnv->pSystem->GetISystemEventDispatcher())
			{
				pDispatcher->RemoveListener(this);
			}
		}
		if (gEnv && gEnv->pFileChangeMonitor)
		{
			gEnv->pFileChangeMonitor->UnregisterListener(this);
		}
	}

	virtual void OnFileChange(const SFileChangeInfo& fileInfo) override;
	virtual void OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam) override;
	virtual EProfiledSubsystem GetSystemEventSubSystem() const override { return PROFILE_UI; }

	static uint32 MakeHash(const char* pName);
	static void ParseCommandFrame(const XmlNodeRef& root, TTempBatchCommands& commandFrames, bool parseEmpty);
	static void EvaluateNode(
		const XmlNodeRef& nodeData,
		TTempBatchCommands& commandInput,
		uint16& groupNum,
		const SNodeUserData& parentUserData);

	static void DrawPath(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput);
	static void DrawPolygon(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput);
	static void DrawRect(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput);
	static void DrawCircle(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput);
	static void DrawLine(const XmlNodeRef& nodeData, TTempDrawCommands& commandInput);

	static SDrawCommand_BeginFill* GetFillCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData);
	static SDrawCommand_SetLineStyle* GetStrokeCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData);

	static void PathCommandCubicBezier(
		const TCustomShapePointData& commandPoints,
		TTempDrawCommands& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void CurveToCubic(
		float x0,
		float y0,
		float c0x,
		float c0y,
		float c1x,
		float c1y,
		float x1,
		float y1,
		float tolerance,
		TTempDrawCommands& commandInput);

	static void FlatToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints);
	static void FlatXToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints);
	static void FlatYToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints);

	static void ApplyNodeTransform(TTempDrawCommands& drawCommands, const stack_string& xformStr, size_t newCount);
	static void OptimizeBatchCommands(TTempBatchCommands& batches);

	static Matrix33 ParseMatrixVector(const stack_string& matStr);
	static Matrix33 ParseTranslationVector(const stack_string& matStr);
	static Matrix33 ParseScaleVector(const stack_string& matStr);
	static void ParseNodeUserData(const stack_string& userStr, SNodeUserData& rOUT_userData);
	static void ParseNodeUserDataAttribute(const stack_string& attributeStr, SNodeUserData& rOUT_userData);

	std::unordered_map<uint32, const SBuildingBlocks_SVGElementDataBase*> m_SVGElements;
	SCIGListenerSet<IBuildingBlocksSVGUpdateListener> m_svgUpdateListeners;
	SBackgroundWorkState m_initJobState;
	bool m_isInitializing = true;

	static CBuildingBlocks_SVGParser* s_svgParserInstance;
};

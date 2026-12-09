#pragma once

#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Containers/CigListenerSet.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryGame/BuildingBlocks/BuildingBlocksTypes.h>
#include <CrySystem/File/IFileChangeMonitor.h>
#include <CrySystem/ISystem.h>
#include <CryThreading/IJobManager.h>
#include <unordered_map>
#include <vector>

struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksSVGUpdateListener;
struct IEntityComponentUIPaintRenderNode;
struct SBuildingBlocks_StyleDef;
struct TPaintObjectHandle;
class XmlNodeRef;

struct SPaintSVGDrawCommandInput
{
	enum EType : uint8
	{
		NEXT = 0,
		FILL = 1,
		STROKE = 2,
		MOVE = 3,
		LINE = 4,
		CURVE = 5
	};

	SPaintSVGDrawCommandInput() = default;
	SPaintSVGDrawCommandInput(EType type, const Vec2& pos, const Vec2& cpos)
		: m_type(type)
		, m_pos(pos)
		, m_cpos(cpos)
	{
	}

	EType m_type = NEXT;
	Vec2 m_pos = Vec2(ZERO);
	Vec2 m_cpos = Vec2(ZERO);
};

struct SPaintSVGCommandBatch
{
	struct SFillColorCommand
	{
		ColorB m_mainColour;
		EBuildingBlocks_ColorStyle::Enum m_colorStyle;
	};

	struct SLineStyleCommand
	{
		float m_lineWidth;
		ColorB m_mainColour;
		EBuildingBlocks_ColorStyle::Enum m_colorStyle;
		EBuildingBlocks_PaintLineSettings::ELineJoins m_lineJoins;
		EBuildingBlocks_PaintLineSettings::ELineCap m_lineCap;
		float m_miterLimit;
	};

	bool HasCommands() const { return !m_drawCommandInput.empty(); }
	bool HasFillCommands() const { return !m_cmdSetFillColorList.empty(); }
	bool HasStrokeCommands() const { return !m_cmdSetLineStyleList.empty(); }

	void PushSetFillColorCommand(const ColorB& color, EBuildingBlocks_ColorStyle::Enum colorStyle);
	void PushStrokeLineStyleCommand(
		float lineWidth,
		const ColorB& color,
		EBuildingBlocks_ColorStyle::Enum colorStyle,
		EBuildingBlocks_PaintLineSettings::ELineJoins lineJoins,
		EBuildingBlocks_PaintLineSettings::ELineCap lineCap,
		float miterLimit);
	void ApplyDrawCommands(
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
		const ColorB& newColor) const;
	void ApplyTransforms(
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
		const float& bY) const;

	std::vector<SFillColorCommand> m_cmdSetFillColorList;
	std::vector<SLineStyleCommand> m_cmdSetLineStyleList;
	std::vector<SPaintSVGDrawCommandInput> m_drawCommandInput;
};

struct SPaintSVGElementDataBase
{
	SPaintSVGElementDataBase() = default;
	SPaintSVGElementDataBase(const Vec4& viewBox, const char* filename)
		: m_viewBox(viewBox)
		, m_filename(filename)
		, m_refCount(0)
	{
	}

	virtual ~SPaintSVGElementDataBase() = default;
	virtual const SPaintSVGCommandBatch* GetDrawCommands(float playhead) const { return nullptr; }

	Vec4 m_viewBox = Vec4(ZERO);
	string m_filename;
	uint16 m_refCount = 0;
};

struct SPaintStaticSVGElementData : public SPaintSVGElementDataBase
{
	SPaintStaticSVGElementData(const Vec4& viewBox, const char* filename, SPaintSVGCommandBatch* pDrawCommands)
		: SPaintSVGElementDataBase(viewBox, filename)
		, m_drawCommands(pDrawCommands)
	{
	}

	virtual ~SPaintStaticSVGElementData() override
	{
		delete m_drawCommands;
	}

	virtual const SPaintSVGCommandBatch* GetDrawCommands(float playhead) const override
	{
		return m_drawCommands;
	}

	SPaintSVGCommandBatch* m_drawCommands = nullptr;
};

struct SPaintAnimatedSVGElementData : public SPaintSVGElementDataBase
{
	SPaintAnimatedSVGElementData(const Vec4& viewBox, const char* filename, const std::vector<SPaintSVGCommandBatch*>& frames)
		: SPaintSVGElementDataBase(viewBox, filename)
		, m_drawCommandFrames(frames)
	{
	}

	virtual ~SPaintAnimatedSVGElementData() override
	{
		for (SPaintSVGCommandBatch* pBatch : m_drawCommandFrames)
		{
			delete pBatch;
		}
	}

	virtual const SPaintSVGCommandBatch* GetDrawCommands(float playhead) const override;

	std::vector<SPaintSVGCommandBatch*> m_drawCommandFrames;
};

class CPaintSVGParser
	: public IFileChangeListener
	, public ISystemEventListener
{
public:
	using TCustomShapePointData = std::vector<Vec2, TempAllocator<Vec2>>;
	using TCustomShapeFlatPointData = std::vector<float, TempAllocator<float>>;
	using TTempPaintDrawCommandInputs = std::vector<SPaintSVGDrawCommandInput, TempAllocator<SPaintSVGDrawCommandInput>>;
	using TTempPaintBatchCommands = std::vector<SPaintSVGCommandBatch*, TempAllocator<SPaintSVGCommandBatch*>>;
	using THash = uint32;

	struct SNodeUserData
	{
		float m_alpha = 1.0f;
		EBuildingBlocks_ColorStyle::Enum m_colorStyle = EBuildingBlocks_ColorStyle::LAST;
	};

	static void ShutDown();
	static CPaintSVGParser* GetInstance();

	void Initialize();
	void AddSVGUpdateListener(IBuildingBlocksSVGUpdateListener* pListener) { m_svgUpdateListeners.Add(pListener, nullptr, false); }
	void RemoveSVGUpdateListener(IBuildingBlocksSVGUpdateListener* pListener) { m_svgUpdateListeners.Remove(pListener); }

	const SPaintSVGElementDataBase* ParseSVGData(const char* filename);
	const SPaintSVGElementDataBase* GetSVGData(const char* filename) const;
	void LoadData(const char* filename, struct IPaintSVGEntry* pEntry);

private:
	CPaintSVGParser() = default;

	virtual ~CPaintSVGParser() override
	{
		for (std::pair<const uint32, SPaintSVGElementDataBase*>& entry : m_SVGElements)
		{
			delete entry.second;
		}
		m_SVGElements.clear();

		if (gEnv && gEnv->pSystem)
		{
			if (ISystemEventDispatcher* pDispatcher = gEnv->pSystem->GetISystemEventDispatcher())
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
	virtual void OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam) override {}

	static uint32 MakeHash(const char* pName);
	static void ParseCommandFrame(const XmlNodeRef& root, TTempPaintBatchCommands& commandFrames, bool parseEmpty);
	static void EvaluateNode(
		const XmlNodeRef& nodeData,
		SPaintSVGCommandBatch* pCommandBatch,
		TTempPaintDrawCommandInputs& commandInputs,
		const SNodeUserData& parentUserData);

	static void DrawPath(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput);
	static void DrawPolygon(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput);
	static void DrawRect(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput);
	static void DrawCircle(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput);
	static void DrawLine(const XmlNodeRef& nodeData, TTempPaintDrawCommandInputs& commandInput);

	static void ParseStrokeCommand(
		const XmlNodeRef& nodeData,
		const SNodeUserData& userData,
		SPaintSVGCommandBatch* pCommandBatch);

	static void PathCommandMove(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& originPoint,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void PathCommandCubicBezier(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void PathCommandCubicBezierShort(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void PathCommandQuadraticBezier(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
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
		TTempPaintDrawCommandInputs& commandInput);

	static void ApplyNodeTransform(
		TTempPaintDrawCommandInputs& drawCommands,
		const stack_string& xformStr,
		size_t newCount);
	static void MatrixTransform(
		TTempPaintDrawCommandInputs& drawCommands,
		const Matrix33& xformVec,
		size_t newCount);

	static void ParseNodeUserData(const stack_string& userStr, SNodeUserData& rOUT_userData);
	static void ParseNodeUserDataAttribute(const stack_string& attributeStr, SNodeUserData& rOUT_userData);
	static bool IsFillCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData);
	static bool IsStrokeCommand(const XmlNodeRef& nodeData, const SNodeUserData& userData);
	static void ParseFillCommand(
		const XmlNodeRef& nodeData,
		const SNodeUserData& userData,
		SPaintSVGCommandBatch* pCommandBatch);
	static Vec4 ParseViewBoxVector(const stack_string& viewBoxStr);
	static bool IsPathCommand(int asciiCode);
	static bool IsZCommand(int asciiCode);
	static bool IsHCommand(int asciiCode);
	static bool IsVCommand(int asciiCode);
	static bool IsRelativeCommand(int asciiCode);
	static void FlatToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints);
	static void FlatXToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints);
	static void FlatYToPoint(TCustomShapePointData& points, const TCustomShapeFlatPointData& flatPoints);
	static void RelativeToAbsolute(TCustomShapePointData& points, const Vec2& offset, bool isH, bool isV);
	static void PathCommandLine(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void PathCommandHLine(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void PathCommandVLine(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static void PathCommandQuadraticBezierShort(
		const TCustomShapePointData& commandPoints,
		TTempPaintDrawCommandInputs& commandInput,
		Vec2& prevPoint,
		Vec2& prevControlPoint);
	static Matrix33 ParseMatrixVector(const stack_string& matStr);
	static Matrix33 ParseTranslationVector(const stack_string& matStr);
	static Matrix33 ParseScaleVector(const stack_string& matStr);
	static void SetRGBFromHexString(ColorF& color, const char* hexCode);

	std::unordered_map<uint32, SPaintSVGElementDataBase*> m_SVGElements;
	SCIGListenerSet<IBuildingBlocksSVGUpdateListener> m_svgUpdateListeners;
	SBackgroundWorkState m_initJobState;
	bool m_isInitializing = true;

	static CPaintSVGParser* s_svgParserInstance;
};

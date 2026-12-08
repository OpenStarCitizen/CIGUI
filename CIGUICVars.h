#pragma once

#include <CryCore/BaseTypes.h>

class CCIGUICVars
{
public:
	struct SCanvasDecalVars
	{
		int useTextureStreaming;
	};

	struct SDebugBase
	{
		int gui;
		float cullDistance;
		const char* entityFilter;
	};

	struct SDebugBreakpoint
	{
		int64 publish_id;
		int64 register_id;
	};

	struct SDebugBindings : public SDebugBase
	{
		const char* variableFilter;
		int watches;
		SDebugBreakpoint breakpoint;
	};

	struct SDebugBuildingBlocks
	{
		int gui;
		float helperLineWidth;
		float helperSize;
		int enableHelpers;
		int debugPadNavigation;
		float navigableDistanceSensitivity;
		float navigableAngleRestriction;
		int logVerbosity;
		float cullDistance;
		const char* widgetFilter;
		const char* entityFilter;
		const char* hierarchyInfo;
		int optimizedStyles;
		int cullingFlags;
		int grabControlsDebug;
		int jobManagerMode;
		int transformAffectsSize;
		int enableOperationChecking;
		float rayIntersectionScaleOffset;
		int forceNodeCulling;
		int batchWorkInstances;
		int forceDeferredInstantiation;
		int displayIntersectionPrimtives;
	};

	struct SDebugEntityService : public SDebugBase
	{
		int poolSize;
		int logVerbosity;
		int overrideCommsSpawner;
	};

	struct SDebugRTT
	{
		int debug;
	};

	struct SPaintVars
	{
		int overrideFlash;
	};

	struct SPrimitiveRenderNodeVars
	{
		int debug;
		int drawAABBs;
	};

	struct STextInput
	{
		float inputRepeatDelay;
		float inputRepeatRate;
	};

	void RegisterConsoleCommandsAndVars();
	void UnregisterConsoleCommandsAndVars();

	SDebugBuildingBlocks ui_buildingBlocks;
	SDebugBindings ui_bindings;
	SDebugBase ui_primitives;
	SDebugEntityService ui_entityservice;
	SCanvasDecalVars ui_canvasDecalVars;
	SPrimitiveRenderNodeVars ui_primitiveRenderNode;
	SDebugRTT ui_rtt;
	STextInput ui_textinput;
	SPaintVars ui_paint;
};

extern CCIGUICVars* g_pCIGUICVars;

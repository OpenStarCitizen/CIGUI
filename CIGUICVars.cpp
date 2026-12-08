#include "StdAfx.h"
#include "CIGUICVars.h"

#include "CIGUI.h"
#include <ICIGUI/IAssetManager.h>
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <CryCore/CryString.h>
#include <CryEntitySystem/IEntity.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/IConsole.h>
#include <ICIGUI/IEntityComponentUIBindingsVendor.h>
#include <cstdlib>
#include <cstring>

static void CmdResetTextureCache(IConsoleCmdArgs* args)
{
	g_pCIGUI->GetAssetManager()->Debug_ResetTextures();
}

static void CmdRetainSpoofVariable(IConsoleCmdArgs* args)
{
	if (args != nullptr && args->GetArgCount() >= 2)
	{
		CryStackStringT<char, 512> pEntityName(args->GetArg(1));
		pEntityName.MakeLower();

		CryStackStringT<char, 512> pVarName(args->GetArg(2));
		pVarName.MakeLower();

		CBindingsURL varURL(CBindingsURL(), pVarName.c_str());

		gEnv->pEntitySystem->ForEachEntity([&pEntityName, &varURL](IEntityPtr pEntity)
		{
			CRY_ASSERT(pEntity);
			CryStackStringT<char, 512> entName(pEntity->GetName());
			entName.MakeLower();
			if (strcmp(entName.c_str(), pEntityName.c_str()) == 0)
			{
				if (TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = pEntity->GetComponent<IEntityComponentUIBindingsVendor>())
				{
					pVendor->Debug_RetainSpoofVariable(varURL);
				}
			}
		}, false);
	}
}

static void CmdChangeSpoofVariable(IConsoleCmdArgs* args)
{
	if (args != nullptr && args->GetArgCount() >= 4)
	{
		CryStackStringT<char, 512> pEntityName(args->GetArg(1));
		pEntityName.MakeLower();

		CryStackStringT<char, 512> pVarName(args->GetArg(2));
		pVarName.MakeLower();

		const EBindingsVariantType varType = static_cast<EBindingsVariantType>(static_cast<uint8>(atoi(args->GetArg(3))));
		const char* pVarValue = args->GetArg(4);
		CBindingsURL varURL(CBindingsURL(), pVarName.c_str());

		gEnv->pEntitySystem->ForEachEntity([&pEntityName, &varURL, &varType, &pVarValue](IEntityPtr pEntity)
		{
			CRY_ASSERT(pEntity);
			CryStackStringT<char, 512> entName(pEntity->GetName());
			entName.MakeLower();
			if (strcmp(entName.c_str(), pEntityName.c_str()) == 0)
			{
				if (TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = pEntity->GetComponent<IEntityComponentUIBindingsVendor>())
				{
					switch (varType)
					{
					case 1:
						pVendor->Debug_ChangeSpoofVariable(varURL, strcmp(pVarValue, "false") != 0, -1.0f);
						break;
					case 2:
						pVendor->Debug_ChangeSpoofVariable(varURL, static_cast<int64>(atoi(pVarValue)), -1.0f);
						break;
					case 3:
						pVendor->Debug_ChangeSpoofVariable(varURL, static_cast<float>(atof(pVarValue)), -1.0f);
						break;
					case 4:
						pVendor->Debug_ChangeSpoofVariable(varURL, CryStringT<char>(pVarValue), -1.0f);
						break;
					case 5:
					{
						const char* locLabel = "@LOC_BADSTRING";
						if (pVarValue != nullptr)
						{
							locLabel = (*pVarValue == '@') ? pVarValue : "@LOC_BADTOKEN";
						}
						CLocIdentifierRef locIdRef(locLabel);
						pVendor->Debug_ChangeSpoofVariable(varURL, CLocString(locIdRef), -1.0f);
						break;
					}
					default:
						break;
					}
				}
			}
		}, false);
	}
}

static void CmdReleaseSpoofVariable(IConsoleCmdArgs* args)
{
	if (args != nullptr && args->GetArgCount() >= 2)
	{
		CryStackStringT<char, 512> pEntityName(args->GetArg(1));
		pEntityName.MakeLower();

		CryStackStringT<char, 512> pVarName(args->GetArg(2));
		pVarName.MakeLower();

		CBindingsURL varURL(CBindingsURL(), pVarName.c_str());

		gEnv->pEntitySystem->ForEachEntity([&pEntityName, &varURL](IEntityPtr pEntity)
		{
			CRY_ASSERT(pEntity);
			CryStackStringT<char, 512> entName(pEntity->GetName());
			entName.MakeLower();
			if (strcmp(entName.c_str(), pEntityName.c_str()) == 0)
			{
				if (TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = pEntity->GetComponent<IEntityComponentUIBindingsVendor>())
				{
					pVendor->Debug_ReleaseSpoofVariable(varURL);
				}
			}
		}, false);
	}
}

static void CmdCallout(IConsoleCmdArgs* args)
{
	if (args != nullptr && args->GetArgCount() >= 4)
	{
		CryStackStringT<char, 512> sEntityName(args->GetArg(1));
		sEntityName.MakeLower();

		CBindingsURL myURL(args->GetArg(2));
		const char* newVal = args->GetArg(3);

		gEnv->pEntitySystem->ForEachEntity([&sEntityName, &myURL, &newVal](IEntityPtr pEntity)
		{
			CRY_ASSERT(pEntity);
			CryStackStringT<char, 512> entName(pEntity->GetName());
			entName.MakeLower();
			if (strcmp(entName.c_str(), sEntityName.c_str()) == 0)
			{
				if (TComponentPtr<IEntityComponentUIBindingsVendor> pVendor = pEntity->GetComponent<IEntityComponentUIBindingsVendor>())
				{
					const IBindingsVariable* pVar = pVendor->FindVariable(myURL);
					bool modified = false;
					if (pVar != nullptr)
					{
						const uint16 flags = pVar->GetTransformFlags();
						const IEntityPtr clientEntity = gEnv->pGame->GetIGameFramework()->GetClientEntity();
						if ((flags & 0x10) != 0)
						{
							CLocIdentifierHash locHash;
							locHash.Assign(newVal);
							modified = pVendor->RequestModifyVariable(myURL, clientEntity, locHash);
						}
						else if ((flags & 0x8) != 0)
						{
							modified = pVendor->RequestModifyVariable(myURL, clientEntity, CryStringT<char>(newVal));
						}
						else if ((flags & 0x4) != 0)
						{
							modified = pVendor->RequestModifyVariable(myURL, clientEntity, static_cast<float>(atof(newVal)));
						}
						else if ((flags & 0x2) != 0)
						{
							modified = pVendor->RequestModifyVariable(myURL, clientEntity, static_cast<int64>(atoi(newVal)), true);
						}
						else if ((flags & 0x1) != 0)
						{
							modified = pVendor->RequestModifyVariable(myURL, clientEntity, strcmp(newVal, "false") != 0);
						}
					}
					if (!modified)
					{
						pVendor->Debug_RetainSpoofVariable(myURL);
						pVendor->Debug_ChangeSpoofVariable(myURL, strcmp(newVal, "false") != 0, -1.0f);
					}
				}
			}
		}, false);
	}
}

void CCIGUICVars::RegisterConsoleCommandsAndVars()
{
	REGISTER_COMMAND("ui_ResetTextureCache", CmdResetTextureCache, VF_CHEAT, "Reset the status of the UI texture cache.");

	REGISTER_CVAR2("ui_buildingBlocks.gui", &ui_buildingBlocks.gui, 0, VF_CHEAT, "0:Disable 1:Enable DebugGUI");
	REGISTER_CVAR2("ui_buildingBlocks.helperLineWidth", &ui_buildingBlocks.helperLineWidth, 1.0f, VF_CHEAT, "Size in virtual coordinate size of thickness of helper lines");
	REGISTER_CVAR2("ui_buildingBlocks.helperSize", &ui_buildingBlocks.helperSize, 10.0f, VF_CHEAT, "Size in virtual coordinate size of the debug helpers");
	REGISTER_CVAR2("ui_buildingBlocks.enableHelpers", &ui_buildingBlocks.enableHelpers, 0, VF_CHEAT, "0:Disable : 1 Show Bounds | 2 Show Pivot | 4:Show Anchor | 8 Nine-slice | 16 Light Orient | 32 Light Radius | 64 Light Bulb Radius");
	REGISTER_CVAR2("ui_buildingBlocks.debugPadNavigation", &ui_buildingBlocks.debugPadNavigation, 0, VF_CHEAT, "0:Disable : 1 Show Element | 2 Show all elements");
	REGISTER_CVAR2("ui_buildingBlocks.navigableDistanceSensitivity", &ui_buildingBlocks.navigableDistanceSensitivity, 0.25f, VF_CHEAT, "How sensitive the Navigable system is to distance between nodes, should ba above 0 but only up to 1");
	REGISTER_CVAR2("ui_buildingBlocks.navigableAngleRestriction", &ui_buildingBlocks.navigableAngleRestriction, 75.0f, VF_CHEAT, "How wide (in degrees) the cone of acceptable navigation is for the Navigable system");
	REGISTER_CVAR2("ui_buildingBlocks.logVerbosity", &ui_buildingBlocks.logVerbosity, 0, VF_CHEAT, "0:Disable 1:Interactions");
	REGISTER_CVAR2("ui_buildingBlocks.cullDistance", &ui_buildingBlocks.cullDistance, 0.0f, VF_CHEAT, "Distance to cull, disable with zero");
	REGISTER_CVAR2("ui_buildingBlocks.entityFilter", &ui_buildingBlocks.entityFilter, nullptr, VF_CHEAT, "Filter by Entity name");
	REGISTER_CVAR2("ui_buildingBlocks.widgetFilter", &ui_buildingBlocks.widgetFilter, nullptr, VF_CHEAT, "Filter by Widget name");
	REGISTER_CVAR2("ui_buildingBlocks.optimizedStyles", &ui_buildingBlocks.optimizedStyles, 3, VF_CHEAT, "0: Use legacy method. 1-3: New methods of increasing aggression / complexity");
	REGISTER_CVAR2("ui_buildingBlocks.cullingFlags", &ui_buildingBlocks.cullingFlags, 7, VF_CHEAT, "0: None : 1 Inactive | 2 Invisible | 4 Clipped");
	REGISTER_CVAR2("ui_buildingBlocks.grabControlsDebug", &ui_buildingBlocks.grabControlsDebug, 0, VF_CHEAT, "0:Disable 1:Enable Debug for the GrabControls system");
	REGISTER_CVAR2("ui_buildingBlocks.jobManagerMode", &ui_buildingBlocks.jobManagerMode, 1, VF_CHEAT, "0:Immediate 1:Deferred");
	REGISTER_CVAR2("ui_buildingBlocks.transformAffectsSize", &ui_buildingBlocks.transformAffectsSize, 0, VF_CHEAT, "0: Size is invalidated from only sizing related fields (optimal) | 1:Any transform including position and orientation also invalidates size (unoptimal)");
	REGISTER_CVAR2("ui_buildingBlocks.enableOperationChecking", &ui_buildingBlocks.enableOperationChecking, 0, VF_CHEAT, "0: Disables check if a widget field is being modified by more than 1 operation | 1: Enables check if a widget field is being modified by more than 1 operation | 2: Enables and checks all nodes for multiple operations, even if they may have no operation targets.");
	REGISTER_CVAR2("ui_buildingBlocks.hierarchyInfo", &ui_buildingBlocks.hierarchyInfo, nullptr, VF_CHEAT, "Enable by types by comma separated string: Children,Performance,Type,Host");
	REGISTER_CVAR2("ui_buildingBlocks.rayIntersectionScaleOffset", &ui_buildingBlocks.rayIntersectionScaleOffset, 100.0f, VF_CHEAT, "Amount to scale up a primitive Pickable object for ray intersection, when it's rendered transform fails an intersection test. Default: 100.f");
	REGISTER_CVAR2("ui_buildingBlocks.forceNodeCulling", &ui_buildingBlocks.forceNodeCulling, 0, VF_CHEAT, "0: Use Node definition 1:Force enable 2:Force disable");
	REGISTER_CVAR2("ui_buildingBlocks.batchWorkInstances", &ui_buildingBlocks.batchWorkInstances, 0, VF_CHEAT, "0: Building Blocks Instances are updated in ECUS 1: Instances updated in batch worker threads");
	REGISTER_CVAR2("ui_buildingBlocks.forceDeferredInstantiation", &ui_buildingBlocks.forceDeferredInstantiation, 0, VF_CHEAT, "0: Use Node definition 1:Force enable");
	REGISTER_CVAR2("ui_buildingBlocks.displayIntersectionPrimtives", &ui_buildingBlocks.displayIntersectionPrimtives, 0, VF_CHEAT, "0:Off. 1:Filled. 2: Edges. 3: Fill + Edges.");

	REGISTER_CVAR2("ui_bindings.gui", &ui_bindings.gui, 0, VF_CHEAT, "0:Disable 1:Enable DebugGUI");
	REGISTER_CVAR2("ui_bindings.cullDistance", &ui_bindings.cullDistance, 0.0f, VF_CHEAT, "Distance to cull, disable with zero");
	REGISTER_CVAR2("ui_bindings.entityFilter", &ui_bindings.entityFilter, nullptr, VF_CHEAT, "Filter by entity name");
	REGISTER_CVAR2("ui_bindings.variableFilter", &ui_bindings.variableFilter, nullptr, VF_CHEAT, "Filter by variable name");
	REGISTER_CVAR2("ui_bindings.watches", &ui_bindings.watches, 1, VF_CHEAT, "1 : Variable watching is enabled | 0 Watched variables are all invisible | 2 Watched variables are all visible");
	REGISTER_CVAR2("ui_bindings.breakpoint.publish_id", &ui_bindings.breakpoint.publish_id, 0, VF_CHEAT, "Variable ID used to breakpoint if the variable is published by the Consumer");
	REGISTER_CVAR2("ui_bindings.breakpoint.register_id", &ui_bindings.breakpoint.register_id, 0, VF_CHEAT, "Variable ID used to breakpoint if the variable is register to the Vendor");

	REGISTER_CVAR2("ui_primitives.gui", &ui_primitives.gui, 0, VF_CHEAT, "0:Disable 1:Enable DebugGUI");
	REGISTER_CVAR2("ui_primitives.cullDistance", &ui_primitives.cullDistance, 0.0f, VF_CHEAT, "Distance to cull, disable with zero");
	REGISTER_CVAR2("ui_primitives.entityFilter", &ui_primitives.entityFilter, nullptr, VF_CHEAT, "Filter by entity name");

	REGISTER_CVAR2("ui_entityservice.gui", &ui_entityservice.gui, 0, VF_CHEAT, "0:Disable 1:Enable DebugGUI");
	REGISTER_CVAR2("ui_entityservice.cullDistance", &ui_entityservice.cullDistance, 0.0f, VF_CHEAT, "0:Disable 1:Enable DebugGUI");
	REGISTER_CVAR2("ui_entityservice.entityFilter", &ui_entityservice.entityFilter, nullptr, VF_CHEAT, "Filter by entity name");
	REGISTER_CVAR2("ui_entityservice.logVerbosity", &ui_entityservice.logVerbosity, 0, VF_CHEAT, "0:Disable 1:Enable");
	REGISTER_CVAR2("ui_entityservice.poolSize", &ui_entityservice.poolSize, 20, VF_CHEAT, "Number of unused entity wrappers to cache - 0 to disable");
	REGISTER_CVAR2("ui_entityservice.overrideCommsSpawner", &ui_entityservice.overrideCommsSpawner, 0, VF_CHEAT, "override comms spawner with general entity spawner for debugging - 1 enabled, 0 disabled");

	REGISTER_CVAR2("ui_canvasDecalVars.useTextureStreaming", &ui_canvasDecalVars.useTextureStreaming, 1, VF_CHEAT, "Enable canvas decal objects to use texture streaming system for allocating and rendering the RTT object texture.");

	REGISTER_CVAR2("ui_primitiveRenderNode.debug", &ui_primitiveRenderNode.debug, 0, VF_CHEAT, "Debug draw distances to PrimitiveRenderNodes.");
	REGISTER_CVAR2("ui_primitiveRenderNode.drawAABBs", &ui_primitiveRenderNode.drawAABBs, 0, VF_CHEAT, "Debug draw bounding boxes around PrimitiveRenderNodes\n1: Draw local bounds\n2: Draw world AABB\n3: Draw both local and world bounds\n");

	REGISTER_CVAR2("ui_paint.overrideFlash", &ui_paint.overrideFlash, 0, VF_CHEAT, "0: Disabled 1: Forces Scene Nodes that use the Flash Renderer to use the Paint Renderer instead (if available)");

	REGISTER_CVAR2("ui_rtt.debug", &ui_rtt.debug, 0, VF_CHEAT, "0:Disable 1:Enable");

	REGISTER_CVAR2("ui_textinput.inputRepeatDelay", &ui_textinput.inputRepeatDelay, 1.0f, VF_CHEAT, "Controls the time to wait while holding a key before it repeats the input");
	REGISTER_CVAR2("ui_textinput.inputRepeatRate", &ui_textinput.inputRepeatRate, 25.0f, VF_CHEAT, "Controls the rate at which to input a button held event while holding a key after the delay has already happened");

	REGISTER_COMMAND("ui_bindings.RetainSpoofVariable", CmdRetainSpoofVariable, VF_CHEAT, "Spoof a variable in an Entity's Bindings Vendor");
	REGISTER_COMMAND("ui_bindings.ChangeSpoofVariable", CmdChangeSpoofVariable, VF_CHEAT, "Change a variable's spoofed value in an Entity's Bindings Vendor");
	REGISTER_COMMAND("ui_bindings.ReleaseSpoofVariable", CmdReleaseSpoofVariable, VF_CHEAT, "Release a variable which has been spoofed in an Entity's Bindings Vendor");
	REGISTER_COMMAND("ui_buildingblocks.callout", CmdCallout, VF_CHEAT, "Callout a specified Scene Node");
}

void CCIGUICVars::UnregisterConsoleCommandsAndVars()
{
	if (IConsole* pConsole = gEnv->pConsole)
	{
		pConsole->UnregisterVariable("ui_buildingBlocks.gui", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.helperLineWidth", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.helperSize", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.enableHelpers", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.debugPadNavigation", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.navigableDistanceSensitivity", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.navigableAngleRestriction", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.logVerbosity", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.cullDistance", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.entityFilter", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.widgetFilter", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.optimizedStyles", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.cullingFlags", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.grabControlsDebug", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.jobManagerMode", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.transformAffectsSize", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.enableOperationChecking", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.hierarchyInfo", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.rayIntersectionScaleOffset", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.forceNodeCulling", true);
		pConsole->UnregisterVariable("ui_buildingBlocks.batchWorkInstances", true);
		pConsole->UnregisterVariable("ui_bindings.gui", true);
		pConsole->UnregisterVariable("ui_bindings.cullDistance", true);
		pConsole->UnregisterVariable("ui_bindings.entityFilter", true);
		pConsole->UnregisterVariable("ui_bindings.variableFilter", true);
		pConsole->UnregisterVariable("ui_bindings.watches", true);
		pConsole->UnregisterVariable("ui_bindings.breakpoint.publish_id", true);
		pConsole->UnregisterVariable("ui_bindings.breakpoint.register_id", true);
		pConsole->UnregisterVariable("ui_primitives.gui", true);
		pConsole->UnregisterVariable("ui_primitives.cullDistance", true);
		pConsole->UnregisterVariable("ui_primitives.entityFilter", true);
		pConsole->UnregisterVariable("ui_entityservice.gui", true);
		pConsole->UnregisterVariable("ui_entityservice.cullDistance", true);
		pConsole->UnregisterVariable("ui_entityservice.entityFilter", true);
		pConsole->UnregisterVariable("ui_entityservice.logVerbosity", true);
		pConsole->UnregisterVariable("ui_entityservice.poolSize", true);
		pConsole->UnregisterVariable("ui_canvasDecalVars.useTextureStreaming", true);
		pConsole->UnregisterVariable("ui_primitiveRenderNode.debug", true);
		pConsole->UnregisterVariable("ui_primitiveRenderNode.drawAABBs", true);
		pConsole->UnregisterVariable("ui_paint.overrideFlash", true);
		pConsole->UnregisterVariable("ui_textinput.inputRepeatDelay", true);
		pConsole->UnregisterVariable("ui_textinput.inputRepeatRate", true);
		pConsole->UnregisterVariable("ui_rtt.debug", true);
	}
}

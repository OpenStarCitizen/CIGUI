#include "StdAfx.h"
#include "Defs/BuildingBlocksWidgets_def.inl"

#include "BindingsOperationsNode.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "Defs/BuildingBlocksNode_def.inl"
#include "BuildingBlocks/Policies/BuildingBlocks_SolidFillPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_BorderPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_ContextMenuPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_DropTargetItemPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_DropTargetPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_FlexContainerPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_FlexItemPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GrabControlsPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_GridPackContainerPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_InteractionPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_LayoutItemCommonPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_PrimitivePolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_RadialTransformPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SegmentedFillPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SpacerContainerPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_StackContainerPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_TooltipPolicy.h"
#include "BuildingBlocks/Policies/BuildingBlocks_UnidirectionalScrollerPolicy.h"
#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_PrimitiveRenderer.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksCanvas_def.inl"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/BindingsFieldModifierNode.h>
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsNode.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/Containers/CigBitSet.h>
#include <CryCore/CryGUID.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <Flash/IFlashPlayer.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksJobManager.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <memory>
#include <vector>

const Color_tpl<uint8> SBuildingBlocks_ColorBaseDef::s_kDefaultColor(0xFFFFFFFFu);
uint32 SBuildingBlocks_Animation::m_cnt = 1;

namespace
{
	struct SVariableToPublish
	{
		const SBuildingBlocks_NodeDef* m_rNode = nullptr;
		CBindingsURL m_url;
	};

	void BuildLongNameRec(const SBuildingBlocks_WidgetBaseDef& rDef, CryStackStringT<char, 512>& longName)
	{
		if (const SBuildingBlocks_WidgetBaseDef* pParent = rDef.m_parent.get())
		{
			BuildLongNameRec(*pParent, longName);
		}
		longName += "/";
		longName += rDef.m_name.c_str();
	}

	float ComputeEdgeSignedDistance(
		const Vec2_tpl<float>& a,
		const Vec2_tpl<float>& b,
		const Vec2_tpl<float>& point,
		float signMultiplier)
	{
		const float edgeValue = (b.y - a.y) * point.x - (b.x - a.x) * point.y + a.y * b.x - a.x * b.y;
		return edgeValue * signMultiplier;
	}

	bool ComputeTriangleCounterClockwise(
		const Vec2_tpl<float>& pivot,
		const Vec2_tpl<float>& first,
		const Vec2_tpl<float>& second)
	{
		const float cross = (first.y - pivot.y) * (second.x - pivot.x) - (second.y - pivot.y) * (first.x - pivot.x);
		return cross >= 0.0f;
	}
}

void SBuildingBlocks_WidgetBaseDef::CreateBindingsOperations(
	const IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL,
	const std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rWidgetStorage,
	CBuildingBlocks_SceneNode& rOperationsNode)
{
	const SBuildingBlocks_CanvasDef& rCanvasDef = rEnvironment.GetCanvasDef();
	const DataCoreArray<DataCoreOptional<SBuildingBlocks_NodeDef>>& operationNodes = rCanvasDef.m_operationNodes;
	if (operationNodes.m_Count == 0)
	{
		return;
	}

	const std::vector<SBuildingBlocks_CanvasDef::SFieldTarget>& fieldTargets = rCanvasDef.GetFieldTargets();
	if (fieldTargets.empty())
	{
		return;
	}

	IBindingsVariableService* pVariableService = rEnvironment.ObtainVariableService();
	if (pVariableService == nullptr)
	{
		return;
	}

	CIG_PROFILE_SCOPE_ENTITY(
		"CreateBindingsOperations",
		rEnvironment.GetHostProfileHandle(),
		"%s:%s",
		rOperationsNode.GetName(),
		gEnv->pDataCore->GetNameFromRecordStruct_Development(&rCanvasDef));

	if (rOperationsNode.m_operations.empty())
	{
		rOperationsNode.m_operations.resize(operationNodes.m_Count);

		CCigBitSet<256> usedOperationBits;
		for (const SBuildingBlocks_CanvasDef::SFieldTarget& target : fieldTargets)
		{
			if (!target.m_pDefs.empty())
			{
				usedOperationBits |= target.m_operationBits;
			}
		}

		usedOperationBits.ForEachBitSet(
			[&operationNodes, &rOperationsNode](int bitIndex)
			{
				if (const SBuildingBlocks_NodeDef* pOpDef = operationNodes[bitIndex].GetPtr())
				{
					rOperationsNode.m_operations[bitIndex].Init(*pOpDef);
				}
			});
	}

	std::vector<SVariableToPublish, TempAllocator<SVariableToPublish>> varsToPublish;
	for (CBuildingBlocks_SceneNode* pSceneNode : rWidgetStorage)
	{
		pSceneNode->m_operationsNode = &rOperationsNode;
		const SBuildingBlocks_CanvasDef::SFieldTarget& target = fieldTargets[pSceneNode->m_rDef->m_index];
		const size_t defCount = target.m_pDefs.size();
		if (defCount == 0)
		{
			continue;
		}

		CCigBitSet<256> fieldModifierBits;
		CCigBitSet<256> operationsBits;
		CCigBitSet<256> variableBits;

		std::vector<IBindingsListener*, TempAllocator<IBindingsListener*>> fieldFromDefIndex;
		fieldFromDefIndex.resize(operationNodes.m_Count, nullptr);
		pSceneNode->m_fieldModifiers.resize(defCount);

		for (size_t i = 0; i < defCount; ++i)
		{
			const SBuildingBlocks_NodeDef* pFieldDef = target.m_pDefs[i];
			CBindingsFieldModifierNode& rFieldModifier = pSceneNode->m_fieldModifiers[i];
			rFieldModifier.Init(*pSceneNode, *pFieldDef);
			const uint16 modifierIndex = pFieldDef->GetFieldTargetModifierIndex();
			fieldFromDefIndex[modifierIndex] = &rFieldModifier;
			fieldModifierBits.Set(modifierIndex);
		}

		operationsBits |= target.m_operationBits;
		variableBits |= target.m_variableBits;

		if (!fieldModifierBits.Any() || !variableBits.Any())
		{
			continue;
		}

		if (varsToPublish.empty())
		{
			varsToPublish.reserve(operationNodes.m_Count);
		}

		operationsBits.ForEachBitSet(
			[&operationNodes, &rOperationsNode, &rNamespaceURL, &rEnvironment](int bitIndex)
			{
				if (const SBuildingBlocks_NodeDef* pOpDef = operationNodes[bitIndex].GetPtr())
				{
					rOperationsNode.m_operations[bitIndex].StartUse(
						*static_cast<const SBindingsOperations_BaseDef*>(pOpDef),
						rNamespaceURL,
						rEnvironment);
				}
			});

		operationsBits.ForEachBitSet(
			[&operationNodes, &rOperationsNode, &fieldModifierBits, &fieldFromDefIndex](int bitIndex)
			{
				if (const SBuildingBlocks_NodeDef* pOpDef = operationNodes[bitIndex].GetPtr())
				{
					const uint64 targetCount = pOpDef->GetOperationTargetCount();
					for (uint64 targetIndex = 0; targetIndex < targetCount; ++targetIndex)
					{
						if (const SBuildingBlocks_NodeDef* pTargetDef = pOpDef->GetOperationTarget(targetIndex))
						{
							const uint16 modifierIndex = pTargetDef->GetFieldTargetModifierIndex();
							if (fieldModifierBits.IsSet(modifierIndex) && fieldFromDefIndex[modifierIndex] != nullptr)
							{
								rOperationsNode.m_operations[bitIndex].AddListener(fieldFromDefIndex[modifierIndex]);
							}
						}
					}
				}
			});

		variableBits.ForEachBitSet(
			[&operationNodes, &rNamespaceURL, &pVariableService, &rEnvironment, &operationsBits, &fieldModifierBits, &rOperationsNode, &fieldFromDefIndex, &varsToPublish](int bitIndex)
			{
				if (const SBuildingBlocks_NodeDef* pVarDef = operationNodes[bitIndex].GetPtr())
				{
					IBindingsNode* pBindingsNode = nullptr;
					CBindingsURL variableURL;
					CBindingsDynamicURL dynamicPath;

					if (pVarDef->BuildDynamicURL(dynamicPath, rNamespaceURL))
					{
						variableURL = dynamicPath.GetStaticURL();
						pBindingsNode = pVariableService->GetVariableNode(dynamicPath, pVarDef->BindingIsTimeStamp());
					}
					else
					{
						CryStackStringT<char, 512> bindingsVariable(pVarDef->BindingGetName());
						rEnvironment.ProcessVariableTokens(bindingsVariable);
						if (!bindingsVariable.empty())
						{
							if (pVarDef->BindingInheritsNamespace())
							{
								variableURL = CBindingsURL(rNamespaceURL, bindingsVariable.c_str());
							}
							else
							{
								variableURL = CBindingsURL(bindingsVariable.c_str());
							}
							pBindingsNode = pVariableService->GetVariableNode(variableURL, pVarDef->BindingIsTimeStamp());
						}
					}

					bool doPublish = false;
					if (pBindingsNode != nullptr)
					{
						if (variableURL.IsValid())
						{
							CCigBitSet<256> tmpOpBits = pVarDef->m_operationDependencies;
							tmpOpBits &= operationsBits;
							CCigBitSet<256> tmpFmBits = pVarDef->m_operationDependencies;
							tmpFmBits &= fieldModifierBits;

							if (tmpOpBits.Any())
							{
								tmpOpBits.ForEachBitSet(
									[&operationNodes, &rOperationsNode, &pVariableService, &pBindingsNode, &variableURL, &doPublish](int opBitIndex)
									{
										if (operationNodes[opBitIndex].GetPtr() != nullptr)
										{
											rOperationsNode.m_operations[opBitIndex].AddVariableNotifier(pVariableService, variableURL);
											pBindingsNode->AddListener(&rOperationsNode.m_operations[opBitIndex]);
											doPublish = true;
										}
									});
							}

							if (tmpFmBits.Any())
							{
								tmpFmBits.ForEachBitSet(
									[&operationNodes, &fieldFromDefIndex, &pVariableService, &pBindingsNode, &variableURL, &doPublish](int fmBitIndex)
									{
										if (operationNodes[fmBitIndex].GetPtr() != nullptr && fieldFromDefIndex[fmBitIndex] != nullptr)
										{
											fieldFromDefIndex[fmBitIndex]->AddVariableNotifier(pVariableService, variableURL);
											pBindingsNode->AddListener(fieldFromDefIndex[fmBitIndex]);
											doPublish = true;
										}
									});
							}

							if (doPublish)
							{
								SVariableToPublish entry;
								entry.m_rNode = pVarDef;
								entry.m_url = variableURL;
								varsToPublish.emplace_back(entry);
							}
						}
						else
						{
							CryWarning(
								VALIDATOR_MODULE_UI,
								VALIDATOR_ERROR,
								"[BuildingBlocks] %s : Target node '%s' has invalid URL",
								"SBuildingBlocks_WidgetBaseDef::CreateBindingsOperations::<lambda_4>::operator ()",
								pVarDef->BindingGetName());
						}
					}
					else
					{
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_ERROR,
							"[BuildingBlocks] %s : Target node '%s' failed to find variable",
							"SBuildingBlocks_WidgetBaseDef::CreateBindingsOperations::<lambda_4>::operator ()",
							pVarDef->BindingGetName());
					}
				}
			});
	}

	for (const SVariableToPublish& varEntry : varsToPublish)
	{
		if (varEntry.m_rNode->BindingIsPulled())
		{
			if (varEntry.m_rNode->BindingIsTimeStamp())
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] %s : Variable '%s' is a timestamp and won't be pulled",
					"SBuildingBlocks_WidgetBaseDef::CreateBindingsOperations",
					varEntry.m_url.GetDebugString());
				pVariableService->PublishVariable(varEntry.m_url);
			}
			else
			{
				rOperationsNode.AddPullBinding(varEntry.m_url);
			}
		}
		else
		{
			pVariableService->PublishVariable(varEntry.m_url);
		}
	}
}

Color_tpl<uint8> SBuildingBlocks_ColorBaseDef::AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth) const
{
	return s_kDefaultColor;
}

Color_tpl<uint8> SBuildingBlocks_ColorSolidDef::AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth) const
{
	return m_color.GetGammaB();
}

Color_tpl<uint8> SBuildingBlocks_ColorStyleDef::AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth) const
{
	if (depth >= 4u)
	{
		cigHandleCodeAssertStaticMessage(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:387;[BuildingBlocks] : AsSolidColor() : Infinite recursion detected for color reference or style type! Ensure color is not a cyclic reference.");
		return Color_tpl<uint8>(255, 255, 255, static_cast<uint8>(m_alpha * 255.0f));
	}

	const SBuildingBlocks_StyleDef* pStyleDef = rEnv.GetStyleDef();
	if (pStyleDef != nullptr)
	{
		if (m_colorStyle < 0)
		{
			cigHandleCodeAssertStaticMessage(
				"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:381;[BuildingBlocks] : AsSolidColor() : Color style not found, check data/inclusions.");
			return Color_tpl<uint8>(255, 255, 255, static_cast<uint8>(m_alpha * 255.0f));
		}

		if (const SBuildingBlocks_ColorBaseDef* pColorDef = pStyleDef->m_colorStyles[m_colorStyle].GetPtr())
		{
			Color_tpl<uint8> col = pColorDef->AsSolidColor(rEnv, static_cast<uint8>(depth + 1));
			col.a = static_cast<uint8>(static_cast<float>(col.a) * m_alpha);
			return col;
		}
	}

	return Color_tpl<uint8>(255, 255, 255, static_cast<uint8>(m_alpha * 255.0f));
}

Color_tpl<uint8> SBuildingBlocks_ColorRecordReferenceDef::AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth) const
{
	if (depth >= 4u)
	{
		cigHandleCodeAssertStaticMessage(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:413;[BuildingBlocks] : AsSolidColor() : Infinite recursion detected for color reference or style type! Ensure color is not a cyclic reference.");
		return Color_tpl<uint8>(255, 255, 255, static_cast<uint8>(m_alpha * 255.0f));
	}

	if (const SBuildingBlocks_ExternalColorReferenceDef* pColorRef = m_colorReference.GetRootStruct())
	{
		if (const SBuildingBlocks_ColorBaseDef* pColorDef = pColorRef->m_color.GetPtr())
		{
			Color_tpl<uint8> col = pColorDef->AsSolidColor(rEnv, static_cast<uint8>(depth + 1));
			col.a = static_cast<uint8>(static_cast<float>(col.a) * m_alpha);
			return col;
		}
	}

	return Color_tpl<uint8>(255, 255, 255, static_cast<uint8>(m_alpha * 255.0f));
}

bool SBuildingBlocks_TRBL::IsAllZero() const
{
	return m_top == 0.0f && m_right == 0.0f && m_bottom == 0.0f && m_left == 0.0f && m_front == 0.0f && m_back == 0.0f;
}

STag SBuildingBlocks_AspectRatioLibraryDef::GetTagForAspectRatio(float width, float height) const
{
	STag closestTag;
	if (height <= 0.0f)
	{
		return closestTag;
	}

	float minDiff = FLT_MAX;
	const float aspectRatio = width / height;
	for (uint32 i = 0; i < m_aspectRatioOptions.m_Count; ++i)
	{
		const SBuildingBlocks_AspectRatioOptionDef& option = m_aspectRatioOptions[i];
		const float diff = fabsf(aspectRatio - option.m_aspectRatio);
		if (diff < minDiff)
		{
			minDiff = diff;
			if (const SDCTag* pTagDef = option.m_tag.GetRootStruct())
			{
				closestTag = pTagDef->m_tag;
			}
		}
	}

	return closestTag;
}

void SBuildingBlocks_StandardContainerModeDef::InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rCanvasSceneNode) const
{
	rCanvasSceneNode.InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_borderLeft);
	rCanvasSceneNode.InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_borderTop);
	rCanvasSceneNode.InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_borderRight);
	rCanvasSceneNode.InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput3, m_borderBottom);
	rCanvasSceneNode.InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput4, m_enableBackground);
}

void SBuildingBlocks_SVGContainerModeDef::InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rCanvasSceneNode) const
{
	rCanvasSceneNode.InitializeStringParamField(EBuildingBlocksComponentParameter::ParamInput0, CryStringT<char>(m_svgPath.c_str()));
	rCanvasSceneNode.InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, m_nineSliceRect.m_top);
	rCanvasSceneNode.InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_nineSliceRect.m_right);
	rCanvasSceneNode.InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_nineSliceRect.m_bottom);
	rCanvasSceneNode.InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_nineSliceRect.m_left);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_UnidirectionalScroller::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_UnidirectionalScrollerPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_FlexContainer::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_FlexContainerPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_GridPackContainer::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_GridPackContainerPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_SpacerContainer::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_SpacerContainerPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_StackContainer::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_StackContainerPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_LayoutItemCommon::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_LayoutItemCommonPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_FlexItem::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_FlexItemPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_DropTarget::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_DropTargetPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_DropTargetItem::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_DropTargetItemPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_TooltipPolicyDef::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_TooltipPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_GrabControlsPolicyDef::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_GrabControlsPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_Border::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_BorderPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_SegmentedFill::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_SegmentedFillPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_Background::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_SolidFillPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_PrimitiveSettingsDef::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_PrimitivePolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_RadialTransform::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_RadialTransformPolicy(rSceneNode, rEnvironment, *this);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_Interactions::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_InteractionPolicy(rSceneNode, rEnvironment, *this);
}

SBuildingBlocks_ContextMenuPolicyDef::~SBuildingBlocks_ContextMenuPolicyDef()
{
	if (m_contextMenuRootWidgetDef != nullptr)
	{
		delete m_contextMenuRootWidgetDef;
		m_contextMenuRootWidgetDef = nullptr;
	}
}

void SBuildingBlocks_ContextMenuPolicyDef::PostLoad()
{
	if (m_canvas.GetRootStruct() == nullptr)
	{
		const CryGUID defaultContextMenuCanvasGUID("581ae196-2a54-4b82-8c8f-5f4a266350d9");
		IDataCore* pDataCore = gEnv->pSystem->GetIDataCore();
		const char* pRecordName = pDataCore->GetRecordNameFromGUID(defaultContextMenuCanvasGUID);
		m_canvas = pDataCore->GetRecord<SBuildingBlocks_CanvasDef>(pRecordName);
	}

	m_contextMenuRootWidgetDef = new SBuildingBlocks_WidgetCanvasDef();
	m_contextMenuRootWidgetDef->ResetToDefault();
	m_contextMenuRootWidgetDef->m_instantiated = true;
	m_contextMenuRootWidgetDef->m_pCanvas = m_canvas;
	m_contextMenuRootWidgetDef->m_name = "__contextMenu__";
	m_contextMenuRootWidgetDef->m_index = 1;
	m_contextMenuRootWidgetDef->m_sizing.m_width.m_behavior = EBuildingBlocks_SizeBehavior::Auto;
	m_contextMenuRootWidgetDef->m_sizing.m_height.m_behavior = EBuildingBlocks_SizeBehavior::Auto;
	m_contextMenuRootWidgetDef->m_sizingMethod = EBuildingBlocks_CanvasWidgetSizingMethod::Size;
	m_contextMenuRootWidgetDef->m_interactions.m_canInteract = true;
	m_contextMenuRootWidgetDef->m_interactions.m_hitDetectionOffset = 1.0f;
	m_contextMenuRootWidgetDef->m_hoverCursor = static_cast<ECursor::Enum>(-1);
}

IBuildingBlocksPolicyBase* SBuildingBlocks_ContextMenuPolicyDef::CreatePolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment) const
{
	return new CBuildingBlocks_ContextMenuPolicy(rSceneNode, rEnvironment, *this);
}

CBuildingBlocks_SceneNode* SBuildingBlocks_ContextMenuPolicyDef::CreateMenu(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	CBuildingBlocks_SceneNode* pParentNode,
	const CBindingsURL& rNamespaceURL) const
{
	return m_contextMenuRootWidgetDef->Instantiate(rEnvironment, pParentNode, rNamespaceURL);
}

bool SBuildingBlocks_Overflow::HasDefaultFieldSettings() const
{
	return m_widthFadeThreshold == 0.0f
		&& m_heightFadeThreshold == 0.0f
		&& m_depthFadeThreshold == 0.0f
		&& m_fadeXAxis
		&& m_fadeYAxis
		&& m_fadeZAxis
		&& m_overflow == static_cast<EBuildingBlocks_OverflowBehavior::Enum>(0);
}

bool SBuildingBlocks_Interactions::HasDefaultFieldSettings() const
{
	return !m_canInteract
		&& !m_disabled
		&& !m_selected
		&& m_collideLeftClick
		&& m_collideRightClick
		&& !m_collideMouseWheel
		&& m_hitDetectionOffset == 1.0f
		&& !m_propagateInteractionStates
		&& !m_inheritHoverState
		&& !m_inheritDownState
		&& !m_inheritSelectedState
		&& !m_inheritDisabledState
		&& !m_blocksCursor;
}

bool SBuildingBlocks_PrimitiveSettingsDef::HasDefaultFieldSettings() const
{
	return m_materialPath.empty()
		&& NumberValid(m_vUVStart.x)
		&& NumberValid(m_vUVStart.y)
		&& m_vUVStart.x == 0.0f
		&& m_vUVStart.y == 0.0f
		&& NumberValid(m_vUVSize.x)
		&& NumberValid(m_vUVSize.y)
		&& m_vUVSize.x == 1.0f
		&& m_vUVSize.y == 1.0f
		&& !m_isUValuePerPixel
		&& !m_isVValuePerPixel
		&& !m_isGrouped
		&& !m_visualState.IsSet();
}

void SBuildingBlocks_Animation::PostLoad()
{
	m_uid = CryInterlockedIncrement(&m_cnt);
}

uint32 SBuildingBlocks_Animation::GetUID() const
{
	return m_uid;
}

CryStackStringT<char, 512> SBuildingBlocks_WidgetBaseDef::BuildLongName() const
{
	CryStackStringT<char, 512> longName;
	if (const SBuildingBlocks_WidgetBaseDef* pParent = m_parent.get())
	{
		BuildLongNameRec(*pParent, longName);
	}
	longName += "/";
	longName += m_name.c_str();
	return longName;
}

void SBuildingBlocks_WidgetBaseDef::ResetToDefault()
{
	SBuildingBlocks_Border defaultBorder;
	SBuildingBlocks_Background defaultBackground;
	SBuildingBlocks_SegmentedFill defaultSegmentedFill;
	SBuildingBlocks_Animation defaultAnimation;

	m_name = "__unknown__";
	m_position.x = 0.0f;
	m_position.y = 0.0f;
	m_position.z = 0.0f;
	m_positionOffset.x = 0.0f;
	m_positionOffset.y = 0.0f;
	m_positionOffset.z = 0.0f;
	m_orientation.x = 0.0f;
	m_orientation.y = 0.0f;
	m_orientation.z = 0.0f;
	m_orientationOffset.x = 0.0f;
	m_orientationOffset.y = 0.0f;
	m_orientationOffset.z = 0.0f;
	m_scale.x = 1.0f;
	m_scale.y = 1.0f;
	m_scale.z = 1.0f;

	m_sizing = SBuildingBlocks_Size();
	m_padding = SBuildingBlocks_TRBL();
	m_margin = SBuildingBlocks_TRBL();

	m_background.m_bCanFreeOnReload = defaultBackground.m_bCanFreeOnReload;
	m_background.m_enable = defaultBackground.m_enable;
	m_background.m_color = defaultBackground.m_color;
	m_background.m_topLeftColor = defaultBackground.m_topLeftColor;
	m_background.m_topRightColor = defaultBackground.m_topRightColor;
	m_background.m_bottomLeftColor = defaultBackground.m_bottomLeftColor;
	m_background.m_bottomRightCColor = defaultBackground.m_bottomRightCColor;

	m_border.m_bCanFreeOnReload = defaultBorder.m_bCanFreeOnReload;
	m_border.m_top.m_bCanFreeOnReload = defaultBorder.m_top.m_bCanFreeOnReload;
	m_border.m_top.m_width = defaultBorder.m_top.m_width;
	m_border.m_top.m_color = defaultBorder.m_top.m_color;
	m_border.m_right.m_bCanFreeOnReload = defaultBorder.m_right.m_bCanFreeOnReload;
	m_border.m_right.m_width = defaultBorder.m_right.m_width;
	m_border.m_right.m_color = defaultBorder.m_right.m_color;
	m_border.m_bottom.m_bCanFreeOnReload = defaultBorder.m_bottom.m_bCanFreeOnReload;
	m_border.m_bottom.m_width = defaultBorder.m_bottom.m_width;
	m_border.m_bottom.m_color = defaultBorder.m_bottom.m_color;
	m_border.m_left.m_bCanFreeOnReload = defaultBorder.m_left.m_bCanFreeOnReload;
	m_border.m_left.m_width = defaultBorder.m_left.m_width;
	m_border.m_left.m_color = defaultBorder.m_left.m_color;
	m_border.m_topLeftRadius.m_bCanFreeOnReload = defaultBorder.m_topLeftRadius.m_bCanFreeOnReload;
	m_border.m_topLeftRadius.m_radius.m_bCanFreeOnReload = defaultBorder.m_topLeftRadius.m_radius.m_bCanFreeOnReload;
	m_border.m_topLeftRadius.m_radius.m_value = defaultBorder.m_topLeftRadius.m_radius.m_value;
	m_border.m_topLeftRadius.m_radius.m_behavior = defaultBorder.m_topLeftRadius.m_radius.m_behavior;
	m_border.m_topLeftRadius.m_chamfer = defaultBorder.m_topLeftRadius.m_chamfer;
	m_border.m_topRightRadius.m_bCanFreeOnReload = defaultBorder.m_topRightRadius.m_bCanFreeOnReload;
	m_border.m_topRightRadius.m_radius.m_bCanFreeOnReload = defaultBorder.m_topRightRadius.m_radius.m_bCanFreeOnReload;
	m_border.m_topRightRadius.m_radius.m_value = defaultBorder.m_topRightRadius.m_radius.m_value;
	m_border.m_topRightRadius.m_radius.m_behavior = defaultBorder.m_topRightRadius.m_radius.m_behavior;
	m_border.m_topRightRadius.m_chamfer = defaultBorder.m_topRightRadius.m_chamfer;
	m_border.m_bottomRightRadius.m_bCanFreeOnReload = defaultBorder.m_bottomRightRadius.m_bCanFreeOnReload;
	m_border.m_bottomRightRadius.m_radius.m_bCanFreeOnReload = defaultBorder.m_bottomRightRadius.m_radius.m_bCanFreeOnReload;
	m_border.m_bottomRightRadius.m_radius.m_value = defaultBorder.m_bottomRightRadius.m_radius.m_value;
	m_border.m_bottomRightRadius.m_radius.m_behavior = defaultBorder.m_bottomRightRadius.m_radius.m_behavior;
	m_border.m_bottomRightRadius.m_chamfer = defaultBorder.m_bottomRightRadius.m_chamfer;
	m_border.m_bottomLeftRadius.m_bCanFreeOnReload = defaultBorder.m_bottomLeftRadius.m_bCanFreeOnReload;
	m_border.m_bottomLeftRadius.m_radius.m_bCanFreeOnReload = defaultBorder.m_bottomLeftRadius.m_radius.m_bCanFreeOnReload;
	m_border.m_bottomLeftRadius.m_radius.m_value = defaultBorder.m_bottomLeftRadius.m_radius.m_value;
	m_border.m_bottomLeftRadius.m_radius.m_behavior = defaultBorder.m_bottomLeftRadius.m_radius.m_behavior;
	m_border.m_bottomLeftRadius.m_chamfer = defaultBorder.m_bottomLeftRadius.m_chamfer;

	m_layoutPolicy = DataCoreOptional<SBuildingBlocks_LayoutPolicyBase>();
	m_layoutPolicyItem = DataCoreOptional<SBuildingBlocks_LayoutPolicyItemBase>();
	m_layoutItemCommon = DataCoreOptional<SBuildingBlocks_LayoutItemCommon>();
	m_dropTargetPolicy = DataCoreOptional<SBuildingBlocks_DropTargetPolicyBase>();
	m_draggablePolicy = DataCoreOptional<SBuildingBlocks_DraggablePolicyBase>();
	m_tooltipPolicy = DataCoreOptional<SBuildingBlocks_TooltipPolicyDef>();
	m_grabControlsPolicy = DataCoreOptional<SBuildingBlocks_GrabControlsPolicyDef>();

	m_overflow = SBuildingBlocks_Overflow();
	m_scrollPolicy = DataCoreOptional<SBuildingBlocks_ScrollPolicyBase>();

	m_radialTransform = SBuildingBlocks_RadialTransform();
	m_radialTransformChild = SBuildingBlocks_RadialTransformChild();

	m_animation.m_bCanFreeOnReload = defaultAnimation.m_bCanFreeOnReload;
	m_animation.m_animationTimeline = defaultAnimation.m_animationTimeline;
	m_animation.m_DynamicStartTimeBindingName = defaultAnimation.m_DynamicStartTimeBindingName;
	m_animation.m_duration = defaultAnimation.m_duration;
	m_animation.m_delay = defaultAnimation.m_delay;
	m_animation.m_delayRandomRange = defaultAnimation.m_delayRandomRange;
	m_animation.m_direction = defaultAnimation.m_direction;
	m_animation.m_fillMode = defaultAnimation.m_fillMode;
	m_animation.m_iterationCount = defaultAnimation.m_iterationCount;
	m_animation.m_loopIndefinitely = defaultAnimation.m_loopIndefinitely;
	m_animation.m_timeSync = defaultAnimation.m_timeSync;
	m_animation.m_additive = defaultAnimation.m_additive;
	m_animation.m_timescaleIndependent = defaultAnimation.m_timescaleIndependent;
	m_animation.m_uid = defaultAnimation.m_uid;

	m_interactions.m_canInteract = false;
	m_interactions.m_disabled = false;
	m_interactions.m_propagateInteractionStates = false;
	m_interactions.m_inheritHoverState = false;
	m_interactions.m_inheritDownState = false;
	m_interactions.m_inheritSelectedState = false;
	m_interactions.m_inheritDisabledState = false;
	m_interactions.m_blocksCursor = false;

	m_pivot.x = 0.0f;
	m_pivot.y = 0.0f;
	m_pivot.z = 0.0f;
	m_anchor.x = 0.0f;
	m_anchor.y = 0.0f;
	m_anchor.z = 0.0f;

	m_rendererType = static_cast<EBuildingBlocks_RendererType::Enum>(0);
	m_cullingLevel = static_cast<EBuildingBlocks_CullingLevel::Enum>(0);
	m_alpha = 1.0f;
	m_layer = 5;
	m_focusIndex = -1;
	m_isActive = true;
	m_affectsLayout = true;
	m_affectsAutosize = true;
	m_inheritsAlpha = true;
	m_exportNode = true;
	m_inheritsScale = true;
	m_inheritsRotation = true;
	m_inheritsTranslation = true;
	m_parent = DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>();
	m_index = static_cast<uint16>(-1);
	m_childNode = nullptr;
	m_lastChildNode = nullptr;
	m_siblingNode = nullptr;
	m_prevSiblingNode = nullptr;
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBaseDef::Instantiate(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	CBuildingBlocks_SceneNode* pParentNode,
	const CBindingsURL& rNamespaceURL) const
{
	if (!m_exportNode)
	{
		const char* pName = pParentNode != nullptr ? pParentNode->GetName() : "<unknown>";
		cigHandleDataAssertDynamicMessageImpl(
			pName,
			EDevTeam::UI,
			"m_exportNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:901;[BuildingBlocks] %s : Attempting to Instantiate an node which isn't exported",
			"SBuildingBlocks_WidgetBaseDef::Instantiate");
	}

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> widgetStorage;
	CBuildingBlocks_SceneNode* pRootNode = InstantiateRecursive(rEnvironment, pParentNode, rNamespaceURL, widgetStorage);
	if (pRootNode == nullptr)
	{
		return nullptr;
	}

	for (CBuildingBlocks_SceneNode* pNode : widgetStorage)
	{
		pNode->PostInitialize();
	}

	pRootNode->SetBoolFlag(0x4000u, true);
	CreateBindingsOperations(rEnvironment, rNamespaceURL, widgetStorage, *pRootNode);

	for (CBuildingBlocks_SceneNode* pNode : widgetStorage)
	{
		pNode->PostCreateBindingsOperations();
		const uint64 dirtyFlags = pNode->GetDirtyFlags();
		pNode->SetDirty(dirtyFlags, false);
	}

	pRootNode->CalculateIsActive();
	return pRootNode;
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBaseDef::BeginInstantiate(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	CBuildingBlocks_SceneNode* pParentNode,
	const CBindingsURL& rNamespaceURL) const
{
	if (!m_exportNode)
	{
		const char* pName = pParentNode != nullptr ? pParentNode->GetName() : "<unknown>";
		cigHandleDataAssertDynamicMessageImpl(
			pName,
			EDevTeam::UI,
			"m_exportNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:929;[BuildingBlocks] %s : Attempting to Instantiate an node which isn't exported",
			"SBuildingBlocks_WidgetBaseDef::BeginInstantiate");
	}

	CBuildingBlocks_SceneNode* pRootNode = CreateSceneNode(rEnvironment, rNamespaceURL);
	if (pRootNode == nullptr)
	{
		return nullptr;
	}

	std::shared_ptr<std::vector<CBuildingBlocks_SceneNode*>> pNodeStorage = std::make_shared<std::vector<CBuildingBlocks_SceneNode*>>();
	pNodeStorage->push_back(pRootNode);
	pRootNode->SetParent(pParentNode);

	const int forceNodeCulling = g_pCIGUICVars->ui_buildingBlocks.forceNodeCulling;
	if (forceNodeCulling == 1 || (forceNodeCulling != 2 && m_cullingLevel == EBuildingBlocks_CullingLevel::Node))
	{
		pRootNode->SetBoolFlag(0x8000000u, true);
	}
	else
	{
		for (const SBuildingBlocks_WidgetBaseDef* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			rEnvironment.GetRootEnvironment()->GetJobManager().AddConstructionJob(
				pRootNode,
				[pChild, pRootNode, pNodeStorage, &rEnvironment, rNamespaceURL]()
				{
					pChild->InstantiateRecursive(rEnvironment, pRootNode, rNamespaceURL, *pNodeStorage);
				});
		}
	}

	rEnvironment.GetRootEnvironment()->GetJobManager().AddConstructionJob(
		pRootNode,
		[this, pRootNode, pNodeStorage, &rEnvironment, rNamespaceURL]()
		{
			pRootNode->Initialize();
			for (CBuildingBlocks_SceneNode* pNode : *pNodeStorage)
			{
				pNode->PostInitialize();
			}

			pRootNode->SetBoolFlag(0x4000u, true);
			std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> tempStorage(
				pNodeStorage->begin(),
				pNodeStorage->end());
			CreateBindingsOperations(rEnvironment, rNamespaceURL, tempStorage, *pRootNode);

			for (CBuildingBlocks_SceneNode* pNode : *pNodeStorage)
			{
				pNode->PostCreateBindingsOperations();
				const uint64 dirtyFlags = pNode->GetDirtyFlags();
				pNode->SetDirty(dirtyFlags, false);
			}

			pRootNode->CalculateIsActive();
		});

	return pRootNode;
}

template<typename TContainer>
CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBaseDef::InstantiateRecursive(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	CBuildingBlocks_SceneNode* pParentNode,
	const CBindingsURL& rNamespaceURL,
	TContainer& rWidgetStorage) const
{
	if (!m_exportNode)
	{
		return nullptr;
	}

	CBuildingBlocks_SceneNode* pSceneNode = CreateSceneNode(rEnvironment, rNamespaceURL);
	if (pSceneNode == nullptr)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_LOG,
			"[BuildingBlocks] %s : Failed to create scene node from %s",
			"SBuildingBlocks_WidgetBaseDef::InstantiateRecursive",
			m_name.c_str());
		return nullptr;
	}

	rWidgetStorage.push_back(pSceneNode);
	pSceneNode->SetParent(pParentNode);

	const int forceNodeCulling = g_pCIGUICVars->ui_buildingBlocks.forceNodeCulling;
	if (forceNodeCulling == 1 || (forceNodeCulling != 2 && m_cullingLevel == EBuildingBlocks_CullingLevel::Node))
	{
		pSceneNode->SetBoolFlag(0x8000000u, true);
	}
	else
	{
		for (const SBuildingBlocks_WidgetBaseDef* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			pChild->InstantiateRecursive(rEnvironment, pSceneNode, rNamespaceURL, rWidgetStorage);
		}
	}

	pSceneNode->Initialize();
	return pSceneNode;
}

template CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBaseDef::InstantiateRecursive<std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>>(
	IBuildingBlocksCanvasEnvironment&,
	CBuildingBlocks_SceneNode*,
	const CBindingsURL&,
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>&) const;

template CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBaseDef::InstantiateRecursive<std::vector<CBuildingBlocks_SceneNode*>>(
	IBuildingBlocksCanvasEnvironment&,
	CBuildingBlocks_SceneNode*,
	const CBindingsURL&,
	std::vector<CBuildingBlocks_SceneNode*>&) const;

bool SBuildingBlocks_WidgetBaseDef::UsesNodeCulling() const
{
	const int forceNodeCulling = g_pCIGUICVars->ui_buildingBlocks.forceNodeCulling;
	if (forceNodeCulling == 1)
	{
		return true;
	}
	if (forceNodeCulling == 2)
	{
		return false;
	}
	return m_cullingLevel == EBuildingBlocks_CullingLevel::Node;
}

bool SBuildingBlocks_WidgetBaseDef::IsAncestorOf(const SBuildingBlocks_WidgetBaseDef& rOther) const
{
	const SBuildingBlocks_WidgetBaseDef* pParent = rOther.m_parent.get();
	while (pParent != nullptr)
	{
		if (pParent == this)
		{
			return true;
		}
		pParent = pParent->m_parent.get();
	}
	return false;
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetBaseDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_SceneNode(*this, rEnvironment, rNamespaceURL);
}

IBuildingBlocksRenderer* SBuildingBlocks_WidgetDisplayBaseDef::CreateFlashRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksFlashService& rService) const
{
	return new CBuildingBlocks_BaseFlashRenderer(rSceneNode, rService);
}

IBuildingBlocksRenderer* SBuildingBlocks_WidgetDisplayBaseDef::CreatePrimitiveRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPrimitiveRenderNode& rService) const
{
	return new CBuildingBlocks_PrimitiveRenderer(rSceneNode, rService);
}

IBuildingBlocksRenderer* SBuildingBlocks_WidgetDisplayBaseDef::CreatePaintRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPaintRenderNode& rService) const
{
	return new CBuildingBlocks_BasePaintRenderer(rSceneNode, rService);
}

void SBuildingBlocks_ShapeQuad::RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const
{
	if (!(m_width > FLT_EPSILON && m_height > FLT_EPSILON))
	{
		cigHandleDataAssertDynamicMessageImpl(
			pCalleeName,
			EDevTeam::UI,
			"m_width > 1.192092896e-07F && m_height > 1.192092896e-07F;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:1104;[BuildingBlocks] %s : Zero Size interaction bounds!",
			"SBuildingBlocks_ShapeQuad::RestrictCursor");
	}

	const float minX = std::max(0.0f, m_center.x - 0.5f * m_width);
	const float maxX = std::min(1.0f, m_center.x + 0.5f * m_width);
	const float minY = std::max(0.0f, m_center.y - 0.5f * m_height);
	const float maxY = std::min(1.0f, m_center.y + 0.5f * m_height);

	rOUT_localCursorPos.x = std::clamp(rOUT_localCursorPos.x, minX, maxX);
	rOUT_localCursorPos.y = std::clamp(rOUT_localCursorPos.y, minY, maxY);
}

bool SBuildingBlocks_ShapeQuad::CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const
{
	if (!(m_width > FLT_EPSILON && m_height > FLT_EPSILON))
	{
		cigHandleDataAssertDynamicMessageImpl(
			pCalleeName,
			EDevTeam::UI,
			"m_width > 1.192092896e-07F && m_height > 1.192092896e-07F;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:1112;[BuildingBlocks] %s : Zero Size interaction bounds!",
			"SBuildingBlocks_ShapeQuad::CursorInBounds");
	}

	const float minX = std::max(0.0f, m_center.x - 0.5f * m_width);
	const float maxX = std::min(1.0f, m_center.x + 0.5f * m_width);
	const float minY = std::max(0.0f, m_center.y - 0.5f * m_height);
	const float maxY = std::min(1.0f, m_center.y + 0.5f * m_height);

	return rLocalCursorPos.x >= minX
		&& rLocalCursorPos.x <= maxX
		&& rLocalCursorPos.y >= minY
		&& rLocalCursorPos.y <= maxY;
}

void SBuildingBlocks_ShapeQuad::Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const
{
	const float minX = std::max(0.0f, m_center.x - 0.5f * m_width);
	const float maxX = std::min(1.0f, m_center.x + 0.5f * m_width);
	const float minY = std::max(0.0f, m_center.y - 0.5f * m_height);
	const float maxY = std::min(1.0f, m_center.y + 0.5f * m_height);

	rVarObject.MoveTo(minX * size.x, minY * size.y);
	rVarObject.LineTo(maxX * size.x, minY * size.y);
	rVarObject.LineTo(maxX * size.x, maxY * size.y);
	rVarObject.LineTo(minX * size.x, maxY * size.y);
	rVarObject.LineTo(minX * size.x, minY * size.y);
}

void SBuildingBlocks_ShapeCircle::RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const
{
	if (!(m_outerRadius > FLT_EPSILON))
	{
		cigHandleDataAssertDynamicMessageImpl(
			pCalleeName,
			EDevTeam::UI,
			"m_outerRadius > 1.192092896e-07F;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:1133;[BuildingBlocks] %s : Zero Size interaction bounds!",
			"SBuildingBlocks_ShapeCircle::RestrictCursor");
	}
	if (!(m_outerRadius > m_innerRadius))
	{
		cigHandleDataAssertDynamicMessageImpl(
			pCalleeName,
			EDevTeam::UI,
			"m_outerRadius > m_innerRadius;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:1134;[BuildingBlocks] %s : Inner Radius should be smaller than Outer Radius!",
			"SBuildingBlocks_ShapeCircle::RestrictCursor");
	}

	const float deltaX = rOUT_localCursorPos.x - m_center.x;
	const float deltaY = rOUT_localCursorPos.y - m_center.y;
	const float distSq = deltaX * deltaX + deltaY * deltaY;

	if (distSq > m_outerRadius * m_outerRadius)
	{
		if (distSq > 0.0f)
		{
			const float scale = m_outerRadius / sqrtf(distSq);
			rOUT_localCursorPos.x = m_center.x + deltaX * scale;
			rOUT_localCursorPos.y = m_center.y + deltaY * scale;
		}
	}
	else if (distSq < m_innerRadius * m_innerRadius)
	{
		if (distSq > 0.0f)
		{
			const float scale = m_innerRadius / sqrtf(distSq);
			rOUT_localCursorPos.x = m_center.x + deltaX * scale;
			rOUT_localCursorPos.y = m_center.y + deltaY * scale;
		}
		else
		{
			rOUT_localCursorPos.x = m_center.x + m_innerRadius;
			rOUT_localCursorPos.y = m_center.y;
		}
	}
}

bool SBuildingBlocks_ShapeCircle::CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const
{
	if (!(m_outerRadius > FLT_EPSILON))
	{
		cigHandleDataAssertDynamicMessageImpl(
			pCalleeName,
			EDevTeam::UI,
			"m_outerRadius > 1.192092896e-07F;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:1149;[BuildingBlocks] %s : Zero Size interaction bounds!",
			"SBuildingBlocks_ShapeCircle::CursorInBounds");
	}
	if (!(m_outerRadius > m_innerRadius))
	{
		cigHandleDataAssertDynamicMessageImpl(
			pCalleeName,
			EDevTeam::UI,
			"m_outerRadius > m_innerRadius;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksWidgets_def.cpp:1150;[BuildingBlocks] %s : Inner Radius should be smaller than Outer Radius!",
			"SBuildingBlocks_ShapeCircle::CursorInBounds");
	}

	const float deltaX = rLocalCursorPos.x - m_center.x;
	const float deltaY = rLocalCursorPos.y - m_center.y;
	const float distSq = deltaX * deltaX + deltaY * deltaY;

	return distSq >= m_innerRadius * m_innerRadius && distSq <= m_outerRadius * m_outerRadius;
}

void SBuildingBlocks_ShapeCircle::Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const
{
	const Vec2_tpl<float> actualCenter(m_center.x * size.x, m_center.y * size.y);
	DrawCircle(m_outerRadius * size.x, m_outerRadius * size.y, actualCenter, rVarObject);
	if (m_innerRadius > 0.0f)
	{
		DrawCircle(m_innerRadius * size.x, m_innerRadius * size.y, actualCenter, rVarObject);
	}
}

void SBuildingBlocks_ShapeCircle::DrawCircle(
	float xRadius,
	float yRadius,
	Vec2_tpl<float> actualCenter,
	IFlashVariableObject& rVarObject) const
{
	const float kControlMultiplier = 1.075f;
	const float kStepAngle = gf_PI * 0.25f;
	const float kHalfStepAngle = gf_PI * 0.125f;

	rVarObject.MoveTo(actualCenter.x + xRadius, actualCenter.y);

	for (int segment = 0; segment < 8; ++segment)
	{
		const float angle = kStepAngle * static_cast<float>(segment + 1);
		const float midAngle = angle - kHalfStepAngle;

		const float endX = actualCenter.x + cosf(angle) * xRadius;
		const float endY = actualCenter.y + sinf(angle) * yRadius;
		const float ctrlX = actualCenter.x + cosf(midAngle) * xRadius * kControlMultiplier;
		const float ctrlY = actualCenter.y + sinf(midAngle) * yRadius * kControlMultiplier;

		rVarObject.CurveTo(ctrlX, ctrlY, endX, endY);
	}
}

void SBuildingBlocks_ShapeTriangle::PostLoad()
{
	if (m_vertex1.y < m_vertex0.y || (m_vertex0.y == m_vertex1.y && m_vertex0.x < m_vertex1.x))
	{
		if (m_vertex2.y >= m_vertex1.y)
		{
			if (m_vertex0.y >= m_vertex1.y)
			{
				if (m_vertex1.y == m_vertex0.y && m_vertex1.x < m_vertex0.x)
				{
					m_areVerticesAntiClockwise = ComputeTriangleCounterClockwise(m_vertex0, m_vertex1, m_vertex2);
					return;
				}
			}
			m_areVerticesAntiClockwise = ComputeTriangleCounterClockwise(m_vertex1, m_vertex2, m_vertex0);
			return;
		}
	}
	else if (m_vertex2.y < m_vertex0.y)
	{
		if (m_vertex0.y == m_vertex2.y && m_vertex0.x < m_vertex2.x)
		{
			m_areVerticesAntiClockwise = ComputeTriangleCounterClockwise(m_vertex2, m_vertex0, m_vertex1);
			return;
		}
		m_areVerticesAntiClockwise = ComputeTriangleCounterClockwise(m_vertex2, m_vertex0, m_vertex1);
		return;
	}
	else if (m_vertex0.y < m_vertex2.y || (m_vertex0.y == m_vertex2.y && m_vertex1.x < m_vertex2.x))
	{
		m_areVerticesAntiClockwise = ComputeTriangleCounterClockwise(m_vertex0, m_vertex1, m_vertex2);
		return;
	}

	m_areVerticesAntiClockwise = ComputeTriangleCounterClockwise(m_vertex2, m_vertex0, m_vertex1);
}

void SBuildingBlocks_ShapeTriangle::RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const
{
	const float signMultiplier = m_areVerticesAntiClockwise ? 1.0f : -1.0f;

	if (ComputeEdgeSignedDistance(m_vertex0, m_vertex1, rOUT_localCursorPos, signMultiplier) < 0.0f)
	{
		rOUT_localCursorPos = FindNearestPointOnLine(m_vertex0, m_vertex1, rOUT_localCursorPos);
	}
	if (ComputeEdgeSignedDistance(m_vertex1, m_vertex2, rOUT_localCursorPos, signMultiplier) < 0.0f)
	{
		rOUT_localCursorPos = FindNearestPointOnLine(m_vertex1, m_vertex2, rOUT_localCursorPos);
	}
	if (ComputeEdgeSignedDistance(m_vertex2, m_vertex0, rOUT_localCursorPos, signMultiplier) < 0.0f)
	{
		rOUT_localCursorPos = FindNearestPointOnLine(m_vertex2, m_vertex0, rOUT_localCursorPos);
	}
}

bool SBuildingBlocks_ShapeTriangle::CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const
{
	const float signMultiplier = m_areVerticesAntiClockwise ? 1.0f : -1.0f;

	return ComputeEdgeSignedDistance(m_vertex0, m_vertex1, rLocalCursorPos, signMultiplier) >= 0.0f
		&& ComputeEdgeSignedDistance(m_vertex1, m_vertex2, rLocalCursorPos, signMultiplier) >= 0.0f
		&& ComputeEdgeSignedDistance(m_vertex2, m_vertex0, rLocalCursorPos, signMultiplier) >= 0.0f;
}

void SBuildingBlocks_ShapeTriangle::Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const
{
	rVarObject.MoveTo(m_vertex0.x * size.x, m_vertex0.y * size.y);
	rVarObject.LineTo(m_vertex1.x * size.x, m_vertex1.y * size.y);
	rVarObject.LineTo(m_vertex2.x * size.x, m_vertex2.y * size.y);
	rVarObject.LineTo(m_vertex0.x * size.x, m_vertex0.y * size.y);
}

Vec2_tpl<float> SBuildingBlocks_ShapeTriangle::FindNearestPointOnLine(
	Vec2_tpl<float> origin,
	Vec2_tpl<float> end,
	Vec2_tpl<float> point) const
{
	const float deltaX = end.x - origin.x;
	const float deltaY = end.y - origin.y;
	const float length = sqrtf(deltaX * deltaX + deltaY * deltaY);
	if (length <= FLT_EPSILON)
	{
		return origin;
	}

	const float invLength = 1.0f / length;
	const float dirX = deltaX * invLength;
	const float dirY = deltaY * invLength;
	const float dot = (point.x - origin.x) * dirX + (point.y - origin.y) * dirY;
	const float clampedProj = std::min(length, std::max(0.0f, dot));

	return Vec2_tpl<float>(origin.x + dirX * clampedProj, origin.y + dirY * clampedProj);
}

DC_DECLARE_AUTO_REGISTER(BuildingBlocks_Widgets_def)
{
	CBuildingBlocks_SceneNode::StaticInitialize();

	DC_REGISTER_STRUCT(SBuildingBlocks_ColorBaseDef, "BuildingBlocks_ColorBase");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ExternalColorReferenceDef,
		"BuildingBlocks_ExternalColorReference",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_ExternalColorReferenceDef, m_color))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ColorSolidDef,
		"BuildingBlocks_ColorSolid",
		false,
		{
			SDataCoreFieldDesc::Create<SSrgba8Def>("color", offsetof(SBuildingBlocks_ColorSolidDef, m_color))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ColorStyleDef,
		"BuildingBlocks_ColorStyle",
		false,
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_ColorStyle::Enum>("colorStyle", offsetof(SBuildingBlocks_ColorStyleDef, m_colorStyle)),
			SDataCoreFieldDesc::Create<float>("alpha", offsetof(SBuildingBlocks_ColorStyleDef, m_alpha))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ColorRecordReferenceDef,
		"BuildingBlocks_ColorRecordReference",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_ExternalColorReferenceDef>>("color", offsetof(SBuildingBlocks_ColorRecordReferenceDef, m_colorReference)),
			SDataCoreFieldDesc::Create<float>("alpha", offsetof(SBuildingBlocks_ColorRecordReferenceDef, m_alpha))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_WidgetBaseDef, "BuildingBlocks_WidgetBase");
	DC_REGISTER_STRUCT(SBuildingBlocks_WidgetBaseEntityDef, "BuildingBlocks_EntityWidgetBase");
	DC_REGISTER_STRUCT(SBuildingBlocks_WidgetDisplayBaseDef, "BuildingBlocks_DisplayWidget");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_BindingsVariableInputDef,
		"BuildingBlocks_BindingsVariableInput",
		false,
		{
			SDataCoreFieldDesc::Create<DCString>("binding", offsetof(SBuildingBlocks_BindingsVariableInputDef, m_bindingName))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_LayoutPolicyBase, "BuildingBlocks_LayoutPolicyBase");
	DC_REGISTER_STRUCT(SBuildingBlocks_LayoutPolicyItemBase, "BuildingBlocks_LayoutPolicyItemBase");
	DC_REGISTER_STRUCT(SBuildingBlocks_ScrollPolicyBase, "BuildingBlocks_ScrollPolicyBase");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_DropTargetPolicyBase,
		"BuildingBlocks_DropTargetPolicyBase",
		false,
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_BindingsVariableInputDef>("IdVariable", offsetof(SBuildingBlocks_DropTargetPolicyBase, m_idVariable))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_DraggablePolicyBase, "BuildingBlocks_DraggablePolicyBase");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_FixedOrRelativeValue,
		"BuildingBlocks_FixedOrRelativeValue",
		false,
		{
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBuildingBlocks_FixedOrRelativeValue, m_value)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_SizeBehavior::Enum>("behavior", offsetof(SBuildingBlocks_FixedOrRelativeValue, m_behavior))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_TRBL,
		"BuildingBlocks_TRBL",
		false,
		{
			SDataCoreFieldDesc::Create<float>("top", offsetof(SBuildingBlocks_TRBL, m_top)),
			SDataCoreFieldDesc::Create<float>("right", offsetof(SBuildingBlocks_TRBL, m_right)),
			SDataCoreFieldDesc::Create<float>("bottom", offsetof(SBuildingBlocks_TRBL, m_bottom)),
			SDataCoreFieldDesc::Create<float>("left", offsetof(SBuildingBlocks_TRBL, m_left)),
			SDataCoreFieldDesc::Create<float>("front", offsetof(SBuildingBlocks_TRBL, m_front)),
			SDataCoreFieldDesc::Create<float>("back", offsetof(SBuildingBlocks_TRBL, m_back))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_Size, "BuildingBlocks_Size");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_BorderSide,
		"BuildingBlocks_BorderSide",
		false,
		{
			SDataCoreFieldDesc::Create<float>("width", offsetof(SBuildingBlocks_BorderSide, m_width)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_BorderSide, m_color))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_BorderRadiusCorner,
		"BuildingBlocks_BorderRadiusCorner",
		false,
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_FixedOrRelativeValue>("radius", offsetof(SBuildingBlocks_BorderRadiusCorner, m_radius)),
			SDataCoreFieldDesc::Create<bool>("chamfer", offsetof(SBuildingBlocks_BorderRadiusCorner, m_chamfer))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_Border, "BuildingBlocks_Border");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_EntityEffectBaseDef,
		"BuildingBlocks_EntityEffectBase",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_EntityEffectBaseDef, m_color)),
			SDataCoreFieldDesc::Create<float>("amount", offsetof(SBuildingBlocks_EntityEffectBaseDef, m_amount))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_EntityEffectSilhouetteDef,
		"BuildingBlocks_EntityEffectSilhouette",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_EntityEffectSilhouetteDef, m_color)),
			SDataCoreFieldDesc::Create<float>("width", offsetof(SBuildingBlocks_EntityEffectSilhouetteDef, m_width)),
			SDataCoreFieldDesc::Create<bool>("enabled", offsetof(SBuildingBlocks_EntityEffectSilhouetteDef, m_enabled)),
			SDataCoreFieldDesc::Create<bool>("enabledInGeneralPass", offsetof(SBuildingBlocks_EntityEffectSilhouetteDef, m_enabledInGeneralPass))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_EntityEffectsDef,
		"SBuildingBlocks_EntityEffects",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_EntityEffectBaseDef>>("glow", offsetof(SBuildingBlocks_EntityEffectsDef, m_glow)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_EntityEffectBaseDef>>("tint", offsetof(SBuildingBlocks_EntityEffectsDef, m_tint)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_EntityEffectSilhouetteDef>>("silhouette", offsetof(SBuildingBlocks_EntityEffectsDef, m_silhouette)),
			SDataCoreFieldDesc::Create<float>("interferenceAmount", offsetof(SBuildingBlocks_EntityEffectsDef, m_interferenceAmount)),
			SDataCoreFieldDesc::Create<float>("dissolveOpacity", offsetof(SBuildingBlocks_EntityEffectsDef, m_dissolveOpacity))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_FlexContainer, "BuildingBlocks_FlexContainer");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_GridPackContainer,
		"BuildingBlocks_GridPackContainer",
		false,
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_GridPackDirection::Enum>("direction", offsetof(SBuildingBlocks_GridPackContainer, m_direction)),
			SDataCoreFieldDesc::Create<float>("gutter", offsetof(SBuildingBlocks_GridPackContainer, m_gutter))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_SpacerContainer,
		"BuildingBlocks_SpacerContainer",
		false,
		{
			SDataCoreFieldDesc::Create<float>("pushSpeed", offsetof(SBuildingBlocks_SpacerContainer, m_pushSpeed)),
			SDataCoreFieldDesc::Create<float>("spacing", offsetof(SBuildingBlocks_SpacerContainer, m_spacing)),
			SDataCoreFieldDesc::Create<float>("boundsScale", offsetof(SBuildingBlocks_SpacerContainer, m_boundsScale)),
			SDataCoreFieldDesc::Create<float>("recoveryScale", offsetof(SBuildingBlocks_SpacerContainer, m_recoveryScale)),
			SDataCoreFieldDesc::Create<bool>("useSphere", offsetof(SBuildingBlocks_SpacerContainer, m_useSphere))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_StackContainer,
		"BuildingBlocks_StackContainer",
		false,
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_StackDirection::Enum>("direction", offsetof(SBuildingBlocks_StackContainer, m_direction)),
			SDataCoreFieldDesc::Create<float>("spacing", offsetof(SBuildingBlocks_StackContainer, m_spacing))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_LayoutItemCommon,
		"BuildingBlocks_LayoutItemCommon",
		false,
		{
			SDataCoreFieldDesc::Create<int64>("order", offsetof(SBuildingBlocks_LayoutItemCommon, m_order)),
			SDataCoreFieldDesc::Create<float>("transitionDuration", offsetof(SBuildingBlocks_LayoutItemCommon, m_transitionDuration)),
			SDataCoreFieldDesc::Create<float>("transitionDelay", offsetof(SBuildingBlocks_LayoutItemCommon, m_transitionDelay)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef>>("timingFunction", offsetof(SBuildingBlocks_LayoutItemCommon, m_timingFunction))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_FlexItem,
		"BuildingBlocks_FlexItem",
		false,
		{
			SDataCoreFieldDesc::Create<float>("growProportion", offsetof(SBuildingBlocks_FlexItem, m_growProportion)),
			SDataCoreFieldDesc::Create<float>("shrinkProportion", offsetof(SBuildingBlocks_FlexItem, m_shrinkProportion))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_DropTarget,
		"BuildingBlocks_DropTarget",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("dragStamp", offsetof(SBuildingBlocks_DropTarget, m_dragStamp))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_DropTargetItem,
		"BuildingBlocks_DropTargetItem",
		false,
		{
			SDataCoreFieldDesc::Create<SBuildingBlocks_BindingsVariableInputDef>("currentDropTargetIdVariable", offsetof(SBuildingBlocks_DropTargetItem, m_currentDropTargetIdVariable)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_BindingsVariableInputDef>("orderIndexVariable", offsetof(SBuildingBlocks_DropTargetItem, m_orderIndexVariable)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("reorderSoundTag", offsetof(SBuildingBlocks_DropTargetItem, m_reorderSoundTag)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("dragProxy", offsetof(SBuildingBlocks_DropTargetItem, m_dragProxy)),
			SDataCoreFieldDesc::Create<bool>("centerOnCursor", offsetof(SBuildingBlocks_DropTargetItem, m_centerOnCursor)),
			SDataCoreFieldDesc::Create<bool>("transformIsRelative", offsetof(SBuildingBlocks_DropTargetItem, m_transformIsRelative))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_Overflow, "BuildingBlocks_Overflow");
	DC_REGISTER_STRUCT(SBuildingBlocks_UnidirectionalScroller, "BuildingBlocks_UnidirectionalScroller");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_Background,
		"BuildingBlocks_Background",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("enable", offsetof(SBuildingBlocks_Background, m_enable)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_Background, m_color)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("topLeftColor", offsetof(SBuildingBlocks_Background, m_topLeftColor)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("topRightColor", offsetof(SBuildingBlocks_Background, m_topRightColor)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("bottomLeftColor", offsetof(SBuildingBlocks_Background, m_bottomLeftColor)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("bottomRightCColor", offsetof(SBuildingBlocks_Background, m_bottomRightCColor))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_RadialTransform,
		"BuildingBlocks_RadialTransform",
		false,
		{
			SDataCoreFieldDesc::Create<float>("transformMultiplier", offsetof(SBuildingBlocks_RadialTransform, m_transformMultiplier)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_CurvatureAxis::Enum>("curvatureAxis", offsetof(SBuildingBlocks_RadialTransform, m_curvatureAxis)),
			SDataCoreFieldDesc::Create<bool>("mouseTestShape", offsetof(SBuildingBlocks_RadialTransform, m_mouseTestShape)),
			SDataCoreFieldDesc::Create<uint8>("polyResolution", offsetof(SBuildingBlocks_RadialTransform, m_polyResolution)),
			SDataCoreFieldDesc::Create<float>("conicSlantFactor", offsetof(SBuildingBlocks_RadialTransform, m_conicSlantFactor))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_RadialTransformChild,
		"BuildingBlocks_RadialTransformChild",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("inheritRotation", offsetof(SBuildingBlocks_RadialTransformChild, m_inheritRotation)),
			SDataCoreFieldDesc::Create<bool>("inheritShapeWarp", offsetof(SBuildingBlocks_RadialTransformChild, m_inheritShapeWarp)),
			SDataCoreFieldDesc::Create<bool>("maintainGapLength", offsetof(SBuildingBlocks_RadialTransformChild, m_maintainGapLength))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_Animation, "BuildingBlocks_Animation", true);
	DC_REGISTER_STRUCT(SBuildingBlocks_Interactions, "BuildingBlocks_Interactions");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ShapeBase,
		"BuildingBlocks_ShapeBase",
		false,
		{
			SDataCoreFieldDesc::Create<SVec2Def>("center", offsetof(SBuildingBlocks_ShapeBase, m_center)),
			SDataCoreFieldDesc::Create<bool>("showBoundsDebug", offsetof(SBuildingBlocks_ShapeBase, m_showBoundsDebug))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ShapeQuad,
		"BuildingBlocks_ShapeQuad",
		false,
		{
			SDataCoreFieldDesc::Create<float>("width", offsetof(SBuildingBlocks_ShapeQuad, m_width)),
			SDataCoreFieldDesc::Create<float>("height", offsetof(SBuildingBlocks_ShapeQuad, m_height))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ShapeCircle,
		"BuildingBlocks_ShapeCircle",
		false,
		{
			SDataCoreFieldDesc::Create<float>("outerRadius", offsetof(SBuildingBlocks_ShapeCircle, m_outerRadius)),
			SDataCoreFieldDesc::Create<float>("innerRadius", offsetof(SBuildingBlocks_ShapeCircle, m_innerRadius))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ShapeTriangle,
		"BuildingBlocks_ShapeTriangle",
		true,
		{
			SDataCoreFieldDesc::Create<SVec2Def>("vertex0", offsetof(SBuildingBlocks_ShapeTriangle, m_vertex0)),
			SDataCoreFieldDesc::Create<SVec2Def>("vertex1", offsetof(SBuildingBlocks_ShapeTriangle, m_vertex1)),
			SDataCoreFieldDesc::Create<SVec2Def>("vertex2", offsetof(SBuildingBlocks_ShapeTriangle, m_vertex2))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_TwoVariablePicker,
		"BuildingBlocks_TwoVariablePicker",
		false,
		{
			SDataCoreFieldDesc::Create<DCString>("variableXURL", offsetof(SBuildingBlocks_TwoVariablePicker, m_variableXURL)),
			SDataCoreFieldDesc::Create<DCString>("variableYURL", offsetof(SBuildingBlocks_TwoVariablePicker, m_variableYURL)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("markerNodeDef", offsetof(SBuildingBlocks_TwoVariablePicker, m_markerNodeDef))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_TooltipPolicyDef, "BuildingBlocks_TooltipPolicy");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ContextMenuItem,
		"BuildingBlocks_ContextMenuItem",
		false,
		{
			SDataCoreFieldDesc::Create<CLocIdentifier>("locString", offsetof(SBuildingBlocks_ContextMenuItem, m_locString)),
			SDataCoreFieldDesc::Create<DCString>("triggerURL", offsetof(SBuildingBlocks_ContextMenuItem, m_triggerURL))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_ContextMenuPolicyDef,
		"BuildingBlocks_ContextMenuPolicy",
		true,
		{
			SDataCoreFieldDesc::Create<DCString>("namespace", offsetof(SBuildingBlocks_ContextMenuPolicyDef, m_namespace)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_CanvasDef>>("canvas", offsetof(SBuildingBlocks_ContextMenuPolicyDef, m_canvas)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_ContextMenuItem>>("menuItems", offsetof(SBuildingBlocks_ContextMenuPolicyDef, m_menuItems)),
			SDataCoreFieldDesc::Create<float>("closeDistance", offsetof(SBuildingBlocks_ContextMenuPolicyDef, m_closeDistance)),
			SDataCoreFieldDesc::Create<bool>("isLocal", offsetof(SBuildingBlocks_ContextMenuPolicyDef, m_isLocal))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_Range,
		"BuildingBlocks_Range",
		false,
		{
			SDataCoreFieldDesc::Create<float>("min", offsetof(SBuildingBlocks_Range, m_min)),
			SDataCoreFieldDesc::Create<float>("max", offsetof(SBuildingBlocks_Range, m_max))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_GrabControlsPolicyDef, "BuildingBlocks_GrabControlsPolicy");
	DC_REGISTER_STRUCT(SBuildingBlocks_RendererPolicyBaseDef, "BuildingBlocks_RendererPolicyBase");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_FlashRendererPolicyDef,
		"BuildingBlocks_FlashRendererPolicy",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("useFlashRenderThreadUpdate", offsetof(SBuildingBlocks_FlashRendererPolicyDef, m_useFlashRenderThreadUpdate)),
			SDataCoreFieldDesc::Create<bool>("transformFrom3D", offsetof(SBuildingBlocks_FlashRendererPolicyDef, m_transformFrom3D))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_PrimitiveVisualState,
		"BuildingBlocks_PrimitiveVisualState",
		false,
		{
			SDataCoreFieldDesc::Create<float>("interference", offsetof(SBuildingBlocks_PrimitiveVisualState, m_nInterferenceAmount))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_PrimitiveRendererPolicyDef,
		"BuildingBlocks_PrimitiveRendererPolicy",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("sortViaPivot", offsetof(SBuildingBlocks_PrimitiveRendererPolicyDef, m_sortViaPivot)),
			SDataCoreFieldDesc::Create<bool>("includeInGroundingEffects", offsetof(SBuildingBlocks_PrimitiveRendererPolicyDef, m_includeInGroundingEffects))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_PaintRendererPolicyDef,
		"BuildingBlocks_PaintRendererPolicy",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("sortViaPivot", offsetof(SBuildingBlocks_PaintRendererPolicyDef, m_sortViaPivot))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_EntityRendererPolicyDef,
		"BuildingBlocks_EntityRendererPolicy",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("sortViaPivot", offsetof(SBuildingBlocks_EntityRendererPolicyDef, m_sortViaPivot)),
			SDataCoreFieldDesc::Create<bool>("includeInGroundingEffects", offsetof(SBuildingBlocks_EntityRendererPolicyDef, m_includeInGroundingEffects))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_SegmentedFill, "BuildingBlocks_SegmentedFill");
	DC_REGISTER_STRUCT(SBuildingBlocks_SvgFill, "BuildingBlocks_SvgFill");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_AspectRatioOptionDef,
		"BuildingBlocks_AspectRatioOption",
		false,
		{
			SDataCoreFieldDesc::Create<float>("aspectRatio", offsetof(SBuildingBlocks_AspectRatioOptionDef, m_aspectRatio)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("tag", offsetof(SBuildingBlocks_AspectRatioOptionDef, m_tag))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_AspectRatioLibraryDef,
		"BuildingBlocks_AspectRatioLibrary",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_AspectRatioOptionDef>>("aspectRatioOptions", offsetof(SBuildingBlocks_AspectRatioLibraryDef, m_aspectRatioOptions))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_ContainerModeBaseDef, "BuildingBlocks_ContainerModeBase");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_StandardContainerModeDef,
		"BuildingBlocks_StandardContainerMode",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("borderLeft", offsetof(SBuildingBlocks_StandardContainerModeDef, m_borderLeft)),
			SDataCoreFieldDesc::Create<bool>("borderTop", offsetof(SBuildingBlocks_StandardContainerModeDef, m_borderTop)),
			SDataCoreFieldDesc::Create<bool>("borderRight", offsetof(SBuildingBlocks_StandardContainerModeDef, m_borderRight)),
			SDataCoreFieldDesc::Create<bool>("borderBottom", offsetof(SBuildingBlocks_StandardContainerModeDef, m_borderBottom)),
			SDataCoreFieldDesc::Create<bool>("enableBackground", offsetof(SBuildingBlocks_StandardContainerModeDef, m_enableBackground))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_SVGContainerModeDef,
		"BuildingBlocks_SVGContainerMode",
		false,
		{
			SDataCoreFieldDesc::Create<DCString>("svgPath", offsetof(SBuildingBlocks_SVGContainerModeDef, m_svgPath)),
			SDataCoreFieldDesc::Create<SBuildingBlocks_TRBL>("nineSliceRect", offsetof(SBuildingBlocks_SVGContainerModeDef, m_nineSliceRect))
		});
	DC_REGISTER_STRUCT(SBuildingBlocks_PrimitiveSettingsDef, "BuildingBlocks_PrimitiveSettings");
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_GhostPrimitiveSettingsDef,
		"BuildingBlocks_GhostPrimitiveSettings",
		false,
		{
			SDataCoreFieldDesc::Create<float>("alphaFactor", offsetof(SBuildingBlocks_GhostPrimitiveSettingsDef, m_alphaFactor)),
			SDataCoreFieldDesc::Create<float>("alphaClamp", offsetof(SBuildingBlocks_GhostPrimitiveSettingsDef, m_alphaClamp)),
			SDataCoreFieldDesc::Create<float>("scaleFactor", offsetof(SBuildingBlocks_GhostPrimitiveSettingsDef, m_scaleFactor)),
			SDataCoreFieldDesc::Create<uint8>("count", offsetof(SBuildingBlocks_GhostPrimitiveSettingsDef, m_count)),
			SDataCoreFieldDesc::Create<bool>("rearOffset", offsetof(SBuildingBlocks_GhostPrimitiveSettingsDef, m_rearOffset))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_CalloutSettingsDef,
		"BuildingBlocks_CalloutSettings",
		false,
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_CanvasDef>>("canvas", offsetof(SBuildingBlocks_CalloutSettingsDef, m_canvas)),
			SDataCoreFieldDesc::Create<DCString>("activationVariableURL", offsetof(SBuildingBlocks_CalloutSettingsDef, m_activationVariableURL))
		});
	DC_REGISTER_STRUCT_EX(
		SBuildingBlocks_VirtualCursorPolicyDef,
		"BuildingBlocks_VirtualCursorPolicy",
		false,
		{
			SDataCoreFieldDesc::Create<bool>("hoverFrictionEnabled", offsetof(SBuildingBlocks_VirtualCursorPolicyDef, m_hoverFrictionEnabled)),
			SDataCoreFieldDesc::Create<bool>("hoverStateEnabled", offsetof(SBuildingBlocks_VirtualCursorPolicyDef, m_hoverStateEnabled))
		});

	DC_REGISTER_ENUM("BB_WidgetType", EBuildingBlocks_WidgetType);
	DC_REGISTER_ENUM("BB_StrokeAlignment", EBuildingBlocks_StrokeAlignment::Enum);
	DC_REGISTER_ENUM("BB_CullingLevel", EBuildingBlocks_CullingLevel::Enum);
	DC_REGISTER_ENUM("BB_RendererType", EBuildingBlocks_RendererType::Enum);
	DC_REGISTER_ENUM("BB_ColorStyle", EBuildingBlocks_ColorStyle::Enum);
	DC_REGISTER_ENUM("BB_SizeBehavior", EBuildingBlocks_SizeBehavior::Enum);
	DC_REGISTER_ENUM("BB_LayoutPolicyType", EBuildingBlocks_LayoutPolicyType::Enum);
	DC_REGISTER_ENUM("BB_ScrollPolicyType", EBuildingBlocks_ScrollPolicyType::Enum);
	DC_REGISTER_ENUM("BB_DropTargetPolicyType", EBuildingBlocks_DropTargetPolicyType::Enum);
	DC_REGISTER_ENUM("BB_DraggablePolicyType", EBuildingBlocks_DraggablePolicyType::Enum);
	DC_REGISTER_ENUM("BB_FlexDirection", EBuildingBlocks_FlexDirection::Enum);
	DC_REGISTER_ENUM("BB_FlexWrap", EBuildingBlocks_FlexWrap::Enum);
	DC_REGISTER_ENUM("BB_FlexAxisJustification", EBuildingBlocks_FlexAxisJustification::Enum);
	DC_REGISTER_ENUM("BB_FlexItemAlignment", EBuildingBlocks_FlexItemAlignment::Enum);
	DC_REGISTER_ENUM("BB_GridPackDirection", EBuildingBlocks_GridPackDirection::Enum);
	DC_REGISTER_ENUM("BB_StackDirection", EBuildingBlocks_StackDirection::Enum);
	DC_REGISTER_ENUM("BB_ScrollBehavior", EBuildingBlocks_ScrollBehavior::Enum);
	DC_REGISTER_ENUM("BB_UnidirectionalAutoScrollBehavior", EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum);
	DC_REGISTER_ENUM("BB_UnidirectionalScrollDirection", EBuildingBlocks_UnidirectionalScrollDirection::Enum);
	DC_REGISTER_ENUM("BB_OverflowBehavior", EBuildingBlocks_OverflowBehavior::Enum);
	DC_REGISTER_ENUM("BB_AnimationDirection", EBuildingBlocks_AnimationDirection::Enum);
	DC_REGISTER_ENUM("BB_AnimationFillMode", EBuildingBlocks_AnimationFillMode::Enum);
	DC_REGISTER_ENUM("BB_JumpTerm", EBuildingBlocks_JumpTerm::Enum);
	DC_REGISTER_ENUM("BB_NavigationType", EBuildingBlocks_NavigationType::Enum);
	DC_REGISTER_ENUM("BB_AutoScalingMethod", EBuildingBlocks_AutoScalingMethod::Enum);
	DC_REGISTER_ENUM("BB_ImageScalingMethod", EBuildingBlocks_ImageScalingMethod::Enum);
	DC_REGISTER_ENUM("BB_CurvatureAxis", EBuildingBlocks_CurvatureAxis::Enum);
	DC_REGISTER_ENUM("BB_DustParticleMovementRestriction", EBuildingBlocks_DustParticleMovementRestriction::Enum);
	DC_REGISTER_ENUM("BB_StrokeCapStyle", EBuildingBlocks_StrokeCapStyle::Enum);
	DC_REGISTER_ENUM("BB_StrokeJointStyle", EBuildingBlocks_StrokeJointStyle::Enum);
	DC_REGISTER_ENUM("BB_LineScaleStyle", EBuildingBlocks_LineScaleStyle::Enum);
	DC_REGISTER_ENUM("BB_ListNavigationType", EBuildingBlocks_ListNavigationType::Enum);
	DC_REGISTER_ENUM("BB_ActivationButtonAction", EBuildingBlocks_ActivationButtonAction::Enum);
}

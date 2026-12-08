#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentMinMaxRangeSliderSceneNode.h"
#include "CIGUI.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "InputFocusManager.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include "PickableObjects/PickableObjectBase.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/DataCore/DataCoreHelpers.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryGame/IGame.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_MinMaxRangeSliderComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kIntegerFieldUpdaterSettings[static_cast<EBuildingBlocksIntegerField::Enum>(52)] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_MinMaxRangeSliderComponentSceneNode, m_localIncrementProportion),
				0,
				0,
				0,
				0,
				0,
				0);
		CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VariableInput0] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_MinMaxRangeSliderComponentSceneNode, m_localMinVariableName),
				0,
				0,
				0,
				0,
				21,
				0);
		CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VariableInput1] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_MinMaxRangeSliderComponentSceneNode, m_localMaxVariableName),
				0,
				0,
				0,
				0,
				22,
				0);
		CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SliderStepSize] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_MinMaxRangeSliderComponentSceneNode, m_localStepSize),
				0,
				0,
				0,
				0,
				0,
				0);

		RegisterDataCoreStructure<SBuildingBlocks_ComponentMinMaxRangeSliderDef>(false);
	}
};

static _CBuildingBlocks_MinMaxRangeSliderComponentSceneNode_AutoRegister s___CBuildingBlocks_MinMaxRangeSliderComponentSceneNode_AutoRegister;

CBuildingBlocks_MinMaxRangeSliderComponentSceneNode* SBuildingBlocks_ComponentMinMaxRangeSliderDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_MinMaxRangeSliderComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentMinMaxRangeSliderDef::DebugGUI_GetTypeName() const
{
	return "Component - Min/Max Range Slider";
}

const char* SBuildingBlocks_ComponentMinMaxRangeSliderDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentMinMaxRangeSlider";
}

const CStringHash SBuildingBlocks_ComponentMinMaxRangeSliderDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_ComponentMinMaxRangeSliderDef::Development_GetURLDescriptor(uint64 index) const
{
	static const size_t k_urlMembersOffsets[2] =
	{
		offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_minVariableName),
		offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_maxVariableName)
	};

	if (index >= 2)
	{
		return nullptr;
	}
	const DCString* const pURLMember = reinterpret_cast<const DCString*>(reinterpret_cast<const char*>(this) + k_urlMembersOffsets[index]);
	return pURLMember->c_str();
}

CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::CBuildingBlocks_MinMaxRangeSliderComponentSceneNode(
	const SBuildingBlocks_ComponentMinMaxRangeSliderDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
	, m_localIncrementProportion(0)
	, m_localStepSize(0.0f)
	, m_pMouseAreaProxy(nullptr)
	, m_pMinHandleNode(nullptr)
	, m_pMaxHandleNode(nullptr)
	, m_handleOffset(0.0f)
	, m_currentMinValue(0.0f)
	, m_currentMaxValue(1.0f)
	, m_isActivated(false)
	, m_activeBound(eNone)
	, m_focusedBound(eNone)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("c0826dd1-a637-4320-96df-20c38f87e107"));
	const char* pCanvasRecordGUID = nullptr;
	if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("29eae641-74bb-4648-a179-586ccc720211"));
		pCanvasRecordGUID = "95e5b16c-a6b8-43fd-9e60-0d067349dc48";
	}
	else
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("9862b0b1-0bcf-4e2a-93a8-3d9dcb611102"));
		pCanvasRecordGUID = "042b97d5-9fdf-411e-a2be-af9fa631f43e";
	}
	SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>(pCanvasRecordGUID), static_cast<EFieldModifyReason::Enum>(1));
	m_localMinVariableName = m_rComponentDef->m_minVariableName.c_str();
	m_localMaxVariableName = m_rComponentDef->m_maxVariableName.c_str();
	m_localIncrementProportion = m_rComponentDef->m_incrementProportion;
	m_localStepSize = m_rComponentDef->m_stepSize;
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 21)
	{
		UpdateSliderVariable(eMin);
	}
	else if (funcId == 22)
	{
		UpdateSliderVariable(eMax);
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	SetupNodes();
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::SetupNodes()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodes;
	const STag mouseAreaProxyTag = gEnv->pTagDatabase->GetTagFromGUID("97cb7a93-87ea-49d5-91d5-5a8aa3af84a4");
	const STag minHandleTag = gEnv->pTagDatabase->GetTagFromGUID("a8cf79a6-1f32-4830-8fee-f39995a9b666");
	const STag maxHandleTag = gEnv->pTagDatabase->GetTagFromGUID("c3350efd-c883-4119-9d45-4358ca853960");

	GetTaggedNodes(mouseAreaProxyTag, nodes);
	if (nodes.empty())
	{
		m_pMouseAreaProxy = (m_pRootNode != nullptr) ? m_pRootNode : this;
	}
	else
	{
		m_pMouseAreaProxy = nodes.front();
		nodes.clear();
	}

	GetTaggedNodes(minHandleTag, nodes);
	if (!nodes.empty())
	{
		m_pMinHandleNode = nodes.front();
		nodes.clear();
	}

	GetTaggedNodes(maxHandleTag, nodes);
	if (!nodes.empty())
	{
		m_pMaxHandleNode = nodes.front();
	}

	UpdateSliderVariable(eMin);
	UpdateSliderVariable(eMax);
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	const float clampedInput = std::clamp(rVariable.AsNumber(), 0.0f, 1.0f);
	if (rStaticURL.GetID() == m_minVariableURL.GetID())
	{
		m_currentMinValue = std::min(m_currentMaxValue, clampedInput);
		SetField(static_cast<EBuildingBlocksNumberField::Enum>(138), m_currentMinValue, static_cast<EFieldModifyReason::Enum>(1));
	}
	else if (rStaticURL.GetID() == m_maxVariableURL.GetID())
	{
		m_currentMaxValue = std::max(m_currentMinValue, clampedInput);
		SetField(static_cast<EBuildingBlocksNumberField::Enum>(139), m_currentMaxValue, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_pMouseAreaProxy != nullptr
		&& HasBoolFlag(4u)
		&& m_pMouseAreaProxy->HasBoolFlag(4u)
		&& m_pMouseAreaProxy->HasBoolFlag(2u)
		&& (m_minVariableURL.GetID() != 0xFFFFFFFF || m_maxVariableURL.GetID() != 0xFFFFFFFF))
	{
		if (m_activeBound != eNone)
		{
			SendVariableRequest(m_activeBound, GetValueFromCursorPos(), userPtr);
		}
		else
		{
			const bool minClicked = (m_pMinHandleNode != nullptr && m_pMinHandleNode->GetIsLeftClicked());
			const bool maxClicked = (m_pMaxHandleNode != nullptr && m_pMaxHandleNode->GetIsLeftClicked());
			if (minClicked || maxClicked)
			{
				ESliderBound activeBound = eNone;
				if (minClicked)
				{
					if (maxClicked)
					{
						const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
						const float axisPos = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical) ? normalizedPos.y : normalizedPos.x;
						activeBound = (axisPos <= 0.5f) ? eMax : eMin;
					}
					else
					{
						activeBound = eMin;
					}
				}
				else if (maxClicked)
				{
					activeBound = eMax;
				}
				m_activeBound = activeBound;
				SetField(static_cast<EBuildingBlocksIntegerField::Enum>(58), 1, static_cast<EFieldModifyReason::Enum>(0));
				m_handleOffset = GetHandleOffset(m_activeBound);
				SendVariableRequest(m_activeBound, GetValueFromCursorPos(), userPtr);
			}
		}
	}
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	m_activeBound = GetNearestBound();
	SetField(static_cast<EBuildingBlocksIntegerField::Enum>(58), 1, static_cast<EFieldModifyReason::Enum>(0));
	m_handleOffset = GetHandleOffset(m_activeBound);
	if (m_handleOffset == 0.0f)
	{
		SendVariableRequest(m_activeBound, GetValueFromCursorPos(), userPtr);
	}
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	OnButtonDown(buttonId, cursorPos, userPtr);
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	m_handleOffset = 0.0f;
	m_activeBound = eNone;
	SetField(static_cast<EBuildingBlocksIntegerField::Enum>(58), 1, static_cast<EFieldModifyReason::Enum>(0));
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnPreCullChildrenNodes();
	m_pMouseAreaProxy = nullptr;
	m_pMinHandleNode = nullptr;
	m_pMaxHandleNode = nullptr;
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnUncullChildrenNodes();
	if (m_pMouseAreaProxy == nullptr && m_pMinHandleNode == nullptr && m_pMaxHandleNode == nullptr)
	{
		SetupNodes();
	}
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_meterState);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, 0);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, 0.0f);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, 1.0f);
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::UpdateSliderVariable(ESliderBound sliderBound)
{
	if (sliderBound == eNone)
	{
		return;
	}

	const CryStringT<char>& minVariableName = GetField(EBuildingBlocksStringField::VariableInput0);
	const CryStringT<char>& maxVariableName = GetField(EBuildingBlocksStringField::VariableInput1);
	if (!minVariableName.empty() && minVariableName.compare(maxVariableName) == 0)
	{
		cigHandleDataAssertDynamicMessageImpl(
			Development_GetAssetName(),
			static_cast<EDevTeam>(34),
			"minVariableName.empty() || minVariableName.compare(maxVariableName) != 0;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentMinMaxRangeSliderSceneNode.cpp:291;[BuildingBlocks] %s - Min and Max variable names are equal.",
			GetName());
	}

	CBindingsURL& rVariableURL = (sliderBound == eMin) ? m_minVariableURL : m_maxVariableURL;
	const CryStringT<char>& rVariableName = (sliderBound == eMin) ? minVariableName : maxVariableName;
	if (rVariableURL.GetID() != 0xFFFFFFFF)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RemoveVariableListener(rVariableURL, this, true);
		}
		rVariableURL = CBindingsURL();
	}
	AddAsListener(rVariableName, rVariableURL);
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::SendVariableRequest(ESliderBound sliderBound, float newValue, IEntityPtr userPtr)
{
	if (sliderBound == eNone)
	{
		return;
	}

	const CBindingsURL& rVariableURL = (sliderBound == eMin) ? m_minVariableURL : m_maxVariableURL;
	const float currentValue = (sliderBound == eMin) ? m_currentMinValue : m_currentMaxValue;
	const float clampedValue = (sliderBound == eMin) ? std::min(m_currentMaxValue, newValue) : std::max(m_currentMinValue, newValue);
	if (clampedValue != currentValue)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RequestModifyVariable(rVariableURL, userPtr, clampedValue);
			RequestMovementStartAudio();
		}
	}
}

float CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::GetValueFromCursorPos() const
{
	if (m_pMouseAreaProxy == nullptr)
	{
		return 1.0f;
	}

	const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
	const float rawAxis = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical) ? (1.0f - normalizedPos.y) : normalizedPos.x;
	const float rawValue = rawAxis + m_handleOffset;
	float clampedValue = std::clamp(rawValue, 0.0f, 1.0f);

	const float incrementProportion = static_cast<float>(GetField(static_cast<EBuildingBlocksIntegerField::Enum>(52)));
	if (incrementProportion > FLT_EPSILON)
	{
		const float increment = 1.0f / incrementProportion;
		if (increment > FLT_EPSILON)
		{
			clampedValue = std::max(0.0f, std::round(clampedValue / increment) * increment);
		}
	}

	return clampedValue;
}

float CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::GetHandleOffset(ESliderBound bound) const
{
	if (bound == eNone)
	{
		return 0.0f;
	}

	CBuildingBlocks_SceneNode* const pHandleNode = (bound == eMin) ? m_pMinHandleNode : m_pMaxHandleNode;
	if (pHandleNode == nullptr || m_pMouseAreaProxy == nullptr)
	{
		return 0.0f;
	}

	if (!pHandleNode->HasBoolFlag(1u))
	{
		if (m_isActivated)
		{
			const EBuildingBlocksNumberField::Enum anchorField = (m_rComponentDef->m_direction != EBuildingBlocks_AxisDirection::Horizontal)
				? EBuildingBlocksNumberField::AnchorY
				: EBuildingBlocksNumberField::AnchorX;
			return pHandleNode->GetField(anchorField);
		}
		return 0.0f;
	}

	const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
	const Vec3_tpl<float> handleAnchor = pHandleNode->GetAnchor();
	if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
	{
		const float cursorValue = 1.0f - normalizedPos.y;
		const float handleValue = 1.0f - handleAnchor.y;
		return handleValue - cursorValue;
	}
	return handleAnchor.x - normalizedPos.x;
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnSetFocused(bool focused)
{
	if (focused)
	{
		if (m_focusedBound != eNone)
		{
			m_focusedBound = (m_focusedBound == eMin) ? eMax : eMin;
		}
		else
		{
			const Vec2_tpl<float> lastFocusPos = g_pCIGUI->GetInputFocusManager()->GetLastFocusPos();
			const float displayWidth = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
			const float displayHeight = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
			const Vec3_tpl<float> screenPos(displayWidth * lastFocusPos.x, displayHeight * lastFocusPos.y, 0.0f);
			Vec3_tpl<float> localPos;
			GetCanvasToLocalCoordinates(localPos, screenPos);
			const float axisPos = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical) ? (1.0f - localPos.y) : localPos.x;
			m_focusedBound = (fabsf(axisPos - m_currentMaxValue) < fabsf(axisPos - m_currentMinValue)) ? eMax : eMin;
		}
		g_pCIGUI->GetInputFocusManager()->SetFocusPosition(CalcScreenPosition());
	}
	else
	{
		m_focusedBound = eNone;
		if (m_isActivated)
		{
			Activate(false);
		}
	}
}

bool CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	if (m_rDef->m_interactions.m_blocksNavigation
		|| GetField(EBuildingBlocksBooleanField::Disabled)
		|| !HasBoolFlag(2u))
	{
		return false;
	}

	const Matrix34_tpl<float> transform = CreateTransform();
	if (transform.Determinant() <= FLT_EPSILON)
	{
		return false;
	}

	const Vec3_tpl<float> size = GetSize();
	if (m_focusedBound != eMin)
	{
		const Vec3_tpl<float> minLocalPos = (m_rComponentDef->m_direction != EBuildingBlocks_AxisDirection::Horizontal)
			? Vec3_tpl<float>(size.x * 0.5f, size.y * m_currentMinValue, 0.0f)
			: Vec3_tpl<float>(size.x * m_currentMinValue, size.y * 0.5f, 0.0f);
		rOUT_elements.emplace_back(transform * minLocalPos, this);
	}
	if (m_focusedBound != eMax)
	{
		const Vec3_tpl<float> maxLocalPos = (m_rComponentDef->m_direction != EBuildingBlocks_AxisDirection::Horizontal)
			? Vec3_tpl<float>(size.x * 0.5f, size.y * m_currentMaxValue, 0.0f)
			: Vec3_tpl<float>(size.x * m_currentMaxValue, size.y * 0.5f, 0.0f);
		rOUT_elements.emplace_back(transform * maxLocalPos, this);
	}

	return true;
}

Vec2_tpl<float> CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::CalcScreenPosition() const
{
	if (m_focusedBound == eNone)
	{
		return Vec2_tpl<float>(m_cachedTranslation.x, m_cachedTranslation.y);
	}

	const Matrix34_tpl<float> transform = CreateTransform();
	if (transform.Determinant() <= FLT_EPSILON)
	{
		return Vec2_tpl<float>(0.0f, 0.0f);
	}

	const Vec3_tpl<float> size = GetSize();
	const float boundValue = (m_focusedBound == eMin) ? m_currentMinValue : m_currentMaxValue;
	const Vec3_tpl<float> localPos = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Horizontal)
		? Vec3_tpl<float>(size.x * boundValue, size.y * 0.5f, 0.0f)
		: Vec3_tpl<float>(size.x * 0.5f, size.y * boundValue, 0.0f);
	const Vec3_tpl<float> objectPos = transform * localPos;
	const Vec3_tpl<double> objectPosDouble(objectPos.x, objectPos.y, objectPos.z);

	const CBuildingBlocks_SceneNode* pNode = this;
	while (pNode != nullptr)
	{
		if (IPickableObject* const pPickable = pNode->GetPickableObject())
		{
			const Vec3_tpl<double> transformed = pPickable->TransformObjectPosition(objectPosDouble);
			return Vec2_tpl<float>(static_cast<float>(transformed.x), static_cast<float>(transformed.y));
		}
		pNode = pNode->m_parentNode;
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		if (IPickableObject* const pPickable = pFlashService->GetPickableObject())
		{
			const Vec3_tpl<double> transformed = pPickable->TransformObjectPosition(objectPosDouble);
			return Vec2_tpl<float>(static_cast<float>(transformed.x), static_cast<float>(transformed.y));
		}
	}

	return Vec2_tpl<float>(m_cachedTranslation.x, m_cachedTranslation.y);
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::Activate(bool activate)
{
	m_isActivated = activate;
	g_pCIGUI->GetInputFocusManager()->SetDpadNavigationEnabled(!activate, GetName());
	if (m_isActivated)
	{
		ESliderBound bound = m_focusedBound;
		if (bound == eNone)
		{
			bound = GetNearestBound();
		}
		m_activeBound = bound;
	}
}

void CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (!HasBoolFlag(0x200u))
	{
		return;
	}

	if (actionId == EGameActions::ui_select)
	{
		if (m_isActivated)
		{
			Activate(false);
			m_pEnvironment->SetFocus(nullptr);
		}
		else
		{
			Activate(true);
		}
		return;
	}

	if (actionId == EGameActions::ui_back && m_isActivated)
	{
		Activate(false);
		return;
	}

	const int action = static_cast<int>(actionId);
	float delta = 0.0f;
	if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
	{
		if (action == 0x389 || action == 0x38A)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		if (action == 0x387)
		{
			delta = -GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else if (action == 0x388)
		{
			delta = GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else
		{
			return;
		}
	}
	else if (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Horizontal)
	{
		if (action == 0x387 || action == 0x388)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		if (action == 0x389)
		{
			delta = -GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else if (action == 0x38A)
		{
			delta = GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else
		{
			return;
		}
	}
	else
	{
		if (action == 0x389)
		{
			delta = -GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else if (action == 0x38A)
		{
			delta = GetField(EBuildingBlocksNumberField::SliderStepSize);
		}
		else
		{
			return;
		}
	}

	const IEntityPtr clientActor = gEnv->pGame->GetClientActor();
	const float currentOffset = GetHandleOffset(m_activeBound);
	SendVariableRequest(m_activeBound, currentOffset + delta, clientActor);
}

CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::ESliderBound CBuildingBlocks_MinMaxRangeSliderComponentSceneNode::GetNearestBound() const
{
	if (m_pMouseAreaProxy == nullptr)
	{
		return eNone;
	}

	const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
	const float cursorAxis = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical) ? (1.0f - normalizedPos.y) : normalizedPos.x;
	if (m_currentMinValue != m_currentMaxValue)
	{
		return (fabsf(cursorAxis - m_currentMaxValue) < fabsf(cursorAxis - m_currentMinValue)) ? eMax : eMin;
	}
	return (cursorAxis >= m_currentMinValue) ? eMax : eMin;
}

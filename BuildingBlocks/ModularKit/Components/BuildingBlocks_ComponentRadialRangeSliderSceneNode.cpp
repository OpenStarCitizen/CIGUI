#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentRadialRangeSliderSceneNode.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Math/Cry_Math.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <vector>

SStaticFieldUpdaterSettings CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_RadialRangeSliderComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kIntegerFieldUpdaterSettings[static_cast<EBuildingBlocksIntegerField::Enum>(52)] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_RadialRangeSliderComponentSceneNode, m_localIncrementProportion),
				0,
				0,
				0,
				0,
				0,
				0);
		CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VariableInput0] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_RadialRangeSliderComponentSceneNode, m_localTargetVariableName),
				0,
				0,
				0,
				0,
				19,
				0);
		CBuildingBlocks_RadialRangeSliderComponentSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::VariableInput1] =
			SStaticFieldUpdaterSettings(
				offsetof(CBuildingBlocks_RadialRangeSliderComponentSceneNode, m_localCurrentVariableName),
				0,
				0,
				0,
				0,
				19,
				0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (!pSystem || !pSystem->GetIDataCore())
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_ComponentRadialRangeSliderDef::Register("BuildingBlocks_ComponentRadialRangeSlider", pDC, false);
	}
};

static _CBuildingBlocks_RadialRangeSliderComponentSceneNode_AutoRegister s___CBuildingBlocks_RadialRangeSliderComponentSceneNode_AutoRegister;

void SBuildingBlocks_ComponentRadialRangeSliderDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_ComponentRadialRangeSliderDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<DCString>("targetVariableName", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_targetVariableName)),
		SDataCoreFieldDesc::Create<DCString>("currentVariableName", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_currentVariableName)),
		SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentLabelPropertiesDef>("labelProperties", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_labelProperties)),
		SDataCoreFieldDesc::Create<SBuildingBlocks_ComponentCaptionPropertiesDef>("captionProperties", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_captionProperties)),
		SDataCoreFieldDesc::Create<float>("limiterAngle", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_limiterAngle)),
		SDataCoreFieldDesc::Create<float>("startAngleOffset", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_startAngleOffset)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_ProgressMeterState::Enum>("meterState", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_meterState)),
		SDataCoreFieldDesc::Create<uint16>("incrementProportion", offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_incrementProportion)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentRadialRangeSliderDef));
}

CBuildingBlocks_CanvasSceneNode* SBuildingBlocks_ComponentRadialRangeSliderDef::CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_RadialRangeSliderComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_ComponentRadialRangeSliderDef::DebugGUI_GetTypeName() const
{
	return "Component - Radial Slider";
}

const char* SBuildingBlocks_ComponentRadialRangeSliderDef::GetTypeName() const
{
	return "BuildingBlocks_ComponentRadialRangeSlider";
}

const CStringHash SBuildingBlocks_ComponentRadialRangeSliderDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_ComponentRadialRangeSliderDef::Development_GetURLDescriptor(uint64 index) const
{
	static const size_t k_urlMembersOffsets[2] =
	{
		offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_targetVariableName),
		offsetof(SBuildingBlocks_ComponentRadialRangeSliderDef, m_currentVariableName)
	};

	if (index >= 2)
	{
		return nullptr;
	}
	const DCString* const pURLMember = reinterpret_cast<const DCString*>(reinterpret_cast<const char*>(this) + k_urlMembersOffsets[index]);
	return pURLMember->c_str();
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 19)
	{
		UpdateSliderVariables();
	}
	else
	{
		CBuildingBlocks_CanvasSceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	SetupNodes();
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::SetupNodes()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodes;
	const STag mouseAreaProxyTag = gEnv->pTagDatabase->GetTagFromGUID("84c12170-d3c2-4996-8c61-226740208b7b");
	const STag handleTag = gEnv->pTagDatabase->GetTagFromGUID("f6095a6f-8c9d-49b8-918d-c26f66456e6a");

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

	GetTaggedNodes(handleTag, nodes);
	if (!nodes.empty())
	{
		m_pHandleNode = nodes.front();
	}

	UpdateSliderVariables();
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	if (rStaticURL.GetID() == m_targetVariableURL.GetID())
	{
		m_targetValue = std::clamp(rVariable.AsNumber(), 0.0f, 1.0f);
		SetField(static_cast<EBuildingBlocksNumberField::Enum>(138), m_targetValue, static_cast<EFieldModifyReason::Enum>(1));
	}
	if (rStaticURL.GetID() == m_currentVariableURL.GetID())
	{
		const float clampedCurrentValue = std::clamp(rVariable.AsNumber(), 0.0f, 1.0f);
		SetField(static_cast<EBuildingBlocksNumberField::Enum>(139), clampedCurrentValue, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_pMouseAreaProxy == nullptr
		|| !HasBoolFlag(4u)
		|| !m_pMouseAreaProxy->HasBoolFlag(4u)
		|| !m_pMouseAreaProxy->HasBoolFlag(2u)
		|| m_targetVariableURL.GetID() == 0xFFFFFFFF)
	{
		return;
	}

	const bool clicked = (m_pHandleNode == nullptr && GetIsLeftClicked()) || (m_pHandleNode != nullptr && m_pHandleNode->GetIsLeftClicked());
	if (!clicked)
	{
		return;
	}

	if (!m_sliderActive)
	{
		ActivateSlider();
	}

	const float currentAngle = GetAngleFromCursorPos();
	if (currentAngle == m_lastAngle)
	{
		return;
	}

	const float meterRange = GetMeterRange();
	const float originAngle = meterRange * m_originValue;
	const float limitBufferAngle = (m_pHandleNode == nullptr) ? 360.0f : 22.5f;
	const uint8 currentQuadrant = GetQuadrantFromCursorPos();

	float updatedDelta = m_currentDelta + (currentAngle - m_lastAngle);
	if (currentQuadrant != m_lastQuadrant)
	{
		if (m_lastQuadrant == 3 && currentQuadrant <= 1)
		{
			updatedDelta -= 360.0f;
		}
		else if (m_lastQuadrant == 0 && (currentQuadrant == 2 || currentQuadrant == 3))
		{
			updatedDelta += 360.0f;
		}
	}
	m_currentDelta = updatedDelta;

	if (-originAngle - limitBufferAngle <= updatedDelta)
	{
		const float maxAllowedDelta = (meterRange - originAngle) + limitBufferAngle;
		m_lastAngle = currentAngle;
		m_currentDelta = std::min(updatedDelta, maxAllowedDelta);
		m_lastQuadrant = currentQuadrant;
	}

	const float activeRange = GetMeterRange();
	const float normalizedDelta = std::clamp(m_currentDelta / activeRange, -1.0f, 1.0f);
	float newTargetValue = std::clamp(normalizedDelta + m_originValue, 0.0f, 1.0f);

	const float incrementProportion = static_cast<float>(GetField(static_cast<EBuildingBlocksIntegerField::Enum>(52)));
	if (incrementProportion > FLT_EPSILON)
	{
		const float increment = 1.0f / incrementProportion;
		if (increment > FLT_EPSILON)
		{
			newTargetValue = std::clamp(std::round(newTargetValue / increment) * increment, 0.0f, 1.0f);
		}
	}

	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		if (m_targetVariableURL.GetID() != 0xFFFFFFFF)
		{
			pVariableService->RequestModifyVariable(m_targetVariableURL, userPtr, newTargetValue);
		}
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if ((m_pHandleNode == nullptr && GetIsLeftClicked()) || (m_pHandleNode != nullptr && m_pHandleNode->GetIsLeftClicked()))
	{
		ActivateSlider();
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	OnButtonDown(buttonId, cursorPos, userPtr);
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_sliderActive)
	{
		m_originValue = 0.0f;
		m_lastAngle = 0.0f;
		m_currentDelta = 0.0f;
		m_lastQuadrant = 0;
		m_sliderActive = false;
		UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(75), false);
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnPreCullChildrenNodes();
	m_pMouseAreaProxy = nullptr;
	m_pHandleNode = nullptr;
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnUncullChildrenNodes();
	if (m_pMouseAreaProxy == nullptr && m_pHandleNode == nullptr)
	{
		SetupNodes();
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, false);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_labelProperties.m_show);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_captionProperties.m_show);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_labelProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_captionProperties.m_caseModifier);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_labelProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_captionProperties.m_style);
	InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput4, m_rComponentDef->m_meterState);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, 0.0f);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, 0.0f);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_limiterAngle);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_startAngleOffset);
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput0, CLocString(m_rComponentDef->m_labelProperties.m_label));
	InitializeLocalizationParamField(EBuildingBlocksComponentParameter::ParamInput1, CLocString(m_rComponentDef->m_captionProperties.m_caption));
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::UpdateSliderVariables()
{
	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	if (pVariableService == nullptr)
	{
		return;
	}

	const uint32 prevCurrentId = m_currentVariableURL.GetID();
	const uint32 prevTargetId = m_targetVariableURL.GetID();

	if (prevTargetId != 0xFFFFFFFF)
	{
		pVariableService->RemoveVariableListener(m_targetVariableURL, this, true);
		m_targetVariableURL = CBindingsURL();
	}

	if (m_currentVariableURL.GetID() != 0xFFFFFFFF)
	{
		if (prevCurrentId != prevTargetId)
		{
			pVariableService->RemoveVariableListener(m_currentVariableURL, this, true);
		}
		m_currentVariableURL = CBindingsURL();
	}

	CBindingsDynamicURL targetDynURL;
	CBindingsDynamicURL currentDynURL;

	const CryStringT<char>& targetName = GetField(EBuildingBlocksStringField::VariableInput0);
	const CryStringT<char>& currentName = GetField(EBuildingBlocksStringField::VariableInput1);

	if (!targetName.empty())
	{
		targetDynURL = CBindingsDynamicURL(GetNamespace(), targetName.c_str());
	}

	if (currentName.empty())
	{
		if (targetDynURL.IsValid())
		{
			currentDynURL = targetDynURL;
		}
	}
	else if (currentName.compare(targetName) == 0)
	{
		currentDynURL = targetDynURL;
	}
	else
	{
		currentDynURL = CBindingsDynamicURL(GetNamespace(), currentName.c_str());
	}

	if (targetDynURL.IsValid())
	{
		m_targetVariableURL = targetDynURL.GetStaticURL();
		pVariableService->AddVariableListener(targetDynURL, this);
	}

	if (currentDynURL.IsValid() && currentDynURL.GetStaticURL().GetID() != targetDynURL.GetStaticURL().GetID())
	{
		m_currentVariableURL = currentDynURL.GetStaticURL();
		pVariableService->AddVariableListener(currentDynURL, this);
	}
}

void CBuildingBlocks_RadialRangeSliderComponentSceneNode::ActivateSlider()
{
	if (!m_sliderActive)
	{
		m_originValue = m_targetValue;
		m_lastAngle = GetAngleFromCursorPos();
		m_lastQuadrant = GetQuadrantFromCursorPos();
		m_sliderActive = true;
		UpdateBooleanField(static_cast<EBuildingBlocksBooleanField::Enum>(75), true);
	}
}

float CBuildingBlocks_RadialRangeSliderComponentSceneNode::GetAngleFromCursorPos() const
{
	if (m_pMouseAreaProxy == nullptr)
	{
		return 0.0f;
	}

	const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
	const Vec2_tpl<float> centered = (normalizedPos * 2.0f) - Vec2Constants<float>::fVec2_One;
	const float angleDeg = atan2f(centered.y, centered.x) * 180.0f / gf_PI;
	return BuildingBlocks_WrapDegrees(angleDeg);
}

float CBuildingBlocks_RadialRangeSliderComponentSceneNode::GetMeterRange() const
{
	return 360.0f - std::clamp(m_rComponentDef->m_limiterAngle, 0.0f, 359.99f);
}

uint8 CBuildingBlocks_RadialRangeSliderComponentSceneNode::GetQuadrantFromCursorPos() const
{
	if (m_pMouseAreaProxy == nullptr)
	{
		return 0;
	}

	const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
	const Vec2_tpl<float> centered = (normalizedPos * 2.0f) - Vec2Constants<float>::fVec2_One;
	if (centered.x < 0.0f)
	{
		return (centered.y >= 0.0f) ? 2 : 1;
	}
	return (centered.y >= 0.0f) ? 3 : 0;
}

#include "StdAfx.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Bindings/BindingsDebugHelpers.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>

namespace
{
	template<size_t Count, typename EnumType>
	void AddModifierToStyleDataArray(
		std::array<SBuildingBlocks_FieldStyleData, Count>& rFieldArray,
		EnumType field,
		const SBuildingBlocks_FieldModifierBaseDef* pModifier,
		uint16 priority,
		const char* assertMessage)
	{
		if (static_cast<uint32>(field) >= static_cast<uint32>(Count))
		{
			cigHandleCodeAssertStaticMessage(assertMessage);
			return;
		}

		SBuildingBlocks_FieldStyleData& rStyleData = rFieldArray[field];
		if (rStyleData.m_pModifier == nullptr || priority >= rStyleData.m_modifierPriority)
		{
			rStyleData.m_pModifier = pModifier;
			rStyleData.m_modifierPriority = priority;
		}
	}
}

CryStringT<char> SBuildingBlocks_FieldModifierRecordRefTypeBaseDef::GetValue() const
{
	return CryStringT<char>();
}

void SBuildingBlocks_FieldModifierBooleanDef::ApplyStyleModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_field == EBuildingBlocksBooleanField::Disabled)
	{
		cigHandleDataAssertStaticMessage(
			"Boolean Field Modifier",
			EDevTeam::UITech,
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:41;[BuildingBlocks] Disabled : This field should not be set through the style sheet! Use bindings operations instead.");
	}
	else if (m_field == EBuildingBlocksBooleanField::Selected)
	{
		cigHandleDataAssertStaticMessage(
			"Boolean Field Modifier",
			EDevTeam::UITech,
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:46;[BuildingBlocks] Selected : This field should not be set through the style sheet! Use bindings operations instead.");
	}
	else
	{
		rSceneNode.SetField(m_field, m_value, EFieldModifyReason::Styles);
	}
}

void SBuildingBlocks_FieldModifierBooleanDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	rSceneNode.SetField(m_field, m_value, reason);
}

void SBuildingBlocks_FieldModifierBooleanDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_field != EBuildingBlocksBooleanField::Disabled)
	{
		rSceneNode.ResetField(m_field);
	}
}

void SBuildingBlocks_FieldModifierBooleanDef::AddToBooleanFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 84>& rFieldArray, uint16 priority) const
{
	AddModifierToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:68;EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldModifierBooleanDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(Bindings_DebugGetTypeColor(1u));
	rInfo.m_data.Format("%s : %s", EBuildingBlocksBooleanField::FromEnum(m_field, "UNDEFINED"), m_value ? "true" : "false");
}

void SBuildingBlocks_FieldModifierIntegerDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	rSceneNode.SetField(m_field, m_value, reason);
}

void SBuildingBlocks_FieldModifierIntegerDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	rSceneNode.ResetField(m_field);
}

void SBuildingBlocks_FieldModifierIntegerDef::AddToIntegerFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 66>& rFieldArray, uint16 priority) const
{
	AddModifierToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:91;EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldModifierIntegerDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(Bindings_DebugGetTypeColor(2u));
	rInfo.m_data.Format("%s", EBuildingBlocksIntegerField::FromEnum(m_field, "UNDEFINED"));
}

void SBuildingBlocks_FieldModifierNumberDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	rSceneNode.SetField(m_field, m_value, reason);
}

void SBuildingBlocks_FieldModifierNumberDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	rSceneNode.ResetField(m_field);
}

void SBuildingBlocks_FieldModifierNumberDef::AddToNumberFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 147>& rFieldArray, uint16 priority) const
{
	AddModifierToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:114;EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldModifierNumberDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(Bindings_DebugGetTypeColor(4u));
	rInfo.m_data.Format("%s %f", EBuildingBlocksNumberField::FromEnum(m_field, "UNDEFINED"), static_cast<double>(m_value));
}

void SBuildingBlocks_FieldModifierStringDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	rSceneNode.SetField(m_field, CryStringT<char>(m_value.c_str()), reason);
}

void SBuildingBlocks_FieldModifierStringDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	rSceneNode.ResetField(m_field);
}

void SBuildingBlocks_FieldModifierStringDef::AddToStringFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 57>& rFieldArray, uint16 priority) const
{
	AddModifierToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:137;EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldModifierStringDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(Bindings_DebugGetTypeColor(8u));
	rInfo.m_data.Format("%s %s", EBuildingBlocksStringField::FromEnum(m_field, "UNDEFINED"), m_value.c_str());
}

void SBuildingBlocks_FieldModifierLocalizationDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	rSceneNode.SetField(m_field, CLocString(m_value), reason);
}

void SBuildingBlocks_FieldModifierLocalizationDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	rSceneNode.ResetField(m_field);
}

void SBuildingBlocks_FieldModifierLocalizationDef::AddToLocalizationFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 12>& rFieldArray, uint16 priority) const
{
	AddModifierToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:160;EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldModifierLocalizationDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(Bindings_DebugGetTypeColor(16u));
	rInfo.m_data.Format("%s %s", EBuildingBlocksLocalizationField::FromEnum(m_field, "UNDEFINED"), m_value.m_sIdentifier.c_str());
}

void SBuildingBlocks_FieldModifierColorDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	const Color_tpl<uint8> color = m_color.HasValue()
		? m_color.Get().GetColor(rSceneNode.GetEnvironment(), false)
		: Color_tpl<uint8>(255, 255, 255, 255);
	rSceneNode.SetField(m_field, color, reason);
}

void SBuildingBlocks_FieldModifierColorDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	rSceneNode.ResetField(m_field);
}

void SBuildingBlocks_FieldModifierColorDef::AddToColorFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 27>& rFieldArray, uint16 priority) const
{
	AddModifierToStyleDataArray(
		rFieldArray,
		m_field,
		this,
		priority,
		"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:183;EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
}

void SBuildingBlocks_FieldModifierColorDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	const Color_tpl<uint8> col(Bindings_DebugGetTypeColor(32u));
	rInfo.m_color = col;
	rInfo.m_data.Format("%s %u:%u:%u:%u", EBuildingBlocksColorField::FromEnum(m_field, "UNDEFINED"), col.r, col.g, col.b, col.a);
}

uint16 SBuildingBlocks_FieldModifierEnumeratedDef::GetSequentialField() const
{
	if (!m_field.HasValue())
	{
		return 380;
	}
	return BuildingBlocks_GetSequentialFieldFromType(m_field.Get().GetField());
}

void SBuildingBlocks_FieldModifierEnumeratedDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	if (m_field.HasValue())
	{
		rSceneNode.SetField(m_field.Get().GetField(), m_field.Get().GetValue(), reason);
	}
}

void SBuildingBlocks_FieldModifierEnumeratedDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_field.HasValue())
	{
		rSceneNode.ResetField(m_field.Get().GetField());
	}
}

void SBuildingBlocks_FieldModifierEnumeratedDef::AddToIntegerFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 66>& rFieldArray, uint16 priority) const
{
	if (m_field.HasValue())
	{
		AddModifierToStyleDataArray(
			rFieldArray,
			m_field.Get().GetField(),
			this,
			priority,
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:219;EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
	}
}

void SBuildingBlocks_FieldModifierEnumeratedDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(255, 255, 255, 255);
	rInfo.m_data = "(Enumerated)";
}

uint16 SBuildingBlocks_FieldModifierRecordRefDef::GetSequentialField() const
{
	if (!m_field.HasValue())
	{
		return 380;
	}
	return BuildingBlocks_GetSequentialFieldFromType(m_field.Get().GetField());
}

void SBuildingBlocks_FieldModifierRecordRefDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	if (m_field.HasValue())
	{
		rSceneNode.SetField(m_field.Get().GetField(), m_field.Get().GetValue(), reason);
	}
}

void SBuildingBlocks_FieldModifierRecordRefDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	if (m_field.HasValue())
	{
		rSceneNode.ResetField(m_field.Get().GetField());
	}
}

void SBuildingBlocks_FieldModifierRecordRefDef::AddToStringFieldStyleData(std::array<SBuildingBlocks_FieldStyleData, 57>& rFieldArray, uint16 priority) const
{
	if (m_field.HasValue())
	{
		AddModifierToStyleDataArray(
			rFieldArray,
			m_field.Get().GetField(),
			this,
			priority,
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\Defs/BuildingBlocksFieldModifiers_def.cpp:256;EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
	}
}

void SBuildingBlocks_FieldModifierRecordRefDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(255, 255, 255, 255);
	rInfo.m_data = "(Record)";
}

void SBuidlingBlocks_FieldModifierAnimationDef::ApplyModifier(CBuildingBlocks_SceneNode& rSceneNode, EFieldModifyReason::Enum reason) const
{
	rSceneNode.AddAnimation(m_value);
}

void SBuidlingBlocks_FieldModifierAnimationDef::ResetModifier(CBuildingBlocks_SceneNode& rSceneNode) const
{
	rSceneNode.ClearAnimation(m_value);
}

void SBuidlingBlocks_FieldModifierAnimationDef::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_FieldModifierInfo& rInfo) const
{
	rInfo.m_color = Color_tpl<uint8>(255, 255, 255, 255);
	rInfo.m_data = "(Animation)";
}

class BuildingBlocksFieldModifiers_def_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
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
		SBuildingBlocks_FieldModifierBaseDef::Register("BuildingBlocks_FieldModifierBase", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeBaseDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeBase", pDC, false);
		SBuildingBlocks_FieldModifierRecordRefTypeBaseDef::Register("BuildingBlocks_FieldModifierRecordRefTypeBase", pDC, false);
		SBuildingBlocks_FieldModifierBooleanDef::Register("BuildingBlocks_FieldModifierBoolean", pDC, false);
		SBuildingBlocks_FieldModifierIntegerDef::Register("BuildingBlocks_FieldModifierInteger", pDC, false);
		SBuildingBlocks_FieldModifierNumberDef::Register("BuildingBlocks_FieldModifierNumber", pDC, false);
		SBuildingBlocks_FieldModifierStringDef::Register("BuildingBlocks_FieldModifierString", pDC, false);
		SBuildingBlocks_FieldModifierLocalizationDef::Register("BuildingBlocks_FieldModifierLocalization", pDC, false);
		SBuildingBlocks_FieldModifierColorDef::Register("BuildingBlocks_FieldModifierColor", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeWidthBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeWidthBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeHeightBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeHeightBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeDepthBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeDepthBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeMinWidthBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeMinHeightBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeMaxWidthBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeMaxHeightBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeBorderTopLeftRadiusBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeBorderTopRightRadiusBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomRightRadiusBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeBorderBottomLeftRadiusBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicyDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeLayoutPolicy", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeFlexDirectionDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeFlexDirection", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeGridPackDirectionDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeGridPackDirection", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeFlexWrapDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeFlexWrap", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustificationDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeFlexAxisJustification", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustificationDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeFlexCrossAxisJustification", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignmentDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeFlexItemAlignment", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeScrollPolicyDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeScrollPolicy", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeScrollBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeScrollBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirectionDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalScrollDirection", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeUnidirectionalAutoScrollBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeScrollEasingTypeDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeScrollEasingType", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicyDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeDropTargetPolicy", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicyDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeDraggablePolicy", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyleDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeStrokeCapStyle", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyleDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeStrokeJointStyle", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignmentDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeStrokeAlignment", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeSegmentProgressBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeSegmentEasingDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeSegmentEasing", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeSvgScalingBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehaviorDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeImageScalingBehavior", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignmentDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeHorizontalAlignment", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignmentDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeVerticalAlignment", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeCaseModifierDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeCaseModifier", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeSliderModeDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeSliderMode", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeTickBoxModeDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeTickBoxMode", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethodDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeCanvasWidgetSizingMethod", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestrictionDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeDustParticleMovementRestriction", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeFillStyleDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeFillStyle", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeProgressMeterStateDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeProgressMeterState", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeContentBoxPositionDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeContentBoxPosition", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePresetDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeTextFieldWidgetStylePreset", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPresetDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeIconWidgetPreset", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignmentDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeModularKitHorizontalAlignment", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignmentDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeModularKitVerticalAlignment", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifierDef::Register("BuildingBlocks_FieldModifierEnumeratedTypeModularKitCaseModifier", pDC, false);
		SBuildingBlocks_FieldModifierEnumeratedDef::Register("BuildingBlocks_FieldModifierEnumerated", pDC, false);
		SBuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecordDef::Register("BuildingBlocks_FieldModifierRecordRefTypeCanvasReferenceRecord", pDC, false);
		SBuildingBlocks_FieldModifierRecordRefTypeFontStyleRecordDef::Register("BuildingBlocks_FieldModifierRecordRefTypeFontStyleRecord", pDC, false);
		SBuildingBlocks_FieldModifierRecordRefDef::Register("BuildingBlocks_FieldModifierRecordRef", pDC, false);
		SBuidlingBlocks_FieldModifierAnimationDef::Register("BuidlingBlocks_FieldModifierAnimation", pDC, false);
	}
};

static BuildingBlocksFieldModifiers_def_AutoRegister s__BuildingBlocksFieldModifiers_def_AutoRegister;

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreString.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <cstddef>
#include <vector>

class CBindingsURL;
class CBuildingBlocks_MinMaxRangeSliderComponentSceneNode;
class CBuildingBlocks_SceneNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SNavigableElement;

struct SBuildingBlocks_ComponentMinMaxRangeSliderDef : public SBuildingBlocks_WidgetCanvasDef
{
	DCString m_minVariableName;
	DCString m_maxVariableName;
	EBuildingBlocks_AxisDirection::Enum m_direction = EBuildingBlocks_AxisDirection::Horizontal;
	EBuildingBlocks_ProgressMeterState::Enum m_meterState = EBuildingBlocks_ProgressMeterState::Static;
	uint16 m_incrementProportion = 0;
	float m_stepSize = 0.0f;

	SBuildingBlocks_ComponentMinMaxRangeSliderDef() = default;
	virtual ~SBuildingBlocks_ComponentMinMaxRangeSliderDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentMinMaxRangeSlider";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentMinMaxRangeSlider").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual CBuildingBlocks_MinMaxRangeSliderComponentSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual const char* Development_GetURLDescriptor(uint64 index) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ComponentMinMaxRangeSliderDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("minVariableName", offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_minVariableName)),
			SDataCoreFieldDesc::Create<DCString>("maxVariableName", offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_maxVariableName)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_AxisDirection::Enum>("direction", offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_direction)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ProgressMeterState::Enum>("meterState", offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_meterState)),
			SDataCoreFieldDesc::Create<uint16>("incrementProportion", offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_incrementProportion)),
			SDataCoreFieldDesc::Create<float>("stepSize", offsetof(SBuildingBlocks_ComponentMinMaxRangeSliderDef, m_stepSize)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, "BuildingBlocks_WidgetCanvas", bDoPostLoad, sizeof(SBuildingBlocks_ComponentMinMaxRangeSliderDef));
	}
};

class CBuildingBlocks_MinMaxRangeSliderComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
	friend class _CBuildingBlocks_MinMaxRangeSliderComponentSceneNode_AutoRegister;

public:
	enum ESliderBound : uint8
	{
		eNone = 0,
		eMin = 1,
		eMax = 2
	};

	CBuildingBlocks_MinMaxRangeSliderComponentSceneNode(
		const SBuildingBlocks_ComponentMinMaxRangeSliderDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_MinMaxRangeSliderComponentSceneNode() override = default;

	virtual bool GetIsNavigable() const override
	{
		return true;
	}

	virtual bool GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) override;

protected:
	virtual void PostCreateBindingsOperations() override;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kBooleanFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kColorFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kIntegerFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kLocalizationFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kNumberFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		const SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (!rSettings.IsValid())
		{
			const SStaticFieldUpdaterSettings& rBaseSettings = CBuildingBlocks_CanvasSceneNode::s_kStringFieldUpdaterSettings[field];
			if (!rBaseSettings.IsValid())
			{
				return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
			}
			return rBaseSettings;
		}
		return rSettings;
	}

	virtual void OnCallFunction(uint8 funcId) override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;
	virtual void OnInitializeIntrinsicInputs() override;
	virtual void OnSetFocused(bool focused) override;
	virtual void OnUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual Vec2_tpl<float> CalcScreenPosition() const override;

	void SetupNodes();
	void UpdateSliderVariable(ESliderBound sliderBound);
	void SendVariableRequest(ESliderBound sliderBound, float newValue, IEntityPtr userPtr);
	float GetValueFromCursorPos() const;
	float GetHandleOffset(ESliderBound bound) const;
	void Activate(bool activate);
	ESliderBound GetNearestBound() const;

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_ComponentMinMaxRangeSliderDef* m_rComponentDef = nullptr;
	CBindingsURL m_minVariableURL;
	CBindingsURL m_maxVariableURL;
	CryStringT<char> m_localMinVariableName;
	CryStringT<char> m_localMaxVariableName;
	int64 m_localIncrementProportion = 0;
	float m_localStepSize = 0.0f;
	CBuildingBlocks_SceneNode* m_pMouseAreaProxy = nullptr;
	CBuildingBlocks_SceneNode* m_pMinHandleNode = nullptr;
	CBuildingBlocks_SceneNode* m_pMaxHandleNode = nullptr;
	float m_handleOffset = 0.0f;
	float m_currentMinValue = 0.0f;
	float m_currentMaxValue = 1.0f;
	bool m_isActivated = false;
	ESliderBound m_activeBound = eNone;
	ESliderBound m_focusedBound = eNone;
};

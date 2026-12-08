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
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <algorithm>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_ComponentLinearRangeSliderDef : public SBuildingBlocks_WidgetCanvasDef
{
	DCString m_variableName;
	EBuildingBlocks_AxisDirection::Enum m_direction = EBuildingBlocks_AxisDirection::Horizontal;
	EBuildingBlocks_ProgressMeterState::Enum m_meterState = EBuildingBlocks_ProgressMeterState::Static;
	uint16 m_incrementProportion = 0;
	float m_minValue = 0.0f;
	float m_maxValue = 1.0f;
	bool m_selectedOnHighlight = false;
	float m_stepSize = 0.0f;

	SBuildingBlocks_ComponentLinearRangeSliderDef() = default;
	virtual ~SBuildingBlocks_ComponentLinearRangeSliderDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentLinearRangeSlider";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentLinearRangeSlider").GetHash();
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

	virtual CBuildingBlocks_CanvasSceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual const char* Development_GetURLDescriptor(uint64 index) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);
};

class CBuildingBlocks_LinearRangeSliderComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
	friend class _CBuildingBlocks_LinearRangeSliderComponentSceneNode_AutoRegister;

public:
	CBuildingBlocks_LinearRangeSliderComponentSceneNode(
		const SBuildingBlocks_ComponentLinearRangeSliderDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
		, m_localIncrementProportion(static_cast<int64>(rDef.m_incrementProportion))
		, m_localMinValue(std::max(0.0f, rDef.m_minValue))
		, m_localMaxValue(std::min(1.0f, rDef.m_maxValue))
		, m_localStepSize(rDef.m_stepSize)
		, m_isActivated(false)
		, m_pMouseAreaProxy(nullptr)
		, m_pHandleNode(nullptr)
		, m_handleOffset(0.0f)
		, m_currentValue(1.0f)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("099953a2-e145-4b6c-a1f4-51d10649d272"));
		const char* pCanvasRecordGUID = nullptr;
		if (rDef.m_direction == EBuildingBlocks_AxisDirection::Vertical)
		{
			m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("29eae641-74bb-4648-a179-586ccc720211"));
			pCanvasRecordGUID = "1a494d31-c4e1-415a-af72-b15065091c98";
		}
		else
		{
			m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("9862b0b1-0bcf-4e2a-93a8-3d9dcb611102"));
			pCanvasRecordGUID = "2356b059-4460-4359-a3cf-17babce5af4d";
		}
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>(pCanvasRecordGUID), static_cast<EFieldModifyReason::Enum>(1));
		m_localVariableName = rDef.m_variableName.c_str();
	}

	virtual ~CBuildingBlocks_LinearRangeSliderComponentSceneNode() override = default;

	virtual bool GetIsNavigable() const override
	{
		return true;
	}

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

	void SetupNodes();
	void UpdateSliderVariable();
	void SendVariableRequest(float newValue, IEntityPtr userPtr);
	float GetValueFromCursorPos() const;
	float GetHandleOffset() const;
	void Activate(bool activate);

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_ComponentLinearRangeSliderDef* m_rComponentDef = nullptr;
	CBindingsURL m_variableURL;
	CryStringT<char> m_localVariableName;
	int64 m_localIncrementProportion = 0;
	float m_localMinValue = 0.0f;
	float m_localMaxValue = 1.0f;
	float m_localStepSize = 0.0f;
	bool m_isActivated = false;
	CBuildingBlocks_SceneNode* m_pMouseAreaProxy = nullptr;
	CBuildingBlocks_SceneNode* m_pHandleNode = nullptr;
	float m_handleOffset = 0.0f;
	float m_currentValue = 1.0f;
};

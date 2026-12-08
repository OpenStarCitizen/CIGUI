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

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_ComponentRadialRangeSliderDef : public SBuildingBlocks_WidgetCanvasDef
{
	DCString m_targetVariableName;
	DCString m_currentVariableName;
	SBuildingBlocks_ComponentLabelPropertiesDef m_labelProperties;
	SBuildingBlocks_ComponentCaptionPropertiesDef m_captionProperties;
	float m_limiterAngle = 0.0f;
	float m_startAngleOffset = 0.0f;
	EBuildingBlocks_ProgressMeterState::Enum m_meterState = EBuildingBlocks_ProgressMeterState::Static;
	uint16 m_incrementProportion = 0;

	SBuildingBlocks_ComponentRadialRangeSliderDef() = default;
	virtual ~SBuildingBlocks_ComponentRadialRangeSliderDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentRadialRangeSlider";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentRadialRangeSlider").GetHash();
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

class CBuildingBlocks_RadialRangeSliderComponentSceneNode : public CBuildingBlocks_CanvasSceneNode
{
	friend class _CBuildingBlocks_RadialRangeSliderComponentSceneNode_AutoRegister;

public:
	CBuildingBlocks_RadialRangeSliderComponentSceneNode(
		const SBuildingBlocks_ComponentRadialRangeSliderDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL)
		: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
		, m_rComponentDef(&rDef)
		, m_localIncrementProportion(static_cast<int64>(rDef.m_incrementProportion))
		, m_pMouseAreaProxy(nullptr)
		, m_pHandleNode(nullptr)
		, m_targetValue(1.0f)
		, m_originValue(0.0f)
		, m_lastAngle(0.0f)
		, m_currentDelta(0.0f)
		, m_lastQuadrant(0)
		, m_sliderActive(false)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("ba435d4f-f86d-473e-88e2-7002ccbc6013"));
		SetField(EBuildingBlocksStringField::CanvasReferenceRecord, CryStringT<char>("1dd09208-2916-476f-a39d-09378d9ff794"), static_cast<EFieldModifyReason::Enum>(1));
		m_localTargetVariableName = rDef.m_targetVariableName.c_str();
		m_localCurrentVariableName = rDef.m_currentVariableName.c_str();
	}

	virtual ~CBuildingBlocks_RadialRangeSliderComponentSceneNode() override = default;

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

	void SetupNodes();
	void UpdateSliderVariables();
	void ActivateSlider();
	float GetAngleFromCursorPos() const;
	float GetMeterRange() const;
	uint8 GetQuadrantFromCursorPos() const;

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	const SBuildingBlocks_ComponentRadialRangeSliderDef* m_rComponentDef = nullptr;
	CBindingsURL m_targetVariableURL;
	CBindingsURL m_currentVariableURL;
	CryStringT<char> m_localTargetVariableName;
	CryStringT<char> m_localCurrentVariableName;
	int64 m_localIncrementProportion = 0;
	CBuildingBlocks_SceneNode* m_pMouseAreaProxy = nullptr;
	CBuildingBlocks_SceneNode* m_pHandleNode = nullptr;
	float m_targetValue = 1.0f;
	float m_originValue = 0.0f;
	float m_lastAngle = 0.0f;
	float m_currentDelta = 0.0f;
	uint8 m_lastQuadrant = 0;
	bool m_sliderActive = false;
};

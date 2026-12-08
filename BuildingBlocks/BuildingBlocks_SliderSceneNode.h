#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreStructPtr.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryInput/IHardwareMouse.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>
#include <vector>

struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetSliderDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_variableName;
	float m_minimum = 0.0f;
	float m_maximum = 1.0f;
	EBuildingBlocks_SliderMode::Enum m_sliderMode = EBuildingBlocks_SliderMode::HorizontalBar;
	int m_markerIncrementProportion = 0;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_graphicDef;

	virtual ~SBuildingBlocks_WidgetSliderDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetSlider";
	}

	static const CStringHash TypeNameHash();
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}
	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual EBuildingBlocks_WidgetType GetWidgetType() const override { return eWT_Slider; }
	virtual void ClearCloneTarget() override;
	virtual bool IsCloner() const override { return true; }
	virtual void GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const override;
	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_SliderSceneNode : public CBuildingBlocks_SceneNode
{
public:
	CBuildingBlocks_SliderSceneNode(
		const SBuildingBlocks_WidgetSliderDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	~CBuildingBlocks_SliderSceneNode() override = default;

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

protected:
	bool CanBeHeld() const override { return true; }
	void OnCallFunction(uint8 funcId) override;
	void OnPostInitialize() override;
	void OnPostUpdate() override;
	void OnCursorMove(const Vec3& rPos, IEntityPtr userPtr) override;
	void OnButtonDown(int buttonId, const Vec3& rPos, IEntityPtr userPtr) override;
	void OnClearNamespace() override;
	void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	void OnPreCullChildrenNodes() override;
	void OnUncullChildrenNodes() override;
	ECursor OnGetHeldCursor() const override;
	ECursor OnGetHoverCursor() const override;

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

private:
	friend class _CBuildingBlocks_SliderSceneNode_AutoRegister;

	void SetupNode();
	void RecalculateGraphicPosOrSize();
	bool IsMarkerMode() const;
	bool IsVerticalMode() const;
	void RequestSliderValueChange(float newValue, IEntityPtr userPtr) const;

	int64 m_localSliderMode;
	const SBuildingBlocks_WidgetSliderDef* m_rSliderDef;
	CBuildingBlocks_SceneNode* m_pGraphicSceneNode;
	CBindingsURL m_variableURL;
	float m_variableRange;
	float m_currentLeftGrabOffset;
	float m_currentRightGrabOffset;
	float m_variableValue;
	bool m_bCursorOverMarker;
};

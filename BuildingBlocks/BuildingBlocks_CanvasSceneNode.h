#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseEnvironment.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/CryGUID.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Color.h>
#include <CryString/CryFixedString.h>
#include <CryString/CryString.h>
#include <ICIGUI/IDebugGUI_BuildingBlocksSceneNode.h>
#include <array>
#include <memory>
#include <unordered_map>
#include <vector>

class CBuildingBlocks_VariableService;
class IBindingsVariable;
class IBindingsVariableService;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIBindingsConsumer;
struct SBuildingBlocks_Animation;
struct SBuildingBlocks_BrandStylesDef;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_DefaultStylesDef;
struct SBuildingBlocks_StyleDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_StyleEntryElement;
struct SBuildingBlocks_TimingFunctionBaseDef;
struct SBuildingBlocks_WidgetBaseDef;

struct SBuildingBlocksCanvasClonerEnvironment : public SBuildingBlocks_BaseEnvironment
{
	SBuildingBlocksCanvasClonerEnvironment(
		const SBuildingBlocks_WidgetBaseDef& rDef,
		IBuildingBlocksCanvasEnvironment& rParentEnvironment,
		const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& pCanvasRef,
		const DataCoreRecordRef<SBuildingBlocks_StyleDef>& pStylesheetOverrideRef,
		const CBindingsURL& rOriginURL,
		const CBindingsURL& rNamespaceURL);
	virtual ~SBuildingBlocksCanvasClonerEnvironment() override = default;

	void Reset(
		const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& pCanvasRef,
		const CBindingsURL& rNamespaceURL,
		const CBindingsURL& rOriginURL);

	virtual IBindingsVariableService* GetVariableService() const override;
	virtual const SBuildingBlocks_CanvasDef& GetCanvasDef() const override;
	virtual const SBuildingBlocks_StyleDef* GetStyleDef() const override;
	virtual const CryGUID GetStyleDefGUID() const override;
	virtual IBuildingBlocksCanvasEnvironment* GetParentEnvironment() const override;
	virtual const std::vector<SBuildingBlocks_StyleEntryElement>& GetStyleEntryElements() const override;
	virtual const DataCoreArray<SBuildingBlocks_StyleEntryDef>& GetEmbeddedStyles() const override;
	virtual const SBuildingBlocks_DefaultStylesDef& GetDefaultStyles() const override;
	virtual const DataCoreArray<SBuildingBlocks_BrandStylesDef>& GetBrandStyles() const override;
	virtual IBindingsVariableService* ObtainVariableService() override;
	virtual void ProcessVariableTokens(CryStackStringT<char, 512>& bindingVariableName) const override;

	std::vector<SBuildingBlocks_StyleEntryElement> m_styleEntryElements;
	IBuildingBlocksCanvasEnvironment* m_pProxyEnvironment = nullptr;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_pClonedCanvasDef;
	const DataCoreRecordRef<SBuildingBlocks_StyleDef> m_pStylesheetOverrideDef;
	const CBindingsURL m_rOriginURL;
	const CBindingsURL m_rNamespaceURL;
	std::unique_ptr<CBuildingBlocks_VariableService> m_pVariableService;
};

class CBuildingBlocks_CanvasSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

	static std::unordered_map<EBuildingBlocksBooleanField::Enum, EBuildingBlocksComponentParameter::Enum> s_kBooleanFieldParamMapping;
	static std::unordered_map<EBuildingBlocksIntegerField::Enum, EBuildingBlocksComponentParameter::Enum> s_kIntegerFieldParamMapping;
	static std::unordered_map<EBuildingBlocksNumberField::Enum, EBuildingBlocksComponentParameter::Enum> s_kNumberFieldParamMapping;
	static std::unordered_map<EBuildingBlocksStringField::Enum, EBuildingBlocksComponentParameter::Enum> s_kStringFieldParamMapping;
	static std::unordered_map<EBuildingBlocksLocalizationField::Enum, EBuildingBlocksComponentParameter::Enum> s_kLocalizationFieldParamMapping;
	static std::unordered_map<EBuildingBlocksColorField::Enum, EBuildingBlocksComponentParameter::Enum> s_kColorFieldParamMapping;

	static std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksBooleanField::Enum> s_kBooleanFieldParamMappingInverse;
	static std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksIntegerField::Enum> s_kIntegerFieldParamMappingInverse;
	static std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksNumberField::Enum> s_kNumberFieldParamMappingInverse;
	static std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksStringField::Enum> s_kStringFieldParamMappingInverse;
	static std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksLocalizationField::Enum> s_kLocalizationFieldParamMappingInverse;
	static std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksColorField::Enum> s_kColorFieldParamMappingInverse;

	CBuildingBlocks_CanvasSceneNode(
		const SBuildingBlocks_WidgetCanvasDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CanvasSceneNode() override;

	static void StaticInitialize();

	virtual void ClearProxyEnvironment() override;
	virtual void SetProxyEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment) override;
	virtual void AddNumberTransition(
		EBuildingBlocksNumberField::Enum field,
		float duration,
		float delay,
		bool timescaleIndependent,
		const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction) override;
	virtual void AddColorTransition(
		EBuildingBlocksColorField::Enum field,
		float duration,
		float delay,
		bool timescaleIndependent,
		const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction) override;
	virtual void InitializeNumberTransition(EBuildingBlocksNumberField::Enum field) override;
	virtual void InitializeColorTransition(EBuildingBlocksColorField::Enum field) override;
	virtual void ClearTransitions() override;
	virtual void AddAnimation(const SBuildingBlocks_Animation& rAnimation) override;
	virtual void ClearAnimation(const SBuildingBlocks_Animation& rAnimation) override;
	virtual void PostCreateBindingsOperations() override;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		SStaticFieldUpdaterSettings& rSettings = s_kBooleanFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		SStaticFieldUpdaterSettings& rSettings = s_kIntegerFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		SStaticFieldUpdaterSettings& rSettings = s_kNumberFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		SStaticFieldUpdaterSettings& rSettings = s_kStringFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		SStaticFieldUpdaterSettings& rSettings = s_kLocalizationFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		SStaticFieldUpdaterSettings& rSettings = s_kColorFieldUpdaterSettings[field];
		if (rSettings.IsValid())
		{
			return rSettings;
		}
		return CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual void DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_SceneNodeInfo& rResult) const override;

	virtual void OnUncullChildrenNodes() override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void UpdateBooleanField(EBuildingBlocksBooleanField::Enum field, bool value) override;
	virtual void UpdateIntegerField(EBuildingBlocksIntegerField::Enum field, int64 value) override;
	virtual void UpdateNumberField(EBuildingBlocksNumberField::Enum field, float value) override;
	virtual void UpdateStringField(EBuildingBlocksStringField::Enum field, const CryStringT<char>& rValue) override;
	virtual void UpdateLocalizationField(EBuildingBlocksLocalizationField::Enum field, const CLocString& rValue) override;
	virtual void UpdateColorField(EBuildingBlocksColorField::Enum field, const ColorB& rValue) override;

	void InitializeBooleanParamField(EBuildingBlocksComponentParameter::Enum parameter, bool value);
	void InitializeIntegerParamField(EBuildingBlocksComponentParameter::Enum parameter, int64 value);
	void InitializeNumberParamField(EBuildingBlocksComponentParameter::Enum parameter, float value);
	void InitializeStringParamField(EBuildingBlocksComponentParameter::Enum parameter, const CryStringT<char>& value);
	void InitializeLocalizationParamField(EBuildingBlocksComponentParameter::Enum parameter, const CLocString& value);
	void InitializeColorParamField(EBuildingBlocksComponentParameter::Enum parameter, const ColorB& value);

	EBuildingBlocks_CanvasWidgetSizingMethod::Enum GetSizingMethodAsEnum() const;
	SBuildingBlocksCanvasClonerEnvironment* GetClonerEnvironment() const;
	void ReserveVariableTokenCount(size_t count);
	void SetVariableToken(const char* token, const char* value);
	void UpdateSizingMethod();

protected:
	virtual void OnCallFunction(uint8 functionID) override;
	virtual void OnPostInitialize() override;
	virtual void OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase) override;
	virtual void OnPostUpdate() override;
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	virtual void OnKilled() override;
	virtual void OnRevived() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual uint16 GetInitialClearedProcessPreparePhaseFlags() const override;
	virtual IBuildingBlocksRenderer* CreateRenderer() override;
	virtual uint8 GetSupportedRenderers() const override;
	virtual void OnInitializeIntrinsicInputs() {}
	virtual void OnSetupVariableTokens() {}

	void SetContentScale();
	void InstantiateCanvas();
	void InstantiateCanvasImpl();
	void AddClonerObserver();
	void RemoveClonerObserver();
	void DetachDefChildNodes();

protected:
	const SBuildingBlocks_WidgetCanvasDef* m_rCanvasDef = nullptr;
	CBuildingBlocks_SceneNode* m_pRootNode = nullptr;
	std::vector<CBuildingBlocks_SceneNode*> m_defChildNodes;
	CryStringT<char> m_previousCanvasRefGUID;
	std::array<bool, 9> m_localBooleanParamInputs;
	std::array<int64, 9> m_localIntegerParamInputs;
	std::array<float, 9> m_localNumberParamInputs;
	std::array<CryStringT<char>, 9> m_localStringParamInputs;
	std::array<CLocString, 9> m_localLocalizationParamInputs;
	std::array<ColorB, 9> m_localColorParamInputs;
	CryStringT<char> m_localCanvasRecordGUID;
	CryStringT<char> m_localStylesheetOverrideRecordGUID;
	CryStringT<char> m_localURLPrefix;
	CryStringT<char> m_localURLOptional;
	int64 m_localSizingMethod = 0;
	bool m_localInstantiated = false;
	uint16 m_activeBooleanParamInputs = 0;
	uint16 m_activeIntegerParamInputs = 0;
	uint16 m_activeNumberParamInputs = 0;
	uint16 m_activeStringParamInputs = 0;
	uint16 m_activeLocalizationParamInputs = 0;
	uint16 m_activeColorParamInputs = 0;
	uint16 m_updatedBooleanParamInputs = 0;
	uint16 m_updatedIntegerParamInputs = 0;
	uint16 m_updatedNumberParamInputs = 0;
	uint16 m_updatedStringParamInputs = 0;
	uint16 m_updatedLocalizationParamInputs = 0;
	uint16 m_updatedColorParamInputs = 0;
	CBindingsURL m_urlOptional;
	CBindingsURL m_urlPrefixStatic;
	CBindingsURL m_urlOrigin;
	SBuildingBlocksCanvasClonerEnvironment* m_pClonerEnvironment = nullptr;
	bool m_restrictParamUpdates = false;
	bool m_doInstantiate = false;
	bool m_optionalValid = true;
};

IEntityComponentUIBindingsConsumer* Bindings_GetConsumerOrigin(
	const CBindingsURL& rOriginURL,
	IEntityComponentUIBindingsConsumer* const pHostConsumer);

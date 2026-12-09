#pragma once

#include "Bindings/BindingsVariantVariable.h"
#include "BindingsServiceVariable.h"
#include "BuildingBlocks/BuildingBlocks_BaseEnvironment.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsListener.h>
#include <Bindings/IBindingsNode.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryAction/IActionMapManager.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/CryTag.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>
#include <memory>
#include <unordered_map>
#include <vector>

class CBindingsDynamicURL;
class CBuildingBlocks_ListSceneNode;
struct IBindingsVariable;
struct SInputEvent;

struct SBuildingBlocks_IndexVariableService : public IBindingsVariableService
{
public:
	SBuildingBlocks_IndexVariableService(
		IBindingsVariableService* pParentService,
		const CBindingsURL& rNamespace);
	virtual ~SBuildingBlocks_IndexVariableService() override;

	virtual IBindingsNode* FindListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) const override;
	virtual IBindingsNode* GetOrCreateListenerNode(const CBindingsDynamicURL& rDynamicURL, bool isTimestamp) override;
	virtual IBindingsNode* GetOrCreateListenerNode(const CBindingsURL& rVariableURL, bool isTimestamp) override;
	virtual void AddVariableListener(const CBindingsDynamicURL& rVariableURL, IBindingsListener* pListener) override;
	virtual void AddVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener) override;
	virtual void RemoveVariableListener(const CBindingsURL& rVariableURL, IBindingsListener* pListener, bool shouldClear) override;
	virtual void RegisterVariableListener(IBindingsNode& rVariableNode, const CBindingsURL& rVariableURL, IBindingsListener* pListener) override;
	virtual void PublishVariable(const CBindingsURL& rVariableURL) override;
	virtual void AddPulledVariable(const CBindingsURL& rVariableURL) override;
	virtual void RemovePulledVariable(const CBindingsURL& rVariableURL) override;
	virtual const IBindingsVariable* FindVariable(const CBindingsURL& rVariableURL) const override;
	virtual const IBindingsVariable* FindVariable(unsigned int variableID) const override;
	virtual const IBindingsVariable* FindServiceVariable(const CBindingsURL& rVariableURL) const override;
	virtual const IBindingsVariable* FindServiceVariable(unsigned int variableID) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rModifierURL, IEntityPtr userPtr, const CryStringT<char>& newVariable) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rModifierURL, IEntityPtr userPtr, float newVariable) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rModifierURL, IEntityPtr userPtr, int64 newVariable, bool isAbsolute) const override;
	virtual bool RequestModifyVariable(const CBindingsURL& rModifierURL, IEntityPtr userPtr, bool newVariable) const override;
	virtual const CBindingsURL& Resolve(const CBindingsURL& rDynamicID) const override;
	virtual bool CallTrigger(const CBindingsURL& rVariableURL, IEntityPtr userPtr, const char* pParam, int __formal) const override;
	virtual void DebugGUI_ForEachServiceVariable(const CigFunction<void(const IBindingsVariable*)>& cb, bool includeAncestors, bool includeUnobserved) const override;

	void ResizeIndexedItemMap(uint16 newCount);
	void ClearIndexedItemMap();
	void SetNamespace(const CBindingsURL& rNamespace);

private:
	std::unordered_map<CBindingsURL, IBindingsNode*> m_variableObservers;
	IBindingsVariableService* const m_pParentVariableService;
	std::unordered_map<CBindingsURL, SBindingsVariantVariable> m_indexVariables;
	CBindingsURL m_namespace;
};

struct SBuildingBlocksIndexEnvironment : public SBuildingBlocks_BaseEnvironment
{
public:
	SBuildingBlocksIndexEnvironment(
		IBuildingBlocksCanvasEnvironment& rParentEnv,
		const CBindingsURL& rNamespace,
		int layer = -1);
	virtual ~SBuildingBlocksIndexEnvironment() override;

	virtual IBindingsVariableService* GetVariableService() const override
	{
		return m_pIndexVariableService;
	}

	virtual IBindingsVariableService* ObtainVariableService() override
	{
		return m_pIndexVariableService;
	}

	SBuildingBlocks_IndexVariableService* GetIndexVariableService() const
	{
		return m_pIndexVariableService;
	}

private:
	SBuildingBlocks_IndexVariableService* m_pIndexVariableService = nullptr;
};

struct SBuildingBlocks_WidgetListDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_arrayVariable;
	DCString m_selectedVariable;
	DCString m_hoverVariable;
	DCString m_gamepadNavVariable;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_target;
	EBuildingBlocks_ListNavigationType::Enum m_listNavigationType = static_cast<EBuildingBlocks_ListNavigationType::Enum>(0);
	EBuildingBlocks_ActivationButtonAction::Enum m_selectionActivationEvent = static_cast<EBuildingBlocks_ActivationButtonAction::Enum>(0);
	bool m_useVirtualization = false;
	uint16 m_preCacheAmount = 0;
	bool m_selectOnHighlight = false;

	virtual ~SBuildingBlocks_WidgetListDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetList";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_List;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - List";
	}

	virtual void ClearCloneTarget() override;
	virtual void GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const override;
	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_ListSceneNode
	: public CBuildingBlocks_SceneNode
	, public IActionListener
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_ListSceneNode(
		const SBuildingBlocks_WidgetListDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_ListSceneNode() override;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field];
	}

	virtual bool GetIsNavigable() const override;
	virtual bool GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) override;
	virtual size_t GetVirtualChildCount() const override;

	void SetSelectedIndex(uint16 index, IEntityPtr userPtr = IEntityPtr());
	void SetHoveredIndex(uint16 index, IEntityPtr userPtr = IEntityPtr());
	CBuildingBlocks_SceneNode* FindElement(uint16 index) const;

protected:
	virtual uint16 GetInitialElementIndex(uint16 elementIndex) const override;
	virtual void OnPrepareUpdatePreStyle() override;
	virtual void OnPreUpdate() override;
	virtual void OnPostUpdate() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;
	virtual void OnSetFocused(bool bFocused) override;
	virtual void OnUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual void OnAnalogChange(const SInputEvent& rKeyEvent, IEntityPtr userPtr) override;
	virtual void OnMouseWheel(float wheelDelta, IEntityPtr userPtr) override;
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	virtual void OnClearNamespace() override;
	virtual void OnRevived() override;
	virtual void OnKilled() override;

	virtual void OnAction(EGameActions::Enum actionId, int activationMode, float value) override;

private:
	void Populate();
	void StartPopulate();
	void EndPopulate();
	void PopulateWithVirtualizationImpl(const IBindingsVariable& variable);
	void PopulateWithoutVirtualizationImpl(const IBindingsVariable& variable);
	void ClearElementNodes();
	void UpdateArrayVariable();
	void UpdateSelectedVariable();
	void UpdateHoverVariable();
	void UpdateGamepadNavVariable();
	CBindingsURL GetValidatedElementVariable(IBindingsVariableService& rVariableService, const CryStringT<char>& rUrlStr) const;

	CryStringT<char> m_localArrayVariable;
	CryStringT<char> m_localSelectedVariable;
	CryStringT<char> m_localHoverVariable;
	CryStringT<char> m_localGamepadNavVariable;
	std::unique_ptr<SBuildingBlocksIndexEnvironment> m_pElementsEnvironment;
	const SBuildingBlocks_WidgetListDef* m_rListDef = nullptr;
	std::vector<CBuildingBlocks_SceneNode*> m_elementNodes;
	CBindingsURL m_arrayURL;
	CBindingsURL m_selectedIndexURL;
	CBindingsURL m_hoverIndexURL;
	CBindingsURL m_gamepadNavURL;
	CBindingsURL m_cachedDynamicURL;
	CBuildingBlocks_SceneNode* m_selectedNode = nullptr;
	bool m_isPopulating = false;
	int64 m_gamepadNavIndex = -1;
	uint64 m_virtualIndex = 0;
	uint64 m_realChildCount = 0;
	uint16 m_hoverIndex = static_cast<uint16>(-1);
	uint16 m_selectedIndex = static_cast<uint16>(-1);
	uint32 m_populateJobId = 0;
	float m_analogLeftXAxis = 0.0f;
	float m_analogLeftYAxis = 0.0f;
};

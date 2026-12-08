#pragma once

#include "BindingsServiceVariable.h"
#include <Bindings/BindingsArray.h>
#include <Bindings/BindingsLinearContainer.h>
#include <Bindings/BindingsStruct.h>
#include <Bindings/BindingsURL.h>
#include <Bindings/BindingsVariable.h>
#include <Bindings/IBindingsRegistry.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Containers/PhmapAdapter.h>
#include <CryCore/Multithreading/CigRWLock.h>
#include <CryEntitySystem/IEntity.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryString/CryString.h>
#include <eastl/allocator.h>
#include <memory>
#include <unordered_map>
#include <vector>

class CBindingsDynamicURL;
class CBuildingBlocks_EditBoxSceneNode;
struct IBindingsListener;
struct IBindingsNode;
struct IBindingsTrigger;
struct IBindingsVariable;
struct IComponent;
struct IEntityComponentUIBindingsConsumer;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_ContextMenuPolicyDef;

struct SContextMenuItemSetup : public CBindingsStruct
{
	explicit SContextMenuItemSetup(const CLocString& label)
		: CBindingsStruct()
		, m_menuitemlabel(label)
		, m_isDisabled(false)
		, m_triggerID(static_cast<int64>(0))
	{
	}

	virtual ~SContextMenuItemSetup() override = default;

	virtual const SBindingsStructDef* GetStructureDef() const override;
	virtual const char* GetTypeName() const override;

	CBindingsVariableLocalization m_menuitemlabel;
	CBindingsVariableBool m_isDisabled;
	CBindingsVariableInt m_triggerID;
};

class CBuildingBlocks_VariableService : public IBindingsVariableService
{
public:
	class CRegistry final : public IBindingsRegistry
	{
	public:
		CRegistry()
			: m_lock()
		{
		}

		virtual ~CRegistry() override = default;

		virtual void RegisterObjectRelative(
			IBindingsAddressedObject& rBindingsObject,
			const CBindingsURL& rVariableURL,
			const TComponentPtr<const IComponent>& targetPtr,
			unsigned short index) override {}

		virtual void UnregisterObject(IBindingsAddressedObject& rBindingsObject) override {}
		virtual void SetDirty(unsigned int variableID) override {}
		virtual void CheckAccess(const CBindingsURL& rURL) const override {}
		virtual bool InsertVariable(IBindingsVariable& rBindingsVariable, const CBindingsURL& rVariableURL) override;
		virtual void RemoveVariable(IBindingsVariable& rBindingsVariable) override;
		virtual bool InsertTrigger(IBindingsTrigger& rBindingsTrigger, const CBindingsURL& rTriggerURL) override { return false; }
		virtual void RemoveTrigger(IBindingsTrigger& rBindingsTrigger) override {}

		std::unordered_map<unsigned int, IBindingsVariable*> m_variables;
		CIGRWLock m_lock;
	};

	CBuildingBlocks_VariableService(
		IEntityComponentUIBindingsConsumer* const pRootConsumer,
		const SBuildingBlocks_CanvasDef* rCanvasDef,
		IBindingsVariableService* const pParentService,
		const CBindingsURL& rNamespace);
	virtual ~CBuildingBlocks_VariableService() override;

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

	void ChangeNamespace(const CBindingsURL& rNamespace);
	void AddServiceVariable(const CBindingsURL& rVariableURL, const SBindingsServiceVariable& rVariable);
	bool ChangeServiceVariable(const CBindingsURL& rVariableURL, const SBindingsServiceVariable& rNewVariable);
	bool RemoveServiceVariable(const CBindingsURL& rVariableURL);
	void CreateOrModifyVariable(const CBindingsURL& rVariableURL, const CLocString& rValue);
	void SetContextMenuTriggers(const SBuildingBlocks_ContextMenuPolicyDef& rPolicyDef, const CBindingsURL& rNamespaceURL);
	void ClearContextMenuTriggers();
	void SetCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox);
	const CBuildingBlocks_EditBoxSceneNode* GetCurrentSelectedEditBox() const;
	void ClearCurrentFocusedEditBox(CBuildingBlocks_EditBoxSceneNode* pEditBox);

private:
	IBindingsNode* FindServiceListenerNode(const IBindingsVariable* pVariable) const;
	IBindingsNode* GetOrCreateServiceListenerNode(const IBindingsVariable* pVariable);

	const SBuildingBlocks_CanvasDef* m_rCanvasDef;
	IEntityComponentUIBindingsConsumer* const m_pRootConsumer;
	IBindingsVariableService* const m_pParentService;
	std::shared_ptr<CRegistry> m_registryPtr;
	cig::phmap_adapter::node_hash_map<unsigned int, SBindingsServiceVariable, cig::hash<unsigned int>, cig::equal_to<unsigned int>, eastl::allocator> m_serviceVariables;
	std::vector<CBindingsLinearContainer> m_serviceArrays;
	std::unordered_map<CBindingsURL, IBindingsNode*> m_variableObservers;
	std::unordered_map<CBindingsURL, CBindingsURL> m_triggerIntercepts;
	CBindingsArray<SContextMenuItemSetup> m_contextMenuItemData;
	CBuildingBlocks_EditBoxSceneNode* m_pCurrentlyFocusedEditBox = nullptr;
	CBindingsURL m_contextMenuURL;
};

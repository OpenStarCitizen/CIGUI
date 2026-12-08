#pragma once

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/Containers/CigBitSet.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/DataCore/DataCoreStructPtr.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CryInput/IInput.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>
#include <CrySystem/ISystem.h>
#include <vector>

class CBuildingBlocks_TextFlashRenderer;
class IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_CanvasDef;
struct SInputEvent;

struct SBuildingBlocks_WidgetEditBoxDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_variableName;
	uint16 m_charLimit = 0;
	bool m_isSingleLine = true;
	bool m_allowSpaces = true;
	bool m_confirmDeselects = true;
	bool m_hiddenText = false;
	CLocIdentifier m_helperString;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_textBoxDef;
	bool m_bindingsAuthoritative = false;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_selectionBackgroundColor;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_blockCursorColor;
	DCString m_confirmTrigger;
	DataCoreRecordRef<SDCTag> m_activeSoundTag;
	DataCoreRecordRef<SDCTag> m_inactiveSoundTag;
	DataCoreRecordRef<SDCTag> m_keyEnterSoundTag;
	DataCoreRecordRef<SDCTag> m_keyEnterFailSoundTag;
	DataCoreRecordRef<SDCTag> m_keyDeleteSoundTag;

	virtual ~SBuildingBlocks_WidgetEditBoxDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetEditBox";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(TypeName());
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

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

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Edit Box";
	}

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_EditBox;
	}

	virtual void Development_DoValidation(const SBuildingBlocks_CanvasDef& rCanvasDef) const override;
	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_EditBoxSceneNode
	: public CBuildingBlocks_SceneNode
	, public IVirtualKeyboardEvents
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static uint32 s_editBoxCutTrigger;
	static uint32 s_editBoxCopyTrigger;
	static uint32 s_editBoxPasteTrigger;
	static uint32 s_editBoxConfirmTrigger;
	static uint32 s_editBoxClearTrigger;

	static void StaticInitialize();

	CBuildingBlocks_EditBoxSceneNode(
		const SBuildingBlocks_WidgetEditBoxDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_EditBoxSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const CBindingsURL& GetReferenceURL() const override;
	virtual void OnPostInitialize() override;
	virtual void OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase) override;
	virtual void OnPostUpdate() override;
	virtual void OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnKeyDown(const SInputEvent& keyEvent, IEntityPtr userPtr) override;
	virtual void OnKeyHeld(const SInputEvent& keyEvent, IEntityPtr userPtr) override;
	virtual void OnClearNamespace() override;
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	virtual void OnSetFocused(bool isFocused) override;
	virtual void OnRendererDeactivated() override;
	virtual void OnKilled() override;
	virtual void OnRevived() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;
	virtual void OnUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual ECursor OnGetHoverCursor() const override;

	virtual void KeyboardFinished(const wchar_t* pInString) override;
	virtual void KeyboardCancelled() override;

private:
	void SetupNodes();
	void CheckSpacesAndCharLimit();
	void TriggerConfirm();
	void TriggerCut();
	void TriggerCopy();
	void TriggerPaste();
	void ChangeVariable(bool recordUndo);
	void Activate(bool active);
	void SetCaretPosition(unsigned int pos);
	CBuildingBlocks_TextFlashRenderer* GetTextBoxRenderer() const;
	void ApplyTextBoxSelection();

	const SBuildingBlocks_WidgetEditBoxDef* m_rEditBoxDef = nullptr;
	CBuildingBlocks_SceneNode* m_pTextBoxNode = nullptr;
	std::vector<CryStringT<char>> m_undoBuffer;
	size_t m_undoPosition = 0;
	bool m_localIsSingleLine = true;
	bool m_localAllowSpaces = true;
	bool m_localBindingsAuthoritative = false;
	bool m_localHiddenText = false;
	int64 m_localCharLimit = 0;
	CryStringT<char> m_localVariableName;
	CryStringT<char> m_localConfirmTrigger;
	CLocString m_localHelperString;
	bool m_localConfirmDeselects = true;
	CBindingsURL m_oldVariableURL;
	CBindingsURL m_variableURL;
	CryStringT<char> m_variableValue;
	bool m_hasSetupTextRenderer = false;
	bool m_inOverwriteMode = false;
	bool m_needsSetCaretToEnd = false;
	CCigBitSet<110> m_keyDownSet;
	unsigned int m_caretIndex = 0;
	int64 m_doubleClickTime = 0;
	int64 m_tripleClickWaitTime = 2000000;
	int m_selectionStart = -1;
	int m_selectionEnd = -1;
	int m_cachedSelectedCharIdx = -1;
	bool m_performedDoubleClick = false;
	bool m_performedTripleClick = false;
	bool m_isDragSelecting = false;
	bool m_isVirtualKeyboardOpened = false;
	bool m_isActivated = false;
};

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_EditBoxSceneNode.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_TextFlashRenderer.h"
#include "CIGUICVars.h"
#include "InputFocusManager.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryAction/IActionMapManager.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/DataCoreTags.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryRenderer/IRenderer.h>
#include <CryString/CryFixedString.h>
#include <CryString/StringUtils.h>
#include <CrySystem/ITagDatabase.h>
#include <ICIGUI/IBuildingBlocksAudioService.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IInputEventObject.h>
#include <algorithm>
#include <cstddef>
#include <cstring>

SStaticFieldUpdaterSettings CBuildingBlocks_EditBoxSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_EditBoxSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_EditBoxSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_EditBoxSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_EditBoxSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_EditBoxSceneNode::s_kStringFieldUpdaterSettings[57];

uint32 CBuildingBlocks_EditBoxSceneNode::s_editBoxCutTrigger = 0;
uint32 CBuildingBlocks_EditBoxSceneNode::s_editBoxCopyTrigger = 0;
uint32 CBuildingBlocks_EditBoxSceneNode::s_editBoxPasteTrigger = 0;
uint32 CBuildingBlocks_EditBoxSceneNode::s_editBoxConfirmTrigger = 0;
uint32 CBuildingBlocks_EditBoxSceneNode::s_editBoxClearTrigger = 0;

class _CBuildingBlocks_EditBoxSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_EditBoxSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_WidgetEditBoxDef::Register(
			SBuildingBlocks_WidgetEditBoxDef::TypeName(),
			pDC,
			false);
	}
};

static _CBuildingBlocks_EditBoxSceneNode_AutoRegister s___CBuildingBlocks_EditBoxSceneNode_AutoRegister;

void SBuildingBlocks_WidgetEditBoxDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetEditBoxDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_variableName)),
		SDataCoreFieldDesc::Create<uint16>("characterLimit", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_charLimit)),
		SDataCoreFieldDesc::Create<bool>("isSingleLine", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_isSingleLine)),
		SDataCoreFieldDesc::Create<bool>("allowSpaces", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_allowSpaces)),
		SDataCoreFieldDesc::Create<bool>("confirmDeselects", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_confirmDeselects)),
		SDataCoreFieldDesc::Create<bool>("hiddenText", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_hiddenText)),
		SDataCoreFieldDesc::Create<CLocIdentifier>("helperString", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_helperString)),
		SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("textBox", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_textBoxDef)),
		SDataCoreFieldDesc::Create<bool>("bindingsAuthoritative", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_bindingsAuthoritative)),
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("selectionBackgroundColor", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_selectionBackgroundColor)),
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("blockCursorColor", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_blockCursorColor)),
		SDataCoreFieldDesc::Create<DCString>("confirmTrigger", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_confirmTrigger)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("activeSoundTag", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_activeSoundTag)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("inactiveSoundTag", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_inactiveSoundTag)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("keyEnterSoundTag", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_keyEnterSoundTag)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("keyEnterFailSoundTag", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_keyEnterFailSoundTag)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("keyDeleteSoundTag", offsetof(SBuildingBlocks_WidgetEditBoxDef, m_keyDeleteSoundTag)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		17u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetEditBoxDef));
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetEditBoxDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_EditBoxSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetEditBoxDef::Development_GetURLDescriptor(size_t index) const
{
	if (index == 0)
	{
		return m_variableName.c_str();
	}
	return nullptr;
}

void SBuildingBlocks_WidgetEditBoxDef::Development_DoValidation(const SBuildingBlocks_CanvasDef& rCanvasDef) const
{
	const SBuildingBlocks_WidgetBaseDef* const pTextBoxDef = m_textBoxDef.get();
	if (pTextBoxDef == nullptr || pTextBoxDef->IsAncestorOf(this))
	{
		return;
	}

	for (size_t i = 0; i < rCanvasDef.m_libraryNodes.size(); ++i)
	{
		if (rCanvasDef.m_libraryNodes[i].get() == pTextBoxDef)
		{
			return;
		}
	}

	const char* const canvasName = gEnv->pDataCore->GetNameFromRecordStruct_Development(&rCanvasDef);
	cigHandleDataAssertDynamicMessageImpl(
		canvasName,
		DataAssertSeverity::UITech,
		"bValidTextNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_EditBoxSceneNode.cpp:102;[BuildingBlocks] EditBox [%s] has TextNode which is neither a child nor a library node, please fix",
		m_name.c_str());
}

void CBuildingBlocks_EditBoxSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EditBoxSingleLine] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localIsSingleLine), 0, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EditBoxAllowSpaces] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localAllowSpaces), 0, 0x80000uLL, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EditBoxBindingsAuthoritative] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localBindingsAuthoritative), 0, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EditBoxConfirmDeselect] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localConfirmDeselects), 0, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EditBoxHiddenText] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localHiddenText), 0, 0, 0, 0, 0, 0);

	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::EditBoxCharLimit] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localCharLimit), 0, 0x100000uLL, 0, 0, 0, 0);

	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EditBoxVariablePath] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localVariableName), 0, 0x200000uLL, 0, 0, 0, 0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EditBoxConfirmTrigger] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localConfirmTrigger), 0, 0x800000uLL, 0, 0, 0, 0);

	s_kLocalizationFieldUpdaterSettings[EBuildingBlocksLocalizationField::EditBoxHelperString] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_EditBoxSceneNode, m_localHelperString), 0, 0x400000uLL, 0, 0, 0, 0);

	s_editBoxCutTrigger = CBindingsURL("editboxCut").GetVariableID();
	s_editBoxCopyTrigger = CBindingsURL("editboxCopy").GetVariableID();
	s_editBoxPasteTrigger = CBindingsURL("editboxPaste").GetVariableID();
	s_editBoxConfirmTrigger = CBindingsURL("editboxConfirm").GetVariableID();
	s_editBoxClearTrigger = CBindingsURL("editboxClear").GetVariableID();
}

CBuildingBlocks_EditBoxSceneNode::CBuildingBlocks_EditBoxSceneNode(
	const SBuildingBlocks_WidgetEditBoxDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rEditBoxDef(&rDef)
	, m_pTextBoxNode(nullptr)
	, m_undoBuffer()
	, m_undoPosition(0)
	, m_localIsSingleLine(rDef.m_isSingleLine)
	, m_localAllowSpaces(rDef.m_allowSpaces)
	, m_localBindingsAuthoritative(rDef.m_bindingsAuthoritative)
	, m_localHiddenText(rDef.m_hiddenText)
	, m_localCharLimit(rDef.m_charLimit)
	, m_localVariableName(rDef.m_variableName.c_str())
	, m_localConfirmTrigger(rDef.m_confirmTrigger.c_str())
	, m_localHelperString(rDef.m_helperString)
	, m_localConfirmDeselects(rDef.m_confirmDeselects)
	, m_oldVariableURL()
	, m_variableURL()
	, m_variableValue()
	, m_hasSetupTextRenderer(false)
	, m_inOverwriteMode(false)
	, m_needsSetCaretToEnd(false)
	, m_keyDownSet()
	, m_caretIndex(0)
	, m_doubleClickTime(0)
	, m_tripleClickWaitTime(2000000)
	, m_selectionStart(-1)
	, m_selectionEnd(-1)
	, m_cachedSelectedCharIdx(-1)
	, m_performedDoubleClick(false)
	, m_performedTripleClick(false)
	, m_isDragSelecting(false)
	, m_isVirtualKeyboardOpened(false)
	, m_isActivated(false)
{
	ObtainInputEventObject();

	m_processPrepareFlags |= 1u;
	if ((m_updatePhaseEnabledFlags & 1u) == 0)
	{
		m_updatePhaseEnabledFlags |= 1u;
		m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnPreCullChildrenNodes()
{
	m_pTextBoxNode = nullptr;
}

void CBuildingBlocks_EditBoxSceneNode::OnRendererDeactivated()
{
	Activate(false);
}

void CBuildingBlocks_EditBoxSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (actionId == EGameActions::ui_select)
	{
		if ((m_boolFlags & 0x200u) != 0 && !m_isActivated)
		{
			Activate(true);
		}
	}
	else if (actionId == EGameActions::ui_back)
	{
		if ((m_boolFlags & 0x200u) != 0 && m_isActivated)
		{
			Activate(false);
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnUncullChildrenNodes()
{
	if (m_pTextBoxNode != nullptr)
	{
		return;
	}

	SetupNodes();
	if (m_pTextBoxNode == nullptr)
	{
		return;
	}

	if (m_variableValue.empty())
	{
		const CLocString& helperStr = GetField(EBuildingBlocksLocalizationField::EditBoxHelperString);
		if (helperStr.empty())
		{
			m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, helperStr);
			m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
		}
	}
	else
	{
		CLocString tempLocString;
		tempLocString.CreateFormatted(L"%S", m_variableValue.c_str());
		m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, tempLocString);
		m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnPostInitialize()
{
	m_boolFlags |= 0x800000u;
	SetupNodes();
}

void CBuildingBlocks_EditBoxSceneNode::SetupNodes()
{
	const SBuildingBlocks_WidgetBaseDef* const pTextBoxDef = m_rEditBoxDef->m_textBoxDef.get();
	if (pTextBoxDef == nullptr)
	{
		return;
	}

	m_pTextBoxNode = GetChildSceneNodeFromDef(*pTextBoxDef);
	if (m_pTextBoxNode == nullptr)
	{
		m_pTextBoxNode = m_pEnvironment->CreateNode(*pTextBoxDef, this, m_namespaceURL, IBuildingBlocksCanvasEnvironment::Enabled);
		if (m_pTextBoxNode == nullptr)
		{
			return;
		}
	}

	m_pTextBoxNode->UpdateNumberField(EBuildingBlocksNumberField::PosX, 0.0f);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0xF4u, static_cast<EFieldModifyReason::Enum>(1));
	m_pTextBoxNode->UpdateNumberField(EBuildingBlocksNumberField::PosY, 0.0f);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0xF5u, static_cast<EFieldModifyReason::Enum>(1));
	m_pTextBoxNode->UpdateNumberField(EBuildingBlocksNumberField::SizeX, 1.0f);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0xFFu, static_cast<EFieldModifyReason::Enum>(1));
	m_pTextBoxNode->UpdateNumberField(EBuildingBlocksNumberField::SizeY, 1.0f);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x100u, static_cast<EFieldModifyReason::Enum>(1));
	m_pTextBoxNode->UpdateIntegerField(EBuildingBlocksIntegerField::WidthBehavior, 1);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x8Cu, static_cast<EFieldModifyReason::Enum>(1));
	m_pTextBoxNode->UpdateIntegerField(EBuildingBlocksIntegerField::HeightBehavior, 1);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x6Du, static_cast<EFieldModifyReason::Enum>(1));

	if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
	{
		pTextFlashRenderer->m_bAllowCustomFormatting = false;

		ColorB selectionBkgColor(255u, 255u, 255u, 63u);
		if (m_rEditBoxDef->m_selectionBackgroundColor.IsSet())
		{
			selectionBkgColor = m_rEditBoxDef->m_selectionBackgroundColor.Get().ResolveColor(m_pEnvironment);
		}
		pTextFlashRenderer->SetSelectionBkgColor(selectionBkgColor);

		ColorB blockCursorColor(255u, 255u, 255u, 63u);
		if (m_rEditBoxDef->m_blockCursorColor.IsSet())
		{
			blockCursorColor = m_rEditBoxDef->m_blockCursorColor.Get().ResolveColor(m_pEnvironment);
		}
		pTextFlashRenderer->SetWideCursorColor(blockCursorColor);
		m_hasSetupTextRenderer = true;
	}

	m_needsSetCaretToEnd = true;
}

void CBuildingBlocks_EditBoxSceneNode::OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase)
{
	if (CInputEventObjectBuildingBlocksSceneNode* const pInputEventObject = ObtainInputEventObject())
	{
		if ((m_boolFlags & 0x200u) != 0)
		{
			if (!pInputEventObject->HasParent())
			{
				IInputEventObject* const pRootInput = g_pCIGUI->GetInputFocusManager()->GetRootInputEventObject();
				pInputEventObject->SetParent(pRootInput);
			}
		}
		else if (pInputEventObject->HasParent())
		{
			pInputEventObject->SetParent(nullptr);
		}
	}

	if ((m_dirtyFlags & 0x200000uLL) != 0)
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			if (m_oldVariableURL.GetVariableID() != static_cast<uint32>(-1))
			{
				pVarService->RemoveVariableListener(m_oldVariableURL, this, true);
			}
			m_variableURL.Reset();
			m_oldVariableURL.Reset();

			const CryStringT<char>& varPath = GetField(EBuildingBlocksStringField::EditBoxVariablePath);
			if (varPath.empty())
			{
				m_variableURL.Reset();
				m_oldVariableURL.Reset();
			}
			else
			{
				AddAsListener(varPath, m_variableURL, pVarService);
				m_oldVariableURL = m_variableURL;
			}
		}
	}

	if ((m_dirtyFlags & 0x180000uLL) != 0)
	{
		CheckSpacesAndCharLimit();
	}

	if (m_pTextBoxNode != nullptr
		&& (m_dirtyFlags & 0x400000uLL) != 0
		&& (m_boolFlags & 0x200u) == 0
		&& m_variableValue.empty())
	{
		const CLocString& helperStr = GetField(EBuildingBlocksLocalizationField::EditBoxHelperString);
		if (!helperStr.empty())
		{
			m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, helperStr);
			m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
		}
	}

	if (m_dirtyFlags != 0)
	{
		m_dirtyFlags &= ~0x780000uLL;
		if (m_dirtyFlags == 0 && (m_updatePhaseEnabledFlags & 2u) != 0)
		{
			m_pEnvironment->UnregisterForProcess(ESceneNodeProcessPhaseId::Update, this);
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::CheckSpacesAndCharLimit()
{
	bool modified = false;
	const size_t charLimit = static_cast<size_t>(GetField(EBuildingBlocksIntegerField::EditBoxCharLimit));
	if (charLimit != 0 && m_variableValue.length() > charLimit)
	{
		m_variableValue.resize(charLimit);
		modified = true;
	}

	if (GetField(EBuildingBlocksBooleanField::EditBoxAllowSpaces))
	{
		if (!modified)
		{
			return;
		}
	}
	else
	{
		char* writePtr = m_variableValue.m_str;
		char* const endPtr = writePtr + m_variableValue.length();
		while (writePtr != endPtr)
		{
			if (*writePtr == ' ' || *writePtr == '\t')
			{
				break;
			}
			++writePtr;
		}
		if (writePtr != endPtr)
		{
			for (char* readPtr = writePtr + 1; readPtr != endPtr; ++readPtr)
			{
				const char ch = *readPtr;
				if (ch != ' ' && ch != '\t')
				{
					*writePtr++ = ch;
				}
			}
		}
		if (writePtr != endPtr)
		{
			m_variableValue.erase(static_cast<size_t>(writePtr - m_variableValue.m_str));
		}
	}

	CLocString tempLocString;
	if (GetField(EBuildingBlocksBooleanField::EditBoxHiddenText))
	{
		CryStackStringT<char, 512> hiddenText;
		hiddenText.append(m_variableValue.length(), '*');
		tempLocString.CreateFormatted(L"%S", hiddenText.c_str());
	}
	else
	{
		tempLocString.CreateFormatted(L"%S", m_variableValue.c_str());
	}

	if (m_pTextBoxNode != nullptr && !GetField(EBuildingBlocksBooleanField::EditBoxBindingsAuthoritative))
	{
		m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, tempLocString);
		m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			pTextFlashRenderer->SetTextContent(tempLocString);
		}
	}

	if (m_variableURL.GetVariableID() != static_cast<uint32>(-1))
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			IBuildingBlocksCanvasEnvironment* const pEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
			pVarService->RequestModifyVariable(m_variableURL, pEnv->GetHostPtr(), m_variableValue);
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.GetVariableID() != m_variableURL.GetVariableID())
	{
		return;
	}

	m_variableValue = rVariable.AsString();
	if (m_undoBuffer.empty())
	{
		m_undoBuffer.push_back(m_variableValue);
	}

	if (m_pTextBoxNode == nullptr)
	{
		return;
	}

	CLocString tempLocString;
	if (GetField(EBuildingBlocksBooleanField::EditBoxHiddenText))
	{
		CryStackStringT<char, 512> hiddenText;
		hiddenText.append(m_variableValue.length(), '*');
		tempLocString.CreateFormatted(L"%S", hiddenText.c_str());
	}
	else
	{
		tempLocString.CreateFormatted(L"%S", m_variableValue.c_str());
	}

	if ((m_boolFlags & 0x200u) == 0 && m_variableValue.empty())
	{
		const CLocString& helperStr = GetField(EBuildingBlocksLocalizationField::EditBoxHelperString);
		if (!helperStr.empty())
		{
			tempLocString = helperStr;
		}
	}

	m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, tempLocString);
	m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));

	if (m_needsSetCaretToEnd)
	{
		m_needsSetCaretToEnd = false;
		SetCaretPosition(static_cast<unsigned int>(m_variableValue.length()));
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnClearNamespace()
{
	if (m_variableURL.GetVariableID() == static_cast<uint32>(-1))
	{
		return;
	}

	IBuildingBlocksCanvasEnvironment* const pEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
	if (IBindingsVariableService* const pVarService = pEnv->GetVariableService())
	{
		if (m_oldVariableURL.GetVariableID() != static_cast<uint32>(-1))
		{
			pVarService->RemoveVariableListener(m_oldVariableURL, this, true);
		}
		if (m_variableURL.GetVariableID() != static_cast<uint32>(-1))
		{
			pVarService->RemoveVariableListener(m_variableURL, this, true);
		}
		m_variableURL.Reset();
		m_oldVariableURL.Reset();
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	if ((m_boolFlags & 2u) != 0)
	{
		if ((m_updatePhaseEnabledFlags & 2u) == 0)
		{
			m_updatePhaseEnabledFlags |= 2u;
			m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Update, this);
		}
		if ((m_updatePhaseEnabledFlags & 1u) == 0)
		{
			m_updatePhaseEnabledFlags |= 1u;
			m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
		}
	}
	m_dirtyFlags |= 0x200000uLL;
}

ECursor CBuildingBlocks_EditBoxSceneNode::OnGetHoverCursor() const
{
	return static_cast<ECursor>(121);
}

void CBuildingBlocks_EditBoxSceneNode::KeyboardCancelled()
{
	m_isVirtualKeyboardOpened = false;
}

void CBuildingBlocks_EditBoxSceneNode::KeyboardFinished(const wchar_t* pInString)
{
	CryStringUtils::WStrToUTF8(pInString, m_variableValue);
	ChangeVariable(false);
	m_isVirtualKeyboardOpened = false;
}

void CBuildingBlocks_EditBoxSceneNode::OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (IBuildingBlocksVirtualKeyboardEnvironment* const pVirtualKeyboard = m_pEnvironment->GetVirtualKeyboardEnvironment())
	{
		const size_t utf8Len = std::strlen(m_variableValue.c_str());
		CryStackStringT<wchar_t, 128> wideBuf;
		wideBuf.resize(utf8Len, L' ');

		size_t outIdx = 0;
		size_t inIdx = 0;
		while (inIdx < utf8Len)
		{
			const uint8 c0 = static_cast<uint8>(m_variableValue[inIdx]);
			wchar_t wc = 0;
			size_t step = 1;
			if (c0 >= 0x80u)
			{
				const uint8 c1 = static_cast<uint8>(m_variableValue[inIdx + 1]) & 0x3Fu;
				if ((c0 & 0xE0u) == 0xC0u)
				{
					step = 2;
					wc = static_cast<wchar_t>(((c0 & 0x1Fu) << 6) | c1);
				}
				else
				{
					step = 3;
					const uint8 c2 = static_cast<uint8>(m_variableValue[inIdx + 2]) & 0x3Fu;
					wc = static_cast<wchar_t>((((c0 << 6) | c1) << 6) | c2);
				}
			}
			else
			{
				wc = static_cast<wchar_t>(c0);
			}
			inIdx += step;
			wideBuf[outIdx++] = wc;
		}

		const size_t validLen = std::min(outIdx, wideBuf.c_str() != nullptr ? std::wcslen(wideBuf.c_str()) : 0);
		const CryStackStringT<wchar_t, 512> initialInput(wideBuf.c_str(), validLen);
		const int maxChars = static_cast<int>(GetField(EBuildingBlocksIntegerField::EditBoxCharLimit));
		if (pVirtualKeyboard->DisplayVirtualKeyboard(0u, nullptr, initialInput.c_str(), maxChars, this))
		{
			m_isVirtualKeyboardOpened = true;
			return;
		}
	}

	if ((m_boolFlags & 0x200u) != 0 && (m_boolFlags & 1u) != 0 && buttonId == 0)
	{
		m_selectionStart = 0;
		int selectionEnd = 0;
		if (m_performedDoubleClick && (Bindings_GetServerTime() - m_doubleClickTime <= m_tripleClickWaitTime))
		{
			m_performedTripleClick = true;
			selectionEnd = 0x7FFFFFFF;
		}
		else
		{
			m_isDragSelecting = true;
		}
		m_selectionEnd = selectionEnd;
		ApplyTextBoxSelection();
		m_performedDoubleClick = false;

		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			if (IFlashVariableObject* const pTextField = pTextFlashRenderer->m_textFieldObjPtr.get())
			{
				const Vec3& rCachedTranslation = m_pTextBoxNode->GetTranslation(ESceneNodeCoordinateSpace::Local);
				const int charIdx = pTextField->GetCharacterIndexAtPoint(cursorPos.x - rCachedTranslation.x, cursorPos.y - rCachedTranslation.y);
				if (charIdx >= 0)
				{
					SetCaretPosition(static_cast<unsigned int>(charIdx));
				}
			}
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_isVirtualKeyboardOpened)
	{
		return;
	}

	if (m_performedDoubleClick || m_performedTripleClick)
	{
		m_performedTripleClick = false;
	}

	if ((m_boolFlags & 0x200u) != 0)
	{
		IBuildingBlocksContextMenuEnvironment* const pContextMenu = m_pEnvironment->GetContextMenuEnvironment();
		if (pContextMenu == nullptr || !pContextMenu->IsContextMenuOpen())
		{
			if (static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) != 0xFFFFu || (m_boolFlags & 1u) != 0)
			{
				m_isDragSelecting = false;
			}
			else
			{
				SetFocused(false);
			}
		}
	}
	else if ((m_boolFlags & 1u) != 0 && buttonId == 0 && (m_buttonDown & 1) != 0)
	{
		if (static_cast<uint16>(GetField(EBuildingBlocksIntegerField::FocusIndex)) == 0xFFFFu)
		{
			SetFocused(true);
		}
		else
		{
			m_pEnvironment->SetFocus(this);
		}
		Activate(true);

		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			int caretIndex = 0;
			if (IFlashVariableObject* const pTextField = pTextFlashRenderer->m_textFieldObjPtr.get())
			{
				SFlashVarValue val(0);
				if (pTextField->GetMember("caretIndex", val))
				{
					caretIndex = val.GetInt();
				}
			}
			m_caretIndex = static_cast<unsigned int>(caretIndex);
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (!m_isDragSelecting)
	{
		return;
	}

	if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
	{
		if (IFlashVariableObject* const pTextField = pTextFlashRenderer->m_textFieldObjPtr.get())
		{
			const Vec3& rCachedTranslation = m_pTextBoxNode->GetTranslation(ESceneNodeCoordinateSpace::Local);
			const int charIdx = pTextField->GetCharacterIndexAtPoint(cursorPos.x - rCachedTranslation.x, cursorPos.y - rCachedTranslation.y);
			if (charIdx >= 0)
			{
				if (static_cast<unsigned int>(charIdx) == m_caretIndex)
				{
					m_selectionStart = charIdx;
					m_selectionEnd = charIdx;
				}
				else if (static_cast<unsigned int>(charIdx) >= m_caretIndex)
				{
					m_selectionStart = static_cast<int>(m_caretIndex);
					m_selectionEnd = charIdx;
				}
				else
				{
					m_selectionStart = charIdx;
					m_selectionEnd = static_cast<int>(m_caretIndex);
				}
				ApplyTextBoxSelection();
			}
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if ((m_boolFlags & 0x201u) != 0x201u || buttonId != 0)
	{
		return;
	}

	m_performedDoubleClick = true;
	m_doubleClickTime = Bindings_GetServerTime();

	if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
	{
		if (IFlashVariableObject* const pTextField = pTextFlashRenderer->m_textFieldObjPtr.get())
		{
			const Vec3& rCachedTranslation = m_pTextBoxNode->GetTranslation(ESceneNodeCoordinateSpace::Local);
			const int charIdx = pTextField->GetCharacterIndexAtPoint(cursorPos.x - rCachedTranslation.x, cursorPos.y - rCachedTranslation.y);
			if (charIdx >= 0)
			{
				const CryStringT<char> leftSubStr = m_variableValue.Left(charIdx);
				m_selectionStart = static_cast<int>(leftSubStr.find_last_of(' ')) + 1;
				int firstSpace = static_cast<int>(m_variableValue.find_first_of(' ', static_cast<size_t>(charIdx)));
				if (firstSpace < 0)
				{
					firstSpace = static_cast<int>(m_variableValue.length());
				}
				m_selectionEnd = firstSpace;

				if (m_selectionStart != m_selectionEnd)
				{
					ApplyTextBoxSelection();
				}
				SetCaretPosition(static_cast<unsigned int>(charIdx));
			}
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnKeyDown(const SInputEvent& keyEvent, IEntityPtr userPtr)
{
	if ((m_boolFlags & 0x200u) == 0 || keyEvent.deviceIndex != 0)
	{
		return;
	}

	const bool isCtrlHeld = (keyEvent.modifiers & eMM_LCtrl) != 0 || (keyEvent.modifiers & eMM_RCtrl) != 0;
	const bool isShiftHeld = (keyEvent.modifiers & eMM_LShift) != 0 || (keyEvent.modifiers & eMM_RShift) != 0;

	m_keyDownSet.Reset(keyEvent.keyId);

	bool changedText = false;
	bool recordUndo = false;
	bool playedDeleteOrEnter = false;
	bool playEnterSound = false;
	int nextCaret = static_cast<int>(m_caretIndex);

	switch (keyEvent.keyId)
	{
	case eKI_Escape:
		Activate(false);
		break;

	case eKI_Backspace:
		if (isCtrlHeld)
		{
			const int lastSpace = static_cast<int>(m_variableValue.substr(0, m_caretIndex).find_last_of(' '));
			const int deleteStart = (lastSpace >= 0)
				? (static_cast<int>(m_variableValue.substr(0, static_cast<size_t>(lastSpace)).find_last_not_of(' ')) + 1)
				: 0;
			const unsigned int deleteCount = m_caretIndex - static_cast<unsigned int>(deleteStart);
			m_variableValue.erase(static_cast<size_t>(deleteStart), deleteCount);
			nextCaret -= static_cast<int>(deleteCount);
			changedText = true;
			recordUndo = true;
		}
		else
		{
			--nextCaret;
			const int deletePos = nextCaret;
			if (m_selectionEnd > 0 && m_selectionStart < m_selectionEnd && m_selectionStart != -1)
			{
				m_variableValue.erase(static_cast<size_t>(m_selectionStart), static_cast<size_t>(m_selectionEnd - m_selectionStart));
				changedText = true;
			}
			else if (deletePos >= 0)
			{
				m_variableValue.erase(static_cast<size_t>(deletePos), 1);
				changedText = true;
			}
			if (nextCaret < 0)
			{
				nextCaret = 0;
			}
			playedDeleteOrEnter = true;
		}
		break;

	case eKI_Tab:
		break;

	case eKI_Enter:
	case eKI_NP_Enter:
		if (GetField(EBuildingBlocksBooleanField::EditBoxSingleLine))
		{
			if (keyEvent.state == eIS_Pressed)
			{
				TriggerConfirm();
			}
		}
		else
		{
			playEnterSound = true;
		}
		break;

	case eKI_LCtrl:
	case eKI_LShift:
	case eKI_RShift:
	case eKI_RCtrl:
		return;

	case eKI_Home:
		if (isShiftHeld)
		{
			m_selectionStart = 0;
			m_selectionEnd = static_cast<int>(m_caretIndex);
			ApplyTextBoxSelection();
			break;
		}
		nextCaret = 0;
		break;

	case eKI_Left:
		if (static_cast<int>(m_caretIndex) <= 0)
		{
			if (isShiftHeld)
			{
				return;
			}
			break;
		}
		if (isCtrlHeld)
		{
			if (isShiftHeld && m_selectionEnd == m_selectionStart)
			{
				m_selectionEnd = static_cast<int>(m_caretIndex);
			}
			const int lastSpace = static_cast<int>(m_variableValue.substr(0, m_caretIndex).find_last_of(' '));
			if (lastSpace >= 0)
			{
				nextCaret = static_cast<int>(m_variableValue.substr(0, static_cast<size_t>(lastSpace)).find_last_not_of(' ')) + 1;
			}
			else
			{
				nextCaret = 0;
			}
			if (isShiftHeld)
			{
				m_selectionStart = nextCaret;
				ApplyTextBoxSelection();
				break;
			}
			break;
		}
		if (!isShiftHeld)
		{
			nextCaret = static_cast<int>(m_caretIndex) - 1;
			break;
		}
		if (m_selectionEnd == m_selectionStart)
		{
			m_selectionEnd = static_cast<int>(m_caretIndex);
			m_selectionStart = static_cast<int>(m_caretIndex) - 1;
			nextCaret = static_cast<int>(m_caretIndex) - 1;
		}
		else if (static_cast<unsigned int>(m_selectionStart) == m_caretIndex)
		{
			nextCaret = static_cast<int>(m_caretIndex) - 1;
			m_selectionStart = static_cast<int>(m_caretIndex) - 1;
		}
		else
		{
			if (static_cast<unsigned int>(m_selectionEnd) == m_caretIndex)
			{
				--m_selectionEnd;
			}
			nextCaret = static_cast<int>(m_caretIndex) - 1;
		}
		ApplyTextBoxSelection();
		break;

	case eKI_Right:
		if (m_caretIndex >= m_variableValue.length())
		{
			if (isShiftHeld)
			{
				return;
			}
			break;
		}
		if (isCtrlHeld)
		{
			if (isShiftHeld && m_selectionEnd == m_selectionStart)
			{
				m_selectionStart = nextCaret;
			}
			const int firstNonSpace = static_cast<int>(m_variableValue.find_first_not_of(' ', m_caretIndex));
			nextCaret = static_cast<int>(m_variableValue.find_first_of(' ', static_cast<size_t>(firstNonSpace)));
			if (nextCaret < 0)
			{
				nextCaret = static_cast<int>(m_variableValue.length());
			}
			if (isShiftHeld)
			{
				m_selectionEnd = nextCaret;
				ApplyTextBoxSelection();
				break;
			}
			break;
		}
		if (!isShiftHeld)
		{
			++nextCaret;
			break;
		}
		if (m_selectionEnd == m_selectionStart)
		{
			m_selectionStart = nextCaret;
			m_selectionEnd = nextCaret + 1;
			++nextCaret;
		}
		else if (m_selectionStart == nextCaret)
		{
			++nextCaret;
			++m_selectionStart;
		}
		else
		{
			if (m_selectionEnd == nextCaret)
			{
				++m_selectionEnd;
			}
			++nextCaret;
		}
		ApplyTextBoxSelection();
		break;

	case eKI_End:
		if (isShiftHeld)
		{
			m_selectionStart = static_cast<int>(m_caretIndex);
			m_selectionEnd = static_cast<int>(m_variableValue.length());
			ApplyTextBoxSelection();
			break;
		}
		nextCaret = static_cast<int>(m_variableValue.length());
		break;

	case eKI_Insert:
		m_inOverwriteMode = !m_inOverwriteMode;
		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			if (IFlashVariableObject* const pTextField = pTextFlashRenderer->m_textFieldObjPtr.get())
			{
				pTextField->SetWideCursor(m_inOverwriteMode);
			}
		}
		break;

	case eKI_Delete:
		if (isCtrlHeld)
		{
			const int firstNonSpace = static_cast<int>(m_variableValue.find_first_not_of(' ', m_caretIndex));
			int firstSpace = static_cast<int>(m_variableValue.find_first_of(' ', static_cast<size_t>(firstNonSpace)));
			if (firstSpace < 0)
			{
				firstSpace = static_cast<int>(m_variableValue.length());
			}
			m_variableValue.erase(static_cast<size_t>(nextCaret), static_cast<size_t>(firstSpace - nextCaret));
			changedText = true;
			playedDeleteOrEnter = true;
		}
		else
		{
			if (m_selectionEnd > 0 && m_selectionStart < m_selectionEnd && m_selectionStart != -1)
			{
				m_variableValue.erase(static_cast<size_t>(m_selectionStart), static_cast<size_t>(m_selectionEnd - m_selectionStart));
				changedText = true;
			}
			else if (nextCaret >= 0)
			{
				m_variableValue.erase(static_cast<size_t>(nextCaret), 1);
				changedText = true;
			}
			playedDeleteOrEnter = true;
		}
		break;

	default:
		playEnterSound = true;
		break;
	}

	if (playEnterSound)
	{
		const char asciiChar = static_cast<char>(gEnv->pInput->GetInputCharAscii(keyEvent));
		if (isCtrlHeld)
		{
			switch (asciiChar)
			{
			case 'a':
				m_selectionStart = 0;
				m_selectionEnd = 0x7FFFFFFF;
				ApplyTextBoxSelection();
				return;
			case 'c':
				TriggerCopy();
				break;
			case 'v':
				TriggerPaste();
				break;
			case 'x':
				TriggerCut();
				break;
			case 'y':
				if (m_undoPosition < m_undoBuffer.size() - 1)
				{
					++m_undoPosition;
					m_variableValue = m_undoBuffer[m_undoPosition];
					ChangeVariable(false);
				}
				break;
			case 'z':
				if (m_undoPosition > 0)
				{
					--m_undoPosition;
					m_variableValue = m_undoBuffer[m_undoPosition];
					ChangeVariable(false);
				}
				break;
			default:
				break;
			}
		}
		else
		{
			const int currentLength = static_cast<int>(m_variableValue.length());
			const int charLimit = m_rEditBoxDef->m_charLimit;
			const bool withinLimit = charLimit == 0 || currentLength < charLimit || (m_inOverwriteMode && nextCaret < currentLength);
			const bool validChar = (asciiChar == ' ') ? GetField(EBuildingBlocksBooleanField::EditBoxAllowSpaces) : (asciiChar != '\0');

			if (withinLimit && validChar)
			{
				if (m_selectionEnd > 0 && m_selectionStart < m_selectionEnd && m_selectionStart != -1)
				{
					const CryStringT<char> left = m_variableValue.Left(m_selectionStart);
					const CryStringT<char> right = m_variableValue.substr(static_cast<size_t>(m_selectionEnd));
					CryStringT<char> replaced = left;
					replaced.append(1u, asciiChar);
					replaced.append(right);
					m_variableValue = replaced;
				}
				else if (m_inOverwriteMode && nextCaret < currentLength)
				{
					m_variableValue[static_cast<size_t>(nextCaret)] = asciiChar;
				}
				else
				{
					m_variableValue.insert(static_cast<size_t>(nextCaret), asciiChar);
				}
				changedText = true;
				++nextCaret;
			}

			if (IBuildingBlocksAudioService* const pAudioService = m_pEnvironment->GetAudioService())
			{
				const DataCoreRecordRef<SDCTag>& soundRef = changedText
					? m_rEditBoxDef->m_keyEnterSoundTag
					: m_rEditBoxDef->m_keyEnterFailSoundTag;
				if (const SDCTag* const pSoundTag = soundRef.Get())
				{
					if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
					{
						const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pSoundTag->m_tag);
						CryWarning(
							VALIDATOR_MODULE_UI,
							VALIDATOR_LOG,
							changedText
								? "[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - KeyEnterSound [%s]"
								: "[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - KeyEnterFailSound [%s]",
							gEnv->pRenderer->GetFrameID(),
							userPtr->GetName(),
							m_rDef->m_name.c_str(),
							tagName.c_str());
					}
					pAudioService->TriggerEvent(pSoundTag->m_tag);
				}
			}
			recordUndo = changedText;
		}
	}
	else if (playedDeleteOrEnter)
	{
		if (IBuildingBlocksAudioService* const pAudioService = m_pEnvironment->GetAudioService())
		{
			if (const SDCTag* const pDeleteSoundTag = m_rEditBoxDef->m_keyDeleteSoundTag.Get())
			{
				if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
				{
					const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pDeleteSoundTag->m_tag);
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_LOG,
						"[BuildingBlocks] Frame [%u] - User [%s] - Node: [%s] - DeleteSound [%s]",
						gEnv->pRenderer->GetFrameID(),
						userPtr->GetName(),
						m_rDef->m_name.c_str(),
						tagName.c_str());
				}
				pAudioService->TriggerEvent(pDeleteSoundTag->m_tag);
			}
		}
		recordUndo = changedText;
	}

	if (recordUndo)
	{
		ChangeVariable(true);
	}

	if (m_selectionStart < m_selectionEnd && m_selectionStart >= 0 && keyEvent.keyId != eKI_Left && keyEvent.keyId != eKI_Right && keyEvent.keyId != eKI_Home && keyEvent.keyId != eKI_End)
	{
		m_selectionStart = static_cast<int>(m_caretIndex);
		m_selectionEnd = static_cast<int>(m_caretIndex);
		ApplyTextBoxSelection();
	}

	if (static_cast<unsigned int>(nextCaret) != m_caretIndex)
	{
		if (nextCaret < 0)
		{
			nextCaret = 0;
		}
		const int maxLen = static_cast<int>(m_variableValue.length());
		if (nextCaret > maxLen)
		{
			nextCaret = maxLen;
		}
		SetCaretPosition(static_cast<unsigned int>(nextCaret));
	}
}

void CBuildingBlocks_EditBoxSceneNode::TriggerConfirm()
{
	const CryStringT<char>& confirmTrigger = GetField(EBuildingBlocksStringField::EditBoxConfirmTrigger);
	if (!confirmTrigger.empty())
	{
		const CBindingsURL trigger = Bindings_CreateRelativePathURL(m_namespaceURL, confirmTrigger.c_str());
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->CallTrigger(trigger, m_pEnvironment->GetUserPtr(), "", 0);
		}
	}

	if (m_isActivated && GetField(EBuildingBlocksBooleanField::EditBoxConfirmDeselect))
	{
		Activate(false);
		m_pEnvironment->IncrementFocus(false);
	}
}

void CBuildingBlocks_EditBoxSceneNode::ChangeVariable(bool recordUndo)
{
	if (!GetField(EBuildingBlocksBooleanField::EditBoxBindingsAuthoritative) && m_pTextBoxNode != nullptr)
	{
		CLocString tempLocString;
		if (GetField(EBuildingBlocksBooleanField::EditBoxHiddenText))
		{
			CryStackStringT<char, 512> hiddenText;
			hiddenText.append(m_variableValue.length(), '*');
			tempLocString.CreateFormatted(L"%S", hiddenText.c_str());
		}
		else
		{
			tempLocString.CreateFormatted(L"%S", m_variableValue.c_str());
		}

		m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, tempLocString);
		m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));

		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			pTextFlashRenderer->SetTextContent(tempLocString);
		}
	}

	if (m_variableURL.GetVariableID() != static_cast<uint32>(-1))
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RequestModifyVariable(m_variableURL, gEnv->pGame->GetClientActor(), m_variableValue);
		}
	}

	if (recordUndo)
	{
		++m_undoPosition;
		m_undoBuffer.resize(m_undoPosition + 1);
		m_undoBuffer[m_undoPosition] = m_variableValue;
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnKeyHeld(const SInputEvent& keyEvent, IEntityPtr userPtr)
{
	OnKeyDown(keyEvent, userPtr);
}

void CBuildingBlocks_EditBoxSceneNode::OnSetFocused(bool isFocused)
{
	if (!isFocused)
	{
		Activate(false);
	}
}

void CBuildingBlocks_EditBoxSceneNode::Activate(bool active)
{
	m_performedDoubleClick = false;
	m_performedTripleClick = false;

	if (!m_hasSetupTextRenderer && active)
	{
		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			pTextFlashRenderer->m_bAllowCustomFormatting = false;

			ColorB selectionBkgColor(255u, 255u, 255u, 63u);
			if (m_rEditBoxDef->m_selectionBackgroundColor.IsSet())
			{
				selectionBkgColor = m_rEditBoxDef->m_selectionBackgroundColor.Get().ResolveColor(m_pEnvironment);
			}
			pTextFlashRenderer->SetSelectionBkgColor(selectionBkgColor);

			ColorB blockCursorColor(255u, 255u, 255u, 63u);
			if (m_rEditBoxDef->m_blockCursorColor.IsSet())
			{
				blockCursorColor = m_rEditBoxDef->m_blockCursorColor.Get().ResolveColor(m_pEnvironment);
			}
			pTextFlashRenderer->SetWideCursorColor(blockCursorColor);
			m_hasSetupTextRenderer = true;
		}
	}

	m_keyDownSet.ClearAll();

	if (IActionMapManager* const pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager())
	{
		pActionMapManager->EnableFilter("TextfieldFocus", active);
	}

	STag focusTag;
	gEnv->pTagDatabase->GetTagFromGUID(focusTag, "a90b0627-d390-4b83-bd44-21c225d7bcfd");

	if (active)
	{
		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			ColorB selectionBkgColor(255u, 255u, 255u, 63u);
			if (m_rEditBoxDef->m_selectionBackgroundColor.IsSet())
			{
				selectionBkgColor = m_rEditBoxDef->m_selectionBackgroundColor.Get().ResolveColor(m_pEnvironment);
			}
			pTextFlashRenderer->SetSelectionBkgColor(selectionBkgColor);
		}

		AddTag(focusTag);

		if (m_pTextBoxNode != nullptr && m_variableValue.empty())
		{
			if (!GetField(EBuildingBlocksLocalizationField::EditBoxHelperString).empty())
			{
				const CLocString emptyLoc(CLocString::EMPTY);
				m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, emptyLoc);
				m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
			}
		}

		m_pEnvironment->GetContextMenuEnvironment()->SetCurrentFocusedEditBox(this);

		if (IBuildingBlocksAudioService* const pAudioService = m_pEnvironment->GetAudioService())
		{
			if (const SDCTag* const pActiveSoundTag = m_rEditBoxDef->m_activeSoundTag.Get())
			{
				if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
				{
					const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pActiveSoundTag->m_tag);
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_LOG,
						"[BuildingBlocks] Frame [%u] - Node: [%s] - ActiveSound [%s]",
						gEnv->pRenderer->GetFrameID(),
						m_rDef->m_name.c_str(),
						tagName.c_str());
				}
				pAudioService->TriggerEvent(pActiveSoundTag->m_tag);
			}
		}
	}
	else
	{
		RemoveTag(focusTag);

		if (m_pTextBoxNode != nullptr && m_variableValue.empty())
		{
			const CLocString& helperStr = GetField(EBuildingBlocksLocalizationField::EditBoxHelperString);
			if (!helperStr.empty())
			{
				m_pTextBoxNode->UpdateLocalizationField(EBuildingBlocksLocalizationField::Text, helperStr);
				m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x163u, static_cast<EFieldModifyReason::Enum>(1));
			}
		}

		if (IBuildingBlocksAudioService* const pAudioService = m_pEnvironment->GetAudioService())
		{
			if (const SDCTag* const pInactiveSoundTag = m_rEditBoxDef->m_inactiveSoundTag.Get())
			{
				if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == eBBL_UIAudioCalls)
				{
					const CryStringT<char> tagName = gEnv->pTagDatabase->GetTagFullName(pInactiveSoundTag->m_tag);
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_LOG,
						"[BuildingBlocks] Frame [%u] - Node: [%s] - InactiveSound [%s]",
						gEnv->pRenderer->GetFrameID(),
						m_rDef->m_name.c_str(),
						tagName.c_str());
				}
				pAudioService->TriggerEvent(pInactiveSoundTag->m_tag);
			}
		}

		if (IBuildingBlocksContextMenuEnvironment* const pContextMenu = m_pEnvironment->GetContextMenuEnvironment())
		{
			pContextMenu->ClearCurrentFocusedEditBox(this);
		}
	}

	m_isActivated = active;
	if (m_pTextBoxNode != nullptr)
	{
		m_pTextBoxNode->UpdateBooleanField(EBuildingBlocksBooleanField::Editable, active);
		m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0xAu, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnRevived()
{
	m_processPrepareFlags |= 1u;
	if ((m_updatePhaseEnabledFlags & 1u) == 0)
	{
		m_updatePhaseEnabledFlags |= 1u;
		m_pEnvironment->RegisterForProcess(ESceneNodeProcessPhaseId::Prepare, this);
	}
}

void CBuildingBlocks_EditBoxSceneNode::OnKilled()
{
	if ((m_boolFlags & 0x200u) != 0)
	{
		if (IActionMapManager* const pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager())
		{
			pActionMapManager->EnableFilter("TextfieldFocus", false);
		}
	}

	if (IBuildingBlocksContextMenuEnvironment* const pContextMenu = m_pEnvironment->GetContextMenuEnvironment())
	{
		pContextMenu->ClearCurrentFocusedEditBox(this);
	}

	if (IBuildingBlocksVirtualKeyboardEnvironment* const pVirtualKeyboard = m_pEnvironment->GetVirtualKeyboardEnvironment())
	{
		pVirtualKeyboard->CancelVirtualKeyboard(this);
	}
}

const CBindingsURL& CBuildingBlocks_EditBoxSceneNode::GetReferenceURL() const
{
	return m_variableURL;
}

void CBuildingBlocks_EditBoxSceneNode::OnPostUpdate()
{
	if ((m_dirtyFlags & 2uLL) != 0 && (m_boolFlags & 2u) == 0)
	{
		Activate(false);
	}
}

void CBuildingBlocks_EditBoxSceneNode::SetCaretPosition(unsigned int pos)
{
	m_caretIndex = pos;
	if (m_pTextBoxNode != nullptr)
	{
		m_pTextBoxNode->UpdateIntegerField(EBuildingBlocksIntegerField::CaretIndex, pos);
		m_pTextBoxNode->DebugGUI_ApplyFieldModificationReason(0x5Au, static_cast<EFieldModifyReason::Enum>(1));
		if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
		{
			pTextFlashRenderer->SetCaretIndex(static_cast<int>(m_caretIndex));
		}
	}
}

CBuildingBlocks_TextFlashRenderer* CBuildingBlocks_EditBoxSceneNode::GetTextBoxRenderer() const
{
	if (m_pTextBoxNode != nullptr
		&& m_pTextBoxNode->m_pRenderer != nullptr
		&& (m_pTextBoxNode->m_boolFlags & 0x20000u) != 0
		&& m_pTextBoxNode->m_pRenderer->GetType() == CBuildingBlocks_TextFlashRenderer::GetTypeStatic())
	{
		return static_cast<CBuildingBlocks_TextFlashRenderer*>(m_pTextBoxNode->m_pRenderer);
	}
	return nullptr;
}

void CBuildingBlocks_EditBoxSceneNode::ApplyTextBoxSelection()
{
	if (CBuildingBlocks_TextFlashRenderer* const pTextFlashRenderer = GetTextBoxRenderer())
	{
		if (IFlashVariableObject* const pTextField = pTextFlashRenderer->m_textFieldObjPtr.get())
		{
			pTextField->SetSelection(m_selectionStart, m_selectionEnd);
		}
	}
}

void CBuildingBlocks_EditBoxSceneNode::TriggerCut()
{
	if ((m_boolFlags & 0x200u) != 0 && m_selectionEnd > 0 && m_selectionStart < m_selectionEnd && m_selectionStart != -1)
	{
		TriggerCopy();
		m_variableValue.erase(static_cast<size_t>(m_selectionStart), static_cast<size_t>(m_selectionEnd - m_selectionStart));
		ChangeVariable(true);
	}
}

void CBuildingBlocks_EditBoxSceneNode::TriggerCopy()
{
	if ((m_boolFlags & 0x200u) != 0 && m_selectionEnd > 0 && m_selectionStart < m_selectionEnd && m_selectionStart != -1)
	{
		CryStackStringT<wchar_t, 512> tempStr;
		const CryStringT<char> subStr = m_variableValue.substr(static_cast<size_t>(m_selectionStart), static_cast<size_t>(m_selectionEnd - m_selectionStart));
		tempStr.Format(L"%S", subStr.c_str());
		cig::SetClipboardString(CryStringT<wchar_t>(tempStr.c_str()));
	}
}

void CBuildingBlocks_EditBoxSceneNode::TriggerPaste()
{
	if ((m_boolFlags & 0x200u) == 0)
	{
		return;
	}

	const CryStringT<wchar_t> clipboardStr = cig::GetClipboardString();
	CryStackStringT<char, 512> pasteStr;
	pasteStr.Format("%S", clipboardStr.c_str());

	unsigned int existingLen = static_cast<unsigned int>(m_variableValue.length());
	if (m_selectionEnd > 0 && m_selectionStart < m_selectionEnd)
	{
		existingLen = static_cast<unsigned int>(static_cast<int>(existingLen) + m_selectionStart - m_selectionEnd);
	}
	if (existingLen > 512u)
	{
		existingLen = 512u;
	}

	if (pasteStr.length() + existingLen > 512u)
	{
		pasteStr.resize(512u - existingLen);
	}

	if (!pasteStr.empty())
	{
		if (m_selectionEnd > 0 && m_selectionStart < m_selectionEnd && m_selectionStart != -1)
		{
			const CryStringT<char> left = m_variableValue.Left(m_selectionStart);
			const CryStringT<char> right = m_variableValue.substr(static_cast<size_t>(m_selectionEnd));
			CryStringT<char> combined = left;
			combined.append(pasteStr.c_str());
			combined.append(right);
			m_variableValue = combined;
		}
		else
		{
			m_variableValue.insert(m_caretIndex, pasteStr.c_str());
		}

		int newCaret = static_cast<int>(pasteStr.length()) + static_cast<int>(m_caretIndex);
		if (newCaret < 0)
		{
			newCaret = 0;
		}
		const int maxLen = static_cast<int>(m_variableValue.length());
		if (newCaret > maxLen)
		{
			newCaret = maxLen;
		}
		SetCaretPosition(static_cast<unsigned int>(newCaret));
		ChangeVariable(true);
	}
}

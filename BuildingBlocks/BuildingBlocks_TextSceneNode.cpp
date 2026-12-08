#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_TextSceneNode.h"

#include "AssetManager.h"
#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_TextEntityRenderer.h"
#include "BuildingBlocks/BuildingBlocks_TextFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_TextPaintRenderer.h"
#include "CIGUI.h"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CryFlash/IFlashPlayer.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IDebugGUI.h>
#include <ICIGUI/IExtendedTextManager.h>
#include <cstddef>
#include <cstdlib>
#include <cwchar>
#include <limits>
#include <map>

SStaticFieldUpdaterSettings CBuildingBlocks_TextSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_TextSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_TextSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_TextSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_TextSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_TextSceneNode::s_kStringFieldUpdaterSettings[57];

const char* SBuildingBlocks_AutoTypeParams::GetTypeName() const
{
	return TypeName();
}

const CStringHash SBuildingBlocks_AutoTypeParams::TypeNameHash()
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

const CStringHash SBuildingBlocks_AutoTypeParams::GetTypeNameHash() const
{
	return TypeNameHash();
}

void SBuildingBlocks_AutoTypeParams::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_AutoTypeParams> creator;
	static SDataCoreFieldDesc defs[7] =
	{
		SDataCoreFieldDesc::Create<DCString>("startVariableName", offsetof(SBuildingBlocks_AutoTypeParams, m_startVariableName)),
		SDataCoreFieldDesc::Create<DCString>("finishVariableName", offsetof(SBuildingBlocks_AutoTypeParams, m_finishVariableName)),
		SDataCoreFieldDesc::Create<DCString>("textProgressVariableName", offsetof(SBuildingBlocks_AutoTypeParams, m_textProgressVariableName)),
		SDataCoreFieldDesc::Create<float>("startDelayTime", offsetof(SBuildingBlocks_AutoTypeParams, m_startDelayTime)),
		SDataCoreFieldDesc::Create<float>("charactersPerSecond", offsetof(SBuildingBlocks_AutoTypeParams, m_charsPerSec)),
		SDataCoreFieldDesc::Create<bool>("timescaleIndependent", offsetof(SBuildingBlocks_AutoTypeParams, m_timescaleIndependent)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		6u,
		nullptr,
		bDoPostLoad,
		sizeof(SBuildingBlocks_AutoTypeParams));
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetTextDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_TextSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetTextDef::DebugGUI_GetTypeName() const
{
	return "Element - Text";
}

const char* SBuildingBlocks_WidgetTextDef::GetTypeName() const
{
	return TypeName();
}

const CStringHash SBuildingBlocks_WidgetTextDef::TypeNameHash()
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

const CStringHash SBuildingBlocks_WidgetTextDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

EBuildingBlocks_WidgetType SBuildingBlocks_WidgetTextDef::GetWidgetType() const
{
	return eWT_Text;
}

void SBuildingBlocks_WidgetTextDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetTextDef> creator;
	static SDataCoreFieldDesc defs[23] =
	{
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_AutoTypeParams>>("autoTypeParams", offsetof(SBuildingBlocks_WidgetTextDef, m_autoTypeParams)),
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_WidgetTextDef, m_color)),
		SDataCoreFieldDesc::Create<CLocIdentifier>("locString", offsetof(SBuildingBlocks_WidgetTextDef, m_locString)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_FontStyle>>("fontStyle", offsetof(SBuildingBlocks_WidgetTextDef, m_fontStyle)),
		SDataCoreFieldDesc::Create<DCString>("materialOverride", offsetof(SBuildingBlocks_WidgetTextDef, m_materialOverride)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_TextAlignment::Enum>("textAlignment", offsetof(SBuildingBlocks_WidgetTextDef, m_textAlignment)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_VerticalTextAlignment::Enum>("verticalAlignment", offsetof(SBuildingBlocks_WidgetTextDef, m_verticalAlignment)),
		SDataCoreFieldDesc::Create<bool>("wordWrap", offsetof(SBuildingBlocks_WidgetTextDef, m_wordWrap)),
		SDataCoreFieldDesc::Create<float>("lineSpacing", offsetof(SBuildingBlocks_WidgetTextDef, m_lineSpacing)),
		SDataCoreFieldDesc::Create<float>("letterSpacing", offsetof(SBuildingBlocks_WidgetTextDef, m_letterSpacing)),
		SDataCoreFieldDesc::Create<bool>("horizontalAutoSize", offsetof(SBuildingBlocks_WidgetTextDef, m_horizontalAutoSize)),
		SDataCoreFieldDesc::Create<bool>("verticalAutoSize", offsetof(SBuildingBlocks_WidgetTextDef, m_verticalAutoSize)),
		SDataCoreFieldDesc::Create<bool>("renderAsHTML", offsetof(SBuildingBlocks_WidgetTextDef, m_renderAsHTML)),
		SDataCoreFieldDesc::Create<bool>("ignoreTags", offsetof(SBuildingBlocks_WidgetTextDef, m_ignoreTags)),
		SDataCoreFieldDesc::Create<float>("fontSize", offsetof(SBuildingBlocks_WidgetTextDef, m_fontSize)),
		SDataCoreFieldDesc::Create<bool>("autoFontSize", offsetof(SBuildingBlocks_WidgetTextDef, m_autoFontSize)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_Axis::Enum>("squashAxis", offsetof(SBuildingBlocks_WidgetTextDef, m_squashAxis)),
		SDataCoreFieldDesc::Create<bool>("bold", offsetof(SBuildingBlocks_WidgetTextDef, m_bold)),
		SDataCoreFieldDesc::Create<bool>("italic", offsetof(SBuildingBlocks_WidgetTextDef, m_italic)),
		SDataCoreFieldDesc::Create<bool>("underline", offsetof(SBuildingBlocks_WidgetTextDef, m_underline)),
		SDataCoreFieldDesc::Create<bool>("kerning", offsetof(SBuildingBlocks_WidgetTextDef, m_kerning)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("caseModifier", offsetof(SBuildingBlocks_WidgetTextDef, m_caseModifier)),
		SDataCoreFieldDesc()
	};
	defs[6].m_size = 4;
	defs[6].m_type = static_cast<EDataCoreFieldType>(15);
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		22u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetTextDef));
}

void SBuildingBlocks_WidgetTextDef::Development_DoValidation(const SBuildingBlocks_CanvasDef& rCanvasDef) const
{
	if ((m_sizing.m_width.m_behavior == 5 || m_sizing.m_height.m_behavior == 5) && m_autoFontSize)
	{
		const char* const assetName = gEnv->pDataCore->GetNameFromRecordStruct_Development(&rCanvasDef);
		cigHandleDataAssertDynamicMessageImpl(
			assetName,
			static_cast<EDevTeam>(34),
			"!m_autoFontSize;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:111;[BuildingBlocks] Text Node [%s] has tried to set Auto Font Size while also enabling Auto Node Size, which is incompatible. Auto Font size will be ignored",
			m_name.c_str());
	}
}

class _CBuildingBlocks_TextSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_TextSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"982;Datacore Enums must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:983"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();

		static std::map<CryStringT<char>, int> textAlignmentValues =
		{
			{ "Left", 0 },
			{ "Center", 1 },
			{ "Right", 2 },
			{ "Justify", 3 },
			{ "UNDEFINED", 4 }
		};
		pDC->RegisterEnumerable("BB_TextAlignment", 4u, &textAlignmentValues, "EBuildingBlocks_TextAlignment");

		static std::map<CryStringT<char>, int> verticalTextAlignmentValues =
		{
			{ "Top", 0 },
			{ "Center", 1 },
			{ "Bottom", 2 },
			{ "UNDEFINED", 3 }
		};
		pDC->RegisterEnumerable("BB_VerticalTextAlignment", 4u, &verticalTextAlignmentValues, "EBuildingBlocks_VerticalTextAlignment");

		static std::map<CryStringT<char>, int> axisValues =
		{
			{ "None", 0 },
			{ "X", 1 },
			{ "Y", 2 },
			{ "Both", 3 },
			{ "UNDEFINED", 4 }
		};
		pDC->RegisterEnumerable("BB_Axis", 4u, &axisValues, "EBuildingBlocks_Axis");

		SBuildingBlocks_FontReplacementPair::Register(
			SBuildingBlocks_FontReplacementPair::TypeName(),
			pDC,
			false);
		SBuildingBlocks_LanguageSpecificFontReplacement::Register(
			SBuildingBlocks_LanguageSpecificFontReplacement::TypeName(),
			pDC,
			false);
		SBuildingBlocks_FontStyle::Register(
			SBuildingBlocks_FontStyle::TypeName(),
			pDC,
			true);
		SBuildingBlocks_AutoTypeParams::Register(
			SBuildingBlocks_AutoTypeParams::TypeName(),
			pDC,
			false);
		SBuildingBlocks_WidgetTextDef::Register(
			SBuildingBlocks_WidgetTextDef::TypeName(),
			pDC,
			false);
	}
};

static _CBuildingBlocks_TextSceneNode_AutoRegister s___CBuildingBlocks_TextSceneNode_AutoRegister;

CBuildingBlocks_TextSceneNode::CBuildingBlocks_TextSceneNode(
	const SBuildingBlocks_WidgetTextDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localColor(rDef.m_color.IsValid() ? rDef.m_color.Get()->GetColor(rEnvironment, 0) : ColorB(255, 66, 66, 255))
	, m_localLocString(rDef.m_locString)
	, m_localMaterialPath(rDef.m_materialOverride.c_str())
	, m_localLineSpacing(rDef.m_lineSpacing)
	, m_localLetterSpacing(rDef.m_letterSpacing)
	, m_localFontSize(rDef.m_fontSize)
	, m_localStartDelayTime(0.0f)
	, m_localCharsPerSec(0.0f)
	, m_localTextAlignment(static_cast<int64>(rDef.m_textAlignment))
	, m_localVerticalAlignment(static_cast<int64>(rDef.m_verticalAlignment))
	, m_localSquashAxis(static_cast<int64>(rDef.m_squashAxis))
	, m_localCaseModifier(static_cast<int64>(rDef.m_caseModifier))
	, m_localCaretIndex(0)
	, m_localAutoFontSize(rDef.m_autoFontSize)
	, m_localRenderAsHTML(rDef.m_renderAsHTML)
	, m_localIsBold(rDef.m_bold)
	, m_localWordWrap(rDef.m_wordWrap)
	, m_localEditable(false)
	, m_localIsItalic(rDef.m_italic)
	, m_localIsUnderlined(rDef.m_underline)
	, m_localIsKerned(rDef.m_kerning)
	, m_rTextNodeDef(&rDef)
	, m_serverTimeToStart(0x7FFFFFFFFFFFFFFFLL)
	, m_serverTimeToFinish(0x7FFFFFFFFFFFFFFFLL)
	, m_savedServerTime(0x7FFFFFFFFFFFFFFFLL)
	, m_processedLocString(rDef.m_locString)
	, m_cachedDisplayString(CLocString::GetInvalid())
	, m_lastAutosizeDimensions(0.0f, 0.0f, 0.0f)
	, m_numImageReplacementSpaces(1)
	, m_imageSizePercent(0.75f)
	, m_typingEnabled(false)
	, m_isStringSplit(false)
	, m_fontForcesBold(false)
{
	OnRevived();
}

void CBuildingBlocks_TextSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL.m_variableID == m_textProgressVariableURL.m_variableID)
	{
		float progress = static_cast<float>(rVariable.AsNumber());
		if (progress < 0.0f)
		{
			progress = 0.0f;
		}
		if (progress > 1.0f)
		{
			progress = 1.0f;
		}

		const float scaledCount = static_cast<float>(m_processedLocString.length()) * progress;
		const size_t displayLength = static_cast<size_t>(scaledCount);
		CryStackStringT<wchar_t, 512> localWString(m_processedLocString.c_str(), m_processedLocString.length());
		localWString.resize(displayLength, L' ');
		const CLocString newDisplayString(CLocString::CreateFormatted(L"%S", localWString.c_str()));

		if (m_cachedDisplayString != newDisplayString || (m_dirtyFlags & 0x80000uLL) != 0)
		{
			m_cachedDisplayString = newDisplayString;
			if ((m_boolFlags & eCalculatedIsActive) != 0)
			{
				EnableUpdatePhase(Update);
				EnableUpdatePhase(Prepare);
			}
			m_dirtyFlags |= 0x200000uLL;
		}
	}
	else if (rStaticURL.m_variableID != -1 && rStaticURL.m_variableID == m_startVariableURL.m_variableID)
	{
		RequestProcessPreparePhase(4);
		m_typingEnabled = true;
		if ((m_updatePhaseEnabledFlags & 1) == 0)
		{
			m_updatePhaseEnabledFlags |= 1;
			m_pEnvironment->RegisterForProcess(Prepare, this);
		}
		InitializeTypingAnimation();
	}
}

void CBuildingBlocks_TextSceneNode::OnRevived()
{
	const SBuildingBlocks_FontStyle* pFontStyle = m_rTextNodeDef->m_fontStyle.GetRootStruct();
	if (pFontStyle != nullptr)
	{
		m_localFontRecordGUID = m_rTextNodeDef->m_fontStyle.GetGUIDString().c_str();
		m_fontName = pFontStyle->m_fontName.c_str();
		m_fontPaintFile = pFontStyle->m_paintFile.c_str();
		m_imageSizePercent = pFontStyle->m_imageSizePercent;
		m_numImageReplacementSpaces = pFontStyle->m_numImageReplacementSpaces;
		if (!m_localIsBold)
		{
			m_fontForcesBold = pFontStyle->m_isBold;
			m_localIsBold = m_fontForcesBold;
		}
		else
		{
			m_localIsBold = true;
		}
	}
	else
	{
		m_localFontRecordGUID = "10ccbfe2-0c9c-45a9-981f-32c12987586e";
		IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
		const CryGUID guid = CryGUID::Construct(m_localFontRecordGUID.c_str());
		const char* const recordName = pDataCore->GetRecordNameFromGUID(guid);
		const DataCoreRecordRef<SBuildingBlocks_FontStyle> fontStyleRef = pDataCore->GetRecord<SBuildingBlocks_FontStyle>(recordName);
		pFontStyle = fontStyleRef.GetRootStruct();
		if (pFontStyle != nullptr)
		{
			m_fontName = pFontStyle->m_fontName.c_str();
			m_fontPaintFile = pFontStyle->m_paintFile.c_str();
			m_imageSizePercent = pFontStyle->m_imageSizePercent;
			m_numImageReplacementSpaces = pFontStyle->m_numImageReplacementSpaces;
			if (!m_localIsBold)
			{
				m_fontForcesBold = pFontStyle->m_isBold;
				m_localIsBold = m_fontForcesBold;
			}
			else
			{
				m_localIsBold = true;
			}
		}
	}

	if (m_rTextNodeDef->m_horizontalAutoSize)
	{
		SetField(EBuildingBlocksIntegerField::WidthBehavior, 5, static_cast<EFieldModifyReason::Enum>(1));
	}
	if (m_rTextNodeDef->m_verticalAutoSize)
	{
		SetField(EBuildingBlocksIntegerField::HeightBehavior, 5, static_cast<EFieldModifyReason::Enum>(1));
	}

	if (const SBuildingBlocks_AutoTypeParams* const pAutoTypeParams = m_rTextNodeDef->m_autoTypeParams.GetPtr())
	{
		RequestProcessPreparePhase(4);
		m_typingEnabled = true;
		if ((m_updatePhaseEnabledFlags & 1) == 0)
		{
			m_updatePhaseEnabledFlags |= 1;
			m_pEnvironment->RegisterForProcess(Prepare, this);
		}
		m_localStartDelayTime = pAutoTypeParams->m_startDelayTime;
		m_localCharsPerSec = pAutoTypeParams->m_charsPerSec;
		m_finishVariableURL = Bindings_CreateRelativePathURL(m_namespaceURL, pAutoTypeParams->m_finishVariableName.c_str());
	}
}

Vec3 CBuildingBlocks_TextSceneNode::GetInitialAutosizeCalculation()
{
	if (m_pRenderer != nullptr
		&& (m_boolFlags & eRendererActivated) != 0
		&& m_pRenderer->GetType() == CBuildingBlocks_TextFlashRenderer::GetTypeStatic())
	{
		if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = static_cast<CBuildingBlocks_TextFlashRenderer*>(m_pRenderer))
		{
			m_lastAutosizeDimensions = pFlashRenderer->GetAutosizeDimensions();
		}
	}
	return m_lastAutosizeDimensions;
}

void CBuildingBlocks_TextSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::AutoFontSize] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localAutoFontSize), 0, 0x400000uLL, 4096, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::WordWrap] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localWordWrap), 0, 0x400000uLL, 2048, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::RenderAsHTML] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localRenderAsHTML), 0, 0, 2048, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::Editable] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localEditable), 0, 0, 2048, 27, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::TextBold] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localIsBold), 0, 0, 2048, 29, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::TextItalic] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localIsItalic), 0, 0, 4096, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::TextUnderline] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localIsUnderlined), 0, 0, 4096, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::TextKerning] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localIsKerned), 0, 0, 2048, 0, 0, 0);

	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SquashAxis] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localSquashAxis), 0, 0, 2048, 0, 0, 0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::CaretIndex] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localCaretIndex), 0, 0, 512, 0, 0, 0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::CaseModifier] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localCaseModifier), 0, 0x80000uLL, 0, 0, 0, 0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::HorizontalAlignment] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localTextAlignment), 0, 0x400000uLL, 4096, 0, 0, 0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::VerticalAlignment] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localVerticalAlignment), 0, 0x400000uLL, 6144, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::FontSize] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localFontSize), 0, 0x400000uLL, 4096, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LineSpacing] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localLineSpacing), 0, 0x400000uLL, 4096, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LetterSpacing] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localLetterSpacing), 0, 0x400000uLL, 4096, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StartDelayTime] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localStartDelayTime), 0, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::CharsPerSecond] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localCharsPerSec), 0, 0, 0, 0, 0, 0);

	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::TextMaterial] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localMaterialPath), 0, 0x100000uLL, 0, 0, 0, 0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::FontStyleRecord] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localFontRecordGUID), 0, 0x80000uLL, 0, 28, 0, 0);

	s_kLocalizationFieldUpdaterSettings[EBuildingBlocksLocalizationField::Text] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localLocString), 0, 0x80000uLL, 256, 0, 0, 0);

	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::FillColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localColor), 0, 0, 1024, 0, 0, 0);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_TextSceneNode, m_localColor), 0, 0, 1024, 32, 0, 0);
}

void CBuildingBlocks_TextSceneNode::OnCallFunction(uint8 funcId)
{
	switch (funcId)
	{
	case 27:
		if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
		{
			pFlashRenderer->UpdateEditable();
		}
		break;
	case 28:
	{
		const CryStringT<char>& rGuidStr = GetField(EBuildingBlocksStringField::FontStyleRecord);
		if (!rGuidStr.empty())
		{
			IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
			const CryGUID guid = CryGUID::Construct(rGuidStr.c_str());
			const char* const recordName = pDataCore->GetRecordNameFromGUID(guid);
			const DataCoreRecordRef<SBuildingBlocks_FontStyle> fontStyleRef = pDataCore->GetRecord<SBuildingBlocks_FontStyle>(recordName);
			if (const SBuildingBlocks_FontStyle* const pFontStyle = fontStyleRef.GetRootStruct())
			{
				m_fontName = pFontStyle->m_fontName.c_str();
				m_fontPaintFile = pFontStyle->m_paintFile.c_str();
				m_fontForcesBold = pFontStyle->m_isBold;
				SetField(EBuildingBlocksBooleanField::TextBold, m_localIsBold || m_fontForcesBold, static_cast<EFieldModifyReason::Enum>(1));
				m_imageSizePercent = pFontStyle->m_imageSizePercent;
				m_numImageReplacementSpaces = pFontStyle->m_numImageReplacementSpaces;
				SetDirty(0x400000uLL, false);
				RequestProcessPreparePhase(4096);
				if ((m_updatePhaseEnabledFlags & 1) == 0)
				{
					m_updatePhaseEnabledFlags |= 1;
					m_pEnvironment->RegisterForProcess(Prepare, this);
				}
			}
			else
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_WARNING,
					"[BuildingBlocks] '%s' : Widget '%s' failed to load '%s' font style record",
					"CBuildingBlocks_TextSceneNode::OnCallFunction",
					m_rDef->m_name.c_str(),
					rGuidStr.c_str());
			}
		}
		break;
	}
	case 29:
		m_localIsBold = m_localIsBold || m_fontForcesBold;
		break;
	case 32:
		SetField(EBuildingBlocksColorField::FillColor, GetField(EBuildingBlocksColorField::StrokeColor), static_cast<EFieldModifyReason::Enum>(0));
		break;
	default:
		CBuildingBlocks_SceneNode::OnCallFunction(funcId);
		break;
	}
}

void CBuildingBlocks_TextSceneNode::ProcessLocStringForFormatting()
{
	CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>();
	CBuildingBlocks_TextPaintRenderer* const pPaintRenderer = QueryRenderer<CBuildingBlocks_TextPaintRenderer>();
	if (pFlashRenderer == nullptr && pPaintRenderer == nullptr)
	{
		return;
	}

	m_sectionFormatting.clear();
	m_isStringSplit = false;

	if (pFlashRenderer != nullptr)
	{
		if (IBuildingBlocksFlashService* const pFlashService = pFlashRenderer->m_rSceneNode->GetEnvironment()->GetFlashService())
		{
			const uint32 rttOid = pFlashRenderer->m_rSceneNode->GetRTTOID();
			for (const SImageTag& rTag : pFlashRenderer->m_imageTags)
			{
				pFlashService->DestroyObject(rTag.m_flashObject, rttOid);
			}
		}
		pFlashRenderer->m_imageTags.clear();
		pFlashRenderer->m_imageflashObjCounter = 0;
	}

	if (pPaintRenderer != nullptr)
	{
		pPaintRenderer->ClearImageTags();
	}

	IExtendedTextManager* const pExtendedTextManager = gEnv->pExtendedTextManager;
	CLocString locOutput;
	pExtendedTextManager->ProcessText(locOutput, GetField(EBuildingBlocksLocalizationField::Text), pExtendedTextManager->GetDefaultMethod(), 5);
	const CryStringT<wchar_t> wOutput(locOutput.c_str(), locOutput.length());

	if (m_rTextNodeDef->m_ignoreTags || wOutput.find(L'<') == CryStringT<wchar_t>::npos)
	{
		m_processedLocString = CLocString(wOutput);
		return;
	}

	std::list<int> activeSectionIds;
	int sectionStart = 0;
	CryStringT<wchar_t> wLowerCaseOutput(wOutput);
	wLowerCaseOutput.MakeLower();

	const size_t wOutputLength = wOutput.length();
	CryStringT<wchar_t> wTagTrimmedLocString;
	wTagTrimmedLocString.reserve(wOutputLength);
	CryStringT<wchar_t> precedingText;

	size_t lastImgTagEndIdx = 0;
	size_t currentIdx = 0;
	size_t nextIdx = 0;

	size_t imgIdx = wOutput.find(L"<img");
	size_t emOpenIdx = wLowerCaseOutput.find(L"<em");
	size_t emCloseIdx = wLowerCaseOutput.find(L"</em");

	while (imgIdx != CryStringT<wchar_t>::npos || emCloseIdx != CryStringT<wchar_t>::npos || emOpenIdx != CryStringT<wchar_t>::npos)
	{
		if (imgIdx < emOpenIdx && imgIdx < emCloseIdx)
		{
			const size_t closeBracketIdx = wOutput.find(L">", imgIdx);
			nextIdx = closeBracketIdx;
			if (closeBracketIdx != 0 && closeBracketIdx <= wOutputLength)
			{
				nextIdx = closeBracketIdx + (closeBracketIdx != CryStringT<wchar_t>::npos ? 1 : 0);
				CryStackStringT<wchar_t, 512> imgTag(wOutput.substr(imgIdx, nextIdx - imgIdx).c_str());

				precedingText = wOutput.substr(currentIdx, imgIdx - currentIdx);
				wTagTrimmedLocString.append(precedingText.c_str(), precedingText.length());

				if (pFlashRenderer != nullptr)
				{
					if (imgIdx - lastImgTagEndIdx < 2)
					{
						wTagTrimmedLocString.append(L" ");
					}
					pFlashRenderer->ProcessImgTag(imgTag, static_cast<int>(wTagTrimmedLocString.length()));
					wTagTrimmedLocString.append(static_cast<size_t>(m_numImageReplacementSpaces), L' ');
				}
				else if (pPaintRenderer != nullptr)
				{
					const int placeholderIndex = pPaintRenderer->ProcessImgTag(imgTag, static_cast<int>(wTagTrimmedLocString.length()));
					if (placeholderIndex >= 0)
					{
						wchar_t placeholderChar[2] = { static_cast<wchar_t>(placeholderIndex + 0xF000), 0 };
						wTagTrimmedLocString.append(placeholderChar);
					}
				}

				lastImgTagEndIdx = nextIdx;
				currentIdx = nextIdx;
				imgIdx = wLowerCaseOutput.find(L"<img", nextIdx);
			}
			else
			{
				const char* const assetName = gEnv->pDataCore->GetNameFromRecordStruct_Development(m_rTextNodeDef);
				cigHandleDataAssertDynamicMessageImpl(
					assetName,
					static_cast<EDevTeam>(34),
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:411;[BuildingBlocks] Text Node[%s] is trying to process a mangled image tag, partial string content = \n\n%S",
					m_rDef->m_name.c_str(),
					wOutput.substr(0, 64).c_str());
				imgIdx = CryStringT<wchar_t>::npos;
			}
		}
		else if (emCloseIdx < emOpenIdx)
		{
			const size_t closeBracketIdx = wOutput.find(L">", emCloseIdx);
			nextIdx = closeBracketIdx + 1;
			if (closeBracketIdx == CryStringT<wchar_t>::npos || nextIdx > wOutputLength || emOpenIdx <= currentIdx)
			{
				const char* const assetName = gEnv->pDataCore->GetNameFromRecordStruct_Development(m_rTextNodeDef);
				cigHandleDataAssertDynamicMessageImpl(
					assetName,
					static_cast<EDevTeam>(34),
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:458;[BuildingBlocks] Text Node[%s] is trying to process a mangled emphasis termination tag, partial string content = \n\n%S",
					m_rDef->m_name.c_str(),
					wOutput.substr(0, 64).c_str());
				emCloseIdx = CryStringT<wchar_t>::npos;
			}
			else
			{
				const CryStringT<wchar_t> idStr = wOutput.substr(emCloseIdx + 4, nextIdx - (emCloseIdx + 4));
				int sectionId = 0;
				if (!idStr.empty())
				{
					wchar_t* pEnd = nullptr;
					sectionId = wcstol(idStr.c_str(), &pEnd, 10);
					if (idStr.c_str() == pEnd)
					{
						sectionId = 0;
					}
				}

				precedingText = wOutput.substr(currentIdx, emCloseIdx - currentIdx);
				const int sectionEnd = static_cast<int>(wTagTrimmedLocString.length() + precedingText.length());

				if (!activeSectionIds.empty())
				{
					STextSectionFormatting formatting;
					formatting.m_sectionStart = sectionStart;
					formatting.m_sectionEnd = sectionEnd;
					formatting.m_sectionEmphasis = static_cast<uint32>(activeSectionIds.front());
					m_sectionFormatting.push_back(formatting);
				}

				bool bFoundSection = false;
				for (std::list<int>::iterator it = activeSectionIds.begin(); it != activeSectionIds.end(); ++it)
				{
					if (*it == sectionId)
					{
						activeSectionIds.erase(it);
						bFoundSection = true;
						break;
					}
				}

				if (!bFoundSection)
				{
					CryWarning(
						VALIDATOR_MODULE_UI,
						VALIDATOR_WARNING,
						"[BuildingBlocks] - UI Split String Formatting - terminating a section (ID %i) which hasn't been started yet!",
						sectionId);
				}

				sectionStart = activeSectionIds.empty() ? -1 : sectionEnd;
				wTagTrimmedLocString.append(precedingText.c_str(), precedingText.length());
				m_isStringSplit = true;
				currentIdx = nextIdx;
				emCloseIdx = wLowerCaseOutput.find(L"</em", nextIdx);
			}
		}
		else
		{
			const size_t closeBracketIdx = wOutput.find(L">", emOpenIdx);
			nextIdx = closeBracketIdx + 1;
			if (closeBracketIdx == CryStringT<wchar_t>::npos || nextIdx > wOutputLength || emOpenIdx < currentIdx)
			{
				const char* const assetName = gEnv->pDataCore->GetNameFromRecordStruct_Development(m_rTextNodeDef);
				cigHandleDataAssertDynamicMessageImpl(
					assetName,
					static_cast<EDevTeam>(34),
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:486;[BuildingBlocks] Text Node[%s] is trying to process a mangled emphasis tag, partial string content = \n\n%S",
					m_rDef->m_name.c_str(),
					wOutput.substr(0, 64).c_str());
				emOpenIdx = CryStringT<wchar_t>::npos;
			}
			else
			{
				const CryStringT<wchar_t> idStr = wOutput.substr(emOpenIdx + 3, nextIdx - (emOpenIdx + 3));
				int sectionId = 0;
				if (!idStr.empty())
				{
					wchar_t* pEnd = nullptr;
					sectionId = wcstol(idStr.c_str(), &pEnd, 10);
					if (idStr.c_str() == pEnd)
					{
						sectionId = 0;
					}
				}

				precedingText = wOutput.substr(currentIdx, emOpenIdx - currentIdx);
				wTagTrimmedLocString.append(precedingText.c_str(), precedingText.length());
				const int sectionEnd = static_cast<int>(wTagTrimmedLocString.length());

				if (!activeSectionIds.empty())
				{
					STextSectionFormatting formatting;
					formatting.m_sectionStart = sectionStart;
					formatting.m_sectionEnd = sectionEnd;
					formatting.m_sectionEmphasis = static_cast<uint32>(activeSectionIds.front());
					m_sectionFormatting.push_back(formatting);
				}

				sectionStart = sectionEnd;
				activeSectionIds.push_back(sectionId);
				currentIdx = nextIdx;
				emOpenIdx = wLowerCaseOutput.find(L"<em", nextIdx);
			}
		}
	}

	if (pPaintRenderer != nullptr && !pPaintRenderer->m_imageTags.empty())
	{
		for (CBuildingBlocks_TextPaintRenderer::SPaintImageTag& rTag : pPaintRenderer->m_imageTags)
		{
			CryStackStringT<char, 512> prefix("img://");
			if (!rTag.m_path.empty() && rTag.m_path.compare(0, prefix.length(), prefix.c_str(), prefix.length()) == 0)
			{
				rTag.m_path = rTag.m_path.substr(prefix.length());
				g_pCIGUI->GetAssetManager()->AddTextureEntry(rTag.m_path.c_str(), &rTag);
			}
		}

		CBuildingBlocks_SceneNode* const pRendererSceneNode = pPaintRenderer->m_rSceneNode;
		pRendererSceneNode->RequestProcessPreparePhase(2);
		pRendererSceneNode->EnableUpdatePhase(Prepare);
	}

	const CryStringT<wchar_t>* pSelectedString = &wTagTrimmedLocString;
	if (wTagTrimmedLocString.empty() && wOutput.empty())
	{
		pSelectedString = &wOutput;
	}
	else
	{
		if (nextIdx != CryStringT<wchar_t>::npos)
		{
			precedingText = wOutput.substr(nextIdx);
			wTagTrimmedLocString.append(precedingText.c_str(), precedingText.length());
		}

		if (pFlashRenderer != nullptr && pFlashRenderer->m_imageTags.empty() && m_sectionFormatting.empty())
		{
			pSelectedString = &wOutput;
		}
		else if (pPaintRenderer != nullptr && pPaintRenderer->m_imageTags.empty() && m_sectionFormatting.empty())
		{
			pSelectedString = &wOutput;
		}
	}

	m_processedLocString = CLocString(*pSelectedString);
}

void CBuildingBlocks_TextSceneNode::OnPreUpdate()
{
	if (CBuildingBlocks_TextPaintRenderer* const pPaintRenderer = QueryRenderer<CBuildingBlocks_TextPaintRenderer>())
	{
		pPaintRenderer->UpdateLayoutFormat(false);
	}

	if ((m_dirtyFlags & 0x80000uLL) != 0)
	{
		if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
		{
			if (pFlashRenderer->m_bAllowCustomFormatting)
			{
				ProcessLocStringForFormatting();
			}
			else
			{
				m_processedLocString = GetField(EBuildingBlocksLocalizationField::Text);
			}
			pFlashRenderer->SetTextContent(m_processedLocString);
		}

		if (CBuildingBlocks_TextPaintRenderer* const pPaintRenderer = QueryRenderer<CBuildingBlocks_TextPaintRenderer>())
		{
			if (pPaintRenderer->m_customFormatting)
			{
				ProcessLocStringForFormatting();
			}
			else
			{
				m_processedLocString = GetField(EBuildingBlocksLocalizationField::Text);
			}
			pPaintRenderer->UpdateTextContent(m_processedLocString);
		}

		if (GetWidthBehaviorAsEnum() == 5 || GetHeightBehaviorAsEnum() == 5)
		{
			if ((m_boolFlags & eCalculatedIsActive) != 0)
			{
				EnableUpdatePhase(Update);
				EnableUpdatePhase(Prepare);
			}
			m_dirtyFlags |= 0xCuLL;
			for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
			{
				pChild->SetDirty((~pChild->m_boolFlags & 0x2000000uLL | 0x4000000uLL) >> 23, true);
			}
			ReflowParent(true, true);
		}

		if (m_typingEnabled && GetField(EBuildingBlocksNumberField::CharsPerSecond) > 0.0f)
		{
			InitializeTypingAnimation();
		}
	}
}

void CBuildingBlocks_TextSceneNode::OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase)
{
	if (m_typingEnabled)
	{
		if ((m_boolFlags & eCalculatedIsActive) != 0)
		{
			EnableUpdatePhase(Update);
			EnableUpdatePhase(Prepare);
		}
		m_dirtyFlags |= 0x200000uLL;
	}
}

void CBuildingBlocks_TextSceneNode::RecalculateSize()
{
	CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>();
	if (pFlashRenderer == nullptr)
	{
		return;
	}

	if ((m_boolFlags & eCalculatedIsActive) != 0)
	{
		EnableUpdatePhase(Update);
		EnableUpdatePhase(Prepare);
	}
	m_dirtyFlags |= 0xCuLL;

	if (m_typingEnabled)
	{
		pFlashRenderer->SetTextContent(m_processedLocString);
	}

	CalculateSize();
	if ((m_dirtyFlags & 0x200uLL) != 0)
	{
		pFlashRenderer->SetTextfieldSize(m_contentSize);
		pFlashRenderer->SetTextfieldPos(m_contentBoxOffset);
	}

	CalculateTransformTree();
	pFlashRenderer->Update();
	pFlashRenderer->UpdateImageTags();

	if (m_typingEnabled)
	{
		pFlashRenderer->SetTextContent(m_cachedDisplayString);
	}

	if (m_dirtyFlags != 0)
	{
		m_dirtyFlags &= ~0xCuLL;
		if (m_dirtyFlags == 0 && (m_updatePhaseEnabledFlags & 2) != 0)
		{
			m_pEnvironment->UnregisterForProcess(Update, this);
		}
	}
}

void CBuildingBlocks_TextSceneNode::OnPostUpdate()
{
	CBuildingBlocks_TextPaintRenderer* const pPaintRenderer = QueryRenderer<CBuildingBlocks_TextPaintRenderer>();

	if ((m_dirtyFlags & 0x202uLL) != 0)
	{
		if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
		{
			pFlashRenderer->SetTextfieldSize(m_contentSize);
			pFlashRenderer->SetTextfieldPos(m_contentBoxOffset);

			if (IFlashVariableObject* const pFlashObj = pFlashRenderer->m_flashObject.get())
			{
				const EBuildingBlocks_Axis::Enum squashAxis = pFlashRenderer->m_rTextNode->GetSquashAxisAsEnum();
				if (squashAxis != EBuildingBlocks_Axis::None)
				{
					CBuildingBlocks_SceneNode* const pOwnerNode = pFlashRenderer->m_rSceneNode;
					if (CBuildingBlocks_SceneNode* const pParentNode = pOwnerNode->m_parentNode)
					{
						float scaleX = 1.0f;
						float scaleY = 1.0f;

						if ((squashAxis == EBuildingBlocks_Axis::X || squashAxis == EBuildingBlocks_Axis::Both)
							&& pOwnerNode->m_calculatedSize.x > pParentNode->m_calculatedSize.x
							&& pOwnerNode->m_calculatedSize.x > 0.0f)
						{
							scaleX = pParentNode->m_calculatedSize.x / pOwnerNode->m_calculatedSize.x;
						}

						if ((squashAxis == EBuildingBlocks_Axis::Y || squashAxis == EBuildingBlocks_Axis::Both)
							&& pOwnerNode->m_calculatedSize.y > pParentNode->m_calculatedSize.y
							&& pOwnerNode->m_calculatedSize.y > 0.0f)
						{
							scaleY = pParentNode->m_calculatedSize.y / pOwnerNode->m_calculatedSize.y;
						}

						SFlashDisplayInfo displayInfo;
						displayInfo.SetXScale(scaleX * 100.0f);
						displayInfo.SetYScale(scaleY * 100.0f);
						displayInfo.SetZScale(100.0f);
						pFlashObj->SetDisplayInfo(displayInfo);
					}
				}
			}
		}

		if ((m_boolFlags & eCalculatedIsActive) != 0)
		{
			EnableUpdatePhase(Update);
			EnableUpdatePhase(Prepare);
		}
		m_dirtyFlags |= 0x400000uLL;
	}

	if ((m_dirtyFlags & 0x200000uLL) != 0)
	{
		if (m_textProgressVariableURL.m_variableID != -1)
		{
			if (pPaintRenderer != nullptr)
			{
				pPaintRenderer->SetMaxTextLength(static_cast<int>(m_cachedDisplayString.length()));
				if (!pPaintRenderer->m_imageTags.empty())
				{
					SetDirty(0x400000uLL, false);
				}
				pPaintRenderer->UpdateRenderInfo();
				if (GetField(EBuildingBlocksBooleanField::IsActive) && (m_dirtyFlags & 0x400000uLL) != 0)
				{
					if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
					{
						pFlashRenderer->UpdateImageTags();
					}
				}
				return;
			}
			else if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
			{
				pFlashRenderer->SetTextContent(m_cachedDisplayString);
				if (!pFlashRenderer->m_imageTags.empty())
				{
					SetDirty(0x400000uLL, false);
				}
			}

			if (GetField(EBuildingBlocksBooleanField::IsActive) && (m_dirtyFlags & 0x400000uLL) != 0)
			{
				if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
				{
					pFlashRenderer->UpdateImageTags();
				}
			}
			return;
		}
		else if (m_serverTimeToStart != 0x7FFFFFFFFFFFFFFFLL)
		{
			CalculateStartStopTimes();
			CLocString newDisplayString;

			const bool timescaleIndependent = m_rTextNodeDef->m_autoTypeParams.GetPtr()->m_timescaleIndependent;
			const CTimeValue step = gEnv->pTimer->GetTimeStep(timescaleIndependent);
			const float timeScale = gEnv->pTimer->GetTimeScale();
			int64 scaledStepTicks = 0;
			if (timeScale <= 1e-7f)
			{
				const double stepSec = 1.0 / static_cast<double>(gEnv->pTimer->GetFrameRate());
				scaledStepTicks = static_cast<int64>(stepSec * 1000000.0);
			}
			else
			{
				const double stepSec = step.GetSecondsAsDouble() / static_cast<double>(timeScale);
				scaledStepTicks = static_cast<int64>(stepSec * 1000000.0);
			}

			m_savedServerTime += scaledStepTicks;
			const int64 elapsed = m_savedServerTime - m_serverTimeToStart;
			if (elapsed > 0)
			{
				const float charsPerSec = GetField(EBuildingBlocksNumberField::CharsPerSecond);
				if (charsPerSec > 0.0f)
				{
					const double elapsedSec = CTimeValue(elapsed).GetSecondsAsDouble();
					const size_t charCount = static_cast<size_t>(charsPerSec * static_cast<float>(elapsedSec));
					if (m_savedServerTime >= m_serverTimeToFinish || charCount >= m_processedLocString.length() - 1)
					{
						if (m_finishVariableURL.m_variableID != -1)
						{
							if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
							{
								const IBuildingBlocksCanvasEnvironment* const pHostEnv = m_pProxyEnvironment ? m_pProxyEnvironment : m_pEnvironment;
								pVariableService->RequestModifyVariable(m_finishVariableURL, pHostEnv->GetHostPtr(), true);
							}
						}

						newDisplayString = m_processedLocString;
						m_typingEnabled = false;
						m_processPrepareFlags &= ~4u;
						if (m_processPrepareFlags == 0 && (m_updatePhaseEnabledFlags & 1) != 0)
						{
							m_updatePhaseEnabledFlags &= ~1u;
							m_pEnvironment->UnregisterForProcess(Prepare, this);
						}
					}
					else
					{
						CryStackStringT<wchar_t, 512> localWString(m_processedLocString.c_str(), m_processedLocString.length());
						localWString.resize(charCount, L' ');
						newDisplayString = CLocString::CreateFormatted(L"%S", localWString.c_str());
					}
				}
			}

			if (m_cachedDisplayString != newDisplayString || (m_dirtyFlags & 0x80000uLL) != 0)
			{
				m_cachedDisplayString = newDisplayString;
				if (pPaintRenderer != nullptr)
				{
					pPaintRenderer->SetMaxTextLength(static_cast<int>(m_cachedDisplayString.length()));
					if (!pPaintRenderer->m_imageTags.empty())
					{
						SetDirty(0x400000uLL, false);
					}
				}
				else if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
				{
					pFlashRenderer->SetTextContent(m_cachedDisplayString);
					if (!pFlashRenderer->m_imageTags.empty())
					{
						SetDirty(0x400000uLL, false);
					}
				}
			}
		}
	}

	if (pPaintRenderer != nullptr)
	{
		pPaintRenderer->UpdateRenderInfo();
	}

	if (GetField(EBuildingBlocksBooleanField::IsActive) && (m_dirtyFlags & 0x400000uLL) != 0)
	{
		if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
		{
			pFlashRenderer->UpdateImageTags();
		}
	}
}

void CBuildingBlocks_TextSceneNode::InitializeTypingAnimation()
{
	const bool bUseFallbackTimes = CalculateStartStopTimes();
	const bool timescaleIndependent = m_rTextNodeDef->m_autoTypeParams.GetPtr()->m_timescaleIndependent;
	m_savedServerTime = gEnv->pTimer->GetFrameStartTime(timescaleIndependent).GetValue();

	if (bUseFallbackTimes)
	{
		const float charsPerSec = GetField(EBuildingBlocksNumberField::CharsPerSecond);
		if (charsPerSec > 0.0f)
		{
			const float startDelayTime = GetField(EBuildingBlocksNumberField::StartDelayTime);
			m_serverTimeToStart = m_savedServerTime + static_cast<int64>(static_cast<double>(startDelayTime) * 1000000.0);
			const float totalSeconds = static_cast<float>(m_processedLocString.length()) / charsPerSec;
			m_serverTimeToFinish = m_serverTimeToStart + static_cast<int64>(static_cast<double>(totalSeconds) * 1000000.0);
		}
	}

	if (m_savedServerTime < m_serverTimeToStart)
	{
		const CLocString newDisplayString;
		if (m_cachedDisplayString != newDisplayString || (m_dirtyFlags & 0x80000uLL) != 0)
		{
			m_cachedDisplayString = newDisplayString;

			if (CBuildingBlocks_TextFlashRenderer* const pFlashRenderer = QueryRenderer<CBuildingBlocks_TextFlashRenderer>())
			{
				pFlashRenderer->SetTextContent(m_cachedDisplayString);
				if (!pFlashRenderer->m_imageTags.empty())
				{
					if ((m_boolFlags & eCalculatedIsActive) != 0)
					{
						EnableUpdatePhase(Update);
						EnableUpdatePhase(Prepare);
					}
					m_dirtyFlags |= 0x400000uLL;
				}
			}

			if (CBuildingBlocks_TextPaintRenderer* const pPaintRenderer = QueryRenderer<CBuildingBlocks_TextPaintRenderer>())
			{
				pPaintRenderer->SetMaxTextLength(static_cast<int>(m_cachedDisplayString.length()));
				if (!pPaintRenderer->m_imageTags.empty())
				{
					if ((m_boolFlags & eCalculatedIsActive) != 0)
					{
						EnableUpdatePhase(Update);
						EnableUpdatePhase(Prepare);
					}
					m_dirtyFlags |= 0x400000uLL;
				}
			}
		}
	}

	if (m_finishVariableURL.m_variableID != -1 && m_savedServerTime < m_serverTimeToFinish)
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			if (const IBindingsVariable* const pVariable = pVariableService->FindVariable(m_finishVariableURL))
			{
				if (Bindings_ConvertVariableToBool(*pVariable))
				{
					const IBuildingBlocksCanvasEnvironment* const pHostEnv = m_pProxyEnvironment ? m_pProxyEnvironment : m_pEnvironment;
					pVariableService->RequestModifyVariable(m_finishVariableURL, pHostEnv->GetHostPtr(), false);
				}
			}
		}
	}
}

bool CBuildingBlocks_TextSceneNode::CalculateStartStopTimes()
{
	if (m_startVariableURL.m_variableID != -1)
	{
		const float charsPerSec = GetField(EBuildingBlocksNumberField::CharsPerSecond);
		if (charsPerSec > 0.0f)
		{
			if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
			{
				const IBindingsVariable* const pVariable = pVariableService->FindVariable(m_startVariableURL);
				if (pVariable == nullptr)
				{
					return false;
				}

				if (!Bindings_ConvertVariableToBool(*pVariable))
				{
					m_serverTimeToFinish = 0x7FFFFFFFFFFFFFFFLL;
					m_serverTimeToStart = 0x7FFFFFFFFFFFFFFFLL;
					return false;
				}

				const int64 changedTime = pVariable->GetServerTimeChanged().GetValue();
				const float startDelayTime = GetField(EBuildingBlocksNumberField::StartDelayTime);
				m_serverTimeToStart = changedTime - static_cast<int64>(static_cast<double>(startDelayTime) * -1000000.0);

				const bool timescaleIndependent = m_rTextNodeDef->m_autoTypeParams.GetPtr()->m_timescaleIndependent;
				const int animationTimer = timescaleIndependent ? 1 : 0;
				if (pVariable->GetTimestampType() != animationTimer)
				{
					const char* const assetName = gEnv->pDataCore->GetNameFromRecordStruct_Development(m_rTextNodeDef);
					cigHandleDataAssertDynamicMessageImpl(
						assetName,
						static_cast<EDevTeam>(34),
						"pVariable->GetTimestampType() == animationTimer;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:829;[BuildingBlocks] Text Node[%s] timeStampType used by the animation System and the timestampType used by the binding does not match up",
						m_rDef->m_name.c_str());
				}

				const float totalSeconds = static_cast<float>(m_processedLocString.length()) / charsPerSec;
				m_serverTimeToFinish = m_serverTimeToStart + static_cast<int64>(static_cast<double>(totalSeconds) * 1000000.0);
				return false;
			}
		}
	}
	return true;
}

void CBuildingBlocks_TextSceneNode::OnPostInitialize()
{
	const SBuildingBlocks_AutoTypeParams* const pAutoTypeParams = m_rTextNodeDef->m_autoTypeParams.GetPtr();
	if (pAutoTypeParams == nullptr)
	{
		return;
	}

	if (pAutoTypeParams->m_textProgressVariableName.empty())
	{
		if (m_typingEnabled && GetField(EBuildingBlocksNumberField::CharsPerSecond) > 0.0f)
		{
			if (!pAutoTypeParams->m_startVariableName.empty())
			{
				if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
				{
					CBindingsDynamicURL dynamicURL(m_namespaceURL, pAutoTypeParams->m_startVariableName.c_str());
					m_startVariableURL = dynamicURL.GetStaticURL();
					pVariableService->AddVariableListener(dynamicURL, this);
				}
			}
			InitializeTypingAnimation();
		}
	}
	else if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		CBindingsDynamicURL dynamicURL(m_namespaceURL, pAutoTypeParams->m_textProgressVariableName.c_str());
		m_textProgressVariableURL = dynamicURL.GetStaticURL();
		pVariableService->AddVariableListener(dynamicURL, this);
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_TextSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return new CBuildingBlocks_TextFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_TextSceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService)
{
	return new CBuildingBlocks_TextEntityRenderer(*this, rEntityService);
}

IBuildingBlocksRenderer* CBuildingBlocks_TextSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return new CBuildingBlocks_TextPaintRenderer(*this, rRenderNode);
}

EBuildingBlocks_TextAlignment::Enum CBuildingBlocks_TextSceneNode::GetHorizontalAlignmentAsEnum() const
{
	const int64 value = GetField(EBuildingBlocksIntegerField::HorizontalAlignment);
	if (value < 0 || value >= 4)
	{
		cigHandleCodeAssertStaticMessage(
			"GetField(EInteger::HorizontalAlignment) >= 0 && GetField(EInteger::HorizontalAlignment) < EBuildingBlocks_TextAlignment::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:895;EBuildingBlocks_TextAlignment : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_TextAlignment::Enum>(GetField(EBuildingBlocksIntegerField::HorizontalAlignment));
}

EBuildingBlocks_VerticalTextAlignment::Enum CBuildingBlocks_TextSceneNode::GetVerticalAlignmentAsEnum() const
{
	const int64 value = GetField(EBuildingBlocksIntegerField::VerticalAlignment);
	if (value < 0 || value >= 3)
	{
		cigHandleCodeAssertStaticMessage(
			"GetField(EInteger::VerticalAlignment) >= 0 && GetField(EInteger::VerticalAlignment) < EBuildingBlocks_VerticalTextAlignment::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:900;EBuildingBlocks_VerticalTextAlignment : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_VerticalTextAlignment::Enum>(GetField(EBuildingBlocksIntegerField::VerticalAlignment));
}

EBuildingBlocks_Axis::Enum CBuildingBlocks_TextSceneNode::GetSquashAxisAsEnum() const
{
	const int64 value = GetField(EBuildingBlocksIntegerField::SquashAxis);
	if (value < 0 || value >= 4)
	{
		cigHandleCodeAssertStaticMessage(
			"GetField(EInteger::SquashAxis) >= 0 && GetField(EInteger::SquashAxis) < EBuildingBlocks_Axis::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_TextSceneNode.cpp:905;EBuildingBlocks_Axis : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_Axis::Enum>(GetField(EBuildingBlocksIntegerField::SquashAxis));
}

uint64 CBuildingBlocks_TextSceneNode::GetInitialNonDirtyFlags() const
{
	return 2115584uLL;
}

uint64 CBuildingBlocks_TextSceneNode::GetDirtyFlagsWhenActivated() const
{
	return 524752uLL;
}

uint16 CBuildingBlocks_TextSceneNode::GetInitialClearedProcessPreparePhaseFlags() const
{
	return 512;
}

uint16 CBuildingBlocks_TextSceneNode::GetProcessPreparePhaseFlagsWhenActivated() const
{
	return 7936;
}

uint8 CBuildingBlocks_TextSceneNode::GetSupportedRenderers() const
{
	return 14;
}

void CBuildingBlocks_TextSceneNode::DebugGUI_OnDrawDirtyFlags(IDebugGUI& rDebugGUI) const
{
	rDebugGUI.Separator();

	const ColorF inactiveColor(0.5019608f, 0.5019608f, 0.5019608f, 1.0f);
	const ColorF activeColor(0.98f, 0.5019608f, 0.4470588f, 1.0f);

	const bool contentDirty = (m_debugGUI.m_dirtyFlags & 0x80000uLL) != 0;
	rDebugGUI.TextColored(contentDirty ? activeColor : inactiveColor, "%c : %s", contentDirty ? '1' : '0', "Content");

	const bool materialPathDirty = (m_debugGUI.m_dirtyFlags & 0x100000uLL) != 0;
	rDebugGUI.TextColored(materialPathDirty ? activeColor : inactiveColor, "%c : %s", materialPathDirty ? '1' : '0', "MaterialPath");
}

void CBuildingBlocks_TextSceneNode::DebugGUI_OnDrawFields(IDebugGUI& rDebugGUI) const
{
	rDebugGUI.TextWrapped("Text: %S", m_processedLocString.c_str());
	rDebugGUI.Text("Font: %s", m_fontName.c_str());
}

Vec3 CBuildingBlocks_TextSceneNode::CalculateSizeDimensions()
{
	Vec3 result = CBuildingBlocks_SceneNode::CalculateSizeDimensions();
	result.x = std::max(result.x, 4.0f);
	result.y = std::max(result.y, 4.0f);
	return result;
}

float CBuildingBlocks_TextSceneNode::GetFontStyleScaleModifier() const
{
	if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNodeDef->m_fontStyle.GetRootStruct())
	{
		return pFontStyle->m_scaleModifier;
	}
	return 1.0f;
}

float CBuildingBlocks_TextSceneNode::GetFontStyleLeadingModifier() const
{
	if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNodeDef->m_fontStyle.GetRootStruct())
	{
		return pFontStyle->m_leadingModifier;
	}
	return 0.0f;
}

float CBuildingBlocks_TextSceneNode::GetFontStyleLeftMarginModifier() const
{
	if (const SBuildingBlocks_FontStyle* const pFontStyle = m_rTextNodeDef->m_fontStyle.GetRootStruct())
	{
		return pFontStyle->m_leftMarginModifier;
	}
	return 0.0f;
}

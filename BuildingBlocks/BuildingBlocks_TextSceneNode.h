#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksFontStyles.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>
#include <list>

class CBuildingBlocks_TextFlashRenderer;
class CBuildingBlocks_TextPaintRenderer;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksRenderer;
struct IDebugGUI;
struct IEntityComponentUIEntityService;
struct IEntityComponentUIPaintRenderNode;
struct SBuildingBlocks_CanvasDef;

struct SBuildingBlocks_AutoTypeParams : public IDataCoreStructure
{
	DCString m_startVariableName;
	DCString m_finishVariableName;
	DCString m_textProgressVariableName;
	float m_startDelayTime = 0.0f;
	float m_charsPerSec = 0.0f;
	bool m_timescaleIndependent = false;

	virtual ~SBuildingBlocks_AutoTypeParams() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_AutoTypeParams";
	}

	static const CStringHash TypeNameHash();
	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);

	virtual const char* GetTypeName() const override;
	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}
	virtual const CStringHash GetTypeNameHash() const override;
	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}
	virtual void PostLoad() override
	{
	}
};

struct SBuildingBlocks_WidgetTextDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DataCoreOptional<SBuildingBlocks_AutoTypeParams> m_autoTypeParams;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	CLocIdentifier m_locString;
	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_fontStyle;
	DCString m_materialOverride;
	EBuildingBlocks_TextAlignment::Enum m_textAlignment = EBuildingBlocks_TextAlignment::Left;
	EBuildingBlocks_VerticalTextAlignment::Enum m_verticalAlignment = EBuildingBlocks_VerticalTextAlignment::Top;
	alignas(4) bool m_wordWrap = false;
	float m_lineSpacing = 0.0f;
	float m_letterSpacing = 0.0f;
	bool m_horizontalAutoSize = false;
	bool m_verticalAutoSize = false;
	bool m_renderAsHTML = false;
	bool m_ignoreTags = false;
	float m_fontSize = 0.0f;
	bool m_autoFontSize = false;
	EBuildingBlocks_Axis::Enum m_squashAxis = EBuildingBlocks_Axis::None;
	bool m_bold = false;
	bool m_italic = false;
	bool m_underline = false;
	bool m_kerning = false;
	EBuildingBlocks_CaseModifierType::Enum m_caseModifier = static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);

	virtual ~SBuildingBlocks_WidgetTextDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetText";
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
	virtual EBuildingBlocks_WidgetType GetWidgetType() const override;
	virtual void Development_DoValidation(const SBuildingBlocks_CanvasDef& rCanvasDef) const override;
};

struct STextSectionFormatting
{
	int m_sectionStart = -1;
	int m_sectionEnd = -1;
	uint32 m_sectionEmphasis = 0;
};

class CBuildingBlocks_TextSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_TextSceneNode(
		const SBuildingBlocks_WidgetTextDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_TextSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field].IsValid()
			? s_kBooleanFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field].IsValid()
			? s_kColorFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field].IsValid()
			? s_kIntegerFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field].IsValid()
			? s_kLocalizationFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field].IsValid()
			? s_kNumberFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field].IsValid()
			? s_kStringFieldUpdaterSettings[field]
			: CBuildingBlocks_SceneNode::GetFieldUpdaterSettings(field);
	}

	void ProcessLocStringForFormatting();
	void RecalculateSize();
	EBuildingBlocks_TextAlignment::Enum GetHorizontalAlignmentAsEnum() const;
	EBuildingBlocks_VerticalTextAlignment::Enum GetVerticalAlignmentAsEnum() const;
	EBuildingBlocks_Axis::Enum GetSquashAxisAsEnum() const;
	float GetFontStyleScaleModifier() const;
	float GetFontStyleLeadingModifier() const;
	float GetFontStyleLeftMarginModifier() const;

	virtual Vec3 CalculateSizeDimensions() override;
	virtual Vec3 GetInitialAutosizeCalculation() override;
	virtual uint64 GetInitialNonDirtyFlags() const override;
	virtual uint64 GetDirtyFlagsWhenActivated() const override;
	virtual uint16 GetInitialClearedProcessPreparePhaseFlags() const override;
	virtual uint16 GetProcessPreparePhaseFlagsWhenActivated() const override;
	virtual void DebugGUI_OnDrawDirtyFlags(IDebugGUI& rDebugGUI) const override;
	virtual void DebugGUI_OnDrawFields(IDebugGUI& rDebugGUI) const override;

protected:
	virtual void OnPostInitialize() override;
	virtual void OnCallFunction(uint8 funcId) override;
	virtual void OnPreUpdate() override;
	virtual void OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase) override;
	virtual void OnPostUpdate() override;
	virtual void OnRevived() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;
	virtual uint8 GetSupportedRenderers() const override;

private:
	friend class CBuildingBlocks_TextFlashRenderer;
	friend class CBuildingBlocks_TextPaintRenderer;

	void InitializeTypingAnimation();
	bool CalculateStartStopTimes();

	Color_tpl<uint8> m_localColor = ColorB(255, 255, 255, 255);
	CLocString m_localLocString;
	CryStringT<char> m_localMaterialPath;
	CryStringT<char> m_localFontRecordGUID;
	float m_localLineSpacing = 0.0f;
	float m_localLetterSpacing = 0.0f;
	float m_localFontSize = 0.0f;
	float m_localStartDelayTime = 0.0f;
	float m_localCharsPerSec = 0.0f;
	int64 m_localTextAlignment = 0;
	int64 m_localVerticalAlignment = 0;
	int64 m_localSquashAxis = 0;
	int64 m_localCaseModifier = 0;
	int64 m_localCaretIndex = 0;
	bool m_localAutoFontSize = false;
	bool m_localRenderAsHTML = false;
	bool m_localIsBold = false;
	bool m_localWordWrap = false;
	bool m_localEditable = false;
	bool m_localIsItalic = false;
	bool m_localIsUnderlined = false;
	bool m_localIsKerned = false;
	const SBuildingBlocks_WidgetTextDef* m_rTextNodeDef = nullptr;
	std::list<STextSectionFormatting> m_sectionFormatting;
	CBindingsURL m_startVariableURL;
	CBindingsURL m_finishVariableURL;
	CBindingsURL m_textProgressVariableURL;
	int64 m_serverTimeToStart = 0x7FFFFFFFFFFFFFFFLL;
	int64 m_serverTimeToFinish = 0x7FFFFFFFFFFFFFFFLL;
	int64 m_savedServerTime = 0x7FFFFFFFFFFFFFFFLL;
	CLocString m_processedLocString;
	CLocString m_cachedDisplayString;
	CryStringT<char> m_fontName;
	CryStringT<char> m_fontPaintFile;
	Vec3 m_lastAutosizeDimensions = Vec3(0.0f, 0.0f, 0.0f);
	int m_numImageReplacementSpaces = 1;
	float m_imageSizePercent = 0.75f;
	bool m_typingEnabled = false;
	bool m_isStringSplit = false;
	bool m_fontForcesBold = false;
};

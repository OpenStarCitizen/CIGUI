#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/BaseTypes.h>
#include <CryCore/DataCore/DataCoreOptional.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Quat.h>
#include <CryString/CryString.h>

class CBindingsURL;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPrimitiveRenderNode;

struct SBuildingBlocks_WidgetStripDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_uStartColor;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_uEndColor;
	DCString m_materialPath;
	DCString m_segmentArrayVariable;
	DCString m_zoneTransformVariable;
	DCString m_offsetStartIndexVariable;
	DCString m_offsetEndIndexVariable;
	DCString m_customEndQuatVariable;
	DCString m_quatMemberName;
	DCString m_fadeMultiplierMemberName;
	float m_fMinimumSectionGap = 0.0f;
	float m_stripWidth = 0.0f;

	virtual ~SBuildingBlocks_WidgetStripDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetStrip";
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
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPrimitiveRenderNode& rService) const override;
	virtual const char* DebugGUI_GetTypeName() const override;
	virtual EBuildingBlocks_WidgetType GetWidgetType() const override { return eWT_Strip; }
	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_StripSceneNode : public CBuildingBlocks_SceneNode
{
public:
	CBuildingBlocks_StripSceneNode(
		const SBuildingBlocks_WidgetStripDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	~CBuildingBlocks_StripSceneNode() override = default;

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
	void OnPostInitialize() override;
	void OnRevived() override;
	void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	uint64 GetInitialNonDirtyFlags() const override;
	uint64 GetDirtyFlagsWhenActivated() const override;
	IBuildingBlocksRenderer* CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService) override;
	uint8 GetSupportedRenderers() const override;

	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];

private:
	friend class _CBuildingBlocks_StripSceneNode_AutoRegister;
	friend class CBuildingBlocks_StripPrimitiveRenderer;

	CryStringT<char> m_localMaterialPath;
	ColorB m_localStartColor;
	ColorB m_localEndColor;
	float m_localMinimumSectionGap;
	float m_localStripWidth;
	const SBuildingBlocks_WidgetStripDef* m_rStripWidgetDef;
	const IBindingsVariable* m_pSegmentArray;
	CBindingsURL m_segmentArrayVariableURL;
	CBindingsURL m_zoneTransformVariableURL;
	CBindingsURL m_offsetStartIndexURL;
	CBindingsURL m_offsetEndIndexURL;
	CBindingsURL m_customEndPositionURL;
	QuatT_tpl<double> m_zoneTransform;
	QuatT_tpl<double> m_customEndPosition;
	int64 m_offsetStartIndex;
	int64 m_offsetEndIndex;
};

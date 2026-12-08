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
#include <CryMath/Cry_Vector3.h>
#include <CryString/CryString.h>
#include <vector>

struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetTickBoxDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_variableName;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_tick;
	EBuildingBlocks_BooleanWriteMode::Enum m_mode = EBuildingBlocks_BooleanWriteMode::Invert;

	virtual ~SBuildingBlocks_WidgetTickBoxDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetTickBox";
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
	virtual EBuildingBlocks_WidgetType GetWidgetType() const override { return eWT_TickBox; }
	virtual void ClearCloneTarget() override;
	virtual bool IsCloner() const override { return true; }
	virtual void GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const override;
	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_TickBoxSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	CBuildingBlocks_TickBoxSceneNode(
		const SBuildingBlocks_WidgetTickBoxDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_TickBoxSceneNode() override = default;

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

protected:
	virtual void OnPostInitialize() override;
	virtual void OnButtonUp(int buttonId, const Vec3& rCursorPos, IEntityPtr userPtr) override;
	virtual void OnClearNamespace() override;
	virtual void OnSetNamespace(const CBindingsURL& rNamespaceURL) override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;

private:
	friend class _CBuildingBlocks_TickBoxSceneNode_AutoRegister;

	int64 m_localTickBoxMode = 0;
	const SBuildingBlocks_WidgetTickBoxDef* m_rTickBoxDef = nullptr;
	CBuildingBlocks_SceneNode* m_pTickSceneNode = nullptr;
	CBindingsURL m_variableURL;
	CryStringT<char> m_variableName;
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksWidgets_edef.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/IDataCore.h>
#include <array>
#include <cstddef>
#include <map>
#include <memory>
#include <utility>
#include <vector>

class CBuildingBlocks_SceneNode;
class CTagList;
struct IBuildingBlocksCanvasEnvironment;
struct IFlashVariableObject;
struct SBuildingBlocks_ColorBaseDef;
struct SBuildingBlocks_ColorSolidDef;
struct SBuildingBlocks_FieldModifierBaseDef;
struct SBuildingBlocks_FieldStyleData;
struct SBuildingBlocks_FieldTransitionBaseDef;
struct SBuildingBlocks_StyleEntryElement;
struct SPaintTextFormatDirective;

template<typename T, typename Alloc>
class TempAllocator;

enum EBuildingBlocks_StyleCountType : int
{
	eSCT_Every = 0,
	eSCT_First = 1,
	eSCT_Last = 2,
	Last_EBuildingBlocks_StyleCountType = 3
};

template<>
inline std::map<CryStringT<char>, int, std::less<CryStringT<char>>, std::allocator<std::pair<const CryStringT<char>, int>>>& DataCoreGetEnums<EBuildingBlocks_StyleCountType>()
{
	static std::map<CryStringT<char>, int, std::less<CryStringT<char>>, std::allocator<std::pair<const CryStringT<char>, int>>> values =
	{
		{ "Every", eSCT_Every },
		{ "First", eSCT_First },
		{ "Last", eSCT_Last }
	};
	return values;
}

struct SBuildingBlocks_StyleSelectorConditionBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StyleSelectorConditionBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override;

	virtual uint8 CalculateConditionInterests() const
	{
		return 0;
	}

	virtual uint16 CalculateSpecificity() const
	{
		return 0;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const
	{
		return false;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const
	{
		return false;
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const {}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = {};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionBaseDef));
	}

	uint8 m_conditionInterests = 0;
};

struct SBuildingBlocks_StyleConditionListDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StyleConditionListDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleConditionList";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleConditionList").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override;

	bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const;
	uint8 CalculateConditionInterests() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleConditionListDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_StyleConditionListDef, m_name)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("conditions", offsetof(SBuildingBlocks_StyleConditionListDef, m_conditions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StyleConditionListDef));
	}

	DCString m_name;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_conditions;
	uint8 m_conditionInterests = 0;
};

struct SBuildingBlocks_StyleEntryDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StyleEntryDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleEntry";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleEntry").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override;

	bool GetModifiers(
		const CBuildingBlocks_SceneNode& rSceneNode,
		std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
		std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
		std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
		std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
		std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
		std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
		std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
		uint16 priorityOffset,
		uint8 styleInterests) const;

	void ApplyModifiers(
		std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
		std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
		std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
		std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
		std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
		std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
		std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
		uint16 priorityOffset) const;

	void ResetByTag(CBuildingBlocks_SceneNode& rSceneNode, const CTagList& tags) const;
	uint8 GetConditionInterests() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleEntryDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_StyleEntryDef, m_name)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_StyleConditionListDef>>("conditionsList", offsetof(SBuildingBlocks_StyleEntryDef, m_conditionsList)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>>>("modifiers", offsetof(SBuildingBlocks_StyleEntryDef, m_modifiers)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldTransitionBaseDef>>>("transitions", offsetof(SBuildingBlocks_StyleEntryDef, m_transitions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StyleEntryDef));
	}

	DCString m_name;
	DataCoreArray<SBuildingBlocks_StyleConditionListDef> m_conditionsList;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldModifierBaseDef>> m_modifiers;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_FieldTransitionBaseDef>> m_transitions;
	uint8 m_conditionInterests = 0;
	uint16 m_specificity = 0;
};

struct SBuildingBlocks_TextFormatModifierBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_TextFormatModifierBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TextFormatModifierBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_TextFormatModifierBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}
	virtual void ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const {}
	virtual void ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const {}

	virtual const SBuildingBlocks_ColorSolidDef* GetColor() const
	{
		return nullptr;
	}

	virtual EBuildingBlocks_CaseModifierType::Enum GetCaseModifier() const
	{
		return static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TextFormatModifierBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = {};
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_TextFormatModifierBaseDef));
	}
};

struct SBuildingBlocks_BooleanTextFormatModifierDef : public SBuildingBlocks_TextFormatModifierBaseDef
{
	virtual ~SBuildingBlocks_BooleanTextFormatModifierDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BooleanTextFormatModifier";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_BooleanTextFormatModifier").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const override;
	virtual void ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BooleanTextFormatModifierDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksBooleanField::Enum>("field", offsetof(SBuildingBlocks_BooleanTextFormatModifierDef, m_field)),
			SDataCoreFieldDesc::Create<bool>("value", offsetof(SBuildingBlocks_BooleanTextFormatModifierDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_TextFormatModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_BooleanTextFormatModifierDef));
	}

	EBuildingBlocksBooleanField::Enum m_field = static_cast<EBuildingBlocksBooleanField::Enum>(0);
	bool m_value = false;
};

struct SBuildingBlocks_NumberTextFormatModifierDef : public SBuildingBlocks_TextFormatModifierBaseDef
{
	virtual ~SBuildingBlocks_NumberTextFormatModifierDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_NumberTextFormatModifier";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_NumberTextFormatModifier").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const override;
	virtual void ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_NumberTextFormatModifierDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksNumberField::Enum>("field", offsetof(SBuildingBlocks_NumberTextFormatModifierDef, m_field)),
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBuildingBlocks_NumberTextFormatModifierDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_TextFormatModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_NumberTextFormatModifierDef));
	}

	EBuildingBlocksNumberField::Enum m_field = static_cast<EBuildingBlocksNumberField::Enum>(0);
	float m_value = 0.0f;
};

struct SBuildingBlocks_ColorTextFormatModifierDef : public SBuildingBlocks_TextFormatModifierBaseDef
{
	virtual ~SBuildingBlocks_ColorTextFormatModifierDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorTextFormatModifier";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ColorTextFormatModifier").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const override;
	virtual void ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const override;
	virtual const SBuildingBlocks_ColorSolidDef* GetColor() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_ColorTextFormatModifierDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocksColorField::Enum>("field", offsetof(SBuildingBlocks_ColorTextFormatModifierDef, m_field)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorSolidDef>>("value", offsetof(SBuildingBlocks_ColorTextFormatModifierDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_TextFormatModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_ColorTextFormatModifierDef));
	}

	EBuildingBlocksColorField::Enum m_field = static_cast<EBuildingBlocksColorField::Enum>(0);
	DataCoreOptional<SBuildingBlocks_ColorSolidDef> m_value;
};

struct SBuildingBlocks_TextEmphasisModifierListDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_TextEmphasisModifierListDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TextEmphasisModifierList";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_TextEmphasisModifierList").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TextEmphasisModifierListDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>>>("textEmphasis", offsetof(SBuildingBlocks_TextEmphasisModifierListDef, m_textEmphasis)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_TextEmphasisModifierListDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_TextFormatModifierBaseDef>> m_textEmphasis;
};

struct SBuildingBlocks_CaseModifierTextFormatModifierDef : public SBuildingBlocks_TextFormatModifierBaseDef
{
	virtual ~SBuildingBlocks_CaseModifierTextFormatModifierDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_CaseModifierTextFormatModifier";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_CaseModifierTextFormatModifier").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TextFormatModifierBaseDef::TypeNameHash();
	}

	virtual void ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const override {}
	virtual void ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const override {}

	virtual EBuildingBlocks_CaseModifierType::Enum GetCaseModifier() const override
	{
		return m_value;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_CaseModifierTextFormatModifierDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("value", offsetof(SBuildingBlocks_CaseModifierTextFormatModifierDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_TextFormatModifierBase", bDoPostLoad, sizeof(SBuildingBlocks_CaseModifierTextFormatModifierDef));
	}

	EBuildingBlocks_CaseModifierType::Enum m_value = static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);
};

struct SBuildingBlocks_StyleDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_StyleDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Style";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_Style").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	void GetModifiers(
		CBuildingBlocks_SceneNode& rSceneNode,
		std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
		std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
		std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
		std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
		std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
		std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
		std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
		uint16 priorityOffset) const;

	void ResetByTag(CBuildingBlocks_SceneNode& rSceneNode, const CTagList& tags) const;

	static void ApplyStyles(CBuildingBlocks_SceneNode& rSceneNode, bool skipResetTransitions);
	static void ApplyStyles_V1(CBuildingBlocks_SceneNode& rSceneNode);
	static void ApplyStyles_V2(CBuildingBlocks_SceneNode& rSceneNode);
	static void ResetStylesByTag(CBuildingBlocks_SceneNode& rSceneNode, const CTagList& tags);

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_StyleEntryDef>>("entries", offsetof(SBuildingBlocks_StyleDef, m_entries)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>>("colorStyles", offsetof(SBuildingBlocks_StyleDef, m_colorStyles)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_TextEmphasisModifierListDef>>("textFieldModifiers", offsetof(SBuildingBlocks_StyleDef, m_textFieldModifiers)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_StyleDef));
	}

	DataCoreArray<SBuildingBlocks_StyleEntryDef> m_entries;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_ColorBaseDef>> m_colorStyles;
	DataCoreArray<SBuildingBlocks_TextEmphasisModifierListDef> m_textFieldModifiers;
};

struct SBuildingBlocks_DefaultStylesDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_DefaultStylesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_DefaultStyles";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_DefaultStyles").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_DefaultStylesDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_StyleDef>>("sharedStyles", offsetof(SBuildingBlocks_DefaultStylesDef, m_sharedStyles)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_StyleEntryDef>>("entries", offsetof(SBuildingBlocks_DefaultStylesDef, m_entries)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_DefaultStylesDef));
	}

	DataCoreRecordRef<SBuildingBlocks_StyleDef> m_sharedStyles;
	DataCoreArray<SBuildingBlocks_StyleEntryDef> m_entries;
};

struct SBuildingBlocks_BrandStylesDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_BrandStylesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BrandStyles";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_BrandStyles").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BrandStylesDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_StyleDef>>("brandIdentifier", offsetof(SBuildingBlocks_BrandStylesDef, m_brandIdentifier)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_StyleDef>>("sharedStyles", offsetof(SBuildingBlocks_BrandStylesDef, m_sharedStyles)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_StyleEntryDef>>("entries", offsetof(SBuildingBlocks_BrandStylesDef, m_entries)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_BrandStylesDef));
	}

	DataCoreRecordRef<SBuildingBlocks_StyleDef> m_brandIdentifier;
	DataCoreRecordRef<SBuildingBlocks_StyleDef> m_sharedStyles;
	DataCoreArray<SBuildingBlocks_StyleEntryDef> m_entries;
};

void BuildingBlocks_BuildStyleEntryElements(
	const IBuildingBlocksCanvasEnvironment& rEnvironment,
	std::vector<SBuildingBlocks_StyleEntryElement>& rOutElements);

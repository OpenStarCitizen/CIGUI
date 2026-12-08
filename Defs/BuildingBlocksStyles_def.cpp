#include "StdAfx.h"
#include "Defs/BuildingBlocksStyles_def.inl"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksFieldModifiers_def.inl"
#include "Defs/BuildingBlocksFieldTransitions_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "PaintTextFormatDirective.h"
#include <Bindings/BindingsEnums.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryGUID.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryFlashUI/IFlashPlayer.h>
#include <CrySystem/ISystem.h>
#include <CryTags/TagList.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <algorithm>
#include <deque>
#include <stack>

static bool BuildingBlocks_DoesConditionListApply(
	const DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>& rConditions,
	const CBuildingBlocks_SceneNode& rSceneNode)
{
	for (uint32 i = 0; i < rConditions.m_Count; ++i)
	{
		if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = rConditions[i].GetPtr())
		{
			if (!pCondition->ShouldApply(rSceneNode))
			{
				return false;
			}
		}
	}
	return true;
}

static bool BuildingBlocks_HasConditionByTag(
	const DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>& rConditions,
	const CTagList& rTags)
{
	for (uint32 i = 0; i < rConditions.m_Count; ++i)
	{
		if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = rConditions[i].GetPtr())
		{
			if (pCondition->HasConditionByTag(rTags))
			{
				return true;
			}
		}
	}
	return false;
}

struct SBuildingBlocks_StyleSelectorConditionTagDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionTagDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionTag";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionTag").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		return 1;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		return 10;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		const SDCTag* pTag = m_tag.GetRootStruct();
		if (pTag == nullptr)
		{
			return true;
		}
		return rSceneNode.GetStyleTags().HasTag(pTag->tag);
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		const SDCTag* pTag = m_tag.GetRootStruct();
		if (pTag == nullptr)
		{
			return false;
		}
		return tags.HasTag(pTag->tag);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		const SDCTag* pTag = m_tag.GetRootStruct();
		info.Format("Tag EQUAL '%s'", (pTag != nullptr) ? pTag->name.c_str() : "?");
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionTagDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("tag", offsetof(SBuildingBlocks_StyleSelectorConditionTagDef, m_tag)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionTagDef));
	}

	DataCoreRecordRef<SDCTag> m_tag;
};

struct SBuildingBlocks_StyleSelectorConditionNotTagDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionNotTagDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionNotTag";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionNotTag").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		return 1;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		return 0;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		const SDCTag* pTag = m_tag.GetRootStruct();
		if (pTag == nullptr)
		{
			return true;
		}
		return !rSceneNode.GetStyleTags().HasTag(pTag->tag);
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		const SDCTag* pTag = m_tag.GetRootStruct();
		if (pTag == nullptr)
		{
			return false;
		}
		return tags.HasTag(pTag->tag);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		const SDCTag* pTag = m_tag.GetRootStruct();
		info.Format("Tag NOT '%s'", (pTag != nullptr) ? pTag->name.c_str() : "?");
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionNotTagDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("tag", offsetof(SBuildingBlocks_StyleSelectorConditionNotTagDef, m_tag)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionNotTagDef));
	}

	DataCoreRecordRef<SDCTag> m_tag;
};

struct SBuildingBlocks_StyleSelectorConditionAnyOfTagDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionAnyOfTagDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionAnyOfTag";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionAnyOfTag").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		return 1;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		return 10;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		for (uint32 i = 0; i < m_tags.m_Count; ++i)
		{
			if (const SDCTag* pTag = m_tags[i].GetRootStruct())
			{
				if (rSceneNode.GetStyleTags().HasTag(pTag->tag))
				{
					return true;
				}
			}
		}
		return false;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		for (uint32 i = 0; i < m_tags.m_Count; ++i)
		{
			if (const SDCTag* pTag = m_tags[i].GetRootStruct())
			{
				if (tags.HasTag(pTag->tag))
				{
					return true;
				}
			}
		}
		return false;
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Any Of Tag";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionAnyOfTagDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreRecordRef<SDCTag>>>("tags", offsetof(SBuildingBlocks_StyleSelectorConditionAnyOfTagDef, m_tags)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionAnyOfTagDef));
	}

	DataCoreArray<DataCoreRecordRef<SDCTag>> m_tags;
};

struct SBuildingBlocks_StyleSelectorConditionAnyOfConditionDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionAnyOfConditionDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionAnyOfCondition";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionAnyOfCondition").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		uint8 interests = 0;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				interests |= pCondition->CalculateConditionInterests();
			}
		}
		return interests;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		uint16 specificity = 0;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				specificity = std::max(specificity, pCondition->CalculateSpecificity());
			}
		}
		return specificity;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				if (pCondition->ShouldApply(rSceneNode))
				{
					return true;
				}
			}
		}
		return false;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		return BuildingBlocks_HasConditionByTag(m_conditions, tags);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Any Of Condition";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionAnyOfConditionDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("conditions", offsetof(SBuildingBlocks_StyleSelectorConditionAnyOfConditionDef, m_conditions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionAnyOfConditionDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_conditions;
};

struct SBuildingBlocks_StyleSelectorConditionAllOfTagDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionAllOfTagDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionAllOfTag";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionAllOfTag").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		return 1;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		return static_cast<uint16>(10 * m_tags.m_Count);
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		for (uint32 i = 0; i < m_tags.m_Count; ++i)
		{
			if (const SDCTag* pTag = m_tags[i].GetRootStruct())
			{
				if (!rSceneNode.GetStyleTags().HasTag(pTag->tag))
				{
					return false;
				}
			}
		}
		return true;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		for (uint32 i = 0; i < m_tags.m_Count; ++i)
		{
			if (const SDCTag* pTag = m_tags[i].GetRootStruct())
			{
				if (tags.HasTag(pTag->tag))
				{
					return true;
				}
			}
		}
		return false;
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "All Of Tag";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionAllOfTagDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreRecordRef<SDCTag>>>("tags", offsetof(SBuildingBlocks_StyleSelectorConditionAllOfTagDef, m_tags)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionAllOfTagDef));
	}

	DataCoreArray<DataCoreRecordRef<SDCTag>> m_tags;
};

struct SBuildingBlocks_StyleSelectorConditionAllOfConditionDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionAllOfConditionDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionAllOfCondition";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionAllOfCondition").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		uint8 interests = 0;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				interests |= pCondition->CalculateConditionInterests();
			}
		}
		return interests;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		uint16 specificity = 0;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				specificity += pCondition->CalculateSpecificity();
			}
		}
		return specificity;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		return BuildingBlocks_DoesConditionListApply(m_conditions, rSceneNode);
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		return BuildingBlocks_HasConditionByTag(m_conditions, tags);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "All Of Condition";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionAllOfConditionDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("conditions", offsetof(SBuildingBlocks_StyleSelectorConditionAllOfConditionDef, m_conditions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionAllOfConditionDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_conditions;
};

struct SBuildingBlocks_StyleSelectorConditionCountDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionCountDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionCount";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionCount").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		return 32;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		return 10;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		if (m_count == 0)
		{
			return false;
		}

		uint8 index = 0;
		switch (m_type)
		{
		case eSCT_Every:
			for (const CBuildingBlocks_SceneNode* pPrev = rSceneNode.m_prevSiblingNode; pPrev != nullptr; pPrev = pPrev->m_prevSiblingNode)
			{
				++index;
			}
			if (index >= m_offset)
			{
				return ((index - m_offset) % m_count) == 0;
			}
			break;
		case eSCT_First:
			for (const CBuildingBlocks_SceneNode* pPrev = rSceneNode.m_prevSiblingNode; pPrev != nullptr; pPrev = pPrev->m_prevSiblingNode)
			{
				++index;
			}
			if (index >= m_offset)
			{
				return (index - m_offset) < m_count;
			}
			break;
		case eSCT_Last:
			for (const CBuildingBlocks_SceneNode* pNext = rSceneNode.m_siblingNode; pNext != nullptr; pNext = pNext->m_siblingNode)
			{
				++index;
			}
			if (index >= m_offset)
			{
				return (index - m_offset) < m_count;
			}
			break;
		default:
			break;
		}
		return false;
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Count";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionCountDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_StyleCountType>("type", offsetof(SBuildingBlocks_StyleSelectorConditionCountDef, m_type)),
			SDataCoreFieldDesc::Create<uint8>("count", offsetof(SBuildingBlocks_StyleSelectorConditionCountDef, m_count)),
			SDataCoreFieldDesc::Create<uint8>("offset", offsetof(SBuildingBlocks_StyleSelectorConditionCountDef, m_offset)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionCountDef));
	}

	EBuildingBlocks_StyleCountType m_type = eSCT_Every;
	uint8 m_count = 0;
	uint8 m_offset = 0;
};

struct SBuildingBlocks_StyleSelectorConditionAncestorDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionAncestorDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionAncestor";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionAncestor").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		uint8 interests = 32;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				const uint8 childInterests = pCondition->CalculateConditionInterests();
				if ((childInterests & 7) != 0)
				{
					interests |= 6;
				}
				interests |= (childInterests & 0x60);
			}
		}
		return interests;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		uint16 specificity = 0;
		for (uint32 i = 0; i < m_breakConditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_breakConditions[i].GetPtr())
			{
				specificity += pCondition->CalculateSpecificity();
			}
		}
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				specificity += pCondition->CalculateSpecificity();
			}
		}
		return specificity;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		const CBuildingBlocks_SceneNode* pParent = rSceneNode.m_parentNode;
		if (m_breakConditions.m_Count != 0)
		{
			while (pParent != nullptr)
			{
				if (BuildingBlocks_DoesConditionListApply(m_breakConditions, *pParent))
				{
					return BuildingBlocks_DoesConditionListApply(m_conditions, *pParent);
				}
				pParent = pParent->m_parentNode;
			}
		}
		else
		{
			while (pParent != nullptr)
			{
				if (BuildingBlocks_DoesConditionListApply(m_conditions, *pParent))
				{
					return true;
				}
				pParent = pParent->m_parentNode;
			}
		}
		return false;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		if (BuildingBlocks_HasConditionByTag(m_breakConditions, tags))
		{
			return true;
		}
		return BuildingBlocks_HasConditionByTag(m_conditions, tags);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Ancestor";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionAncestorDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("breakConditions", offsetof(SBuildingBlocks_StyleSelectorConditionAncestorDef, m_breakConditions)),
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("conditions", offsetof(SBuildingBlocks_StyleSelectorConditionAncestorDef, m_conditions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionAncestorDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_breakConditions;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_conditions;
};

struct SBuildingBlocks_StyleSelectorConditionParentDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionParentDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionParent";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionParent").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		uint8 interests = 32;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				const uint8 childInterests = pCondition->CalculateConditionInterests();
				if ((childInterests & 1) != 0)
				{
					interests |= 4;
				}
				if ((childInterests & 6) != 0)
				{
					interests |= 2;
				}
				interests |= (childInterests & 0x60);
			}
		}
		return interests;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		uint16 specificity = 0;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				specificity += pCondition->CalculateSpecificity();
			}
		}
		return specificity;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		if (rSceneNode.m_parentNode != nullptr)
		{
			return BuildingBlocks_DoesConditionListApply(m_conditions, *rSceneNode.m_parentNode);
		}
		return false;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		return BuildingBlocks_HasConditionByTag(m_conditions, tags);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Parent";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionParentDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("conditions", offsetof(SBuildingBlocks_StyleSelectorConditionParentDef, m_conditions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionParentDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_conditions;
};

struct SBuildingBlocks_StyleSelectorConditionChildDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionChildDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionChild";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionChild").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		uint8 interests = 32;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				const uint8 childInterests = pCondition->CalculateConditionInterests();
				if ((childInterests & 1) != 0)
				{
					interests |= 8;
				}
				if ((childInterests & 8) != 0)
				{
					interests |= 16;
				}
				interests |= (childInterests & 0x60);
			}
		}
		return interests;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		uint16 specificity = 0;
		for (uint32 i = 0; i < m_conditions.m_Count; ++i)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
			{
				specificity += pCondition->CalculateSpecificity();
			}
		}
		return specificity;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		for (const CBuildingBlocks_SceneNode* pChild = rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			if (BuildingBlocks_DoesConditionListApply(m_conditions, *pChild))
			{
				return true;
			}
		}
		return false;
	}

	virtual bool HasConditionByTag(const CTagList& tags) const override
	{
		return BuildingBlocks_HasConditionByTag(m_conditions, tags);
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Child";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionChildDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>>>("conditions", offsetof(SBuildingBlocks_StyleSelectorConditionChildDef, m_conditions)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionChildDef));
	}

	DataCoreArray<DataCoreOptional<SBuildingBlocks_StyleSelectorConditionBaseDef>> m_conditions;
};

struct SBuildingBlocks_StyleSelectorConditionTypeDef : public SBuildingBlocks_StyleSelectorConditionBaseDef
{
	virtual ~SBuildingBlocks_StyleSelectorConditionTypeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StyleSelectorConditionType";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_StyleSelectorConditionType").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_StyleSelectorConditionBaseDef::TypeNameHash();
	}

	virtual uint8 CalculateConditionInterests() const override
	{
		return 64;
	}

	virtual uint16 CalculateSpecificity() const override
	{
		return 1;
	}

	virtual bool ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const override
	{
		return rSceneNode.m_rDef->GetWidgetType() == m_type;
	}

	virtual void DebugGUI_FetchInfo(CryStringT<char>& info) const override
	{
		info = "Type";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_StyleSelectorConditionTypeDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_WidgetType>("type", offsetof(SBuildingBlocks_StyleSelectorConditionTypeDef, m_type)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_StyleSelectorConditionBase", bDoPostLoad, sizeof(SBuildingBlocks_StyleSelectorConditionTypeDef));
	}

	EBuildingBlocks_WidgetType m_type = static_cast<EBuildingBlocks_WidgetType>(0);
};

void SBuildingBlocks_StyleSelectorConditionBaseDef::PostLoad()
{
	m_conditionInterests = CalculateConditionInterests();
}

bool SBuildingBlocks_StyleConditionListDef::ShouldApply(const CBuildingBlocks_SceneNode& rSceneNode) const
{
	return BuildingBlocks_DoesConditionListApply(m_conditions, rSceneNode);
}

void SBuildingBlocks_StyleConditionListDef::PostLoad()
{
	m_conditionInterests = CalculateConditionInterests();
}

uint8 SBuildingBlocks_StyleConditionListDef::CalculateConditionInterests() const
{
	uint8 interests = 0;
	for (uint32 i = 0; i < m_conditions.m_Count; ++i)
	{
		if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = m_conditions[i].GetPtr())
		{
			interests |= pCondition->CalculateConditionInterests();
		}
	}
	return interests;
}

void SBuildingBlocks_StyleEntryDef::PostLoad()
{
	for (uint32 i = 0; i < m_conditionsList.m_Count; ++i)
	{
		const SBuildingBlocks_StyleConditionListDef& rConditionList = m_conditionsList[i];
		uint16 specificity = 0;
		uint8 interests = 0;
		for (uint32 j = 0; j < rConditionList.m_conditions.m_Count; ++j)
		{
			if (const SBuildingBlocks_StyleSelectorConditionBaseDef* pCondition = rConditionList.m_conditions[j].GetPtr())
			{
				specificity += pCondition->CalculateSpecificity();
				interests |= pCondition->CalculateConditionInterests();
			}
		}
		m_specificity = std::max(m_specificity, specificity);
		m_conditionInterests |= interests;
	}
}

bool SBuildingBlocks_StyleEntryDef::GetModifiers(
	const CBuildingBlocks_SceneNode& rSceneNode,
	std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
	std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
	std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
	std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
	std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
	std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
	uint16 priorityOffset,
	uint8 styleInterests) const
{
	if (m_modifiers.m_Count == 0 && m_transitions.m_Count == 0)
	{
		return false;
	}

	if (m_conditionsList.m_Count != 0)
	{
		bool matched = false;
		for (uint32 i = 0; i < m_conditionsList.m_Count; ++i)
		{
			const SBuildingBlocks_StyleConditionListDef& rConditionList = m_conditionsList[i];
			if (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles >= 2 && (styleInterests & rConditionList.m_conditionInterests) == 0)
			{
				continue;
			}
			if (BuildingBlocks_DoesConditionListApply(rConditionList.m_conditions, rSceneNode))
			{
				matched = true;
				break;
			}
		}
		if (!matched)
		{
			return false;
		}
	}

	ApplyModifiers(bD, iD, nD, sD, lD, cD, mM, priorityOffset);
	return true;
}

void SBuildingBlocks_StyleEntryDef::ApplyModifiers(
	std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
	std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
	std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
	std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
	std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
	std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
	uint16 priorityOffset) const
{
	const uint16 priority = static_cast<uint16>(m_specificity + priorityOffset);
	for (uint32 i = 0; i < m_transitions.m_Count; ++i)
	{
		if (const SBuildingBlocks_FieldTransitionBaseDef* pTransition = m_transitions[i].GetPtr())
		{
			const EBindingsVariantType type = pTransition->GetType();
			if (type == eBVT_Number)
			{
				pTransition->AddToNumberFieldStyleData(nD, priority);
			}
			else if (type == eBVT_Color)
			{
				pTransition->AddToColorFieldStyleData(cD, priority);
			}
		}
	}

	for (uint32 i = 0; i < m_modifiers.m_Count; ++i)
	{
		if (const SBuildingBlocks_FieldModifierBaseDef* pModifier = m_modifiers[i].GetPtr())
		{
			switch (pModifier->GetType())
			{
			case eBVT_Boolean:
				pModifier->AddToBooleanFieldStyleData(bD, priority);
				break;
			case eBVT_Integer:
				pModifier->AddToIntegerFieldStyleData(iD, priority);
				break;
			case eBVT_Number:
				pModifier->AddToNumberFieldStyleData(nD, priority);
				break;
			case eBVT_String:
				pModifier->AddToStringFieldStyleData(sD, priority);
				break;
			case eBVT_Localization:
				pModifier->AddToLocalizationFieldStyleData(lD, priority);
				break;
			case eBVT_Color:
				pModifier->AddToColorFieldStyleData(cD, priority);
				break;
			default:
				mM.push_back(pModifier);
				break;
			}
		}
	}
}

void SBuildingBlocks_StyleEntryDef::ResetByTag(CBuildingBlocks_SceneNode& rSceneNode, const CTagList& tags) const
{
	if (m_modifiers.m_Count == 0 || m_conditionsList.m_Count == 0)
	{
		return;
	}

	bool matched = false;
	for (uint32 i = 0; i < m_conditionsList.m_Count; ++i)
	{
		const SBuildingBlocks_StyleConditionListDef& rConditionList = m_conditionsList[i];
		if (BuildingBlocks_HasConditionByTag(rConditionList.m_conditions, tags)
			&& BuildingBlocks_DoesConditionListApply(rConditionList.m_conditions, rSceneNode))
		{
			matched = true;
			break;
		}
	}

	if (!matched)
	{
		return;
	}

	for (uint32 i = 0; i < m_modifiers.m_Count; ++i)
	{
		if (const SBuildingBlocks_FieldModifierBaseDef* pModifier = m_modifiers[i].GetPtr())
		{
			if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 5)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_LOG,
					"[BuildingBlocks] %s : V0 - ResetModifier %016llu on '%s'",
					"SBuildingBlocks_StyleEntryDef::ResetByTag",
					reinterpret_cast<unsigned long long>(pModifier),
					rSceneNode.GetName());
			}
			pModifier->ResetModifier(rSceneNode);
		}
	}
}

uint8 SBuildingBlocks_StyleEntryDef::GetConditionInterests() const
{
	return m_conditionInterests;
}

static void GetStyleModifiers(
	const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEntryArray,
	CBuildingBlocks_SceneNode& rSceneNode,
	std::vector<const SBuildingBlocks_StyleEntryDef*>& rOUT_appliedStyleEntries,
	std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
	std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
	std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
	std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
	std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
	std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
	uint16 priorityOffset)
{
	for (uint32 i = 0; i < rEntryArray.m_Count; ++i)
	{
		const SBuildingBlocks_StyleEntryDef& rEntry = rEntryArray[i];
		if (rEntry.GetModifiers(rSceneNode, bD, iD, nD, sD, lD, cD, mM, priorityOffset, 0xFF))
		{
			rOUT_appliedStyleEntries.push_back(&rEntry);
		}
	}
}

void SBuildingBlocks_StyleDef::GetModifiers(
	CBuildingBlocks_SceneNode& rSceneNode,
	std::array<SBuildingBlocks_FieldStyleData, 84>& bD,
	std::array<SBuildingBlocks_FieldStyleData, 66>& iD,
	std::array<SBuildingBlocks_FieldStyleData, 147>& nD,
	std::array<SBuildingBlocks_FieldStyleData, 57>& sD,
	std::array<SBuildingBlocks_FieldStyleData, 12>& lD,
	std::array<SBuildingBlocks_FieldStyleData, 27>& cD,
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>>& mM,
	uint16 priorityOffset) const
{
	GetStyleModifiers(m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, mM, priorityOffset);
}

void SBuildingBlocks_StyleDef::ResetByTag(CBuildingBlocks_SceneNode& rSceneNode, const CTagList& tags) const
{
	for (uint32 i = 0; i < m_entries.m_Count; ++i)
	{
		m_entries[i].ResetByTag(rSceneNode, tags);
	}
}

void SBuildingBlocks_StyleDef::ApplyStyles(CBuildingBlocks_SceneNode& rSceneNode, bool skipResetTransitions)
{
	if (!skipResetTransitions)
	{
		if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 5)
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_LOG,
				"[BuildingBlocks] %s : V0 - ClearTransitions on '%s'",
				"SBuildingBlocks_StyleDef::ApplyStyles",
				rSceneNode.GetName());
		}
		rSceneNode.ClearTransitions();
	}

	IBuildingBlocksCanvasEnvironment* pEnvironment = rSceneNode.GetEnvironment();
	const SBuildingBlocks_StyleDef* pStyleDef = pEnvironment->GetStyleDef();
	const CryGUID styleDefGUID = pEnvironment->GetStyleDefGUID();
	const bool hasStyleDefGUID = !styleDefGUID.IsNull();

	std::array<SBuildingBlocks_FieldStyleData, 84> bD = {};
	std::array<SBuildingBlocks_FieldStyleData, 66> iD = {};
	std::array<SBuildingBlocks_FieldStyleData, 147> nD = {};
	std::array<SBuildingBlocks_FieldStyleData, 57> sD = {};
	std::array<SBuildingBlocks_FieldStyleData, 12> lD = {};
	std::array<SBuildingBlocks_FieldStyleData, 27> cD = {};
	std::vector<const SBuildingBlocks_FieldTransitionBaseDef*, TempAllocator<const SBuildingBlocks_FieldTransitionBaseDef*>> transitions;
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>> miscModifiers;

	for (const SBuildingBlocks_StyleEntryDef* pAppliedEntry : rSceneNode.m_appliedStyleEntries)
	{
		if (pAppliedEntry->m_conditionsList.m_Count != 0)
		{
			bool anyConditionApplied = false;
			for (uint32 i = 0; i < pAppliedEntry->m_conditionsList.m_Count; ++i)
			{
				if (BuildingBlocks_DoesConditionListApply(pAppliedEntry->m_conditionsList[i].m_conditions, rSceneNode))
				{
					anyConditionApplied = true;
					break;
				}
			}
			if (!anyConditionApplied)
			{
				for (uint32 i = 0; i < pAppliedEntry->m_modifiers.m_Count; ++i)
				{
					if (const SBuildingBlocks_FieldModifierBaseDef* pModifier = pAppliedEntry->m_modifiers[i].GetPtr())
					{
						pModifier->ResetModifier(rSceneNode);
					}
				}
			}
		}
	}
	rSceneNode.m_appliedStyleEntries.clear();

	uint16 priorityOffset = 0;
	if (pStyleDef != nullptr)
	{
		pStyleDef->GetModifiers(rSceneNode, bD, iD, nD, sD, lD, cD, miscModifiers, 0);
	}

	while (pEnvironment != nullptr)
	{
		const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEmbeddedStyles = pEnvironment->GetEmbeddedStyles();
		if (rEmbeddedStyles.m_Count != 0)
		{
			priorityOffset += 100;
			GetStyleModifiers(rEmbeddedStyles, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
		}

		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pEnvironment->GetBrandStyles();
		bool matchedBrand = false;
		if (hasStyleDefGUID && rBrandStyles.m_Count != 0)
		{
			for (uint32 i = rBrandStyles.m_Count; i > 0; --i)
			{
				const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i - 1];
				if (rBrandStyle.m_brandIdentifier.GetRootStruct() != nullptr && rBrandStyle.m_brandIdentifier.GetGUID() == styleDefGUID)
				{
					matchedBrand = true;
					if (rBrandStyle.m_sharedStyles.GetRootStruct() != nullptr || rBrandStyle.m_entries.m_Count != 0)
					{
						priorityOffset += 100;
					}
					if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rBrandStyle.m_sharedStyles.GetRootStruct())
					{
						if (rBrandStyle.m_sharedStyles.GetGUID() != styleDefGUID)
						{
							pSharedStyleDef->GetModifiers(rSceneNode, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
						}
					}
					GetStyleModifiers(rBrandStyle.m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
					break;
				}
			}
		}

		if (!matchedBrand)
		{
			const SBuildingBlocks_DefaultStylesDef& rDefaultStyles = pEnvironment->GetDefaultStyles();
			if (rDefaultStyles.m_sharedStyles.GetRootStruct() != nullptr || rDefaultStyles.m_entries.m_Count != 0)
			{
				priorityOffset += 100;
			}
			if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rDefaultStyles.m_sharedStyles.GetRootStruct())
			{
				if (!hasStyleDefGUID || rDefaultStyles.m_sharedStyles.GetGUID() != styleDefGUID)
				{
					pSharedStyleDef->GetModifiers(rSceneNode, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
				}
			}
			GetStyleModifiers(rDefaultStyles.m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
		}

		pEnvironment = pEnvironment->GetParentEnvironment();
	}

	for (const SBuildingBlocks_FieldStyleData& rFieldData : bD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : iD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : nD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : sD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : lD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : cD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}

	for (const SBuildingBlocks_FieldModifierBaseDef* pModifier : miscModifiers)
	{
		if (pModifier != nullptr)
		{
			pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldTransitionBaseDef* pTransition : transitions)
	{
		if (pTransition != nullptr)
		{
			pTransition->InitializeTransition(rSceneNode);
		}
	}
}

void SBuildingBlocks_StyleDef::ApplyStyles_V1(CBuildingBlocks_SceneNode& rSceneNode)
{
	IBuildingBlocksCanvasEnvironment* pEnvironment = rSceneNode.GetEnvironment();
	const CryGUID styleDefGUID = pEnvironment->GetStyleDefGUID();
	const bool hasStyleDefGUID = !styleDefGUID.IsNull();

	std::array<SBuildingBlocks_FieldStyleData, 84> bD = {};
	std::array<SBuildingBlocks_FieldStyleData, 66> iD = {};
	std::array<SBuildingBlocks_FieldStyleData, 147> nD = {};
	std::array<SBuildingBlocks_FieldStyleData, 57> sD = {};
	std::array<SBuildingBlocks_FieldStyleData, 12> lD = {};
	std::array<SBuildingBlocks_FieldStyleData, 27> cD = {};
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>> miscModifiers;

	uint16 priorityOffset = 0;
	if (const SBuildingBlocks_StyleDef* pStyleDef = pEnvironment->GetStyleDef())
	{
		GetStyleModifiers(pStyleDef->m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, 0);
	}

	do
	{
		const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEmbeddedStyles = pEnvironment->GetEmbeddedStyles();
		if (rEmbeddedStyles.m_Count != 0)
		{
			priorityOffset += 100;
			GetStyleModifiers(rEmbeddedStyles, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
		}

		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pEnvironment->GetBrandStyles();
		bool matchedBrand = false;
		if (hasStyleDefGUID && rBrandStyles.m_Count != 0)
		{
			for (uint32 i = rBrandStyles.m_Count; i > 0; --i)
			{
				const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i - 1];
				if (rBrandStyle.m_brandIdentifier.GetRootStruct() != nullptr && rBrandStyle.m_brandIdentifier.GetGUID() == styleDefGUID)
				{
					matchedBrand = true;
					if (rBrandStyle.m_sharedStyles.GetRootStruct() != nullptr || rBrandStyle.m_entries.m_Count != 0)
					{
						priorityOffset += 100;
					}
					if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rBrandStyle.m_sharedStyles.GetRootStruct())
					{
						if (rBrandStyle.m_sharedStyles.GetGUID() != styleDefGUID)
						{
							GetStyleModifiers(pSharedStyleDef->m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
						}
					}
					GetStyleModifiers(rBrandStyle.m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
					break;
				}
			}
		}

		if (!matchedBrand)
		{
			const SBuildingBlocks_DefaultStylesDef& rDefaultStyles = pEnvironment->GetDefaultStyles();
			if (rDefaultStyles.m_sharedStyles.GetRootStruct() != nullptr || rDefaultStyles.m_entries.m_Count != 0)
			{
				priorityOffset += 100;
			}
			if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rDefaultStyles.m_sharedStyles.GetRootStruct())
			{
				if (!hasStyleDefGUID || rDefaultStyles.m_sharedStyles.GetGUID() != styleDefGUID)
				{
					GetStyleModifiers(pSharedStyleDef->m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
				}
			}
			GetStyleModifiers(rDefaultStyles.m_entries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
		}

		pEnvironment = pEnvironment->GetParentEnvironment();
	}
	while (pEnvironment != nullptr);

	std::stack<const CBuildingBlocks_SceneNode*, std::deque<const CBuildingBlocks_SceneNode*, TempAllocator<const CBuildingBlocks_SceneNode*>>> inlineStyleNodes;
	for (const CBuildingBlocks_SceneNode* pNode = &rSceneNode; pNode != nullptr; pNode = pNode->m_parentNode)
	{
		if (pNode->m_rDef->m_inlineStyles.m_Count != 0)
		{
			inlineStyleNodes.push(pNode);
		}
	}

	while (!inlineStyleNodes.empty())
	{
		const CBuildingBlocks_SceneNode* pNode = inlineStyleNodes.top();
		inlineStyleNodes.pop();
		priorityOffset += 100;
		GetStyleModifiers(pNode->m_rDef->m_inlineStyles, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
	}

	std::vector<const SBuildingBlocks_FieldTransitionBaseDef*, TempAllocator<const SBuildingBlocks_FieldTransitionBaseDef*>> transitions;
	for (const SBuildingBlocks_FieldStyleData& rFieldData : bD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : iD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : nD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : sD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : lD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldStyleData& rFieldData : cD)
	{
		if (rFieldData.m_pTransition != nullptr)
		{
			rFieldData.m_pTransition->ApplyTransition(rSceneNode);
			transitions.push_back(rFieldData.m_pTransition);
		}
		if (rFieldData.m_pModifier != nullptr)
		{
			rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
		}
	}

	for (const SBuildingBlocks_FieldModifierBaseDef* pModifier : miscModifiers)
	{
		if (pModifier != nullptr)
		{
			pModifier->ApplyStyleModifier(rSceneNode);
		}
	}
	for (const SBuildingBlocks_FieldTransitionBaseDef* pTransition : transitions)
	{
		if (pTransition != nullptr)
		{
			pTransition->InitializeTransition(rSceneNode);
		}
	}
}

void SBuildingBlocks_StyleDef::ApplyStyles_V2(CBuildingBlocks_SceneNode& rSceneNode)
{
	const IBuildingBlocksCanvasEnvironment* pEnvironment = rSceneNode.GetEnvironment();
	const std::vector<SBuildingBlocks_StyleEntryElement>& rStyleEntryElements = pEnvironment->GetStyleEntryElements();
	const std::vector<const DataCoreArray<SBuildingBlocks_StyleEntryDef>*>& rInlineStyles = rSceneNode.GetInlineStyles();
	if (rStyleEntryElements.empty() && rInlineStyles.empty())
	{
		return;
	}

	CRY_ASSERT_MESSAGE(
		rStyleEntryElements.size() < CBuildingBlocks_SceneNode::s_kMaximumRules,
		"[BuildingBlocks] %s : Number of rules exceed storage for %s",
		"SBuildingBlocks_StyleDef::ApplyStyles_V2",
		rSceneNode.GetName());

	std::array<SBuildingBlocks_FieldStyleData, 84> bD = {};
	std::array<SBuildingBlocks_FieldStyleData, 66> iD = {};
	std::array<SBuildingBlocks_FieldStyleData, 147> nD = {};
	std::array<SBuildingBlocks_FieldStyleData, 57> sD = {};
	std::array<SBuildingBlocks_FieldStyleData, 12> lD = {};
	std::array<SBuildingBlocks_FieldStyleData, 27> cD = {};
	std::vector<const SBuildingBlocks_FieldModifierBaseDef*, TempAllocator<const SBuildingBlocks_FieldModifierBaseDef*>> miscModifiers;

	size_t ruleIndex = 0;
	for (const SBuildingBlocks_StyleEntryElement& rElement : rStyleEntryElements)
	{
		uint8 styleInterests = rSceneNode.GetStyleConditionInterests();
		if (g_pCIGUICVars->ui_buildingBlocks.optimizedStyles == 2 && rElement.m_hasDependencies)
		{
			styleInterests = 0xFF;
		}

		const SBuildingBlocks_StyleEntryDef* pEntryDef = rElement.m_pEntryDef;
		if ((styleInterests & pEntryDef->m_conditionInterests) != 0)
		{
			const bool applied = pEntryDef->GetModifiers(
				rSceneNode,
				bD,
				iD,
				nD,
				sD,
				lD,
				cD,
				miscModifiers,
				rElement.m_conditionPriority,
				styleInterests);
			if (applied)
			{
				rSceneNode.m_appliedStyleEntries.push_back(pEntryDef);
			}
			if (rElement.m_hasDependencies)
			{
				rSceneNode.SetDependentStyleRulesApplies(ruleIndex, applied);
			}
		}
		else if (rElement.m_hasDependencies && rSceneNode.GetDependentStyleRulesApplies(ruleIndex))
		{
			pEntryDef->ApplyModifiers(bD, iD, nD, sD, lD, cD, miscModifiers, rElement.m_conditionPriority);
			if (std::find(rSceneNode.m_appliedStyleEntries.begin(), rSceneNode.m_appliedStyleEntries.end(), pEntryDef) == rSceneNode.m_appliedStyleEntries.end())
			{
				rSceneNode.m_appliedStyleEntries.push_back(pEntryDef);
			}
		}

		++ruleIndex;
		if (ruleIndex >= CBuildingBlocks_SceneNode::s_kMaximumRules)
		{
			CRY_DATA_ASSERT_MESSAGE(
				rSceneNode.Development_GetAssetName(),
				EDevTeam::UI,
				false,
				"[BuildingBlocks] Maximum number of styles of %zu, reached for '%s'",
				CBuildingBlocks_SceneNode::s_kMaximumRules,
				rSceneNode.GetName());
			break;
		}
	}

	uint16 priorityOffset = rStyleEntryElements.empty() ? 0 : rStyleEntryElements.back().m_conditionPriority;
	for (const DataCoreArray<SBuildingBlocks_StyleEntryDef>* pInlineEntries : rInlineStyles)
	{
		priorityOffset += 100;
		GetStyleModifiers(*pInlineEntries, rSceneNode, rSceneNode.m_appliedStyleEntries, bD, iD, nD, sD, lD, cD, miscModifiers, priorityOffset);
	}

	if (!rSceneNode.m_appliedStyleEntries.empty())
	{
		std::vector<const SBuildingBlocks_FieldTransitionBaseDef*, TempAllocator<const SBuildingBlocks_FieldTransitionBaseDef*>> transitions;
		for (const SBuildingBlocks_FieldStyleData& rFieldData : bD)
		{
			if (rFieldData.m_pTransition != nullptr)
			{
				rFieldData.m_pTransition->ApplyTransition(rSceneNode);
				transitions.push_back(rFieldData.m_pTransition);
			}
			if (rFieldData.m_pModifier != nullptr)
			{
				rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
			}
		}
		for (const SBuildingBlocks_FieldStyleData& rFieldData : iD)
		{
			if (rFieldData.m_pTransition != nullptr)
			{
				rFieldData.m_pTransition->ApplyTransition(rSceneNode);
				transitions.push_back(rFieldData.m_pTransition);
			}
			if (rFieldData.m_pModifier != nullptr)
			{
				rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
			}
		}
		for (const SBuildingBlocks_FieldStyleData& rFieldData : nD)
		{
			if (rFieldData.m_pTransition != nullptr)
			{
				rFieldData.m_pTransition->ApplyTransition(rSceneNode);
				transitions.push_back(rFieldData.m_pTransition);
			}
			if (rFieldData.m_pModifier != nullptr)
			{
				rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
			}
		}
		for (const SBuildingBlocks_FieldStyleData& rFieldData : sD)
		{
			if (rFieldData.m_pTransition != nullptr)
			{
				rFieldData.m_pTransition->ApplyTransition(rSceneNode);
				transitions.push_back(rFieldData.m_pTransition);
			}
			if (rFieldData.m_pModifier != nullptr)
			{
				rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
			}
		}
		for (const SBuildingBlocks_FieldStyleData& rFieldData : lD)
		{
			if (rFieldData.m_pTransition != nullptr)
			{
				rFieldData.m_pTransition->ApplyTransition(rSceneNode);
				transitions.push_back(rFieldData.m_pTransition);
			}
			if (rFieldData.m_pModifier != nullptr)
			{
				rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
			}
		}
		for (const SBuildingBlocks_FieldStyleData& rFieldData : cD)
		{
			if (rFieldData.m_pTransition != nullptr)
			{
				rFieldData.m_pTransition->ApplyTransition(rSceneNode);
				transitions.push_back(rFieldData.m_pTransition);
			}
			if (rFieldData.m_pModifier != nullptr)
			{
				rFieldData.m_pModifier->ApplyStyleModifier(rSceneNode);
			}
		}

		for (const SBuildingBlocks_FieldModifierBaseDef* pModifier : miscModifiers)
		{
			if (pModifier != nullptr)
			{
				pModifier->ApplyStyleModifier(rSceneNode);
			}
		}
		for (const SBuildingBlocks_FieldTransitionBaseDef* pTransition : transitions)
		{
			if (pTransition != nullptr)
			{
				pTransition->InitializeTransition(rSceneNode);
			}
		}
	}
}

void SBuildingBlocks_StyleDef::ResetStylesByTag(CBuildingBlocks_SceneNode& rSceneNode, const CTagList& tags)
{
	IBuildingBlocksCanvasEnvironment* pEnvironment = rSceneNode.GetEnvironment();
	const SBuildingBlocks_StyleDef* pStyleDef = pEnvironment->GetStyleDef();
	const CryGUID styleDefGUID = pEnvironment->GetStyleDefGUID();
	const bool hasStyleDefGUID = !styleDefGUID.IsNull();

	if (pStyleDef != nullptr)
	{
		pStyleDef->ResetByTag(rSceneNode, tags);
	}

	while (pEnvironment != nullptr)
	{
		const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEmbeddedStyles = pEnvironment->GetEmbeddedStyles();
		for (uint32 i = 0; i < rEmbeddedStyles.m_Count; ++i)
		{
			rEmbeddedStyles[i].ResetByTag(rSceneNode, tags);
		}

		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pEnvironment->GetBrandStyles();
		bool matchedBrand = false;
		if (hasStyleDefGUID && rBrandStyles.m_Count != 0)
		{
			for (uint32 i = rBrandStyles.m_Count; i > 0; --i)
			{
				const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i - 1];
				if (rBrandStyle.m_brandIdentifier.GetRootStruct() != nullptr && rBrandStyle.m_brandIdentifier.GetGUID() == styleDefGUID)
				{
					matchedBrand = true;
					if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rBrandStyle.m_sharedStyles.GetRootStruct())
					{
						if (rBrandStyle.m_sharedStyles.GetGUID() != styleDefGUID)
						{
							pSharedStyleDef->ResetByTag(rSceneNode, tags);
						}
					}
					for (uint32 j = 0; j < rBrandStyle.m_entries.m_Count; ++j)
					{
						rBrandStyle.m_entries[j].ResetByTag(rSceneNode, tags);
					}
					break;
				}
			}
		}

		if (!matchedBrand)
		{
			const SBuildingBlocks_DefaultStylesDef& rDefaultStyles = pEnvironment->GetDefaultStyles();
			if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rDefaultStyles.m_sharedStyles.GetRootStruct())
			{
				if (!hasStyleDefGUID || rDefaultStyles.m_sharedStyles.GetGUID() != styleDefGUID)
				{
					pSharedStyleDef->ResetByTag(rSceneNode, tags);
				}
			}
			for (uint32 j = 0; j < rDefaultStyles.m_entries.m_Count; ++j)
			{
				rDefaultStyles.m_entries[j].ResetByTag(rSceneNode, tags);
			}
		}

		pEnvironment = pEnvironment->GetParentEnvironment();
	}
}

void SBuildingBlocks_BooleanTextFormatModifierDef::ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const
{
	const wchar_t* trueDirective = nullptr;
	const wchar_t* falseDirective = nullptr;

	switch (m_field)
	{
	case EBuildingBlocksBooleanField::TextBold:
		trueDirective = L"bold(true)";
		falseDirective = L"bold(false)";
		break;
	case EBuildingBlocksBooleanField::TextItalic:
		trueDirective = L"skew(0.1);scale(0.99,1.0)";
		falseDirective = L"skew(0);scale(1.0,1.0)";
		break;
	case EBuildingBlocksBooleanField::TextKerning:
		trueDirective = L"kern(true)";
		falseDirective = L"kern(false)";
		break;
	case EBuildingBlocksBooleanField::TextUnderline:
		trueDirective = L"under(true)";
		falseDirective = L"under(false)";
		break;
	default:
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] SBuildingBlocks_BooleanTextFormatModifierDef : Invalid field input into section text formatting");
		return;
	}

	pPaintFormatDirective->PushDirective(m_value ? trueDirective : falseDirective);
}

void SBuildingBlocks_BooleanTextFormatModifierDef::ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const
{
	switch (m_field)
	{
	case EBuildingBlocksBooleanField::TextBold:
		{
			SFlashVarValue forceBold;
			if (!objectPtr->GetMember("forcebold", forceBold) || !forceBold.GetBool())
			{
				objectPtr->SetMember("bold", SFlashVarValue(m_value));
			}
		}
		break;
	case EBuildingBlocksBooleanField::TextItalic:
		objectPtr->SetMember("italic", SFlashVarValue(m_value));
		break;
	case EBuildingBlocksBooleanField::TextKerning:
		objectPtr->SetMember("kerning", SFlashVarValue(m_value));
		break;
	case EBuildingBlocksBooleanField::TextUnderline:
		objectPtr->SetMember("underline", SFlashVarValue(m_value));
		break;
	default:
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] SBuildingBlocks_BooleanTextFormatModifierDef : Invalid field input into section text formatting");
		break;
	}
}

void SBuildingBlocks_NumberTextFormatModifierDef::ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const
{
	CryStringT<wchar_t> directive;
	switch (m_field)
	{
	case EBuildingBlocksNumberField::Alpha:
		directive = cig::FormatString(L"alpha(%i)", static_cast<int>(static_cast<uint8>(m_value * 255.0f)));
		break;
	case EBuildingBlocksNumberField::FontSize:
		directive = cig::FormatString(L"size(%.1f)", m_value);
		break;
	case EBuildingBlocksNumberField::LetterSpacing:
		directive = cig::FormatString(L"track(%.1f)", m_value);
		break;
	default:
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] SBuildingBlocks_NumberTextFormatModifierDef : Invalid field input into section text formatting");
		return;
	}

	pPaintFormatDirective->PushDirective(directive);
}

void SBuildingBlocks_NumberTextFormatModifierDef::ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const
{
	switch (m_field)
	{
	case EBuildingBlocksNumberField::Alpha:
		objectPtr->SetMember("alpha", SFlashVarValue(m_value * 100.0f));
		break;
	case EBuildingBlocksNumberField::FontSize:
		objectPtr->SetMember("size", SFlashVarValue(m_value));
		break;
	case EBuildingBlocksNumberField::LetterSpacing:
		objectPtr->SetMember("letterSpacing", SFlashVarValue(m_value));
		break;
	default:
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] SBuildingBlocks_NumberTextFormatModifierDef : Invalid field input into section text formatting");
		break;
	}
}

void SBuildingBlocks_ColorTextFormatModifierDef::ApplyFormatting(SPaintTextFormatDirective* pPaintFormatDirective) const
{
	if (m_field == EBuildingBlocksColorField::FillColor)
	{
		const SSrgba8Def& rColor = m_value.GetPtr()->m_color;
		const CryStringT<wchar_t> directive = cig::FormatString(L"color(%i,%i,%i,%i)", rColor.r, rColor.g, rColor.b, rColor.a);
		pPaintFormatDirective->PushDirective(directive);
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] SBuildingBlocks_NumberTextFormatModifierDef : Invalid field input into section text formatting");
	}
}

void SBuildingBlocks_ColorTextFormatModifierDef::ApplyFormatting(const std::shared_ptr<IFlashVariableObject>& objectPtr) const
{
	if (m_field == EBuildingBlocksColorField::FillColor)
	{
		const SSrgba8Def& rColor = m_value.GetPtr()->m_color;
		const Color_tpl<uint8> linear = rColor.GetLinearB();
		const int packedRGB = (static_cast<int>(linear.r) << 16) | (static_cast<int>(linear.g) << 8) | static_cast<int>(linear.b);
		objectPtr->SetMember("color", SFlashVarValue(packedRGB));
		objectPtr->SetMember("alpha", SFlashVarValue(static_cast<float>(rColor.a) / 2.55f));
	}
	else
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] SBuildingBlocks_ColorTextFormatModifierDef : Invalid field input into section text formatting");
	}
}

const SBuildingBlocks_ColorSolidDef* SBuildingBlocks_ColorTextFormatModifierDef::GetColor() const
{
	return m_value.GetPtr();
}

void BuildingBlocks_BuildStyleEntryElements(
	const IBuildingBlocksCanvasEnvironment& rEnvironment,
	std::vector<SBuildingBlocks_StyleEntryElement>& rOutElements)
{
	rOutElements.clear();

	const CryGUID styleDefGUID = rEnvironment.GetStyleDefGUID();
	const bool hasStyleDefGUID = !styleDefGUID.IsNull();

	uint16 priorityOffset = 0;
	if (const SBuildingBlocks_StyleDef* pStyleDef = rEnvironment.GetStyleDef())
	{
		rOutElements.reserve(pStyleDef->m_entries.m_Count);
		for (uint32 i = 0; i < pStyleDef->m_entries.m_Count; ++i)
		{
			rOutElements.push_back(SBuildingBlocks_StyleEntryElement{ &pStyleDef->m_entries[i], 0, false });
		}
	}

	const IBuildingBlocksCanvasEnvironment* pEnv = &rEnvironment;
	while (pEnv != nullptr)
	{
		const DataCoreArray<SBuildingBlocks_StyleEntryDef>& rEmbeddedStyles = pEnv->GetEmbeddedStyles();
		if (rEmbeddedStyles.m_Count != 0)
		{
			priorityOffset += 100;
			rOutElements.reserve(rOutElements.size() + rEmbeddedStyles.m_Count);
			for (uint32 i = 0; i < rEmbeddedStyles.m_Count; ++i)
			{
				rOutElements.push_back(SBuildingBlocks_StyleEntryElement{ &rEmbeddedStyles[i], priorityOffset, false });
			}
		}

		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pEnv->GetBrandStyles();
		bool matchedBrand = false;
		if (hasStyleDefGUID && rBrandStyles.m_Count != 0)
		{
			for (uint32 i = rBrandStyles.m_Count; i > 0; --i)
			{
				const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i - 1];
				if (rBrandStyle.m_brandIdentifier.GetRootStruct() != nullptr && rBrandStyle.m_brandIdentifier.GetGUID() == styleDefGUID)
				{
					matchedBrand = true;
					if (rBrandStyle.m_sharedStyles.GetRootStruct() != nullptr || rBrandStyle.m_entries.m_Count != 0)
					{
						priorityOffset += 100;
					}
					if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rBrandStyle.m_sharedStyles.GetRootStruct())
					{
						if (rBrandStyle.m_sharedStyles.GetGUID() != styleDefGUID)
						{
							rOutElements.reserve(rOutElements.size() + pSharedStyleDef->m_entries.m_Count);
							for (uint32 j = 0; j < pSharedStyleDef->m_entries.m_Count; ++j)
							{
								rOutElements.push_back(SBuildingBlocks_StyleEntryElement{ &pSharedStyleDef->m_entries[j], priorityOffset, false });
							}
						}
					}
					rOutElements.reserve(rOutElements.size() + rBrandStyle.m_entries.m_Count);
					for (uint32 j = 0; j < rBrandStyle.m_entries.m_Count; ++j)
					{
						rOutElements.push_back(SBuildingBlocks_StyleEntryElement{ &rBrandStyle.m_entries[j], priorityOffset, false });
					}
					break;
				}
			}
		}

		if (!matchedBrand)
		{
			const SBuildingBlocks_DefaultStylesDef& rDefaultStyles = pEnv->GetDefaultStyles();
			if (rDefaultStyles.m_sharedStyles.GetRootStruct() != nullptr || rDefaultStyles.m_entries.m_Count != 0)
			{
				priorityOffset += 100;
			}
			if (const SBuildingBlocks_StyleDef* pSharedStyleDef = rDefaultStyles.m_sharedStyles.GetRootStruct())
			{
				if (!hasStyleDefGUID || rDefaultStyles.m_sharedStyles.GetGUID() != styleDefGUID)
				{
					rOutElements.reserve(rOutElements.size() + pSharedStyleDef->m_entries.m_Count);
					for (uint32 j = 0; j < pSharedStyleDef->m_entries.m_Count; ++j)
					{
						rOutElements.push_back(SBuildingBlocks_StyleEntryElement{ &pSharedStyleDef->m_entries[j], priorityOffset, false });
					}
				}
			}
			rOutElements.reserve(rOutElements.size() + rDefaultStyles.m_entries.m_Count);
			for (uint32 j = 0; j < rDefaultStyles.m_entries.m_Count; ++j)
			{
				rOutElements.push_back(SBuildingBlocks_StyleEntryElement{ &rDefaultStyles.m_entries[j], priorityOffset, false });
			}
		}

		pEnv = pEnv->GetParentEnvironment();
	}

	std::vector<size_t, TempAllocator<size_t>> multipleDependentFields;
	std::array<std::vector<size_t>, 380> combinedInterests;

	for (size_t elementIdx = 0; elementIdx < rOutElements.size(); ++elementIdx)
	{
		const SBuildingBlocks_StyleEntryDef* pEntry = rOutElements[elementIdx].m_pEntryDef;
		for (uint32 modIdx = 0; modIdx < pEntry->m_modifiers.m_Count; ++modIdx)
		{
			if (const SBuildingBlocks_FieldModifierBaseDef* pModifier = pEntry->m_modifiers[modIdx].GetPtr())
			{
				const uint16 seqField = pModifier->GetSequentialField();
				if (seqField < 380)
				{
					std::vector<size_t>& rElementsForField = combinedInterests[seqField];
					rElementsForField.push_back(elementIdx);
					if (rElementsForField.size() == 2)
					{
						multipleDependentFields.push_back(seqField);
					}
				}
			}
		}
	}

	for (const size_t fieldIdx : multipleDependentFields)
	{
		for (const size_t elemIdx : combinedInterests[fieldIdx])
		{
			rOutElements[elemIdx].m_hasDependencies = true;
		}
	}
}

DC_DECLARE_AUTO_REGISTER(BuildingBlocksStyles_def)
{
	DC_REGISTER_ENUM("BB_StyleCountType", EBuildingBlocks_StyleCountType, sizeof(EBuildingBlocks_StyleCountType), "EBuildingBlocks_StyleCountType", DataCoreGetEnums<EBuildingBlocks_StyleCountType>());

	DC_REGISTER_STRUCT_EX("BuildingBlocks_StyleSelectorConditionBase", SBuildingBlocks_StyleSelectorConditionBaseDef, true);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionTag", SBuildingBlocks_StyleSelectorConditionTagDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionNotTag", SBuildingBlocks_StyleSelectorConditionNotTagDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionAnyOfTag", SBuildingBlocks_StyleSelectorConditionAnyOfTagDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionAnyOfCondition", SBuildingBlocks_StyleSelectorConditionAnyOfConditionDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionAllOfTag", SBuildingBlocks_StyleSelectorConditionAllOfTagDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionAllOfCondition", SBuildingBlocks_StyleSelectorConditionAllOfConditionDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionCount", SBuildingBlocks_StyleSelectorConditionCountDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionAncestor", SBuildingBlocks_StyleSelectorConditionAncestorDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionParent", SBuildingBlocks_StyleSelectorConditionParentDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionChild", SBuildingBlocks_StyleSelectorConditionChildDef);
	DC_REGISTER_STRUCT("BuildingBlocks_StyleSelectorConditionType", SBuildingBlocks_StyleSelectorConditionTypeDef);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_StyleConditionList", SBuildingBlocks_StyleConditionListDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_StyleEntry", SBuildingBlocks_StyleEntryDef, true);
	DC_REGISTER_STRUCT("BuildingBlocks_Style", SBuildingBlocks_StyleDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TextEmphasisModifierList", SBuildingBlocks_TextEmphasisModifierListDef);
	DC_REGISTER_STRUCT("BuildingBlocks_TextFormatModifierBase", SBuildingBlocks_TextFormatModifierBaseDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BooleanTextFormatModifier", SBuildingBlocks_BooleanTextFormatModifierDef);
	DC_REGISTER_STRUCT("BuildingBlocks_NumberTextFormatModifier", SBuildingBlocks_NumberTextFormatModifierDef);
	DC_REGISTER_STRUCT("BuildingBlocks_ColorTextFormatModifier", SBuildingBlocks_ColorTextFormatModifierDef);
	DC_REGISTER_STRUCT("BuildingBlocks_CaseModifierTextFormatModifier", SBuildingBlocks_CaseModifierTextFormatModifierDef);
	DC_REGISTER_STRUCT("BuildingBlocks_DefaultStyles", SBuildingBlocks_DefaultStylesDef);
	DC_REGISTER_STRUCT("BuildingBlocks_BrandStyles", SBuildingBlocks_BrandStylesDef);
}

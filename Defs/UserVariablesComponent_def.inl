#pragma once

#include "Defs/BuildingBlocksCanvas_def.inl"
#include "Defs/BuildingBlocksFontStyles.inl"
#include <CryMovie/ISequence.h>
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntityComponentSystem.h>
#include <CryLocalization/ILocalizationManager.h>

struct SFloatUserVariableTask : public SSequencerDefTaskParams
{
	virtual ~SFloatUserVariableTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("FloatUserVariableTask");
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
		return "FloatUserVariableTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "SSequencerDefTaskParams";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SSequencerDefTaskParams::TypeNameHash();
	}
};

struct SIntUserVariableTask : public SSequencerDefTaskParams
{
	virtual ~SIntUserVariableTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("IntUserVariableTask");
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
		return "IntUserVariableTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "SSequencerDefTaskParams";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SSequencerDefTaskParams::TypeNameHash();
	}
};

struct SBoolUserVariableTask : public SSequencerDefTaskParams
{
	virtual ~SBoolUserVariableTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("BoolUserVariableTask");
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
		return "BoolUserVariableTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "SSequencerDefTaskParams";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SSequencerDefTaskParams::TypeNameHash();
	}
};

struct SStringUserVariableTask : public SSequencerDefTaskParams
{
	virtual ~SStringUserVariableTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("StringUserVariableTask");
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
		return "StringUserVariableTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "SSequencerDefTaskParams";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SSequencerDefTaskParams::TypeNameHash();
	}
};

struct SFloatUserVariableSetValueTask : public SFloatUserVariableTask
{
	virtual ~SFloatUserVariableSetValueTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("FloatUserVariableSetValueTask");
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
		return "FloatUserVariableSetValueTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "FloatUserVariableTask";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SFloatUserVariableTask::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		CryStackStringT<char, 512> taskName;
		taskName.Format("[UserVariable] %s", m_name.c_str());
		m_nameHash = CStringHash(taskName.c_str());
	}

	DCString m_name;
	float m_value = 0.0f;
};

struct SIntUserVariableSetValueTask : public SIntUserVariableTask
{
	virtual ~SIntUserVariableSetValueTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("IntUserVariableSetValueTask");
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
		return "IntUserVariableSetValueTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "IntUserVariableTask";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SIntUserVariableTask::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		CryStackStringT<char, 512> taskName;
		taskName.Format("[UserVariable] %s", m_name.c_str());
		m_nameHash = CStringHash(taskName.c_str());
	}

	DCString m_name;
	int64 m_value = 0;
};

struct SBoolUserVariableSetValueTask : public SBoolUserVariableTask
{
	virtual ~SBoolUserVariableSetValueTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("BoolUserVariableSetValueTask");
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
		return "BoolUserVariableSetValueTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BoolUserVariableTask";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBoolUserVariableTask::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		CryStackStringT<char, 512> taskName;
		taskName.Format("[UserVariable] %s", m_name.c_str());
		m_nameHash = CStringHash(taskName.c_str());
	}

	DCString m_name;
	bool m_value = false;
};

struct SStringUserVariableSetValueTask : public SStringUserVariableTask
{
	virtual ~SStringUserVariableSetValueTask() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("StringUserVariableSetValueTask");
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
		return "StringUserVariableSetValueTask";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "StringUserVariableTask";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SStringUserVariableTask::TypeNameHash();
	}

	virtual void PostLoad() override
	{
		CryStackStringT<char, 512> taskName;
		taskName.Format("[UserVariable] %s", m_name.c_str());
		m_nameHash = CStringHash(taskName.c_str());
	}

	DCString m_name;
	DCString m_value;
};

struct SFloatUserVariable : public IDataCoreStructure
{
	virtual ~SFloatUserVariable() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("FloatUserVariable");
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
		return "FloatUserVariable";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual void PostLoad() override
	{
		for (DataCoreOptional<SFloatUserVariableTask>& task : m_tasks)
		{
			if (task)
			{
				task->PostLoad();
			}
		}
	}

	DCString m_name;
	float m_defaultValue = 0.0f;
	DataCoreArray<DataCoreOptional<SFloatUserVariableTask>> m_tasks;
};

struct SIntUserVariable : public IDataCoreStructure
{
	virtual ~SIntUserVariable() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("IntUserVariable");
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
		return "IntUserVariable";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual void PostLoad() override
	{
		for (DataCoreOptional<SIntUserVariableTask>& task : m_tasks)
		{
			if (task)
			{
				task->PostLoad();
			}
		}
	}

	DCString m_name;
	int64 m_defaultValue = 0;
	DataCoreArray<DataCoreOptional<SIntUserVariableTask>> m_tasks;
};

struct SBoolUserVariable : public IDataCoreStructure
{
	virtual ~SBoolUserVariable() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("BoolUserVariable");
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
		return "BoolUserVariable";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual void PostLoad() override
	{
		for (DataCoreOptional<SBoolUserVariableTask>& task : m_tasks)
		{
			if (task)
			{
				task->PostLoad();
			}
		}
	}

	DCString m_name;
	bool m_defaultValue = false;
	DataCoreArray<DataCoreOptional<SBoolUserVariableTask>> m_tasks;
};

struct SRecordRefUserVariableTypeBase : public IDataCoreStructure
{
	virtual ~SRecordRefUserVariableTypeBase() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("RecordRefUserVariableTypeBase");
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
		return "RecordRefUserVariableTypeBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual bool IsValidRecord() const
	{
		return false;
	}

	virtual const CryStringT<char> GetGUID() const
	{
		return CryStringT<char>("");
	}
};

struct SRecordRefUserVariableTypeCanvasRecord : public SRecordRefUserVariableTypeBase
{
	virtual ~SRecordRefUserVariableTypeCanvasRecord() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("RecordRefUserVariableTypeCanvasRecord");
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
		return "RecordRefUserVariableTypeCanvasRecord";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "RecordRefUserVariableTypeBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SRecordRefUserVariableTypeBase::TypeNameHash();
	}

	virtual bool IsValidRecord() const override
	{
		return m_value.GetRootStruct() != nullptr;
	}

	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_value;
};

struct SRecordRefUserVariableTypeFontStyle : public SRecordRefUserVariableTypeBase
{
	virtual ~SRecordRefUserVariableTypeFontStyle() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("RecordRefUserVariableTypeFontStyle");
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
		return "RecordRefUserVariableTypeFontStyle";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "RecordRefUserVariableTypeBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SRecordRefUserVariableTypeBase::TypeNameHash();
	}

	virtual bool IsValidRecord() const override
	{
		return m_value.GetRootStruct() != nullptr;
	}

	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_value;
};

struct SStringUserVariable : public IDataCoreStructure
{
	virtual ~SStringUserVariable() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("StringUserVariable");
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
		return "StringUserVariable";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual void PostLoad() override
	{
		for (DataCoreOptional<SStringUserVariableTask>& task : m_tasks)
		{
			task->PostLoad();
		}
	}

	DCString m_name;
	DCString m_defaultValue;
	DataCoreOptional<SRecordRefUserVariableTypeBase> m_recordRefValue;
	DataCoreArray<DataCoreOptional<SStringUserVariableTask>> m_tasks;
};

struct SLocStringUserVariable : public IDataCoreStructure
{
	virtual ~SLocStringUserVariable() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("LocStringUserVariable");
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
		return "LocStringUserVariable";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	DCString m_name;
	CLocIdentifier m_defaultValue;
};

struct SUserVariablesComponentParams : public SDataCoreComponentParams
{
	virtual ~SUserVariablesComponentParams() override = default;

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash("UserVariablesComponentParams");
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
		return "UserVariablesComponentParams";
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "DataForgeComponentParams";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SDataCoreComponentParams::TypeNameHash();
	}

	virtual CIGInplaceTrie<EComponentTypeIndex>::SEntry GetComponentIdFromRecord() const override
	{
		return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUserVariables");
	}

	virtual void PostLoad() override
	{
		for (SFloatUserVariable& var : m_floats)
		{
			var.PostLoad();
		}
		for (SIntUserVariable& var : m_ints)
		{
			var.PostLoad();
		}
		for (SBoolUserVariable& var : m_bools)
		{
			var.PostLoad();
		}
		for (SStringUserVariable& var : m_strings)
		{
			var.PostLoad();
		}
	}

	bool m_bAlwaysUseDefaultValues = false;
	DataCoreArray<SFloatUserVariable> m_floats;
	DataCoreArray<SIntUserVariable> m_ints;
	DataCoreArray<SBoolUserVariable> m_bools;
	DataCoreArray<SStringUserVariable> m_strings;
	DataCoreArray<SLocStringUserVariable> m_locStrings;
};

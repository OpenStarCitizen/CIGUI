#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <cstddef>

class CBindingsURL;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_TriggerBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_TriggerBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerBase";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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

	virtual const char* GetTargetName() const;
	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const;

	virtual const char* GetParameter() const
	{
		return "";
	}

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerBaseDef> creator;
		static SDataCoreFieldDesc defs;
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			&defs,
			0u,
			nullptr,
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerBaseDef));
	}
};

struct SBuildingBlocks_TriggerModifyIntDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_name;
	int64 m_value = 0;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerModifyInt";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override
	{
		return m_name.c_str();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerModifyIntDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_TriggerModifyIntDef, m_name)),
			SDataCoreFieldDesc::Create<int64>("value", offsetof(SBuildingBlocks_TriggerModifyIntDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerModifyIntDef));
	}
};

struct SBuildingBlocks_TriggerModifyNumberDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_name;
	float m_value = 0.0f;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerModifyNumber";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override
	{
		return m_name.c_str();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerModifyNumberDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_TriggerModifyNumberDef, m_name)),
			SDataCoreFieldDesc::Create<float>("value", offsetof(SBuildingBlocks_TriggerModifyNumberDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerModifyNumberDef));
	}
};

struct SBuildingBlocks_TriggerModifyBoolDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_name;
	bool m_value = false;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerModifyBool";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override
	{
		return m_name.c_str();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerModifyBoolDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_TriggerModifyBoolDef, m_name)),
			SDataCoreFieldDesc::Create<bool>("value", offsetof(SBuildingBlocks_TriggerModifyBoolDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerModifyBoolDef));
	}
};

struct SBuildingBlocks_TriggerModifyStringDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_name;
	DCString m_value;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerModifyString";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override
	{
		return m_name.c_str();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerModifyStringDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_TriggerModifyStringDef, m_name)),
			SDataCoreFieldDesc::Create<DCString>("value", offsetof(SBuildingBlocks_TriggerModifyStringDef, m_value)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerModifyStringDef));
	}
};

struct SBuildingBlocks_TriggerHyperLinkBaseDef : public SBuildingBlocks_TriggerBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerHyperLink";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	void CallImpl(const char* charPath) const;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerHyperLinkBaseDef> creator;
		static SDataCoreFieldDesc defs;
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			&defs,
			0u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerHyperLinkBaseDef));
	}
};

struct SBuildingBlocks_TriggerDirectHyperLinkDef : public SBuildingBlocks_TriggerHyperLinkBaseDef
{
	DCString m_link;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerDirectHyperLink";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerHyperLinkBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerHyperLinkBaseDef::TypeNameHash();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerDirectHyperLinkDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("link", offsetof(SBuildingBlocks_TriggerDirectHyperLinkDef, m_link)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TriggerHyperLink",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerDirectHyperLinkDef));
	}
};

struct SBuildingBlocks_TriggerBindingsHyperLinkDef : public SBuildingBlocks_TriggerHyperLinkBaseDef
{
	DCString m_url;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerBindingsHyperLink";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerHyperLinkBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerHyperLinkBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override
	{
		return "";
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerBindingsHyperLinkDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("url", offsetof(SBuildingBlocks_TriggerBindingsHyperLinkDef, m_url)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TriggerHyperLink",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerBindingsHyperLinkDef));
	}
};

struct SBuildingBlocks_TriggerURLDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_name;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerURL";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override
	{
		return m_name.c_str();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rTargetURL, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerURLDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_TriggerURLDef, m_name)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerURLDef));
	}
};

struct SBuildingBlocks_TriggerNavigationDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_layerName;
	EBuildingBlocks_NavigationType::Enum m_type = static_cast<EBuildingBlocks_NavigationType::Enum>(0);
	CryStringT<char> m_triggerName;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerNavigation";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;

	virtual const char* GetTargetName() const override
	{
		return m_triggerName.c_str();
	}

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerNavigationDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("layerName", offsetof(SBuildingBlocks_TriggerNavigationDef, m_layerName)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_NavigationType::Enum>("type", offsetof(SBuildingBlocks_TriggerNavigationDef, m_type)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerNavigationDef));
	}
};

struct SBuildingBlocks_TriggerSubsumptionBroadcastDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_name;
	float m_eventRange = 0.0f;
	CryStringT<char> m_triggerName;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerSubsumptionBroadcast";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;

	virtual const char* GetTargetName() const override
	{
		return m_triggerName.c_str();
	}

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerSubsumptionBroadcastDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_TriggerSubsumptionBroadcastDef, m_name)),
			SDataCoreFieldDesc::Create<float>("eventRange", offsetof(SBuildingBlocks_TriggerSubsumptionBroadcastDef, m_eventRange)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			2u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerSubsumptionBroadcastDef));
	}
};

struct SBuildingBlocks_TriggerSubsumptionCallbackDef : public SBuildingBlocks_TriggerBaseDef
{
	DCString m_interactionName;

	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerSubsumptionCallback";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual const char* GetTargetName() const override;
	virtual const char* GetParameter() const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerSubsumptionCallbackDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("interactionName", offsetof(SBuildingBlocks_TriggerSubsumptionCallbackDef, m_interactionName)),
			SDataCoreFieldDesc()
		};
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			defs,
			1u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerSubsumptionCallbackDef));
	}
};

struct SBuildingBlocks_TriggerCloseContextMenuDef : public SBuildingBlocks_TriggerBaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_TriggerCloseContextMenu";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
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
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_TriggerBaseDef::TypeNameHash();
	}

	virtual void Call(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespace, IEntityPtr userPtr) const override;

	static void Register(const char* szTypeName, IDataCore* pDataCore, bool doPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TriggerCloseContextMenuDef> creator;
		static SDataCoreFieldDesc defs;
		pDataCore->RegisterStruct(
			szTypeName,
			&creator,
			&defs,
			0u,
			"BuildingBlocks_TriggerBase",
			doPostLoad,
			sizeof(SBuildingBlocks_TriggerCloseContextMenuDef));
	}
};

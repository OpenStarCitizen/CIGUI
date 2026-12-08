#pragma once

#include <Bindings/BindingsURL.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Containers/CigBitSet.h>
#include <CryCore/CryFixedString.h>
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <vector>

class CBindingsDynamicURL;
class CBuildingBlocks_CanvasSceneNode;
class CBuildingBlocks_SceneNode;
struct IBindingsNode;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_WidgetBaseDef;
struct SSrgba8Def;

namespace EBindingsComparisonType
{
	enum Enum : int
	{
		Equal = 0,
		NotEqual = 1,
		Greater = 2,
		GreaterOrEqual = 3,
		Less = 4,
		LessOrEqual = 5,
		UNDEFINED = 6
	};

	inline const char* ToString(Enum value)
	{
		switch (value)
		{
		case Equal:
			return "Equal";
		case NotEqual:
			return "NotEqual";
		case Greater:
			return "Greater";
		case GreaterOrEqual:
			return "GreaterOrEqual";
		case Less:
			return "Less";
		case LessOrEqual:
			return "LessOrEqual";
		default:
			return "UNDEFINED";
		}
	}
}

namespace EBindingsArithmeticType
{
	enum Enum : int
	{
		Add = 0,
		Sub = 1,
		Mul = 2,
		Div = 3,
		Min = 4,
		Max = 5,
		Mod = 6,
		Pow = 7,
		UNDEFINED = 8
	};

	inline const char* ToString(Enum value)
	{
		switch (value)
		{
		case Add:
			return "Add";
		case Sub:
			return "Sub";
		case Mul:
			return "Mul";
		case Div:
			return "Div";
		case Min:
			return "Min";
		case Max:
			return "Max";
		case Mod:
			return "Mod";
		case Pow:
			return "Pow";
		default:
			return "UNDEFINED";
		}
	}
}

namespace EBindingsIntegerFunctionType
{
	enum Enum : int
	{
		Abs = 0,
		Squared = 1,
		Cubed = 2,
		UNDEFINED = 3
	};

	inline const char* ToString(Enum value)
	{
		switch (value)
		{
		case Abs:
			return "Abs";
		case Squared:
			return "Squared";
		case Cubed:
			return "Cubed";
		default:
			return "UNDEFINED";
		}
	}
}

namespace EBindingsNumberFunctionType
{
	enum Enum : int;
	const std::map<CryStringT<char>, int>& DataCoreGetEnums();
}

namespace EBindingsProgressType
{
	enum Enum : int
	{
		Ratio = 0,
		Percent = 1,
		UNDEFINED = 2
	};
}

namespace EBindingsIntegerConstants
{
	enum Enum : int
	{
		InvalidIndex = 0,
		UNDEFINED = 1
	};
}

namespace EBuildingBlocks_CaseModifierType
{
	enum Enum : int
	{
		None = 0,
		Upper = 1,
		Lower = 2,
		Pascal = 3,
		Camel = 4,
		UNDEFINED = 5
	};
}

namespace EBuildingBlocks_SIPrefix
{
	enum Enum : int;
}

namespace EBuildingBlocks_SIUnit
{
	enum Enum : int
	{
		None = 0,
		Acceleration = 1,
		Area = 2,
		Distance = 3,
		Force = 4,
		Percent = 5,
		Power = 6,
		Speed = 7,
		Temperature = 8,
		Volume = 9,
		Weight = 10,
		UNDEFINED = 11
	};
}

namespace EBuildingBlocks_GrabBounds
{
	enum Enum : int
	{
		Sphere = 0,
		Box = 1,
		UNDEFINED = 2
	};
}

namespace EGrabRotationMode
{
	enum Enum : int
	{
		Orbital = 0,
		Planar = 1,
		UNDEFINED = 2
	};
}

namespace EBindingsCurrencyType
{
	enum Enum : int
	{
		CURRENCY_UEC = 0,
		CURRENCY_REC = 1,
		CURRENCY_AUEC = 2,
		CURRENCY_MER = 3,
		UNDEFINED = 4
	};
}

namespace EBuildingBlocks_BuiltInVariablesTypeNumber
{
	enum Enum : int
	{
		TimerSeconds = 0,
		CameraDistance = 1,
		AspectRatio = 2,
		UNDEFINED = 3
	};
}

namespace EBuildingBlocks_BuiltInVariablesTypeInteger
{
	enum Enum : int
	{
		ServerTime = 0,
		ListIndex = 1,
		UNDEFINED = 2
	};
}

namespace EBuildingBlocksComponentParameter
{
	enum Enum : int;
}

struct SBuildingBlocks_NodeDef : public IDataCoreStructure
{
	SBuildingBlocks_NodeDef()
		: m_index(0)
	{
	}

	virtual ~SBuildingBlocks_NodeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Node";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_NodeDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_NodeDef));
	}

	virtual IBindingsNode* CreateOperation(const CBindingsURL& rNamespace, IBuildingBlocksCanvasEnvironment* pEnvironment) const
	{
		return nullptr;
	}

	virtual size_t GetOperationTargetCount() const
	{
		return 0;
	}

	virtual const SBuildingBlocks_NodeDef* GetOperationTarget(size_t index) const
	{
		return nullptr;
	}

	virtual const SBuildingBlocks_WidgetBaseDef* GetFieldTarget() const
	{
		return nullptr;
	}

	virtual uint16 GetFieldTargetModifierIndex() const
	{
		return 0xFFFF;
	}

	virtual bool HasOperationTargets() const
	{
		return false;
	}

	virtual bool HasCyclicTarget(std::vector<const SBuildingBlocks_NodeDef*, TempAllocator<const SBuildingBlocks_NodeDef*>>& comparisonVector) const
	{
		return false;
	}

	virtual void ClearTargets()
	{
	}

	virtual void DebugGUI_FetchTargetName(CryStackStringT<char, 512>& rResult) const;

	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const
	{
		return false;
	}

	virtual const char* BindingGetName() const;

	virtual bool BindingIsTimeStamp() const
	{
		return false;
	}

	virtual bool BindingIsPulled() const
	{
		return false;
	}

	virtual bool BindingIsWatched() const
	{
		return false;
	}

	virtual bool BindingInheritsNamespace() const
	{
		return false;
	}

	virtual bool IsParameterNode() const
	{
		return false;
	}

	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const
	{
	}

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, CBuildingBlocks_SceneNode& rSceneNode) const
	{
	}

	virtual ColorF GetDebugColor() const;

	CCigBitSet<256> m_targets;
	CBindingsURL m_nodeURL;
	uint8 m_index;
};

#include "Defs/BindingsOperationsBase_def.inl"

struct SBindingsOperations_BooleanBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BooleanBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_BooleanBaseDef));
	}
};

struct SBindingsOperations_IntegerBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_IntegerBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_IntegerBaseDef));
	}
};

struct SBindingsOperations_NumberBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_NumberBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_NumberBaseDef));
	}
};

struct SBindingsOperations_StringBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_StringBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_StringBaseDef));
	}
};

struct SBindingsOperations_LocalizationBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_LocalizationBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_LocalizationBaseDef));
	}
};

struct SBindingsOperations_ColorBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_ColorBaseDef));
	}
};

struct SBindingsOperations_VectorBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsVectorBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_VectorBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_VectorBaseDef));
	}
};

struct SBindingsOperations_RotationBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsRotationBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_RotationBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_RotationBaseDef));
	}
};

struct SBindingsOperations_TransformBaseDef : public SBindingsOperations_BaseDef
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTransformBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsOperationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_TransformBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsOperationBase", bDoPostLoad, sizeof(SBindingsOperations_TransformBaseDef));
	}
};

struct SBindingsOperations_PathBaseDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsPathBase";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_PathBaseDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_PathBaseDef));
	}
};

struct SBindingsOperations_PathStructureDef : public SBindingsOperations_PathBaseDef
{
	DCString m_name;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsPathStructure";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsPathBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_PathBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_PathStructureDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBindingsOperations_PathStructureDef, m_name)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsPathBase", bDoPostLoad, sizeof(SBindingsOperations_PathStructureDef));
	}
};

struct SBindingsOperations_PathArrayIndexNumberDef : public SBindingsOperations_PathBaseDef
{
	uint16 m_index = 0;
	CryStringT<char> m_value;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsPathArrayIndexNumber";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsPathBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_PathBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_PathArrayIndexNumberDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<uint16>("index", offsetof(SBindingsOperations_PathArrayIndexNumberDef, m_index)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsPathBase", bDoPostLoad, sizeof(SBindingsOperations_PathArrayIndexNumberDef));
	}
};

struct SBindingsOperations_BooleanVariableDef : public SBindingsOperations_BooleanBaseDef
{
	SBindingsOperations_BooleanVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_IntegerVariableDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_NumberVariableDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_NumberVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_IntegerTimestampDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_IntegerTimestampDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerTimestamp";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsTimeStamp() const override
	{
		return true;
	}
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_StringVariableDef : public SBindingsOperations_StringBaseDef
{
	SBindingsOperations_StringVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsStringBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_LocalizationVariableDef : public SBindingsOperations_LocalizationBaseDef
{
	SBindingsOperations_LocalizationVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_VectorVariableDef : public SBindingsOperations_VectorBaseDef
{
	SBindingsOperations_VectorVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsVectorVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsVectorBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_VectorBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_RotationVariableDef : public SBindingsOperations_RotationBaseDef
{
	SBindingsOperations_RotationVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsRotationVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsRotationBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_RotationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_TransformVariableDef : public SBindingsOperations_TransformBaseDef
{
	SBindingsOperations_TransformVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsTransformVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsTransformBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_TransformBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual bool BuildDynamicURL(CBindingsDynamicURL& rDynamicURL, const CBindingsURL& rNamespace) const override;
	virtual const char* BindingGetName() const override;
	virtual bool BindingIsPulled() const override;
	virtual bool BindingIsWatched() const override;
	virtual bool BindingInheritsNamespace() const override;

	DataCoreArray<DataCoreOptional<SBindingsOperations_PathBaseDef>> m_path;
	DCString m_bindingName;
	bool m_inheritsNamespace = false;
	bool m_isPulled = false;
	bool m_isWatched = false;
	CryStringT<char> m_fullPath;
	const char* m_pBindingName = nullptr;
};

struct SBindingsOperations_BuiltInNumberVariableDef : public SBindingsOperations_NumberBaseDef
{
	SBindingsOperations_BuiltInNumberVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberBuiltInVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual const char* BindingGetName() const override;
	virtual bool BindingInheritsNamespace() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BuiltInNumberVariableDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_BuiltInVariablesTypeNumber::Enum>("variableType", offsetof(SBindingsOperations_BuiltInNumberVariableDef, m_variableType)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBindingsOperations_BuiltInNumberVariableDef));
	}

	EBuildingBlocks_BuiltInVariablesTypeNumber::Enum m_variableType = EBuildingBlocks_BuiltInVariablesTypeNumber::TimerSeconds;
};

struct SBindingsOperations_BuiltInIntegerVariableDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_BuiltInIntegerVariableDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerBuiltInVariable";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual const char* BindingGetName() const override;
	virtual bool BindingInheritsNamespace() const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_BuiltInIntegerVariableDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_BuiltInVariablesTypeInteger::Enum>("variableType", offsetof(SBindingsOperations_BuiltInIntegerVariableDef, m_variableType)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_BuiltInIntegerVariableDef));
	}

	EBuildingBlocks_BuiltInVariablesTypeInteger::Enum m_variableType = EBuildingBlocks_BuiltInVariablesTypeInteger::ServerTime;
};

struct SBindingsOperations_ListIndexDef : public SBindingsOperations_IntegerBaseDef
{
	SBindingsOperations_ListIndexDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsListIndex";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual const char* BindingGetName() const override;
	virtual bool BindingInheritsNamespace() const override
	{
		return true;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ListIndexDef> creator;
		static SDataCoreFieldDesc defs[1] = { {} };
		pDC->RegisterStruct(typeName, &creator, defs, 0u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBindingsOperations_ListIndexDef));
	}
};

struct SBuildingBlocks_BindingsBooleanComponentParameterDef : public SBindingsOperations_BooleanBaseDef
{
	SBuildingBlocks_BindingsBooleanComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsBooleanComponentParameter";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsBooleanBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_BooleanBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* BindingGetName() const override;
	virtual bool IsParameterNode() const override
	{
		return true;
	}
	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsBooleanComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsBooleanComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsBooleanComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<bool>("defaultValue", offsetof(SBuildingBlocks_BindingsBooleanComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsBooleanBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsBooleanComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	bool m_defaultValue = false;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsIntegerComponentParameterDef : public SBindingsOperations_IntegerBaseDef
{
	SBuildingBlocks_BindingsIntegerComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsIntegerComponentParameter";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsIntegerBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_IntegerBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* BindingGetName() const override;
	virtual bool IsParameterNode() const override
	{
		return true;
	}
	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsIntegerComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsIntegerComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsIntegerComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<int64>("defaultValue", offsetof(SBuildingBlocks_BindingsIntegerComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsIntegerBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsIntegerComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	int64 m_defaultValue = 0;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsNumberComponentParameterDef : public SBindingsOperations_NumberBaseDef
{
	SBuildingBlocks_BindingsNumberComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsNumberComponentParameter";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsNumberBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_NumberBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* BindingGetName() const override;
	virtual bool IsParameterNode() const override
	{
		return true;
	}
	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsNumberComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsNumberComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsNumberComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<float>("defaultValue", offsetof(SBuildingBlocks_BindingsNumberComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsNumberBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsNumberComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	float m_defaultValue = 0.0f;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsStringComponentParameterDef : public SBindingsOperations_StringBaseDef
{
	SBuildingBlocks_BindingsStringComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsStringComponentParameter";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsStringBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_StringBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* BindingGetName() const override;
	virtual bool IsParameterNode() const override
	{
		return true;
	}
	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsStringComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsStringComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsStringComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<DCString>("defaultValue", offsetof(SBuildingBlocks_BindingsStringComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsStringBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsStringComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	DCString m_defaultValue;
	CryStringT<char> m_bindingName;
};

struct SBuildingBlocks_BindingsLocalizationComponentParameterDef : public SBindingsOperations_LocalizationBaseDef
{
	SBuildingBlocks_BindingsLocalizationComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsLocalizedComponentParameter";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsLocalizedBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_LocalizationBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* BindingGetName() const override;
	virtual bool IsParameterNode() const override
	{
		return true;
	}
	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsLocalizationComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsLocalizationComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsLocalizationComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("defaultValue", offsetof(SBuildingBlocks_BindingsLocalizationComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsLocalizedBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsLocalizationComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	CLocIdentifier m_defaultValue;
	CryStringT<char> m_bindingName;
};

struct SSrgba8Def : public IDataCoreStructure
{
	Color_tpl<uint8> GetLinearB() const
	{
		return Color_tpl<uint8>(r, g, b, a);
	}

	uint8 r = 255;
	uint8 g = 255;
	uint8 b = 255;
	uint8 a = 255;
};

struct SBuildingBlocks_BindingsColorComponentParameterDef : public SBindingsOperations_ColorBaseDef
{
	SBuildingBlocks_BindingsColorComponentParameterDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorComponentParameter";
	}

	static const CStringHash& TypeNameHash()
	{
		static CStringHash hashId(TypeName());
		return hashId;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return "BuildingBlocks_BindingsColorBase";
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBindingsOperations_ColorBaseDef::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual const char* BindingGetName() const override;
	virtual bool IsParameterNode() const override
	{
		return true;
	}
	virtual void InitializeParamField(CBuildingBlocks_CanvasSceneNode& rNode) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_BindingsColorComponentParameterDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SBuildingBlocks_BindingsColorComponentParameterDef, m_name)),
			SDataCoreFieldDesc::Create<EBuildingBlocksComponentParameter::Enum>("parameter", offsetof(SBuildingBlocks_BindingsColorComponentParameterDef, m_parameter)),
			SDataCoreFieldDesc::Create<SSrgba8Def>("defaultValue", offsetof(SBuildingBlocks_BindingsColorComponentParameterDef, m_defaultValue)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBuildingBlocks_BindingsColorComponentParameterDef));
	}

	DCString m_name;
	EBuildingBlocksComponentParameter::Enum m_parameter = static_cast<EBuildingBlocksComponentParameter::Enum>(0);
	SSrgba8Def m_defaultValue;
	CryStringT<char> m_bindingName;
};

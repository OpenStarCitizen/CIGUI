#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreOptional.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/DataCoreStructPtr.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <cstddef>
#include <map>
#include <utility>
#include <vector>

class CBindingsURL;
class CBuildingBlocks_CanvasSceneNode;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksPolicyBase;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIEntityService;
struct IEntityComponentUIPaintRenderNode;
struct IEntityComponentUIPrimitiveRenderNode;
struct IFlashVariableObject;
struct SBuildingBlocks_CanvasDef;
struct SBuildingBlocks_PreviewSceneBaseDef;
struct SBuildingBlocks_StyleEntryDef;
struct SBuildingBlocks_TimelineTypeBaseDef;
struct SBuildingBlocks_TimingFunctionBaseDef;
struct SBuildingBlocks_TriggerBaseDef;
struct SBuildingBlocks_WidgetBaseDef;
struct SBuildingBlocks_WidgetCanvasDef;
struct SDCTag;

namespace ECursor
{
	enum Enum : int;
}

enum EBuildingBlocksWidgetColorType : uint8
{
	eCT_Base = 0,
	eCT_Solid = 1,
	eCT_Style = 2,
	eCT_Reference = 3
};

enum EBuildingBlocks_WidgetType : int
{
	eWT_ActorEntity = 0,
	eWT_Base = 1,
	eWT_Canvas = 2,
	eWT_Card = 3,
	eWT_CardTexture = 4,
	eWT_Circle = 5,
	eWT_Clone = 6,
	eWT_CustomShape = 7,
	eWT_EditBox = 8,
	eWT_EnvironmentProbe = 9,
	eWT_GeneralEntity = 10,
	eWT_GeomEntity = 11,
	eWT_HoloVolume = 12,
	eWT_Image = 13,
	eWT_Light = 14,
	eWT_Line = 15,
	eWT_LineList = 16,
	eWT_List = 17,
	eWT_Movie = 18,
	eWT_ParticleEffect = 19,
	eWT_Polygon = 20,
	eWT_Polymorphic = 21,
	eWT_RuntimeImage = 22,
	eWT_RuntimeVolume = 23,
	eWT_Slider = 24,
	eWT_Slice = 25,
	eWT_Strip = 26,
	eWT_Text = 27,
	eWT_TickBox = 28,
	eWT_VehicleEntity = 29,
	eWT_Window = 30,
	eWT_DustVolume = 31,
	Last_EBuildingBlocks_WidgetType = 32
};

template<>
inline std::map<CryStringT<char>, int, std::less<CryStringT<char>>, std::allocator<std::pair<const CryStringT<char>, int>>>& DataCoreGetEnums<EBuildingBlocks_WidgetType>()
{
	static std::map<CryStringT<char>, int, std::less<CryStringT<char>>, std::allocator<std::pair<const CryStringT<char>, int>>> values =
	{
		{ "ActorEntity", eWT_ActorEntity },
		{ "Base", eWT_Base },
		{ "Canvas", eWT_Canvas },
		{ "Card", eWT_Card },
		{ "CardTexture", eWT_CardTexture },
		{ "Circle", eWT_Circle },
		{ "Clone", eWT_Clone },
		{ "CustomShape", eWT_CustomShape },
		{ "EditBox", eWT_EditBox },
		{ "EnvironmentProbe", eWT_EnvironmentProbe },
		{ "GeneralEntity", eWT_GeneralEntity },
		{ "GeomEntity", eWT_GeomEntity },
		{ "HoloVolume", eWT_HoloVolume },
		{ "Image", eWT_Image },
		{ "Light", eWT_Light },
		{ "Line", eWT_Line },
		{ "LineList", eWT_LineList },
		{ "List", eWT_List },
		{ "Movie", eWT_Movie },
		{ "ParticleEffect", eWT_ParticleEffect },
		{ "Polygon", eWT_Polygon },
		{ "Polymorphic", eWT_Polymorphic },
		{ "RuntimeImage", eWT_RuntimeImage },
		{ "RuntimeVolume", eWT_RuntimeVolume },
		{ "Slider", eWT_Slider },
		{ "Slice", eWT_Slice },
		{ "Strip", eWT_Strip },
		{ "Text", eWT_Text },
		{ "TickBox", eWT_TickBox },
		{ "VehicleEntity", eWT_VehicleEntity },
		{ "Window", eWT_Window },
		{ "DustVolume", eWT_DustVolume }
	};
	return values;
}

struct SBuildingBlocks_BindingsVariableInputDef : public IDataCoreStructure
{
	DCString m_bindingName;

	virtual ~SBuildingBlocks_BindingsVariableInputDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsVariableInput";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_ColorBaseDef : public IDataCoreStructure
{
	static const Color_tpl<uint8> s_kDefaultColor;

	virtual ~SBuildingBlocks_ColorBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual EBuildingBlocksWidgetColorType GetType() const
	{
		return eCT_Base;
	}

	virtual Color_tpl<uint8> AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth = 0) const;
};

struct SBuildingBlocks_ExternalColorReferenceDef : public IDataCoreStructure
{
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;

	virtual ~SBuildingBlocks_ExternalColorReferenceDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ExternalColorReference";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_ColorSolidDef : public SBuildingBlocks_ColorBaseDef
{
	SSrgba8Def m_color;

	virtual ~SBuildingBlocks_ColorSolidDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorSolid";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ColorBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ColorBaseDef::TypeNameHash();
	}

	virtual EBuildingBlocksWidgetColorType GetType() const override
	{
		return eCT_Solid;
	}

	virtual Color_tpl<uint8> AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth = 0) const override;
};

struct SBuildingBlocks_ColorStyleDef : public SBuildingBlocks_ColorBaseDef
{
	EBuildingBlocks_ColorStyle::Enum m_colorStyle = static_cast<EBuildingBlocks_ColorStyle::Enum>(0);
	float m_alpha = 1.0f;

	virtual ~SBuildingBlocks_ColorStyleDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorStyle";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ColorBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ColorBaseDef::TypeNameHash();
	}

	virtual EBuildingBlocksWidgetColorType GetType() const override
	{
		return eCT_Style;
	}

	virtual Color_tpl<uint8> AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth = 0) const override;
};

struct SBuildingBlocks_ColorRecordReferenceDef : public SBuildingBlocks_ColorBaseDef
{
	DataCoreRecordRef<SBuildingBlocks_ExternalColorReferenceDef> m_colorReference;
	float m_alpha = 1.0f;

	virtual ~SBuildingBlocks_ColorRecordReferenceDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorRecordReference";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ColorBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ColorBaseDef::TypeNameHash();
	}

	virtual EBuildingBlocksWidgetColorType GetType() const override
	{
		return eCT_Reference;
	}

	virtual Color_tpl<uint8> AsSolidColor(const IBuildingBlocksCanvasEnvironment& rEnv, uint8 depth = 0) const override;
};

struct SBuildingBlocks_LayoutPolicyBase : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_LayoutPolicyBase() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LayoutPolicyBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual EBuildingBlocks_LayoutPolicyType::Enum GetType() const
	{
		return static_cast<EBuildingBlocks_LayoutPolicyType::Enum>(0);
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const
	{
		return nullptr;
	}
};

struct SBuildingBlocks_LayoutPolicyItemBase : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_LayoutPolicyItemBase() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LayoutPolicyItemBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual int GetType() const
	{
		return 0;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const
	{
		return nullptr;
	}
};

struct SBuildingBlocks_ScrollPolicyBase : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_ScrollPolicyBase() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ScrollPolicyBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual EBuildingBlocks_ScrollPolicyType::Enum GetType() const
	{
		return static_cast<EBuildingBlocks_ScrollPolicyType::Enum>(0);
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const
	{
		return nullptr;
	}
};

struct SBuildingBlocks_DropTargetPolicyBase : public IDataCoreStructure
{
	SBuildingBlocks_BindingsVariableInputDef m_idVariable;

	virtual ~SBuildingBlocks_DropTargetPolicyBase() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_DropTargetPolicyBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual int GetType() const
	{
		return 0;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const
	{
		return nullptr;
	}
};

struct SBuildingBlocks_DraggablePolicyBase : public IDataCoreStructure
{
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onDragStart;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onDragEnd;
	DataCoreRecordRef<SDCTag> m_dragStartSoundTag;
	DataCoreRecordRef<SDCTag> m_dragEndSoundTag;
	DataCoreRecordRef<SDCTag> m_cursorSpeedSoundTag;
	DCString m_dragXPosURL;
	DCString m_dragYPosURL;

	virtual ~SBuildingBlocks_DraggablePolicyBase() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_DraggablePolicyBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual EBuildingBlocks_DraggablePolicyType::Enum GetType() const
	{
		return static_cast<EBuildingBlocks_DraggablePolicyType::Enum>(0);
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const
	{
		return nullptr;
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_DraggablePolicyBase> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "onDragStart", offsetof(SBuildingBlocks_DraggablePolicyBase, m_onDragStart), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "onDragEnd", offsetof(SBuildingBlocks_DraggablePolicyBase, m_onDragEnd), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "dragStartSoundTag", offsetof(SBuildingBlocks_DraggablePolicyBase, m_dragStartSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "dragEndSoundTag", offsetof(SBuildingBlocks_DraggablePolicyBase, m_dragEndSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "cursorSpeedSoundTag", offsetof(SBuildingBlocks_DraggablePolicyBase, m_cursorSpeedSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "dragXPosURL", offsetof(SBuildingBlocks_DraggablePolicyBase, m_dragXPosURL), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "dragYPosURL", offsetof(SBuildingBlocks_DraggablePolicyBase, m_dragYPosURL), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_DraggablePolicyBase));
	}
};

struct SBuildingBlocks_FixedOrRelativeValue : public IDataCoreStructure
{
	float m_value = 0.0f;
	EBuildingBlocks_SizeBehavior::Enum m_behavior = static_cast<EBuildingBlocks_SizeBehavior::Enum>(0);

	virtual ~SBuildingBlocks_FixedOrRelativeValue() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FixedOrRelativeValue";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_TRBL : public IDataCoreStructure
{
	float m_top = 0.0f;
	float m_right = 0.0f;
	float m_bottom = 0.0f;
	float m_left = 0.0f;
	float m_front = 0.0f;
	float m_back = 0.0f;

	virtual ~SBuildingBlocks_TRBL() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TRBL";
	}

	static const CStringHash TypeNameHash()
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

	bool IsAllZero() const;
};

struct SBuildingBlocks_Size : public IDataCoreStructure
{
	SBuildingBlocks_FixedOrRelativeValue m_width;
	SBuildingBlocks_FixedOrRelativeValue m_height;
	SBuildingBlocks_FixedOrRelativeValue m_depth;
	SBuildingBlocks_FixedOrRelativeValue m_minWidth;
	SBuildingBlocks_FixedOrRelativeValue m_minHeight;
	SBuildingBlocks_FixedOrRelativeValue m_maxWidth;
	SBuildingBlocks_FixedOrRelativeValue m_maxHeight;
	bool m_enableMinWidth = false;
	bool m_enableMinHeight = false;
	bool m_enableMaxWidth = false;
	bool m_enableMaxHeight = false;

	virtual ~SBuildingBlocks_Size() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Size";
	}

	static const CStringHash TypeNameHash()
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
		static SRecordCreator<SBuildingBlocks_Size> creator;
		static SDataCoreFieldDesc defs[12] =
		{
			{ "width", offsetof(SBuildingBlocks_Size, m_width), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "height", offsetof(SBuildingBlocks_Size, m_height), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "depth", offsetof(SBuildingBlocks_Size, m_depth), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "minWidth", offsetof(SBuildingBlocks_Size, m_minWidth), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "minHeight", offsetof(SBuildingBlocks_Size, m_minHeight), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "maxWidth", offsetof(SBuildingBlocks_Size, m_maxWidth), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "maxHeight", offsetof(SBuildingBlocks_Size, m_maxHeight), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "enableMinWidth", offsetof(SBuildingBlocks_Size, m_enableMinWidth), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "enableMinHeight", offsetof(SBuildingBlocks_Size, m_enableMinHeight), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "enableMaxWidth", offsetof(SBuildingBlocks_Size, m_enableMaxWidth), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "enableMaxHeight", offsetof(SBuildingBlocks_Size, m_enableMaxHeight), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			11u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_Size));
	}
};

struct SBuildingBlocks_BorderSide : public IDataCoreStructure
{
	float m_width = 0.0f;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;

	virtual ~SBuildingBlocks_BorderSide() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BorderSide";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_BorderRadiusCorner : public IDataCoreStructure
{
	SBuildingBlocks_FixedOrRelativeValue m_radius;
	bool m_chamfer = false;

	virtual ~SBuildingBlocks_BorderRadiusCorner() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_BorderRadiusCorner";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_Border : public IDataCoreStructure
{
	SBuildingBlocks_BorderSide m_top;
	SBuildingBlocks_BorderSide m_right;
	SBuildingBlocks_BorderSide m_bottom;
	SBuildingBlocks_BorderSide m_left;
	SBuildingBlocks_BorderRadiusCorner m_topLeftRadius;
	SBuildingBlocks_BorderRadiusCorner m_topRightRadius;
	SBuildingBlocks_BorderRadiusCorner m_bottomRightRadius;
	SBuildingBlocks_BorderRadiusCorner m_bottomLeftRadius;

	virtual ~SBuildingBlocks_Border() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Border";
	}

	static const CStringHash TypeNameHash()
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

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_Border> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			{ "top", offsetof(SBuildingBlocks_Border, m_top), sizeof(SBuildingBlocks_BorderSide), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "right", offsetof(SBuildingBlocks_Border, m_right), sizeof(SBuildingBlocks_BorderSide), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "bottom", offsetof(SBuildingBlocks_Border, m_bottom), sizeof(SBuildingBlocks_BorderSide), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "left", offsetof(SBuildingBlocks_Border, m_left), sizeof(SBuildingBlocks_BorderSide), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "topLeftRadius", offsetof(SBuildingBlocks_Border, m_topLeftRadius), sizeof(SBuildingBlocks_BorderRadiusCorner), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "topRightRadius", offsetof(SBuildingBlocks_Border, m_topRightRadius), sizeof(SBuildingBlocks_BorderRadiusCorner), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "bottomRightRadius", offsetof(SBuildingBlocks_Border, m_bottomRightRadius), sizeof(SBuildingBlocks_BorderRadiusCorner), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "bottomLeftRadius", offsetof(SBuildingBlocks_Border, m_bottomLeftRadius), sizeof(SBuildingBlocks_BorderRadiusCorner), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			8u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_Border));
	}
};

struct SBuildingBlocks_Background : public IDataCoreStructure
{
	bool m_enable = false;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_topLeftColor;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_topRightColor;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_bottomLeftColor;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_bottomRightCColor;

	virtual ~SBuildingBlocks_Background() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Background";
	}

	static const CStringHash TypeNameHash()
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

	IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;
};

struct SBuildingBlocks_AspectRatioOptionDef : public IDataCoreStructure
{
	float m_aspectRatio = 0.0f;
	DataCoreRecordRef<SDCTag> m_tag;

	virtual ~SBuildingBlocks_AspectRatioOptionDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_AspectRatioOption";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_AspectRatioLibraryDef : public IDataCoreStructure
{
	DataCoreArray<SBuildingBlocks_AspectRatioOptionDef> m_aspectRatioOptions;

	virtual ~SBuildingBlocks_AspectRatioLibraryDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_AspectRatioLibrary";
	}

	static const CStringHash TypeNameHash()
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

	STag GetTagForAspectRatio(float width, float height) const;
};

struct SBuildingBlocks_ContainerModeBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_ContainerModeBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ContainerModeBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual uint8 GetType() const
	{
		return 0;
	}

	virtual void InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rCanvasSceneNode) const {}
};

struct SBuildingBlocks_StandardContainerModeDef : public SBuildingBlocks_ContainerModeBaseDef
{
	bool m_borderLeft = false;
	bool m_borderTop = false;
	bool m_borderRight = false;
	bool m_borderBottom = false;
	bool m_enableBackground = false;

	virtual ~SBuildingBlocks_StandardContainerModeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StandardContainerMode";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ContainerModeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ContainerModeBaseDef::TypeNameHash();
	}

	virtual uint8 GetType() const override
	{
		return 1;
	}

	virtual void InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rCanvasSceneNode) const override;
};

struct SBuildingBlocks_SVGContainerModeDef : public SBuildingBlocks_ContainerModeBaseDef
{
	DCString m_svgPath;
	SBuildingBlocks_TRBL m_nineSliceRect;

	virtual ~SBuildingBlocks_SVGContainerModeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_SVGContainerMode";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ContainerModeBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ContainerModeBaseDef::TypeNameHash();
	}

	virtual uint8 GetType() const override
	{
		return 2;
	}

	virtual void InitializeParamFields(CBuildingBlocks_CanvasSceneNode& rCanvasSceneNode) const override;
};

struct SBuildingBlocks_SegmentedFill : public IDataCoreStructure
{
	bool m_enable = false;
	SBuildingBlocks_FixedOrRelativeValue m_segmentSize;
	SBuildingBlocks_FixedOrRelativeValue m_spaceSize;
	float m_angle = 0.0f;
	float m_xOffset = 0.0f;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_segmentColor;
	bool m_barFill = false;

	virtual ~SBuildingBlocks_SegmentedFill() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_SegmentedFill";
	}

	static const CStringHash TypeNameHash()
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

	IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_SegmentedFill> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "enable", offsetof(SBuildingBlocks_SegmentedFill, m_enable), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "segmentSize", offsetof(SBuildingBlocks_SegmentedFill, m_segmentSize), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "spaceSize", offsetof(SBuildingBlocks_SegmentedFill, m_spaceSize), sizeof(SBuildingBlocks_FixedOrRelativeValue), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "angle", offsetof(SBuildingBlocks_SegmentedFill, m_angle), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "xOffset", offsetof(SBuildingBlocks_SegmentedFill, m_xOffset), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "segmentColor", offsetof(SBuildingBlocks_SegmentedFill, m_segmentColor), sizeof(DataCoreOptional<SBuildingBlocks_ColorBaseDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "barFill", offsetof(SBuildingBlocks_SegmentedFill, m_barFill), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_SegmentedFill));
	}
};

struct SBuildingBlocks_SvgFill : public IDataCoreStructure
{
	DCString m_svgPath;
	SBuildingBlocks_TRBL m_nineSliceRect;
	bool m_renderShape = false;
	bool m_flipHorizontal = false;
	bool m_flipVertical = false;
	bool m_enableColorOverlay = false;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	EBuildingBlocks_SVGScalingBehavior::Enum m_scalingBehavior = static_cast<EBuildingBlocks_SVGScalingBehavior::Enum>(0);
	float m_containPositionX = 0.0f;
	float m_containPositionY = 0.0f;
	bool m_enableNineSliceRect = false;
	float m_nineSliceScale = 0.0f;
	float m_strokeExtent = 0.0f;
	float m_playhead = 0.0f;

	virtual ~SBuildingBlocks_SvgFill() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_SvgFill";
	}

	static const CStringHash TypeNameHash()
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
		static SRecordCreator<SBuildingBlocks_SvgFill> creator;
		static SDataCoreFieldDesc defs[15] =
		{
			{ "svgPath", offsetof(SBuildingBlocks_SvgFill, m_svgPath), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "nineSliceRect", offsetof(SBuildingBlocks_SvgFill, m_nineSliceRect), sizeof(SBuildingBlocks_TRBL), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "renderShape", offsetof(SBuildingBlocks_SvgFill, m_renderShape), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "flipHorizontal", offsetof(SBuildingBlocks_SvgFill, m_flipHorizontal), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "flipVertical", offsetof(SBuildingBlocks_SvgFill, m_flipVertical), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "enableColorOverlay", offsetof(SBuildingBlocks_SvgFill, m_enableColorOverlay), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "color", offsetof(SBuildingBlocks_SvgFill, m_color), sizeof(DataCoreOptional<SBuildingBlocks_ColorBaseDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "scalingBehavior", offsetof(SBuildingBlocks_SvgFill, m_scalingBehavior), sizeof(EBuildingBlocks_SVGScalingBehavior::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "containPositionX", offsetof(SBuildingBlocks_SvgFill, m_containPositionX), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "containPositionY", offsetof(SBuildingBlocks_SvgFill, m_containPositionY), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "enableNineSliceRect", offsetof(SBuildingBlocks_SvgFill, m_enableNineSliceRect), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "nineSliceScale", offsetof(SBuildingBlocks_SvgFill, m_nineSliceScale), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "strokeExtent", offsetof(SBuildingBlocks_SvgFill, m_strokeExtent), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "playhead", offsetof(SBuildingBlocks_SvgFill, m_playhead), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			14u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_SvgFill));
	}
};

struct SBuildingBlocks_EntityEffectBaseDef : public IDataCoreStructure
{
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	float m_amount = 0.0f;

	virtual ~SBuildingBlocks_EntityEffectBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_EntityEffectBase";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_EntityEffectSilhouetteDef : public IDataCoreStructure
{
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
	float m_width = 0.0f;
	bool m_enabled = false;
	bool m_enabledInGeneralPass = false;

	virtual ~SBuildingBlocks_EntityEffectSilhouetteDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_EntityEffectSilhouette";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_EntityEffectsDef : public IDataCoreStructure
{
	DataCoreOptional<SBuildingBlocks_EntityEffectBaseDef> m_glow;
	DataCoreOptional<SBuildingBlocks_EntityEffectBaseDef> m_tint;
	DataCoreOptional<SBuildingBlocks_EntityEffectSilhouetteDef> m_silhouette;
	float m_interferenceAmount = 0.0f;
	float m_dissolveOpacity = 0.0f;

	virtual ~SBuildingBlocks_EntityEffectsDef() override = default;

	static const char* TypeName()
	{
		return "SBuildingBlocks_EntityEffects";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_UnidirectionalScroller : public SBuildingBlocks_ScrollPolicyBase
{
	EBuildingBlocks_ScrollBehavior::Enum m_scrollBehavior = static_cast<EBuildingBlocks_ScrollBehavior::Enum>(0);
	EBuildingBlocks_UnidirectionalScrollDirection::Enum m_scrollDirection = static_cast<EBuildingBlocks_UnidirectionalScrollDirection::Enum>(0);
	float m_scrollPixelIncrement = 0.0f;
	float m_scrollEasingTime = 0.0f;
	uint8 m_scrollEasingType = 0;
	bool m_autoScroll = false;
	EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum m_autoScrollBehavior = static_cast<EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum>(0);
	float m_autoScrollSpeed = 0.0f;
	float m_autoScrollStartPause = 0.0f;
	float m_autoScrollEndPause = 0.0f;
	float m_autoScrollFadeSpeed = 0.0f;
	float m_scrollThrottleInterval = 0.0f;
	DataCoreRecordRef<SDCTag> m_startMoveSoundTag;
	DataCoreRecordRef<SDCTag> m_stopMoveSoundTag;
	bool m_mouseWheelSelection = false;

	virtual ~SBuildingBlocks_UnidirectionalScroller() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_UnidirectionalScroller";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ScrollPolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ScrollPolicyBase::TypeNameHash();
	}

	virtual EBuildingBlocks_ScrollPolicyType::Enum GetType() const override
	{
		return EBuildingBlocks_ScrollPolicyType::UnidirectionalScroller;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_UnidirectionalScroller> creator;
		static SDataCoreFieldDesc defs[16] =
		{
			{ "scrollBehavior", offsetof(SBuildingBlocks_UnidirectionalScroller, m_scrollBehavior), sizeof(EBuildingBlocks_ScrollBehavior::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "scrollDirection", offsetof(SBuildingBlocks_UnidirectionalScroller, m_scrollDirection), sizeof(EBuildingBlocks_UnidirectionalScrollDirection::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "scrollPixelIncrement", offsetof(SBuildingBlocks_UnidirectionalScroller, m_scrollPixelIncrement), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "scrollEasingTime", offsetof(SBuildingBlocks_UnidirectionalScroller, m_scrollEasingTime), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "scrollEasingType", offsetof(SBuildingBlocks_UnidirectionalScroller, m_scrollEasingType), sizeof(uint8), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "autoScroll", offsetof(SBuildingBlocks_UnidirectionalScroller, m_autoScroll), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "autoScrollBehavior", offsetof(SBuildingBlocks_UnidirectionalScroller, m_autoScrollBehavior), sizeof(EBuildingBlocks_UnidirectionalAutoScrollBehavior::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "autoScrollSpeed", offsetof(SBuildingBlocks_UnidirectionalScroller, m_autoScrollSpeed), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "autoScrollStartPause", offsetof(SBuildingBlocks_UnidirectionalScroller, m_autoScrollStartPause), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "autoScrollEndPause", offsetof(SBuildingBlocks_UnidirectionalScroller, m_autoScrollEndPause), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "autoScrollFadeSpeed", offsetof(SBuildingBlocks_UnidirectionalScroller, m_autoScrollFadeSpeed), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "scrollThrottleInterval", offsetof(SBuildingBlocks_UnidirectionalScroller, m_scrollThrottleInterval), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "startMoveSoundTag", offsetof(SBuildingBlocks_UnidirectionalScroller, m_startMoveSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "stopMoveSoundTag", offsetof(SBuildingBlocks_UnidirectionalScroller, m_stopMoveSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "mouseWheelSelection", offsetof(SBuildingBlocks_UnidirectionalScroller, m_mouseWheelSelection), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			15u,
			"BuildingBlocks_ScrollPolicyBase",
			bDoPostLoad,
			sizeof(SBuildingBlocks_UnidirectionalScroller));
	}
};

struct SBuildingBlocks_FlexContainer : public SBuildingBlocks_LayoutPolicyBase
{
	EBuildingBlocks_FlexDirection::Enum m_direction = static_cast<EBuildingBlocks_FlexDirection::Enum>(0);
	EBuildingBlocks_FlexWrap::Enum m_wrap = static_cast<EBuildingBlocks_FlexWrap::Enum>(0);
	EBuildingBlocks_FlexAxisJustification::Enum m_axisJustification = static_cast<EBuildingBlocks_FlexAxisJustification::Enum>(0);
	EBuildingBlocks_FlexAxisJustification::Enum m_crossAxisJustification = static_cast<EBuildingBlocks_FlexAxisJustification::Enum>(0);
	EBuildingBlocks_FlexItemAlignment::Enum m_itemAlignment = static_cast<EBuildingBlocks_FlexItemAlignment::Enum>(0);
	float m_columnSpacing = 0.0f;
	float m_rowSpacing = 0.0f;

	virtual ~SBuildingBlocks_FlexContainer() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FlexContainer";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeNameHash();
	}

	virtual EBuildingBlocks_LayoutPolicyType::Enum GetType() const override
	{
		return EBuildingBlocks_LayoutPolicyType::Flex;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FlexContainer> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "direction", offsetof(SBuildingBlocks_FlexContainer, m_direction), sizeof(EBuildingBlocks_FlexDirection::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "wrap", offsetof(SBuildingBlocks_FlexContainer, m_wrap), sizeof(EBuildingBlocks_FlexWrap::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "axisJustification", offsetof(SBuildingBlocks_FlexContainer, m_axisJustification), sizeof(EBuildingBlocks_FlexAxisJustification::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "crossAxisJustification", offsetof(SBuildingBlocks_FlexContainer, m_crossAxisJustification), sizeof(EBuildingBlocks_FlexAxisJustification::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "itemAlignment", offsetof(SBuildingBlocks_FlexContainer, m_itemAlignment), sizeof(EBuildingBlocks_FlexItemAlignment::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "columnSpacing", offsetof(SBuildingBlocks_FlexContainer, m_columnSpacing), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "rowSpacing", offsetof(SBuildingBlocks_FlexContainer, m_rowSpacing), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			"BuildingBlocks_LayoutPolicyBase",
			bDoPostLoad,
			sizeof(SBuildingBlocks_FlexContainer));
	}
};

struct SBuildingBlocks_GridPackContainer : public SBuildingBlocks_LayoutPolicyBase
{
	EBuildingBlocks_GridPackDirection::Enum m_direction = static_cast<EBuildingBlocks_GridPackDirection::Enum>(0);
	float m_gutter = 0.0f;

	virtual ~SBuildingBlocks_GridPackContainer() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_GridPackContainer";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeNameHash();
	}

	virtual EBuildingBlocks_LayoutPolicyType::Enum GetType() const override
	{
		return EBuildingBlocks_LayoutPolicyType::GridPack;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	SBuildingBlocks_BindingsVariableInputDef m_currentDropTargetIdVariable;
	SBuildingBlocks_BindingsVariableInputDef m_orderIndexVariable;
	DataCoreRecordRef<SDCTag> m_reorderSoundTag;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragProxy;
	bool m_centerOnCursor = false;
	bool m_transformIsRelative = false;
};

struct SBuildingBlocks_SpacerContainer : public SBuildingBlocks_LayoutPolicyBase
{
	float m_pushSpeed = 0.0f;
	float m_spacing = 0.0f;
	float m_boundsScale = 0.0f;
	float m_recoveryScale = 0.0f;
	bool m_useSphere = false;

	virtual ~SBuildingBlocks_SpacerContainer() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_SpacerContainer";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeNameHash();
	}

	virtual EBuildingBlocks_LayoutPolicyType::Enum GetType() const override
	{
		return EBuildingBlocks_LayoutPolicyType::Spacer;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	SBuildingBlocks_BindingsVariableInputDef m_currentDropTargetIdVariable;
	SBuildingBlocks_BindingsVariableInputDef m_orderIndexVariable;
	DataCoreRecordRef<SDCTag> m_reorderSoundTag;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragProxy;
	bool m_centerOnCursor = false;
	bool m_transformIsRelative = false;
};

struct SBuildingBlocks_StackContainer : public SBuildingBlocks_LayoutPolicyBase
{
	EBuildingBlocks_StackDirection::Enum m_direction = static_cast<EBuildingBlocks_StackDirection::Enum>(0);
	float m_spacing = 0.0f;

	virtual ~SBuildingBlocks_StackContainer() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_StackContainer";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_LayoutPolicyBase::TypeNameHash();
	}

	virtual EBuildingBlocks_LayoutPolicyType::Enum GetType() const override
	{
		return EBuildingBlocks_LayoutPolicyType::Stack;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	SBuildingBlocks_BindingsVariableInputDef m_currentDropTargetIdVariable;
	SBuildingBlocks_BindingsVariableInputDef m_orderIndexVariable;
	DataCoreRecordRef<SDCTag> m_reorderSoundTag;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragProxy;
	bool m_centerOnCursor = false;
	bool m_transformIsRelative = false;
};

struct SBuildingBlocks_LayoutItemCommon : public IDataCoreStructure
{
	int64 m_order = 0;
	float m_transitionDuration = 0.0f;
	float m_transitionDelay = 0.0f;
	DataCoreOptional<SBuildingBlocks_TimingFunctionBaseDef> m_timingFunction;

	virtual ~SBuildingBlocks_LayoutItemCommon() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LayoutItemCommon";
	}

	static const CStringHash TypeNameHash()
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

	IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;
};

struct SBuildingBlocks_FlexItem : public SBuildingBlocks_LayoutPolicyItemBase
{
	float m_growProportion = 0.0f;
	float m_shrinkProportion = 0.0f;

	virtual ~SBuildingBlocks_FlexItem() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FlexItem";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_LayoutPolicyItemBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_LayoutPolicyItemBase::TypeNameHash();
	}

	virtual int GetType() const override
	{
		return 1;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	SBuildingBlocks_BindingsVariableInputDef m_currentDropTargetIdVariable;
	SBuildingBlocks_BindingsVariableInputDef m_orderIndexVariable;
	DataCoreRecordRef<SDCTag> m_reorderSoundTag;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragProxy;
	bool m_centerOnCursor = false;
	bool m_transformIsRelative = false;
};

struct SBuildingBlocks_DropTarget : public SBuildingBlocks_DropTargetPolicyBase
{
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragStamp;

	virtual ~SBuildingBlocks_DropTarget() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_DropTarget";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_DropTargetPolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_DropTargetPolicyBase::TypeNameHash();
	}

	virtual int GetType() const override
	{
		return 1;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	SBuildingBlocks_BindingsVariableInputDef m_currentDropTargetIdVariable;
	SBuildingBlocks_BindingsVariableInputDef m_orderIndexVariable;
	DataCoreRecordRef<SDCTag> m_reorderSoundTag;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragProxy;
	bool m_centerOnCursor = false;
	bool m_transformIsRelative = false;
};

struct SBuildingBlocks_DropTargetItem : public SBuildingBlocks_DraggablePolicyBase
{
	virtual ~SBuildingBlocks_DropTargetItem() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_DropTargetItem";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_DraggablePolicyBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_DraggablePolicyBase::TypeNameHash();
	}

	virtual EBuildingBlocks_DraggablePolicyType::Enum GetType() const override
	{
		return EBuildingBlocks_DraggablePolicyType::DropTargetItem;
	}

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const override;

	SBuildingBlocks_BindingsVariableInputDef m_currentDropTargetIdVariable;
	SBuildingBlocks_BindingsVariableInputDef m_orderIndexVariable;
	DataCoreRecordRef<SDCTag> m_reorderSoundTag;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_dragProxy;
	bool m_centerOnCursor = false;
	bool m_transformIsRelative = false;
};

struct SBuildingBlocks_Overflow : public IDataCoreStructure
{
	EBuildingBlocks_OverflowBehavior::Enum m_overflow = static_cast<EBuildingBlocks_OverflowBehavior::Enum>(0);
	float m_widthFadeThreshold = 0.0f;
	float m_heightFadeThreshold = 0.0f;
	float m_depthFadeThreshold = 0.0f;
	bool m_fadeXAxis = true;
	bool m_fadeYAxis = true;
	bool m_fadeZAxis = true;

	virtual ~SBuildingBlocks_Overflow() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Overflow";
	}

	static const CStringHash TypeNameHash()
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

	bool HasDefaultFieldSettings() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_Overflow> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "overflow", offsetof(SBuildingBlocks_Overflow, m_overflow), sizeof(EBuildingBlocks_OverflowBehavior::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "widthFadeThreshold", offsetof(SBuildingBlocks_Overflow, m_widthFadeThreshold), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "heightFadeThreshold", offsetof(SBuildingBlocks_Overflow, m_heightFadeThreshold), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "depthFadeThreshold", offsetof(SBuildingBlocks_Overflow, m_depthFadeThreshold), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "fadeXAxis", offsetof(SBuildingBlocks_Overflow, m_fadeXAxis), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "fadeYAxis", offsetof(SBuildingBlocks_Overflow, m_fadeYAxis), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "fadeZAxis", offsetof(SBuildingBlocks_Overflow, m_fadeZAxis), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_Overflow));
	}
};

struct SBuildingBlocks_RadialTransform : public IDataCoreStructure
{
	float m_transformMultiplier = 0.0f;
	EBuildingBlocks_CurvatureAxis::Enum m_curvatureAxis = static_cast<EBuildingBlocks_CurvatureAxis::Enum>(2);
	bool m_mouseTestShape = true;
	uint8 m_polyResolution = 45;
	float m_conicSlantFactor = 0.0f;

	virtual ~SBuildingBlocks_RadialTransform() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_RadialTransform";
	}

	static const CStringHash TypeNameHash()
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

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;
};

struct SBuildingBlocks_RadialTransformChild : public IDataCoreStructure
{
	bool m_inheritRotation = true;
	bool m_inheritShapeWarp = true;
	bool m_maintainGapLength = true;

	virtual ~SBuildingBlocks_RadialTransformChild() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_RadialTransformChild";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_Animation : public IDataCoreStructure
{
	static uint32 m_cnt;

	DataCoreOptional<SBuildingBlocks_TimelineTypeBaseDef> m_animationTimeline;
	DCString m_DynamicStartTimeBindingName;
	float m_duration = 0.0f;
	float m_delay = 0.0f;
	float m_delayRandomRange = 0.0f;
	EBuildingBlocks_AnimationDirection::Enum m_direction = static_cast<EBuildingBlocks_AnimationDirection::Enum>(0);
	EBuildingBlocks_AnimationFillMode::Enum m_fillMode = static_cast<EBuildingBlocks_AnimationFillMode::Enum>(0);
	uint8 m_iterationCount = 1;
	bool m_loopIndefinitely = false;
	bool m_timeSync = false;
	bool m_additive = true;
	bool m_timescaleIndependent = false;
	uint32 m_uid = 0;

	virtual ~SBuildingBlocks_Animation() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Animation";
	}

	static const CStringHash TypeNameHash()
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

	uint32 GetUID() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_Animation> creator;
		static SDataCoreFieldDesc defs[13] =
		{
			{ "animationTimeline", offsetof(SBuildingBlocks_Animation, m_animationTimeline), sizeof(DataCoreOptional<SBuildingBlocks_TimelineTypeBaseDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "dynamicStartTimeVariableName", offsetof(SBuildingBlocks_Animation, m_DynamicStartTimeBindingName), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "duration", offsetof(SBuildingBlocks_Animation, m_duration), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "delay", offsetof(SBuildingBlocks_Animation, m_delay), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "delayRandomRange", offsetof(SBuildingBlocks_Animation, m_delayRandomRange), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "direction", offsetof(SBuildingBlocks_Animation, m_direction), sizeof(EBuildingBlocks_AnimationDirection::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "fillMode", offsetof(SBuildingBlocks_Animation, m_fillMode), sizeof(EBuildingBlocks_AnimationFillMode::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "iterationCount", offsetof(SBuildingBlocks_Animation, m_iterationCount), sizeof(uint8), static_cast<EDataCoreFieldType>(6), false, nullptr },
			{ "loopIndefinitely", offsetof(SBuildingBlocks_Animation, m_loopIndefinitely), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "timeSync", offsetof(SBuildingBlocks_Animation, m_timeSync), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "additive", offsetof(SBuildingBlocks_Animation, m_additive), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "timescaleIndependent", offsetof(SBuildingBlocks_Animation, m_timescaleIndependent), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			12u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_Animation));
	}
};

struct SBuildingBlocks_ShapeBase : public IDataCoreStructure
{
	SVec2Def m_center;
	bool m_showBoundsDebug = false;

	virtual ~SBuildingBlocks_ShapeBase() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ShapeBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual void RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const {}

	virtual bool CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const
	{
		return false;
	}

	virtual void Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const {}
};

struct SBuildingBlocks_ShapeQuad : public SBuildingBlocks_ShapeBase
{
	float m_width = 0.0f;
	float m_height = 0.0f;

	virtual ~SBuildingBlocks_ShapeQuad() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ShapeQuad";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ShapeBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ShapeBase::TypeNameHash();
	}

	virtual void RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const override;
	virtual bool CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const override;
	virtual void Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const override;
};

struct SBuildingBlocks_ShapeCircle : public SBuildingBlocks_ShapeBase
{
	float m_outerRadius = 0.0f;
	float m_innerRadius = 0.0f;

	virtual ~SBuildingBlocks_ShapeCircle() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ShapeCircle";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ShapeBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ShapeBase::TypeNameHash();
	}

	virtual void RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const override;
	virtual bool CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const override;
	virtual void Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const override;

	void DrawCircle(float xRadius, float yRadius, Vec2_tpl<float> actualCenter, IFlashVariableObject& rVarObject) const;
};

struct SBuildingBlocks_ShapeTriangle : public SBuildingBlocks_ShapeBase
{
	SVec2Def m_vertex0;
	SVec2Def m_vertex1;
	SVec2Def m_vertex2;
	bool m_areVerticesAntiClockwise = false;

	virtual ~SBuildingBlocks_ShapeTriangle() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ShapeTriangle";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_ShapeBase::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_ShapeBase::TypeNameHash();
	}

	virtual void PostLoad() override;
	virtual void RestrictCursor(Vec2_tpl<float>& rOUT_localCursorPos, const char* pCalleeName) const override;
	virtual bool CursorInBounds(const Vec2_tpl<float>& rLocalCursorPos, const char* pCalleeName) const override;
	virtual void Draw(IFlashVariableObject& rVarObject, const Vec3_tpl<float>& size) const override;

	Vec2_tpl<float> FindNearestPointOnLine(Vec2_tpl<float> origin, Vec2_tpl<float> end, Vec2_tpl<float> point) const;
};

struct SBuildingBlocks_TwoVariablePicker : public IDataCoreStructure
{
	DCString m_variableXURL;
	DCString m_variableYURL;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_markerNodeDef;

	virtual ~SBuildingBlocks_TwoVariablePicker() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TwoVariablePicker";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_Interactions : public IDataCoreStructure
{
	bool m_canInteract = false;
	bool m_disabled = false;
	bool m_selected = false;
	bool m_collideLeftClick = true;
	bool m_collideRightClick = true;
	bool m_collideMouseWheel = false;
	float m_hitDetectionOffset = 1.0f;
	bool m_propagateInteractionStates = false;
	bool m_inheritHoverState = false;
	bool m_inheritDownState = false;
	bool m_inheritSelectedState = false;
	bool m_inheritDisabledState = false;
	bool m_blocksCursor = false;
	bool m_blocksNavigation = false;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onLeftClick;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onRightClick;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onLeftDown;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onLeftDoubleClick;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onRollOver;
	DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>> m_onRollOff;
	DataCoreOptional<SBuildingBlocks_ShapeBase> m_boundRestrictionShape;
	DataCoreOptional<SBuildingBlocks_TwoVariablePicker> m_twoVariablePicker;
	DataCoreRecordRef<SDCTag> m_buttonDownSoundTag;
	DataCoreRecordRef<SDCTag> m_rightButtonDownSoundTag;
	DataCoreRecordRef<SDCTag> m_leftClickSoundTag;
	DataCoreRecordRef<SDCTag> m_rightClickSoundTag;
	DataCoreRecordRef<SDCTag> m_leftDoubleClickSoundTag;
	DataCoreRecordRef<SDCTag> m_rollOverSoundTag;
	DataCoreRecordRef<SDCTag> m_rollOffSoundTag;
	DataCoreRecordRef<SDCTag> m_movementStartSoundTag;
	DataCoreRecordRef<SDCTag> m_movementStopSoundTag;
	float m_movementStopDelayMs = 0.0f;

	virtual ~SBuildingBlocks_Interactions() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Interactions";
	}

	static const CStringHash TypeNameHash()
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

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	bool HasDefaultFieldSettings() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_Interactions> creator;
		static SDataCoreFieldDesc defs[33] =
		{
			{ "canInteract", offsetof(SBuildingBlocks_Interactions, m_canInteract), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "disabled", offsetof(SBuildingBlocks_Interactions, m_disabled), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "selected", offsetof(SBuildingBlocks_Interactions, m_selected), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "collideLeftClick", offsetof(SBuildingBlocks_Interactions, m_collideLeftClick), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "collideRightClick", offsetof(SBuildingBlocks_Interactions, m_collideRightClick), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "collideMouseWheel", offsetof(SBuildingBlocks_Interactions, m_collideMouseWheel), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "hitDetectionOffset", offsetof(SBuildingBlocks_Interactions, m_hitDetectionOffset), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "propagateInteractionStates", offsetof(SBuildingBlocks_Interactions, m_propagateInteractionStates), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritHoverState", offsetof(SBuildingBlocks_Interactions, m_inheritHoverState), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritDownState", offsetof(SBuildingBlocks_Interactions, m_inheritDownState), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritSelectedState", offsetof(SBuildingBlocks_Interactions, m_inheritSelectedState), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritDisabledState", offsetof(SBuildingBlocks_Interactions, m_inheritDisabledState), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "blocksCursor", offsetof(SBuildingBlocks_Interactions, m_blocksCursor), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "blocksNavigation", offsetof(SBuildingBlocks_Interactions, m_blocksNavigation), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "onLeftClick", offsetof(SBuildingBlocks_Interactions, m_onLeftClick), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "onRightClick", offsetof(SBuildingBlocks_Interactions, m_onRightClick), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "onLeftDown", offsetof(SBuildingBlocks_Interactions, m_onLeftDown), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "onLeftDoubleClick", offsetof(SBuildingBlocks_Interactions, m_onLeftDoubleClick), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "onRollOver", offsetof(SBuildingBlocks_Interactions, m_onRollOver), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "onRollOff", offsetof(SBuildingBlocks_Interactions, m_onRollOff), sizeof(DataCoreArray<DataCoreOptional<SBuildingBlocks_TriggerBaseDef>>), static_cast<EDataCoreFieldType>(272), true, nullptr },
			{ "boundRestrictionShape", offsetof(SBuildingBlocks_Interactions, m_boundRestrictionShape), sizeof(DataCoreOptional<SBuildingBlocks_ShapeBase>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "twoVariablePicker", offsetof(SBuildingBlocks_Interactions, m_twoVariablePicker), sizeof(DataCoreOptional<SBuildingBlocks_TwoVariablePicker>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "buttonDownSoundTag", offsetof(SBuildingBlocks_Interactions, m_buttonDownSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "rightButtonDownSoundTag", offsetof(SBuildingBlocks_Interactions, m_rightButtonDownSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "leftClickSoundTag", offsetof(SBuildingBlocks_Interactions, m_leftClickSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "rightClickSoundTag", offsetof(SBuildingBlocks_Interactions, m_rightClickSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "leftDoubleClickSoundTag", offsetof(SBuildingBlocks_Interactions, m_leftDoubleClickSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "rollOverSoundTag", offsetof(SBuildingBlocks_Interactions, m_rollOverSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "rollOffSoundTag", offsetof(SBuildingBlocks_Interactions, m_rollOffSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "movementStartSoundTag", offsetof(SBuildingBlocks_Interactions, m_movementStartSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "movementStopSoundTag", offsetof(SBuildingBlocks_Interactions, m_movementStopSoundTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "movementStopDelayMs", offsetof(SBuildingBlocks_Interactions, m_movementStopDelayMs), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			32u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_Interactions));
	}
};

struct SBuildingBlocks_TooltipPolicyDef : public IDataCoreStructure
{
	float m_startDelay = 0.0f;
	float m_duration = 0.0f;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_canvas;
	CLocIdentifier m_text;
	SVec2Def m_positionOffset;
	bool m_shouldUseParentOffsets = false;
	bool m_isLocal = false;

	virtual ~SBuildingBlocks_TooltipPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_TooltipPolicy";
	}

	static const CStringHash TypeNameHash()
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

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_TooltipPolicyDef> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "startDelay", offsetof(SBuildingBlocks_TooltipPolicyDef, m_startDelay), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "duration", offsetof(SBuildingBlocks_TooltipPolicyDef, m_duration), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "canvas", offsetof(SBuildingBlocks_TooltipPolicyDef, m_canvas), sizeof(DataCoreRecordRef<SBuildingBlocks_CanvasDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "text", offsetof(SBuildingBlocks_TooltipPolicyDef, m_text), sizeof(CLocIdentifier), static_cast<EDataCoreFieldType>(13), false, nullptr },
			{ "positionOffset", offsetof(SBuildingBlocks_TooltipPolicyDef, m_positionOffset), sizeof(SVec2Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "shouldUseParentOffsets", offsetof(SBuildingBlocks_TooltipPolicyDef, m_shouldUseParentOffsets), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "isLocal", offsetof(SBuildingBlocks_TooltipPolicyDef, m_isLocal), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_TooltipPolicyDef));
	}
};

struct SBuildingBlocks_Range : public IDataCoreStructure
{
	float m_min = 0.0f;
	float m_max = 0.0f;

	virtual ~SBuildingBlocks_Range() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_Range";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_GrabControlsPolicyDef : public IDataCoreStructure
{
	EBuildingBlocks_GrabBounds::Enum m_grabBounds = static_cast<EBuildingBlocks_GrabBounds::Enum>(0);
	float m_grabRotationSpeed = 0.0f;
	float m_grabRotationSlowdown = 0.0f;
	float m_grabResponsiveness = 0.0f;
	DataCoreOptional<SBuildingBlocks_Range> m_pitchRestrictions;
	DataCoreOptional<SBuildingBlocks_Range> m_yawRestrictions;
	EGrabRotationMode::Enum m_grabRotationMode = static_cast<EGrabRotationMode::Enum>(0);

	virtual ~SBuildingBlocks_GrabControlsPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_GrabControlsPolicy";
	}

	static const CStringHash TypeNameHash()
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

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_GrabControlsPolicyDef> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "grabBounds", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_grabBounds), sizeof(EBuildingBlocks_GrabBounds::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "grabRotationSpeed", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_grabRotationSpeed), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "grabRotationSlowdown", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_grabRotationSlowdown), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "grabResponsiveness", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_grabResponsiveness), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "pitchRestrictions", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_pitchRestrictions), sizeof(DataCoreOptional<SBuildingBlocks_Range>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "yawRestrictions", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_yawRestrictions), sizeof(DataCoreOptional<SBuildingBlocks_Range>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "grabRotationMode", offsetof(SBuildingBlocks_GrabControlsPolicyDef, m_grabRotationMode), sizeof(EGrabRotationMode::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_GrabControlsPolicyDef));
	}
};

struct SBuildingBlocks_PrimitiveVisualState : public IDataCoreStructure
{
	float m_nInterferenceAmount = 0.0f;

	virtual ~SBuildingBlocks_PrimitiveVisualState() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PrimitiveVisualState";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_PrimitiveSettingsDef : public IDataCoreStructure
{
	DCString m_materialPath;
	SVec2Def m_vUVStart;
	SVec2Def m_vUVSize;
	bool m_isUValuePerPixel = false;
	bool m_isVValuePerPixel = false;
	bool m_isGrouped = false;
	DataCoreOptional<SBuildingBlocks_PrimitiveVisualState> m_visualState;

	virtual ~SBuildingBlocks_PrimitiveSettingsDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PrimitiveSettings";
	}

	static const CStringHash TypeNameHash()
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

	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	bool HasDefaultFieldSettings() const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_PrimitiveSettingsDef> creator;
		static SDataCoreFieldDesc defs[8] =
		{
			{ "materialPath", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_materialPath), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "UVStart", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_vUVStart), sizeof(SVec2Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "UVSize", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_vUVSize), sizeof(SVec2Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "isUValuePerPixel", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_isUValuePerPixel), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "isVValuePerPixel", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_isVValuePerPixel), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "isGrouped", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_isGrouped), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "visualState", offsetof(SBuildingBlocks_PrimitiveSettingsDef, m_visualState), sizeof(DataCoreOptional<SBuildingBlocks_PrimitiveVisualState>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			7u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_PrimitiveSettingsDef));
	}
};

struct SBuildingBlocks_GhostPrimitiveSettingsDef : public IDataCoreStructure
{
	float m_alphaFactor = 0.0f;
	float m_alphaClamp = 0.0f;
	float m_scaleFactor = 0.0f;
	uint8 m_count = 0;
	bool m_rearOffset = false;

	virtual ~SBuildingBlocks_GhostPrimitiveSettingsDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_GhostPrimitiveSettings";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_CalloutSettingsDef : public IDataCoreStructure
{
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_canvas;
	DCString m_activationVariableURL;

	virtual ~SBuildingBlocks_CalloutSettingsDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_CalloutSettings";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_VirtualCursorPolicyDef : public IDataCoreStructure
{
	bool m_hoverFrictionEnabled = false;
	bool m_hoverStateEnabled = false;

	virtual ~SBuildingBlocks_VirtualCursorPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_VirtualCursorPolicy";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_RendererPolicyBaseDef : public IDataCoreStructure
{
	virtual ~SBuildingBlocks_RendererPolicyBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_RendererPolicyBase";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_FlashRendererPolicyDef : public SBuildingBlocks_RendererPolicyBaseDef
{
	bool m_useFlashRenderThreadUpdate = false;
	bool m_transformFrom3D = false;

	virtual ~SBuildingBlocks_FlashRendererPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FlashRendererPolicy";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeNameHash();
	}
};

struct SBuildingBlocks_PrimitiveRendererPolicyDef : public SBuildingBlocks_RendererPolicyBaseDef
{
	bool m_sortViaPivot = false;
	bool m_includeInGroundingEffects = false;

	virtual ~SBuildingBlocks_PrimitiveRendererPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PrimitiveRendererPolicy";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeNameHash();
	}
};

struct SBuildingBlocks_PaintRendererPolicyDef : public SBuildingBlocks_RendererPolicyBaseDef
{
	bool m_sortViaPivot = false;

	virtual ~SBuildingBlocks_PaintRendererPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PaintRendererPolicy";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeNameHash();
	}
};

struct SBuildingBlocks_EntityRendererPolicyDef : public SBuildingBlocks_RendererPolicyBaseDef
{
	bool m_sortViaPivot = false;
	bool m_includeInGroundingEffects = false;

	virtual ~SBuildingBlocks_EntityRendererPolicyDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_EntityRendererPolicy";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_RendererPolicyBaseDef::TypeNameHash();
	}
};

struct SBuildingBlocks_ContextMenuItem : public IDataCoreStructure
{
	CLocIdentifier m_locString;
	DCString m_triggerURL;

	virtual ~SBuildingBlocks_ContextMenuItem() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ContextMenuItem";
	}

	static const CStringHash TypeNameHash()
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
};

struct SBuildingBlocks_ContextMenuPolicyDef : public IDataCoreStructure
{
	DCString m_namespace;
	DataCoreRecordRef<SBuildingBlocks_CanvasDef> m_canvas;
	DataCoreArray<SBuildingBlocks_ContextMenuItem> m_menuItems;
	float m_closeDistance = 0.0f;
	bool m_isLocal = false;
	SBuildingBlocks_WidgetCanvasDef* m_contextMenuRootWidgetDef = nullptr;

	virtual ~SBuildingBlocks_ContextMenuPolicyDef() override;

	static const char* TypeName()
	{
		return "BuildingBlocks_ContextMenuPolicy";
	}

	static const CStringHash TypeNameHash()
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
	virtual IBuildingBlocksPolicyBase* CreatePolicy(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksCanvasEnvironment& rEnvironment) const;

	CBuildingBlocks_SceneNode* CreateMenu(IBuildingBlocksCanvasEnvironment& rEnvironment, CBuildingBlocks_SceneNode* pParentNode, const CBindingsURL& rNamespaceURL) const;
};

struct SBuildingBlocks_WidgetBaseDef : public IDataCoreStructure
{
	DCString m_name;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_parent;
	DataCoreStructPtr<SBuildingBlocks_PreviewSceneBaseDef> m_previewScene;
	DataCoreStructPtr<SBuildingBlocks_PreviewSceneBaseDef> m_previewSceneFlattened;
	DataCoreArray<DataCoreRecordRef<SDCTag>> m_styleTags;
	SBuildingBlocks_PrimitiveSettingsDef m_primitiveSettings;
	SVec3Def m_position;
	SVec3Def m_positionOffset;
	SRad3Def m_orientation;
	SRad3Def m_orientationOffset;
	SVec3Def m_scale;
	SBuildingBlocks_Size m_sizing;
	EBuildingBlocks_AutoScalingMethod::Enum m_autoScalingMethod = static_cast<EBuildingBlocks_AutoScalingMethod::Enum>(0);
	SBuildingBlocks_TRBL m_padding;
	SBuildingBlocks_TRBL m_margin;
	SVec3Def m_pivot;
	SVec3Def m_anchor;
	SBuildingBlocks_Background m_background;
	SBuildingBlocks_Border m_border;
	SBuildingBlocks_SegmentedFill m_segmentedFill;
	SBuildingBlocks_SvgFill m_svgFill;
	DataCoreOptional<SBuildingBlocks_RendererPolicyBaseDef> m_rendererPolicy;
	DataCoreOptional<SBuildingBlocks_LayoutPolicyBase> m_layoutPolicy;
	DataCoreOptional<SBuildingBlocks_LayoutPolicyItemBase> m_layoutPolicyItem;
	DataCoreOptional<SBuildingBlocks_LayoutItemCommon> m_layoutItemCommon;
	DataCoreOptional<SBuildingBlocks_DropTargetPolicyBase> m_dropTargetPolicy;
	DataCoreOptional<SBuildingBlocks_DraggablePolicyBase> m_draggablePolicy;
	DataCoreOptional<SBuildingBlocks_TooltipPolicyDef> m_tooltipPolicy;
	DataCoreOptional<SBuildingBlocks_ContextMenuPolicyDef> m_contextMenuPolicy;
	DataCoreOptional<SBuildingBlocks_GrabControlsPolicyDef> m_grabControlsPolicy;
	DataCoreOptional<SBuildingBlocks_CalloutSettingsDef> m_calloutSettings;
	DataCoreOptional<SBuildingBlocks_ScrollPolicyBase> m_scrollPolicy;
	DataCoreOptional<SBuildingBlocks_VirtualCursorPolicyDef> m_virtualCursorPolicy;
	SBuildingBlocks_Overflow m_overflow;
	SBuildingBlocks_Interactions m_interactions;
	SBuildingBlocks_RadialTransform m_radialTransform;
	SBuildingBlocks_RadialTransformChild m_radialTransformChild;
	SBuildingBlocks_Animation m_animation;
	EBuildingBlocks_RendererType::Enum m_rendererType = static_cast<EBuildingBlocks_RendererType::Enum>(0);
	EBuildingBlocks_CullingLevel::Enum m_cullingLevel = static_cast<EBuildingBlocks_CullingLevel::Enum>(0);
	float m_alpha = 1.0f;
	bool m_isActive = true;
	bool m_affectsLayout = true;
	bool m_affectsAutosize = true;
	bool m_inheritsAlpha = true;
	bool m_inheritsScale = true;
	bool m_inheritsRotation = true;
	bool m_inheritsTranslation = true;
	bool m_inheritsOverflow = false;
	bool m_enableHeldCursor = false;
	bool m_exportNode = true;
	int16 m_focusIndex = -1;
	uint8 m_layer = 5;
	DataCoreArray<SBuildingBlocks_StyleEntryDef> m_inlineStyles;
	DataCoreRecordRef<SBuildingBlocks_AspectRatioLibraryDef> m_aspectRatioLibrary;
	ECursor::Enum m_hoverCursor = static_cast<ECursor::Enum>(-1);
	ECursor::Enum m_heldCursor = static_cast<ECursor::Enum>(0);
	const SBuildingBlocks_WidgetBaseDef* m_childNode = nullptr;
	const SBuildingBlocks_WidgetBaseDef* m_lastChildNode = nullptr;
	const SBuildingBlocks_WidgetBaseDef* m_siblingNode = nullptr;
	const SBuildingBlocks_WidgetBaseDef* m_prevSiblingNode = nullptr;
	uint16 m_index = static_cast<uint16>(-1);

	virtual ~SBuildingBlocks_WidgetBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(IBuildingBlocksCanvasEnvironment& rEnvironment, const CBindingsURL& rNamespaceURL) const;

	virtual IBuildingBlocksRenderer* CreateFlashRenderer(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksFlashService& rService) const
	{
		return nullptr;
	}

	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(CBuildingBlocks_SceneNode& rSceneNode, IEntityComponentUIPrimitiveRenderNode& rService) const
	{
		return nullptr;
	}

	virtual IBuildingBlocksRenderer* CreatePaintRenderer(CBuildingBlocks_SceneNode& rSceneNode, IEntityComponentUIPaintRenderNode& rService) const
	{
		return nullptr;
	}

	virtual IBuildingBlocksRenderer* CreateEntityRenderer(CBuildingBlocks_SceneNode& rSceneNode, IEntityComponentUIEntityService& rService) const
	{
		return nullptr;
	}

	virtual const char* DebugGUI_GetTypeName() const
	{
		return "Element - Base";
	}

	virtual EBuildingBlocks_WidgetType GetWidgetType() const
	{
		return eWT_Base;
	}

	virtual void ClearCloneTarget() {}

	virtual bool IsCloner() const
	{
		return false;
	}

	virtual void GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const {}

	virtual void Development_DoValidation() const {}

	virtual const char* Development_GetURLDescriptor(size_t index) const
	{
		return nullptr;
	}

	static void CreateBindingsOperations(
		const IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL,
		const std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rWidgetStorage,
		CBuildingBlocks_SceneNode& rOperationsNode);

	CryStackStringT<char, 512> BuildLongName() const;
	void ResetToDefault();
	CBuildingBlocks_SceneNode* Instantiate(IBuildingBlocksCanvasEnvironment& rEnvironment, CBuildingBlocks_SceneNode* pParentNode, const CBindingsURL& rNamespaceURL) const;
	CBuildingBlocks_SceneNode* BeginInstantiate(IBuildingBlocksCanvasEnvironment& rEnvironment, CBuildingBlocks_SceneNode* pParentNode, const CBindingsURL& rNamespaceURL) const;

	template<typename TContainer>
	CBuildingBlocks_SceneNode* InstantiateRecursive(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		CBuildingBlocks_SceneNode* pParentNode,
		const CBindingsURL& rNamespaceURL,
		TContainer& rWidgetStorage) const;

	bool UsesNodeCulling() const;
	bool IsAncestorOf(const SBuildingBlocks_WidgetBaseDef& rOther) const;

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_WidgetBaseDef> creator;
		static SDataCoreFieldDesc defs[58] =
		{
			{ "name", offsetof(SBuildingBlocks_WidgetBaseDef, m_name), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "parent", offsetof(SBuildingBlocks_WidgetBaseDef, m_parent), sizeof(DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "previewScene", offsetof(SBuildingBlocks_WidgetBaseDef, m_previewScene), sizeof(DataCoreStructPtr<SBuildingBlocks_PreviewSceneBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "previewSceneFlattened", offsetof(SBuildingBlocks_WidgetBaseDef, m_previewSceneFlattened), sizeof(DataCoreStructPtr<SBuildingBlocks_PreviewSceneBaseDef>), static_cast<EDataCoreFieldType>(528), false, nullptr },
			{ "styleTags", offsetof(SBuildingBlocks_WidgetBaseDef, m_styleTags), sizeof(DataCoreArray<DataCoreRecordRef<SDCTag>>), static_cast<EDataCoreFieldType>(784), true, nullptr },
			{ "primitiveSettings", offsetof(SBuildingBlocks_WidgetBaseDef, m_primitiveSettings), sizeof(SBuildingBlocks_PrimitiveSettingsDef), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "position", offsetof(SBuildingBlocks_WidgetBaseDef, m_position), sizeof(SVec3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "positionOffset", offsetof(SBuildingBlocks_WidgetBaseDef, m_positionOffset), sizeof(SVec3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "orientation", offsetof(SBuildingBlocks_WidgetBaseDef, m_orientation), sizeof(SRad3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "orientationOffset", offsetof(SBuildingBlocks_WidgetBaseDef, m_orientationOffset), sizeof(SRad3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "scale", offsetof(SBuildingBlocks_WidgetBaseDef, m_scale), sizeof(SVec3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "sizing", offsetof(SBuildingBlocks_WidgetBaseDef, m_sizing), sizeof(SBuildingBlocks_Size), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "autoScalingMethod", offsetof(SBuildingBlocks_WidgetBaseDef, m_autoScalingMethod), sizeof(EBuildingBlocks_AutoScalingMethod::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "padding", offsetof(SBuildingBlocks_WidgetBaseDef, m_padding), sizeof(SBuildingBlocks_TRBL), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "margin", offsetof(SBuildingBlocks_WidgetBaseDef, m_margin), sizeof(SBuildingBlocks_TRBL), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "pivot", offsetof(SBuildingBlocks_WidgetBaseDef, m_pivot), sizeof(SVec3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "anchor", offsetof(SBuildingBlocks_WidgetBaseDef, m_anchor), sizeof(SVec3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "background", offsetof(SBuildingBlocks_WidgetBaseDef, m_background), sizeof(SBuildingBlocks_Background), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "border", offsetof(SBuildingBlocks_WidgetBaseDef, m_border), sizeof(SBuildingBlocks_Border), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "segmentedFill", offsetof(SBuildingBlocks_WidgetBaseDef, m_segmentedFill), sizeof(SBuildingBlocks_SegmentedFill), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "svgFill", offsetof(SBuildingBlocks_WidgetBaseDef, m_svgFill), sizeof(SBuildingBlocks_SvgFill), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "rendererPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_rendererPolicy), sizeof(DataCoreOptional<SBuildingBlocks_RendererPolicyBaseDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "layoutPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_layoutPolicy), sizeof(DataCoreOptional<SBuildingBlocks_LayoutPolicyBase>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "layoutPolicyItem", offsetof(SBuildingBlocks_WidgetBaseDef, m_layoutPolicyItem), sizeof(DataCoreOptional<SBuildingBlocks_LayoutPolicyItemBase>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "layoutItemCommon", offsetof(SBuildingBlocks_WidgetBaseDef, m_layoutItemCommon), sizeof(DataCoreOptional<SBuildingBlocks_LayoutItemCommon>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "dropTargetPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_dropTargetPolicy), sizeof(DataCoreOptional<SBuildingBlocks_DropTargetPolicyBase>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "draggablePolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_draggablePolicy), sizeof(DataCoreOptional<SBuildingBlocks_DraggablePolicyBase>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "tooltipPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_tooltipPolicy), sizeof(DataCoreOptional<SBuildingBlocks_TooltipPolicyDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "contextMenuPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_contextMenuPolicy), sizeof(DataCoreOptional<SBuildingBlocks_ContextMenuPolicyDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "grabControlsPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_grabControlsPolicy), sizeof(DataCoreOptional<SBuildingBlocks_GrabControlsPolicyDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "calloutSettings", offsetof(SBuildingBlocks_WidgetBaseDef, m_calloutSettings), sizeof(DataCoreOptional<SBuildingBlocks_CalloutSettingsDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "scrollPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_scrollPolicy), sizeof(DataCoreOptional<SBuildingBlocks_ScrollPolicyBase>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "virtualCursorPolicy", offsetof(SBuildingBlocks_WidgetBaseDef, m_virtualCursorPolicy), sizeof(DataCoreOptional<SBuildingBlocks_VirtualCursorPolicyDef>), static_cast<EDataCoreFieldType>(272), false, nullptr },
			{ "overflow", offsetof(SBuildingBlocks_WidgetBaseDef, m_overflow), sizeof(SBuildingBlocks_Overflow), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "interactions", offsetof(SBuildingBlocks_WidgetBaseDef, m_interactions), sizeof(SBuildingBlocks_Interactions), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "radialTransform", offsetof(SBuildingBlocks_WidgetBaseDef, m_radialTransform), sizeof(SBuildingBlocks_RadialTransform), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "radialTransformChild", offsetof(SBuildingBlocks_WidgetBaseDef, m_radialTransformChild), sizeof(SBuildingBlocks_RadialTransformChild), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "animation", offsetof(SBuildingBlocks_WidgetBaseDef, m_animation), sizeof(SBuildingBlocks_Animation), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "rendererType", offsetof(SBuildingBlocks_WidgetBaseDef, m_rendererType), sizeof(EBuildingBlocks_RendererType::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "cullingLevel", offsetof(SBuildingBlocks_WidgetBaseDef, m_cullingLevel), sizeof(EBuildingBlocks_CullingLevel::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "alpha", offsetof(SBuildingBlocks_WidgetBaseDef, m_alpha), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "isActive", offsetof(SBuildingBlocks_WidgetBaseDef, m_isActive), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "affectsLayout", offsetof(SBuildingBlocks_WidgetBaseDef, m_affectsLayout), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "affectsAutosize", offsetof(SBuildingBlocks_WidgetBaseDef, m_affectsAutosize), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritsAlpha", offsetof(SBuildingBlocks_WidgetBaseDef, m_inheritsAlpha), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritsScale", offsetof(SBuildingBlocks_WidgetBaseDef, m_inheritsScale), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritsRotation", offsetof(SBuildingBlocks_WidgetBaseDef, m_inheritsRotation), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritsTranslation", offsetof(SBuildingBlocks_WidgetBaseDef, m_inheritsTranslation), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "inheritsOverflow", offsetof(SBuildingBlocks_WidgetBaseDef, m_inheritsOverflow), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "enableHeldCursor", offsetof(SBuildingBlocks_WidgetBaseDef, m_enableHeldCursor), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "exportNode", offsetof(SBuildingBlocks_WidgetBaseDef, m_exportNode), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "focusIndex", offsetof(SBuildingBlocks_WidgetBaseDef, m_focusIndex), sizeof(int16), static_cast<EDataCoreFieldType>(3), false, nullptr },
			{ "layer", offsetof(SBuildingBlocks_WidgetBaseDef, m_layer), sizeof(uint8), static_cast<EDataCoreFieldType>(6), false, nullptr },
			{ "inlineStyles", offsetof(SBuildingBlocks_WidgetBaseDef, m_inlineStyles), sizeof(DataCoreArray<SBuildingBlocks_StyleEntryDef>), static_cast<EDataCoreFieldType>(16), true, nullptr },
			{ "aspectRatioLibrary", offsetof(SBuildingBlocks_WidgetBaseDef, m_aspectRatioLibrary), sizeof(DataCoreRecordRef<SBuildingBlocks_AspectRatioLibraryDef>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "hoverCursor", offsetof(SBuildingBlocks_WidgetBaseDef, m_hoverCursor), sizeof(ECursor::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "heldCursor", offsetof(SBuildingBlocks_WidgetBaseDef, m_heldCursor), sizeof(ECursor::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			57u,
			nullptr,
			bDoPostLoad,
			sizeof(SBuildingBlocks_WidgetBaseDef));
	}
};

struct SBuildingBlocks_WidgetDisplayBaseDef : public SBuildingBlocks_WidgetBaseDef
{
	virtual ~SBuildingBlocks_WidgetDisplayBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_DisplayWidget";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetBaseDef::TypeNameHash();
	}

	virtual IBuildingBlocksRenderer* CreateFlashRenderer(CBuildingBlocks_SceneNode& rSceneNode, IBuildingBlocksFlashService& rService) const override;
	virtual IBuildingBlocksRenderer* CreatePrimitiveRenderer(CBuildingBlocks_SceneNode& rSceneNode, IEntityComponentUIPrimitiveRenderNode& rService) const override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(CBuildingBlocks_SceneNode& rSceneNode, IEntityComponentUIPaintRenderNode& rService) const override;
};

struct SBuildingBlocks_WidgetBaseEntityDef : public SBuildingBlocks_WidgetBaseDef
{
	SBuildingBlocks_EntityEffectsDef m_effects;
	STintPaletteRefDef m_tintPalette;
	SRad3Def m_contentOrientation;
	DataCoreRecordRef<SDCTag> m_geometryTag;
	DCString m_materialPath;
	DataCoreArray<DCString> m_loadoutNames;
	RuntimeImageSource::Enum m_imageSource = static_cast<RuntimeImageSource::Enum>(0);
	float m_contentScaleLimitMin = 0.0f;
	float m_contentScaleLimitMax = 0.0f;
	float m_dirt = 0.0f;
	float m_wear = 0.0f;
	bool m_useCustomPivot = false;
	DCString m_spawnerType;

	virtual ~SBuildingBlocks_WidgetBaseEntityDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_EntityWidgetBase";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetBaseDef::TypeNameHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_WidgetBaseEntityDef> creator;
		static SDataCoreFieldDesc defs[14] =
		{
			{ "effects", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_effects), sizeof(SBuildingBlocks_EntityEffectsDef), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "tintPalette", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_tintPalette), sizeof(STintPaletteRefDef), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "contentOrientation", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_contentOrientation), sizeof(SRad3Def), static_cast<EDataCoreFieldType>(16), false, nullptr },
			{ "geometryTag", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_geometryTag), sizeof(DataCoreRecordRef<SDCTag>), static_cast<EDataCoreFieldType>(784), false, nullptr },
			{ "materialPath", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_materialPath), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ "loadoutNames", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_loadoutNames), sizeof(DataCoreArray<DCString>), static_cast<EDataCoreFieldType>(10), true, nullptr },
			{ "imageSource", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_imageSource), sizeof(RuntimeImageSource::Enum), static_cast<EDataCoreFieldType>(15), false, nullptr },
			{ "contentScaleLimitMin", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_contentScaleLimitMin), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "contentScaleLimitMax", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_contentScaleLimitMax), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "dirt", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_dirt), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "wear", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_wear), sizeof(float), static_cast<EDataCoreFieldType>(11), false, nullptr },
			{ "useCustomPivot", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_useCustomPivot), sizeof(bool), static_cast<EDataCoreFieldType>(1), false, nullptr },
			{ "spawnerType", offsetof(SBuildingBlocks_WidgetBaseEntityDef, m_spawnerType), sizeof(DCString), static_cast<EDataCoreFieldType>(10), false, nullptr },
			{ nullptr, 0, 0, static_cast<EDataCoreFieldType>(0), false, nullptr }
		};
		pDC->RegisterStruct(
			typeName,
			&creator,
			defs,
			13u,
			"BuildingBlocks_WidgetBase",
			bDoPostLoad,
			sizeof(SBuildingBlocks_WidgetBaseEntityDef));
	}
};

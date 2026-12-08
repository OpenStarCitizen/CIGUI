#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksModularKit_edef.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <cstddef>
#include <map>

namespace EBuildingBlocks_FillStyle
{
	enum Enum : int
	{
		Filled = 0,
		Ghost = 1,
		UNDEFINED = 2
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Filled", Filled },
			{ "Ghost", Ghost },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_AxisDirection
{
	enum Enum : int
	{
		Horizontal = 0,
		Vertical = 1,
		UNDEFINED = 2
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Horizontal", Horizontal },
			{ "Vertical", Vertical },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_DropdownAlignment
{
	enum Enum : int
	{
		Up = 0,
		Down = 1,
		UNDEFINED = 2
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Up", Up },
			{ "Down", Down },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_SeparatorStyle
{
	enum Enum : int
	{
		Primary = 0,
		Secondary = 1,
		Tertiary = 2,
		UNDEFINED = 3
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Primary", Primary },
			{ "Secondary", Secondary },
			{ "Tertiary", Tertiary },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_ProgressMeterState
{
	enum Enum : int
	{
		Static = 0,
		Active = 1,
		UNDEFINED = 2
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Static", Static },
			{ "Active", Active },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_ContentBoxPosition
{
	enum Enum : int
	{
		Top = 0,
		Right = 1,
		Bottom = 2,
		Left = 3,
		UNDEFINED = 4
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Top", Top },
			{ "Right", Right },
			{ "Bottom", Bottom },
			{ "Left", Left },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_BackgroundType
{
	enum Enum : int
	{
		None = 0,
		Texture = 1,
		UNDEFINED = 2
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "None", None },
			{ "Texture", Texture },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_TextureOrientation
{
	enum Enum : int
	{
		Landscape = 0,
		Portrait = 1,
		UNDEFINED = 2
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "Landscape", Landscape },
			{ "Portrait", Portrait },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

namespace EBuildingBlocks_FlipDirection
{
	enum Enum : int
	{
		None = 0,
		Vertical = 1,
		Horizontal = 2,
		Both = 3,
		UNDEFINED = 4
	};

	inline std::map<CryStringT<char>, int>* DataCoreGetEnums()
	{
		static std::map<CryStringT<char>, int> values =
		{
			{ "None", None },
			{ "Vertical", Vertical },
			{ "Horizontal", Horizontal },
			{ "Both", Both },
			{ "UNDEFINED", UNDEFINED }
		};
		return &values;
	}
}

struct SBuildingBlocks_ComponentLabelPropertiesDef : public IDataCoreStructure
{
	bool m_show = false;
	CLocIdentifier m_label;
	EBuildingBlocks_TextFieldWidgetStylePreset::Enum m_style = static_cast<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>(0);
	EBuildingBlocks_CaseModifierType::Enum m_caseModifier = static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);
	float m_anchorToParentX = 0.0f;
	float m_anchorToParentY = 0.0f;
	float m_scale = 0.0f;

	virtual ~SBuildingBlocks_ComponentLabelPropertiesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentLabelProperties";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentLabelProperties").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_ComponentLabelProperties";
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
		static SRecordCreator<SBuildingBlocks_ComponentLabelPropertiesDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<bool>("show", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_show)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("label", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_label)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>("style", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_style)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("caseModifier", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_caseModifier)),
			SDataCoreFieldDesc::Create<float>("anchorToParentX", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_anchorToParentX)),
			SDataCoreFieldDesc::Create<float>("anchorToParentY", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_anchorToParentY)),
			SDataCoreFieldDesc::Create<float>("scale", offsetof(SBuildingBlocks_ComponentLabelPropertiesDef, m_scale)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 7u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_ComponentLabelPropertiesDef));
	}
};

struct SBuildingBlocks_ComponentCaptionPropertiesDef : public IDataCoreStructure
{
	bool m_show = false;
	CLocIdentifier m_caption;
	EBuildingBlocks_TextFieldWidgetStylePreset::Enum m_style = static_cast<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>(0);
	EBuildingBlocks_CaseModifierType::Enum m_caseModifier = static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);

	virtual ~SBuildingBlocks_ComponentCaptionPropertiesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentCaptionProperties";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentCaptionProperties").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_ComponentCaptionProperties";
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
		static SRecordCreator<SBuildingBlocks_ComponentCaptionPropertiesDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<bool>("show", offsetof(SBuildingBlocks_ComponentCaptionPropertiesDef, m_show)),
			SDataCoreFieldDesc::Create<CLocIdentifier>("caption", offsetof(SBuildingBlocks_ComponentCaptionPropertiesDef, m_caption)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>("style", offsetof(SBuildingBlocks_ComponentCaptionPropertiesDef, m_style)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("caseModifier", offsetof(SBuildingBlocks_ComponentCaptionPropertiesDef, m_caseModifier)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_ComponentCaptionPropertiesDef));
	}
};

struct SBuildingBlocks_ComponentIconPropertiesDef : public IDataCoreStructure
{
	bool m_show = false;
	EBuildingBlocks_IconWidgetPreset::Enum m_iconPreset = EBuildingBlocks_IconWidgetPreset::_None;
	DCString m_customIcon;
	float m_anchorToParentX = 0.0f;
	float m_anchorToParentY = 0.0f;
	float m_scale = 0.0f;

	virtual ~SBuildingBlocks_ComponentIconPropertiesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentIconProperties";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentIconProperties").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_ComponentIconProperties";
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
		static SRecordCreator<SBuildingBlocks_ComponentIconPropertiesDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<bool>("show", offsetof(SBuildingBlocks_ComponentIconPropertiesDef, m_show)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_IconWidgetPreset::Enum>("iconPreset", offsetof(SBuildingBlocks_ComponentIconPropertiesDef, m_iconPreset)),
			SDataCoreFieldDesc::Create<DCString>("customIcon", offsetof(SBuildingBlocks_ComponentIconPropertiesDef, m_customIcon)),
			SDataCoreFieldDesc::Create<float>("anchorToParentX", offsetof(SBuildingBlocks_ComponentIconPropertiesDef, m_anchorToParentX)),
			SDataCoreFieldDesc::Create<float>("anchorToParentY", offsetof(SBuildingBlocks_ComponentIconPropertiesDef, m_anchorToParentY)),
			SDataCoreFieldDesc::Create<float>("scale", offsetof(SBuildingBlocks_ComponentIconPropertiesDef, m_scale)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 6u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_ComponentIconPropertiesDef));
	}
};

struct SBuildingBlocks_ComponentBadgePropertiesDef : public IDataCoreStructure
{
	CLocIdentifier m_badgeLabel;
	EBuildingBlocks_TextFieldWidgetStylePreset::Enum m_style = static_cast<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>(0);
	EBuildingBlocks_CaseModifierType::Enum m_caseModifier = static_cast<EBuildingBlocks_CaseModifierType::Enum>(0);
	EBuildingBlocks_FillStyle::Enum m_fillStyle = EBuildingBlocks_FillStyle::Filled;

	virtual ~SBuildingBlocks_ComponentBadgePropertiesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentBadgeProperties";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentBadgeProperties").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_ComponentBadgeProperties";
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
		static SRecordCreator<SBuildingBlocks_ComponentBadgePropertiesDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<CLocIdentifier>("badgeLabel", offsetof(SBuildingBlocks_ComponentBadgePropertiesDef, m_badgeLabel)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>("style", offsetof(SBuildingBlocks_ComponentBadgePropertiesDef, m_style)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_CaseModifierType::Enum>("caseModifier", offsetof(SBuildingBlocks_ComponentBadgePropertiesDef, m_caseModifier)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_FillStyle::Enum>("fillStyle", offsetof(SBuildingBlocks_ComponentBadgePropertiesDef, m_fillStyle)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_ComponentBadgePropertiesDef));
	}
};

struct SBuildingBlocks_ComponentTexturePropertiesDef : public IDataCoreStructure
{
	float m_alpha = 0.0f;
	bool m_flipH = false;
	bool m_flipV = false;
	EBuildingBlocks_TextureOrientation::Enum m_orientation = EBuildingBlocks_TextureOrientation::Landscape;

	virtual ~SBuildingBlocks_ComponentTexturePropertiesDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentTextureProperties";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_ComponentTextureProperties").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_ComponentTextureProperties";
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
		static SRecordCreator<SBuildingBlocks_ComponentTexturePropertiesDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<float>("alpha", offsetof(SBuildingBlocks_ComponentTexturePropertiesDef, m_alpha)),
			SDataCoreFieldDesc::Create<bool>("flipH", offsetof(SBuildingBlocks_ComponentTexturePropertiesDef, m_flipH)),
			SDataCoreFieldDesc::Create<bool>("flipV", offsetof(SBuildingBlocks_ComponentTexturePropertiesDef, m_flipV)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_TextureOrientation::Enum>("orientation", offsetof(SBuildingBlocks_ComponentTexturePropertiesDef, m_orientation)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_ComponentTexturePropertiesDef));
	}
};

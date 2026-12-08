#include "StdAfx.h"
#include "Defs/BindingsOperations_def.h"
#include "Defs/BuildingBlocksStyles_def.inl"
#include <Bindings/BindingsVariantVariable.h>
#include <CryCore/Assert/CryAssert.h>
#include <CryCore/CryFixedString.h>
#include <CryCore/CryGUID.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreRecordRef.h>
#include <CryCore/Math/Cry_Color.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <vector>

static ColorB ResolveOptionalColor(
	const DataCoreOptional<SBuildingBlocks_ColorBaseDef>& rOptionalColor,
	const IBuildingBlocksCanvasEnvironment* pEnvironment)
{
	if (pEnvironment != nullptr && rOptionalColor.get() != nullptr)
	{
		return rOptionalColor->GetColor(*pEnvironment, nullptr);
	}
	return ColorB(255, 255, 255, 255);
}

struct SBindingsOperations_ColorFromStringDef : public SBindingsOperations_ColorBaseDef
{
	SBindingsOperations_ColorFromStringDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromString";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromStringDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_ColorFromStringDef, m_input)),
			SDataCoreFieldDesc::Create<bool>("threeChannels", offsetof(SBindingsOperations_ColorFromStringDef, m_threeChannels)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromStringDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		CryStackStringT<char, 512> colorString(args[0].AsString());
		int base = 10;
		if (colorString.Left(1) == "#")
		{
			colorString.TrimLeft('#');
			base = 16;
		}
		const uint32 packed = static_cast<uint32>(strtoul(colorString.c_str(), nullptr, base));
		ColorB temp;
		temp.r = static_cast<uint8>((packed >> 16) & 0xFF);
		temp.g = static_cast<uint8>((packed >> 8) & 0xFF);
		temp.b = static_cast<uint8>(packed & 0xFF);
		temp.a = m_threeChannels ? 255 : static_cast<uint8>((packed >> 24) & 0xFF);
		output = temp;
	}

	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
	bool m_threeChannels = false;
};

struct SBindingsOperations_ColorFromIntegerRGBADef : public SBindingsOperations_ColorBaseDef
{
	enum ETargetArgs
	{
		eRed = 0,
		eGreen = 1,
		eBlue = 2
	};

	SBindingsOperations_ColorFromIntegerRGBADef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromIntegerRGBA";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromIntegerRGBADef> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			SDataCoreFieldDesc::Create<int64>("defaultRedValue", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_defaultRedValue)),
			SDataCoreFieldDesc::Create<int64>("defaultGreenValue", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_defaultGreenValue)),
			SDataCoreFieldDesc::Create<int64>("defaultBlueValue", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_defaultBlueValue)),
			SDataCoreFieldDesc::Create<int64>("defaultAlphaValue", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_defaultAlphaValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputRed", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_inputRed)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputGreen", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_inputGreen)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputBlue", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_inputBlue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("inputAlpha", offsetof(SBindingsOperations_ColorFromIntegerRGBADef, m_inputAlpha)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromIntegerRGBADef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputRed.get());
		m_opTargets.push_back(m_inputGreen.get());
		m_opTargets.push_back(m_inputBlue.get());
		m_opTargets.push_back(m_inputAlpha.get());

		const SBindingsVariantBase initialValues[4] =
		{
			SBindingsVariantBase(m_defaultRedValue),
			SBindingsVariantBase(m_defaultGreenValue),
			SBindingsVariantBase(m_defaultBlueValue),
			SBindingsVariantBase(m_defaultAlphaValue)
		};
		for (size_t i = 0; i < 4; ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < 4)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const ColorB temp(
			static_cast<uint8>(args[eRed].AsInteger()),
			static_cast<uint8>(args[eGreen].AsInteger()),
			static_cast<uint8>(args[eBlue].AsInteger()),
			static_cast<uint8>(args[3].AsInteger()));
		output = temp;
	}

	int64 m_defaultRedValue = 0;
	int64 m_defaultGreenValue = 0;
	int64 m_defaultBlueValue = 0;
	int64 m_defaultAlphaValue = 0;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputRed;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputGreen;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputBlue;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_inputAlpha;
	std::array<SBindingsVariantVariable, 4> m_values;
};

struct SBindingsOperations_ColorFromIntegerPackedDef : public SBindingsOperations_ColorBaseDef
{
	SBindingsOperations_ColorFromIntegerPackedDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromIntegerPacked";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromIntegerPackedDef> creator;
		static SDataCoreFieldDesc defs[2] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_ColorFromIntegerPackedDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromIntegerPackedDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const uint32 packed = static_cast<uint32>(args[0].AsInteger());
		const ColorB temp(
			static_cast<uint8>(packed & 0xFF),
			static_cast<uint8>((packed >> 8) & 0xFF),
			static_cast<uint8>((packed >> 16) & 0xFF),
			static_cast<uint8>((packed >> 24) & 0xFF));
		output = temp;
	}

	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
};

struct SBindingsOperations_ColorFromNumberRGBADef : public SBindingsOperations_ColorBaseDef
{
	enum ETargetArgs
	{
		eRed = 0,
		eGreen = 1,
		eBlue = 2
	};

	SBindingsOperations_ColorFromNumberRGBADef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromNumberRGBA";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromNumberRGBADef> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			SDataCoreFieldDesc::Create<float>("defaultRedValue", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_defaultRedValue)),
			SDataCoreFieldDesc::Create<float>("defaultGreenValue", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_defaultGreenValue)),
			SDataCoreFieldDesc::Create<float>("defaultBlueValue", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_defaultBlueValue)),
			SDataCoreFieldDesc::Create<float>("defaultAlphaValue", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_defaultAlphaValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputRed", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_inputRed)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputGreen", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_inputGreen)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputBlue", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_inputBlue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("inputAlpha", offsetof(SBindingsOperations_ColorFromNumberRGBADef, m_inputAlpha)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromNumberRGBADef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_inputRed.get());
		m_opTargets.push_back(m_inputGreen.get());
		m_opTargets.push_back(m_inputBlue.get());
		m_opTargets.push_back(m_inputAlpha.get());

		const SBindingsVariantBase initialValues[4] =
		{
			SBindingsVariantBase(m_defaultRedValue),
			SBindingsVariantBase(m_defaultGreenValue),
			SBindingsVariantBase(m_defaultBlueValue),
			SBindingsVariantBase(m_defaultAlphaValue)
		};
		for (size_t i = 0; i < 4; ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < 4)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const ColorB temp(
			static_cast<uint8>(clamp_tpl(args[eRed].AsNumber() * 255.0f, 0.0f, 255.0f)),
			static_cast<uint8>(clamp_tpl(args[eGreen].AsNumber() * 255.0f, 0.0f, 255.0f)),
			static_cast<uint8>(clamp_tpl(args[eBlue].AsNumber() * 255.0f, 0.0f, 255.0f)),
			static_cast<uint8>(clamp_tpl(args[3].AsNumber() * 255.0f, 0.0f, 255.0f)));
		output = temp;
	}

	float m_defaultRedValue = 0.0f;
	float m_defaultGreenValue = 0.0f;
	float m_defaultBlueValue = 0.0f;
	float m_defaultAlphaValue = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputRed;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputGreen;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputBlue;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_inputAlpha;
	std::array<SBindingsVariantVariable, 4> m_values;
};

struct SBindingsOperations_ColorFromNumberInterpolateDef : public SBindingsOperations_ColorBaseDef
{
	enum ETargetArgs
	{
		eColorA = 1,
		eColorB = 2
	};

	SBindingsOperations_ColorFromNumberInterpolateDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromNumberInterpolate";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromNumberInterpolateDef> creator;
		static SDataCoreFieldDesc defs[9] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("defaultColorA", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_defaultColorA)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("defaultColorB", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_defaultColorB)),
			SDataCoreFieldDesc::Create<float>("amount", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_amount)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_NumberBaseDef>>("input", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_input)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_ColorBaseDef>>("inputColorA", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_inputColorA)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_ColorBaseDef>>("inputColorB", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_inputColorB)),
			SDataCoreFieldDesc::Create<bool>("hsvMode", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_hsvMode)),
			SDataCoreFieldDesc::Create<bool>("threeChannels", offsetof(SBindingsOperations_ColorFromNumberInterpolateDef, m_threeChannels)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 8u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromNumberInterpolateDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
		m_opTargets.push_back(m_inputColorA.get());
		m_opTargets.push_back(m_inputColorB.get());

		const ColorB defaultColor(255, 255, 255, 255);
		const SBindingsVariantBase initialValues[3] =
		{
			SBindingsVariantBase(m_amount),
			SBindingsVariantBase(defaultColor),
			SBindingsVariantBase(defaultColor)
		};
		for (size_t i = 0; i < 3; ++i)
		{
			m_values[i].CopyValue(initialValues[i]);
		}
	}

	virtual void WriteOperationValue(size_t index, SBindingsVariantVariable& value) const override
	{
		if (index < 3)
		{
			value.CopyValue(m_values[index]);
		}
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const ColorB white(255, 255, 255, 255);
		const ColorB argColorA = args[eColorA].AsColor();
		const ColorB argColorB = args[eColorB].AsColor();

		ColorB colorA = ResolveOptionalColor(m_defaultColorA, pEnvironment);
		ColorB colorB = ResolveOptionalColor(m_defaultColorB, pEnvironment);
		if (argColorA != white)
		{
			colorA = argColorA;
		}
		if (argColorB != white)
		{
			colorB = argColorB;
		}

		const float t = clamp_tpl(args[0].AsNumber(), 0.0f, 1.0f);
		ColorB result;

		if (!m_hsvMode)
		{
			result.lerpFloat(colorA, colorB, t);
			if (m_threeChannels)
			{
				result.a = 255;
			}
		}
		else
		{
			float hA = 0.0f;
			float sA = 0.0f;
			float vA = 0.0f;
			ColorF(colorA).toHSV(hA, sA, vA);

			float hB = 0.0f;
			float sB = 0.0f;
			float vB = 0.0f;
			ColorF(colorB).toHSV(hB, sB, vB);

			const ColorB hsvA(ColorF(hA, sA, vA, static_cast<float>(colorA.a) / 255.0f));
			const ColorB hsvB(ColorF(hB, sB, vB, static_cast<float>(colorB.a) / 255.0f));
			ColorB hsvLerped;
			hsvLerped.lerpFloat(hsvA, hsvB, t);

			ColorF finalColor;
			finalColor.fromHSV(
				clamp_tpl(static_cast<float>(hsvLerped.r) / 255.0f, 0.0f, 1.0f),
				clamp_tpl(static_cast<float>(hsvLerped.g) / 255.0f, 0.0f, 1.0f),
				clamp_tpl(static_cast<float>(hsvLerped.b) / 255.0f, 0.0f, 1.0f));
			finalColor.a = clamp_tpl(static_cast<float>(hsvLerped.a) / 255.0f, 0.0f, 1.0f);
			result = ColorB(finalColor);
		}

		output = result;
	}

	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_defaultColorA;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_defaultColorB;
	float m_amount = 0.0f;
	DataCoreStructPtr<SBindingsOperations_NumberBaseDef> m_input;
	DataCoreStructPtr<SBindingsOperations_ColorBaseDef> m_inputColorA;
	DataCoreStructPtr<SBindingsOperations_ColorBaseDef> m_inputColorB;
	bool m_hsvMode = false;
	bool m_threeChannels = false;
	std::array<SBindingsVariantVariable, 3> m_values;
};

struct SBuildingBlocks_ColorIntegerPairDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_ColorIntegerPairDef";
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
		static SRecordCreator<SBuildingBlocks_ColorIntegerPairDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<int64>("integer", offsetof(SBuildingBlocks_ColorIntegerPairDef, m_integer)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_ColorIntegerPairDef, m_color)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_ColorIntegerPairDef));
	}

	int64 m_integer = 0;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_color;
};

struct SBindingsOperations_ColorFromIntegerSwitchDef : public SBindingsOperations_ColorBaseDef
{
	SBindingsOperations_ColorFromIntegerSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromIntegerSwitch";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromIntegerSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("defaultValue", offsetof(SBindingsOperations_ColorFromIntegerSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_IntegerBaseDef>>("input", offsetof(SBindingsOperations_ColorFromIntegerSwitchDef, m_input)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_ColorIntegerPairDef>>("pairs", offsetof(SBindingsOperations_ColorFromIntegerSwitchDef, m_pairs)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromIntegerSwitchDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const int64 value = args[0].AsInteger();
		for (const SBuildingBlocks_ColorIntegerPairDef& rPair : m_pairs)
		{
			if (rPair.m_integer == value)
			{
				output = ResolveOptionalColor(rPair.m_color, pEnvironment);
				return;
			}
		}
		output = ResolveOptionalColor(m_defaultValue, pEnvironment);
	}

	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_defaultValue;
	DataCoreStructPtr<SBindingsOperations_IntegerBaseDef> m_input;
	DataCoreArray<SBuildingBlocks_ColorIntegerPairDef> m_pairs;
};

struct SBindingsOperations_TagColorPairDef : public IDataCoreStructure
{
	static const char* TypeName()
	{
		return "BuildingBlocks_TagColorPair";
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
		static SRecordCreator<SBindingsOperations_TagColorPairDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("first", offsetof(SBindingsOperations_TagColorPairDef, m_first)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("second", offsetof(SBindingsOperations_TagColorPairDef, m_second)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SBindingsOperations_TagColorPairDef));
	}

	DataCoreRecordRef<SDCTag> m_first;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_second;
};

struct SBindingsOperations_ColorFromTagSwitchDef : public SBindingsOperations_ColorBaseDef
{
	SBindingsOperations_ColorFromTagSwitchDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_BindingsColorFromTagSwitch";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromTagSwitchDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("defaultValue", offsetof(SBindingsOperations_ColorFromTagSwitchDef, m_defaultValue)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBindingsOperations_TagColorPairDef>>("pairs", offsetof(SBindingsOperations_ColorFromTagSwitchDef, m_pairs)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_StringBaseDef>>("input", offsetof(SBindingsOperations_ColorFromTagSwitchDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromTagSwitchDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		output = ResolveOptionalColor(m_defaultValue, pEnvironment);
		const CryStringT<char>& rValue = args[0].AsString();
		const CryGUID guid = CryGUID::IsValidGUIDFormat(rValue.c_str()) ? CryGUID::Construct(rValue.c_str()) : CryGUID::Null();
		if (!guid.IsNull())
		{
			for (const SBindingsOperations_TagColorPairDef& rPair : m_pairs)
			{
				if (guid == rPair.m_first.GetGUID())
				{
					output = ResolveOptionalColor(rPair.m_second, pEnvironment);
					return;
				}
			}
		}
	}

	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_defaultValue;
	DataCoreArray<SBindingsOperations_TagColorPairDef> m_pairs;
	DataCoreStructPtr<SBindingsOperations_StringBaseDef> m_input;
};

struct SBindingsOperations_ColorFromBooleanToggleDef : public SBindingsOperations_ColorBaseDef
{
	SBindingsOperations_ColorFromBooleanToggleDef()
	{
		m_createdAtRuntime = false;
	}

	static const char* TypeName()
	{
		return "BuildingBlocks_ColorFromBooleanToggle";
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

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBindingsOperations_ColorFromBooleanToggleDef> creator;
		static SDataCoreFieldDesc defs[4] =
		{
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("colorIfTrue", offsetof(SBindingsOperations_ColorFromBooleanToggleDef, m_colorIfTrue)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("colorIfFalse", offsetof(SBindingsOperations_ColorFromBooleanToggleDef, m_colorIfFalse)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBindingsOperations_BooleanBaseDef>>("input", offsetof(SBindingsOperations_ColorFromBooleanToggleDef, m_input)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, "BuildingBlocks_BindingsColorBase", bDoPostLoad, sizeof(SBindingsOperations_ColorFromBooleanToggleDef));
	}

	virtual void PostLoad() override
	{
		m_opTargets.push_back(m_input.get());
	}

	virtual void PerformOperation(
		const std::vector<SBindingsVariantVariable>& args,
		SBindingsVariantVariable& output,
		const IBuildingBlocksCanvasEnvironment* pEnvironment) const override
	{
		const bool condition = args[0].AsBoolean();
		output = ResolveOptionalColor(condition ? m_colorIfTrue : m_colorIfFalse, pEnvironment);
	}

	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_colorIfTrue;
	DataCoreOptional<SBuildingBlocks_ColorBaseDef> m_colorIfFalse;
	DataCoreStructPtr<SBindingsOperations_BooleanBaseDef> m_input;
};

DC_DECLARE_AUTO_REGISTER(BindingsOperationsColor_def)
{
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromString", SBindingsOperations_ColorFromStringDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromIntegerRGBA", SBindingsOperations_ColorFromIntegerRGBADef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromIntegerPacked", SBindingsOperations_ColorFromIntegerPackedDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromNumberRGBA", SBindingsOperations_ColorFromNumberRGBADef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromNumberInterpolate", SBindingsOperations_ColorFromNumberInterpolateDef, true);
	DC_REGISTER_STRUCT("BuildingBlocks_ColorIntegerPairDef", SBuildingBlocks_ColorIntegerPairDef);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromIntegerSwitch", SBindingsOperations_ColorFromIntegerSwitchDef, true);
	DC_REGISTER_STRUCT("BuildingBlocks_TagColorPair", SBindingsOperations_TagColorPairDef);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_BindingsColorFromTagSwitch", SBindingsOperations_ColorFromTagSwitchDef, true);
	DC_REGISTER_STRUCT_EX("BuildingBlocks_ColorFromBooleanToggle", SBindingsOperations_ColorFromBooleanToggleDef, true);
}

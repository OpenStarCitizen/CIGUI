#pragma once

#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/DataCoreString.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

struct SBuildingBlocks_FontStyle;

struct SBuildingBlocks_FontReplacementPair : public IDataCoreStructure
{
	DataCoreRecordRef<SBuildingBlocks_FontStyle> m_englishFont;
	DCString m_replacementFontName;
	DCString m_replacementFontPaintFile;

	virtual ~SBuildingBlocks_FontReplacementPair() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FontReplacementPair";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FontReplacementPair").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FontReplacementPair";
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
		static SRecordCreator<SBuildingBlocks_FontReplacementPair> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SBuildingBlocks_FontStyle>>("englishFont", offsetof(SBuildingBlocks_FontReplacementPair, m_englishFont)),
			SDataCoreFieldDesc::Create<DCString>("replacementFontName", offsetof(SBuildingBlocks_FontReplacementPair, m_replacementFontName)),
			SDataCoreFieldDesc::Create<DCString>("replacementFontPaintFile", offsetof(SBuildingBlocks_FontReplacementPair, m_replacementFontPaintFile)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 3u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_FontReplacementPair));
	}
};

struct SBuildingBlocks_LanguageSpecificFontReplacement : public IDataCoreStructure
{
	DataCoreArray<SBuildingBlocks_FontReplacementPair> fontReplacementList;

	virtual ~SBuildingBlocks_LanguageSpecificFontReplacement() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_LanguageSpecificFontReplacement";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_LanguageSpecificFontReplacement").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_LanguageSpecificFontReplacement";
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
		static SRecordCreator<SBuildingBlocks_LanguageSpecificFontReplacement> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_FontReplacementPair>>("fontReplacementList", offsetof(SBuildingBlocks_LanguageSpecificFontReplacement, fontReplacementList)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 1u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_LanguageSpecificFontReplacement));
	}
};

struct SBuildingBlocks_FontStyle : public IDataCoreStructure
{
	DCString m_font;
	DCString m_paintFile;
	bool m_isBold = false;
	float m_imageSizePercent = 0.0f;
	float m_scaleModifier = 1.0f;
	float m_leadingModifier = 1.0f;
	float m_topMarginModifier = 0.0f;
	float m_leftMarginModifier = 0.0f;
	int m_numImageReplacementSpaces = 0;
	const char* m_langReplacementFont = nullptr;
	const char* m_langReplacementPaintFile = nullptr;

	virtual ~SBuildingBlocks_FontStyle() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_FontStyle";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_FontStyle").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return "BuildingBlocks_FontStyle";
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

	virtual void PostLoad() override
	{
		m_langReplacementFont = m_font.c_str();
		m_langReplacementPaintFile = m_paintFile.c_str();

		if (gEnv && gEnv->pSystem)
		{
			ILocalizationManager* const pLocManager = gEnv->pSystem->GetLocalizationManager();
			IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
			if (pLocManager && pDataCore)
			{
				CryStringT<char> currentLang(pLocManager->GetLanguage());
				currentLang.replace("(", "_");
				currentLang.replace(")", "_");

				const CryStringT<char> recordName = CryStringT<char>("BuildingBlocks_LanguageSpecificFontReplacement.") + currentLang;
				const DataCoreRecordRef<SBuildingBlocks_LanguageSpecificFontReplacement> record =
					pDataCore->GetRecord<SBuildingBlocks_LanguageSpecificFontReplacement>(recordName);
				const SBuildingBlocks_LanguageSpecificFontReplacement* const pReplacement = record.GetRootStruct();
				if (pReplacement != nullptr)
				{
					for (size_t i = 0; i < pReplacement->fontReplacementList.size(); ++i)
					{
						const SBuildingBlocks_FontReplacementPair& rPair = pReplacement->fontReplacementList[i];
						if (rPair.m_englishFont.GetRootStruct() == this)
						{
							m_langReplacementFont = rPair.m_replacementFontName.c_str();
							m_langReplacementPaintFile = rPair.m_replacementFontPaintFile.c_str();
							break;
						}
					}
				}
			}
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SBuildingBlocks_FontStyle> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("font", offsetof(SBuildingBlocks_FontStyle, m_font)),
			SDataCoreFieldDesc::Create<DCString>("paintFile", offsetof(SBuildingBlocks_FontStyle, m_paintFile)),
			SDataCoreFieldDesc::Create<bool>("isBold", offsetof(SBuildingBlocks_FontStyle, m_isBold)),
			SDataCoreFieldDesc::Create<float>("imageSizePercent", offsetof(SBuildingBlocks_FontStyle, m_imageSizePercent)),
			SDataCoreFieldDesc::Create<float>("scaleModifier", offsetof(SBuildingBlocks_FontStyle, m_scaleModifier)),
			SDataCoreFieldDesc::Create<float>("leadingModifier", offsetof(SBuildingBlocks_FontStyle, m_leadingModifier)),
			SDataCoreFieldDesc::Create<float>("topMarginModifier", offsetof(SBuildingBlocks_FontStyle, m_topMarginModifier)),
			SDataCoreFieldDesc::Create<float>("leftMarginModifier", offsetof(SBuildingBlocks_FontStyle, m_leftMarginModifier)),
			SDataCoreFieldDesc::Create<int>("numImageReplacementSpaces", offsetof(SBuildingBlocks_FontStyle, m_numImageReplacementSpaces)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(typeName, &creator, defs, 9u, nullptr, bDoPostLoad, sizeof(SBuildingBlocks_FontStyle));
	}
};

#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <Bindings/BindingsURL.h>
#include <CryCore/CryString.h>
#include <CryCore/DataCore/DataCoreArray.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <vector>

class IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksFlashService;
struct IBuildingBlocksMoviePlayer;
struct IBuildingBlocksRenderer;
struct IEntityComponentUIPaintRenderNode;

struct SBuildingBlocks_WidgetMovieDef : public SBuildingBlocks_WidgetDisplayBaseDef
{
	DCString m_moviePath;
	DataCoreArray<DCString> m_movieList;
	int32 m_movieStartTimeMs = 0;
	bool m_moviePlaying = false;
	bool m_movieLooping = false;
	bool m_movieSeeks = true;
	bool m_neverSeeks = false;
	DCString m_movieCompleteURL;
	DCString m_movieSkipOffsetURL;
	DCString m_currentMovieIndexURL;
	DCString m_movieListContainerURL;
	DCString m_movieListVariableURL;
	DCString m_currentMovieStartTimeURL;
	DCString m_currentMovieLengthURL;

	virtual ~SBuildingBlocks_WidgetMovieDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetMovie";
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
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetDisplayBaseDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual EBuildingBlocks_WidgetType GetWidgetType() const override
	{
		return eWT_Movie;
	}

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Element - Movie";
	}

	virtual const char* Development_GetURLDescriptor(size_t index) const override;
};

class CBuildingBlocks_MovieSceneNode : public CBuildingBlocks_SceneNode
{
public:
	static SStaticFieldUpdaterSettings s_kBooleanFieldUpdaterSettings[84];
	static SStaticFieldUpdaterSettings s_kColorFieldUpdaterSettings[27];
	static SStaticFieldUpdaterSettings s_kIntegerFieldUpdaterSettings[66];
	static SStaticFieldUpdaterSettings s_kLocalizationFieldUpdaterSettings[12];
	static SStaticFieldUpdaterSettings s_kNumberFieldUpdaterSettings[147];
	static SStaticFieldUpdaterSettings s_kStringFieldUpdaterSettings[57];

	static void StaticInitialize();

	CBuildingBlocks_MovieSceneNode(
		const SBuildingBlocks_WidgetMovieDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_MovieSceneNode() override = default;

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksBooleanField::Enum field) const override
	{
		return s_kBooleanFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksIntegerField::Enum field) const override
	{
		return s_kIntegerFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksNumberField::Enum field) const override
	{
		return s_kNumberFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksStringField::Enum field) const override
	{
		return s_kStringFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksLocalizationField::Enum field) const override
	{
		return s_kLocalizationFieldUpdaterSettings[field];
	}

	virtual const SStaticFieldUpdaterSettings& GetFieldUpdaterSettings(EBuildingBlocksColorField::Enum field) const override
	{
		return s_kColorFieldUpdaterSettings[field];
	}

	virtual void DebugGUI_AddParams(IDebugGUI& rDebugGUI, DebugGuiUser::SBuildingBlocks_AddParamsOptions& rOptions) const override;

	void OnMovieFinished();
	void SetMovieDuration(int64 durationMs);
	CryStringT<char> GetValidMoviePath() const
	{
		return m_validPath;
	}
	bool IsLooping() const
	{
		return m_rMovieDef != nullptr && m_rMovieDef->m_movieLooping;
	}
	bool GetNeverSeeks() const
	{
		return m_rMovieDef != nullptr && m_rMovieDef->m_neverSeeks;
	}
	bool GetMovieSeeks() const
	{
		return m_rMovieDef != nullptr && m_rMovieDef->m_movieSeeks;
	}
	int64 GetMovieOffset() const;
	void SetMovieStartTime(int64 startTimeMs);

protected:
	virtual void OnCallFunction(uint8 functionID) override;
	virtual void OnPrepareUpdatePostStyle(bool bForce) override;
	virtual void OnRevived() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual IBuildingBlocksRenderer* CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService) override;
	virtual IBuildingBlocksRenderer* CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode) override;
	virtual void OnRendererDeactivated() override;
	virtual uint64 GetInitialNonDirtyFlags() const override;
	virtual uint8 GetSupportedRenderers() const override;

private:
	friend class CBuildingBlocks_MovieFlashRenderer;
	friend class CBuildingBlocks_MoviePaintRenderer;

	void RefreshCurrentMovieListIndex(bool bForce);
	void RefreshValidPath();
	int CalculateCurrentMovie(int64 elapsedTimeMs);
	IBuildingBlocksMoviePlayer* GetMoviePlayer() const;

	const SBuildingBlocks_WidgetMovieDef* m_rMovieDef = nullptr;
	bool m_localMoviePlaying = false;
	int64 m_localServerTimeStartedAtMs = 0;
	CryStringT<char> m_localMoviePath;
	CryStringT<char> m_localMovieListContainerURL;
	CryStringT<char> m_localMovieListVariableURL;
	CBindingsURL m_movieCompleteURL;
	CBindingsURL m_offsetIndexURL;
	CBindingsURL m_currentMovieIndexURL;
	CBindingsURL m_movieListContainerURL;
	CBindingsURL m_currentMovieStartTimeURL;
	CBindingsURL m_currentMovieLengthURL;
	IBuildingBlocksMoviePlayer* m_pMoviePlayer = nullptr;
	std::vector<int64> m_movieLengths;
	std::vector<CryStringT<char>> m_movieList;
	int64 m_movieStartOffset = 0;
	int64 m_totalMovieTime = 0;
	CryStringT<char> m_validPath;
	int m_movieIndex = 0;
};

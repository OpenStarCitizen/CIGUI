#pragma once

#include "BinkVideoManager.h"
#include "BuildingBlocks/BuildingBlocks_BasePaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "PaintObjectHandle.h"
#include <CryCore/BaseTypes.h>
#include <CryString/CryString.h>

class CBuildingBlocks_MovieSceneNode;
struct ICIGVideoAudioInterface;
struct IEntityComponentUIPaintRenderNode;

class CBuildingBlocks_MoviePaintRenderer
	: public CBuildingBlocks_BasePaintRenderer
	, public IBuildingBlocksMoviePlayer
{
public:
	CBuildingBlocks_MoviePaintRenderer(
		CBuildingBlocks_MovieSceneNode& rMovieNode,
		IEntityComponentUIPaintRenderNode& rRenderNode);

	virtual ~CBuildingBlocks_MoviePaintRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1095784013u;
	}

	virtual uint32 GetType() const override
	{
		return 1095784013u;
	}

	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void PrepareUpdate() override;
	virtual void OnUpdate() override;

	virtual void OnPlayerActivate() override {}
	virtual void OnPlayerDeactivate() override {}
	virtual void UpdatePath() override;
	virtual void UpdatePlaying() override;
	virtual void UpdateTime() override;
	virtual void StartVideo(float startTime) override;
	virtual void PauseVideo() override;
	virtual void ResumeVideo() override;
	virtual void StopVideo() override;
	virtual void ResizeVideo(int width, int height) override;

private:
	CryStringT<char> GetFilename() const;

	const bool m_movieSeeks;
	CBuildingBlocks_MovieSceneNode* m_rMovieNode = nullptr;
	TPaintObjectHandle m_movieHandle;
	TBinkVideoHandle m_fileHandle;
	int64 m_movieDurationMs = 0;
	ICIGVideoAudioInterface* m_pAudioInterface = nullptr;
};

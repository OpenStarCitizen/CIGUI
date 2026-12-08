#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/SmartPtr.h>
#include <CryFlash/IFlashPlayer.h>

class CBuildingBlocks_MovieSceneNode;
struct IBuildingBlocksFlashService;
struct IFlashPlayerWrapper;

class CBuildingBlocks_MovieFlashRenderer
	: public CBuildingBlocks_BaseFlashRenderer
	, public IExternalInterfaceHandler
	, public IBuildingBlocksMoviePlayer
{
public:
	CBuildingBlocks_MovieFlashRenderer(
		CBuildingBlocks_MovieSceneNode& rMovieNode,
		IBuildingBlocksFlashService& rFlashService);

	virtual ~CBuildingBlocks_MovieFlashRenderer() override = default;

	static uint32 GetTypeStatic()
	{
		return 1279678029u;
	}

	virtual uint32 GetType() const override
	{
		return 1279678029u;
	}

	virtual void Update() override;
	virtual const char* GetFlashClassName() const override;
	virtual void PopulateFlashObject(IFlashVariableObject& rParams) const override;
	virtual void OnSetFlashObject(IFlashVariableObject* pFlashObject) override;

	virtual void OnPlayerActivate() override {}
	virtual void OnPlayerDeactivate() override;
	virtual void UpdatePath() override;
	virtual void UpdatePlaying() override;
	virtual void UpdateTime() override;
	virtual void StartVideo(float startTime) override;
	virtual void PauseVideo() override;
	virtual void ResumeVideo() override;
	virtual void StopVideo() override;
	virtual void ResizeVideo(int width, int height) override;

	virtual void HandleExternalInterfaceCall(const char* methodName, const SFlashVarValue* pArgs, uint32 numArgs) override;

private:
	void ReadDuration();

	const bool m_movieSeeks;
	CBuildingBlocks_MovieSceneNode* m_rMovieNode = nullptr;
	_smart_ptr<IFlashPlayerWrapper> m_flashPlayerWrapperPtr;
	int64 m_movieDurationMs = 0;
};

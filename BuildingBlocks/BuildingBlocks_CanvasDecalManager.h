#pragma once

#include <CryCore/BaseTypes.h>
#include <CryCore/ThreadSafeAccess.h>
#include <CryEntitySystem/IComponent.h>
#include <CryFlash/IFlashPlayer.h>
#include <CryThreading/CryThread.h>
#include <ICIGUI/ICanvasDecalManager.h>
#include <list>
#include <memory>

class CBuildingBlocks_CanvasDecalObject;
struct IEntityComponentUICanvasDecal;
struct IFlashPlayerBootStrapper;
struct IFlashVariableObject;

class CBuildingBlocks_CanvasDecalManager
	: public ICanvasDecalManager
	, public IExternalInterfaceHandler
{
public:
	CBuildingBlocks_CanvasDecalManager();
	virtual ~CBuildingBlocks_CanvasDecalManager() override;

	virtual void Register(TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr) override;
	virtual void Unregister(TComponentPtr<IEntityComponentUICanvasDecal> canvasDecalPtr) override;
	virtual void Update() override;

private:
	virtual void HandleExternalInterfaceCall(
		const char* pMethodName,
		const SFlashVarValue* pArgs,
		uint32 numArgs) override;

	static bool SortCDO(
		const CBuildingBlocks_CanvasDecalObject* pCDOLeft,
		const CBuildingBlocks_CanvasDecalObject* pCDORight);

	LockedSet<TComponentPtr<IEntityComponentUICanvasDecal>> m_pendingRegistrations;
	IFlashPlayerBootStrapper* m_pBootStrapper;
	IFlashPlayer* m_pFlashPlayer;
	std::unique_ptr<IFlashVariableObject> m_pScreenController;
	std::shared_ptr<IFlashVariableObject> m_pViewController;
	std::list<CBuildingBlocks_CanvasDecalObject*> m_vCanvasDecalObjects;
	CBuildingBlocks_CanvasDecalObject* m_pObjectCurrentlyDrawing;
	CIGCriticalSection m_canvasDecalObjectLock;
};

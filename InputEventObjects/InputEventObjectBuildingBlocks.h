#pragma once

#include "InputEventObjects/InputEventObjectBase.h"

class CBuildingBlocksInstance;
class CBuildingBlocks_SceneNode;

class CInputEventObjectBuildingBlocksSceneNode : public CInputEventObjectBase
{
public:
	explicit CInputEventObjectBuildingBlocksSceneNode(CBuildingBlocks_SceneNode* rSceneNode);
	virtual ~CInputEventObjectBuildingBlocksSceneNode() override = default;

	virtual void SendInputEvent(const SInputEvent& inputEvent) override;
	virtual bool GetIsActive() const override;
	virtual void SendUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual void DisableFocus() override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SInputEventObject_Info& rResult) const override;

private:
	double m_timeKeyDown;
	double m_timeLastInput;
	CBuildingBlocks_SceneNode* m_rSceneNode;
};

class CInputEventObjectBuildingBlocksInstance : public CInputEventObjectBase
{
public:
	explicit CInputEventObjectBuildingBlocksInstance(CBuildingBlocksInstance* rInstance);
	virtual ~CInputEventObjectBuildingBlocksInstance() override = default;

	virtual bool GetIsActive() const override { return true; }
	virtual void SendUIAction(EGameActions::Enum actionId, int activationMode, float value) override;
	virtual void EnableFocusChain(bool enabled) override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SInputEventObject_Info& rResult) const override;

private:
	CBuildingBlocksInstance* m_rInstance;
};

#pragma once

#include "BuildingBlocks/Policies/BuildingBlocks_PolicyBase.h"
#include <Bindings/BindingsListenerBase.h>
#include <Bindings/BindingsURL.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Math/Cry_Geo.h>
#include <ICIGUI/IBuildingBlocksDropTargetPolicy.h>

class CBuildingBlocks_SceneNode;
struct IBindingsListener;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBuildingBlocks_DropTarget;
struct SBuildingBlocks_WidgetBaseDef;

namespace DebugGuiUser
{
	struct SBuildingBlocks_BindingsListenerInfo;
}

class CBuildingBlocks_DropTargetPolicy
	: public CBuildingBlocks_PolicyBase
	, public IBuildingBlocksDropTargetPolicy
	, public CBindingsListenerBase
{
public:
	CBuildingBlocks_DropTargetPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment);
	CBuildingBlocks_DropTargetPolicy(
		CBuildingBlocks_SceneNode& rSceneNode,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const SBuildingBlocks_DropTarget& rWidgetDef);
	virtual ~CBuildingBlocks_DropTargetPolicy() override = default;

	virtual uint32 GetType() const override
	{
		return 1414550084u;
	}

	virtual uint16 GetDropTargetId() const override;
	virtual uint16 GetOrderIndex() const override;
	virtual bool GetIsSuspended() const override;
	virtual void Drag(const Vec3& cursorPos, const CBindingsURL& rNamespace) override;
	virtual void Undrag() override;
	virtual void Suspend() override;
	virtual void Unsuspend() override;

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void DebugGUI_ForEachListener(const CigFunction<void(const IBindingsListener&)>& cb) const override {}
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override {}

private:
	const SBuildingBlocks_WidgetBaseDef* const m_pStampDef;
	CBindingsURL m_dropTargetIdURL;
	uint16 m_dropTargetId;
	bool m_active;
	bool m_suspended;
};

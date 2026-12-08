#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKitWidgets_def.inl"
#include <Bindings/BindingsURL.h>

class CBuildingBlocks_TabListBaseSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_TabListBaseSceneNode(
		const SBuildingBlocks_TabListBaseDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_TabListBaseSceneNode() override = default;

protected:
	virtual void OnPostInitialize() override;
	virtual void OnInitializeIntrinsicInputs() override;
	virtual void OnSetupVariableTokens() override;
	virtual void OnRevived() override;
	virtual void OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;

private:
	const SBuildingBlocks_TabListBaseDef* m_rComponentDef;
	CBindingsURL m_arrayURL;
	CBindingsURL m_selectedURL;
	float m_selectedIndex = 0.0f;
	float m_numElements = 0.0f;
};

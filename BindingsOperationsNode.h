#pragma once

#include "BindingsNodeBase.h"
#include <Bindings/BindingsVariantVariable.h>
#include <vector>

class CBindingsURL;
struct IBindingsVariable;
struct IBuildingBlocksCanvasEnvironment;
struct SBindingsOperations_BaseDef;

namespace DebugGuiUser
{
	struct SBuildingBlocks_BindingsListenerInfo;
}

class CBindingsOperations_StandardNode : public CBindingsNodeBase
{
public:
	CBindingsOperations_StandardNode(const SBindingsOperations_BaseDef& rDef, const CBindingsURL& rNamespace, const IBuildingBlocksCanvasEnvironment& rEnvironment);
	virtual ~CBindingsOperations_StandardNode() override = default;

	void StartUse(const SBindingsOperations_BaseDef& rDef, const CBindingsURL& rNamespace, const IBuildingBlocksCanvasEnvironment& rEnvironment);
	void StopUse();
	bool InUse() const;

	virtual void OnVariableUpdated(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL) override;
	virtual void DebugGUI_FetchListenerInfo(DebugGuiUser::SBuildingBlocks_BindingsListenerInfo& rResult) const override;

private:
	const SBindingsOperations_BaseDef* m_pDef;
	const IBuildingBlocksCanvasEnvironment* m_pEnvironment;
	std::vector<SBindingsVariantVariable> m_argumentsList;
	SBindingsVariantVariable m_value;
	SBindingsVariantVariable m_prevValue;
	uint8 m_variablesMask;
	uint8 m_targetMask;
	uint8 m_useCount;
};

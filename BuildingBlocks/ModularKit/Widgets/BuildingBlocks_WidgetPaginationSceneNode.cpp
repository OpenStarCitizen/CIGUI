#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Widgets/BuildingBlocks_WidgetPaginationSceneNode.h"

#include "BindingsHelpers.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include <Bindings/BindingsURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/CryString.h>
#include <CryDataCore/IDataCore.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetPaginationDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_PaginationWidgetSceneNode(*this, rEnvironment, rNamespaceURL);
}

class BuildingBlocks_PaginationWidgetSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		RegisterDataCoreStructure<SBuildingBlocks_WidgetPaginationDef>(false);
	}
};

static BuildingBlocks_PaginationWidgetSceneNode_AutoRegister s__BuildingBlocks_PaginationWidgetSceneNode_AutoRegister;

void CBuildingBlocks_PaginationWidgetSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, m_rComponentDef->m_showFirstPageButton);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, m_rComponentDef->m_showPreviousPageButton);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput2, m_rComponentDef->m_showNextPageButton);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput3, m_rComponentDef->m_showLastPageButton);

	bool hasPageNumber = false;
	bool hasNumPages = false;
	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	if (pVariableService != nullptr)
	{
		const CBindingsURL pageNumberURL = Bindings_CreateRelativePathURL(GetNamespace(), m_rComponentDef->m_pageNumberURL.c_str());
		const CBindingsURL numPagesURL = Bindings_CreateRelativePathURL(GetNamespace(), m_rComponentDef->m_numPagesURL.c_str());
		if (pageNumberURL.IsValid() || numPagesURL.IsValid())
		{
			int64 numPages = 0;
			int64 pageNumber = 0;

			if (const IBindingsVariable* const pPageNumberVar = pVariableService->FindVariable(pageNumberURL))
			{
				hasPageNumber = true;
				pageNumber = pPageNumberVar->AsInteger();
			}
			if (const IBindingsVariable* const pNumPagesVar = pVariableService->FindVariable(numPagesURL))
			{
				hasNumPages = true;
				numPages = pNumPagesVar->AsInteger();
			}

			InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput0, pageNumber);
			InitializeIntegerParamField(EBuildingBlocksComponentParameter::ParamInput1, numPages);

			if (pageNumberURL.IsValid())
			{
				pVariableService->AddVariableListener(pageNumberURL, this);
			}
			if (numPagesURL.IsValid())
			{
				pVariableService->AddVariableListener(numPagesURL, this);
			}
		}
	}

	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput4, hasPageNumber);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput5, hasNumPages);
}

void CBuildingBlocks_PaginationWidgetSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	const CBindingsURL pageNumberURL = Bindings_CreateRelativePathURL(GetNamespace(), m_rComponentDef->m_pageNumberURL.c_str());
	if (rStaticURL.m_variableID == pageNumberURL.m_variableID)
	{
		SetField(EBuildingBlocksIntegerField::ParamInput0, rVariable.AsInteger(), static_cast<EFieldModifyReason::Enum>(1));
		return;
	}

	const CBindingsURL numPagesURL = Bindings_CreateRelativePathURL(GetNamespace(), m_rComponentDef->m_numPagesURL.c_str());
	if (rStaticURL.m_variableID == numPagesURL.m_variableID)
	{
		SetField(EBuildingBlocksIntegerField::ParamInput1, rVariable.AsInteger(), static_cast<EFieldModifyReason::Enum>(1));
	}
}

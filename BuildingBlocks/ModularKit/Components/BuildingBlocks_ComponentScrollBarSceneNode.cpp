#include "StdAfx.h"
#include "BuildingBlocks/ModularKit/Components/BuildingBlocks_ComponentScrollBarSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksComponentParameters_edef.inl"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/CryString.h>
#include <CryCore/Tag/ITagDatabase.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <vector>

class BuildingBlocks_ScrollBarComponentSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_ComponentScrollBarDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<EBuildingBlocks_AxisDirection::Enum>("direction", offsetof(SBuildingBlocks_ComponentScrollBarDef, m_direction)),
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("target", offsetof(SBuildingBlocks_ComponentScrollBarDef, m_target)),
			SDataCoreFieldDesc::Create<DCString>("scrollPositionURL", offsetof(SBuildingBlocks_ComponentScrollBarDef, m_scrollPositionURL)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			"BuildingBlocks_ComponentScrollBar",
			&creator,
			defs,
			3u,
			"BuildingBlocks_WidgetCanvas",
			false,
			sizeof(SBuildingBlocks_ComponentScrollBarDef));
	}
};

static BuildingBlocks_ScrollBarComponentSceneNode_AutoRegister s__BuildingBlocks_ScrollBarComponentSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_ComponentScrollBarDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ScrollBarComponentSceneNode(*this, rEnvironment, rNamespaceURL);
}

CBuildingBlocks_ScrollBarComponentSceneNode::CBuildingBlocks_ScrollBarComponentSceneNode(
	const SBuildingBlocks_ComponentScrollBarDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_CanvasSceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rComponentDef(&rDef)
	, m_pScrollBarListener(nullptr)
	, m_pMouseAreaProxy(nullptr)
	, m_pHandleNode(nullptr)
	, m_handleOffset(0.0f)
	, m_windowSize(1.0f)
	, m_windowPos(0.0f)
	, m_performedRegistration(false)
	, m_recalculateHandle(false)
{
	m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("2baae3c3-c797-4ace-bc40-7e442c103ef3"));

	const char* pCanvasRecordGUID = nullptr;
	if (m_rComponentDef->m_direction != EBuildingBlocks_AxisDirection::Horizontal)
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("29eae641-74bb-4648-a179-586ccc720211"));
		pCanvasRecordGUID = "fa9476f6-7340-4403-a674-c77dabdfd086";
	}
	else
	{
		m_styleTagList.AddTag(gEnv->pTagDatabase->GetTagFromGUID("9862b0b1-0bcf-4e2a-93a8-3d9dcb611102"));
		pCanvasRecordGUID = "31c5b41a-8e4b-416b-a490-28e8610b77f3";
	}

	SetField(
		EBuildingBlocksStringField::CanvasReferenceRecord,
		CryStringT<char>(pCanvasRecordGUID),
		static_cast<EFieldModifyReason::Enum>(1));
	RequestProcessPreparePhase(1u);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnPostInitialize()
{
	m_scrollPositionURL = ProcessDynamicURL(CryStringT<char>(m_rComponentDef->m_scrollPositionURL.c_str()), nullptr);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnPreDelete()
{
	if (m_pScrollBarListener != nullptr)
	{
		m_pScrollBarListener->UnregisterScrollBar(this);
		m_pScrollBarListener = nullptr;
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnPrepareUpdatePreStyle()
{
	if (!HasBoolFlag(0x200000u) || m_performedRegistration)
	{
		return;
	}

	const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rComponentDef->m_target.get();
	if (pTargetDef == nullptr)
	{
		m_performedRegistration = true;
		return;
	}

	CBuildingBlocks_SceneNode* pTargetNode = nullptr;
	const CigFunction<bool(CBuildingBlocks_SceneNode*)> findTargetCallback =
		[&pTargetNode, pTargetDef, this](CBuildingBlocks_SceneNode* pNode) -> bool
		{
			if (pNode != this && pNode->m_rDef == pTargetDef)
			{
				pTargetNode = pNode;
				return false;
			}
			return true;
		};

	if (m_parentNode != nullptr)
	{
		if (m_parentNode->m_rDef == pTargetDef)
		{
			pTargetNode = m_parentNode;
		}
		else
		{
			m_parentNode->ForEachChild(findTargetCallback, true);
		}
	}

	if (pTargetNode == nullptr)
	{
		if (CBuildingBlocks_SceneNode* const pRootNode = m_pEnvironment->GetRootNode())
		{
			pRootNode->ForEachChild(findTargetCallback, true);
		}
	}

	if (pTargetNode != nullptr)
	{
		if (IBuildingBlocksScrollPolicy* const pScrollPolicy = pTargetNode->GetScrollPolicy())
		{
			pScrollPolicy->RegisterScrollBar(this);
		}
	}

	m_performedRegistration = true;
}

void CBuildingBlocks_ScrollBarComponentSceneNode::PostCreateBindingsOperations()
{
	CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations();
	SetupNodes();
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnPreCullChildrenNodes();
	m_pMouseAreaProxy = nullptr;
	m_pHandleNode = nullptr;
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_CanvasSceneNode::OnUncullChildrenNodes();
	if (m_pMouseAreaProxy == nullptr && m_pHandleNode == nullptr)
	{
		SetupNodes();
		m_performedRegistration = false;
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::SetupNodes()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodes;
	const STag mouseAreaProxyTag = gEnv->pTagDatabase->GetTagFromGUID("ab840bec-d3f0-4804-bf7b-c3b7dc39cf05");
	const STag handleTag = gEnv->pTagDatabase->GetTagFromGUID("9ca447ec-f238-4751-9f22-440db0c25cb2");

	GetTaggedNodes(mouseAreaProxyTag, nodes);
	if (nodes.empty())
	{
		m_pMouseAreaProxy = (m_pRootNode != nullptr) ? m_pRootNode : this;
	}
	else
	{
		m_pMouseAreaProxy = nodes.front();
		nodes.clear();
	}

	GetTaggedNodes(handleTag, nodes);
	if (!nodes.empty())
	{
		m_pHandleNode = nodes.front();
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr)
{
	if (m_pScrollBarListener != nullptr
		&& m_pMouseAreaProxy != nullptr
		&& HasBoolFlag(4u)
		&& m_pMouseAreaProxy->HasBoolFlag(4u)
		&& m_pMouseAreaProxy->HasBoolFlag(2u)
		&& GetIsLeftClicked())
	{
		SendScrollPosition(userPtr);
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnButtonDown(
	int buttonId,
	const Vec3_tpl<float>& cursorPos,
	IEntityPtr userPtr)
{
	if (m_pMouseAreaProxy == nullptr)
	{
		return;
	}

	if (m_pHandleNode != nullptr
		&& m_pHandleNode->HasBoolFlag(4u)
		&& m_pHandleNode->HasBoolFlag(2u))
	{
		const Vec2_tpl<float> handleCursorPos = m_pHandleNode->GetNormalisedCursorPos();
		const float handleAxisPos = (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
			? handleCursorPos.y
			: handleCursorPos.x;

		if (handleAxisPos < 0.0f || handleAxisPos > 1.0f)
		{
			m_handleOffset = m_windowSize * -0.5f;
		}
		else
		{
			m_handleOffset = (1.0f - m_windowSize) * m_windowPos - GetNormalizedPos();
		}
	}
	else
	{
		m_handleOffset = 0.0f;
	}

	SendScrollPosition(userPtr);
	UpdateBooleanField(EBuildingBlocksBooleanField::ParamInput0, true);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnDoubleClick(
	int buttonId,
	const Vec3_tpl<float>& cursorPos,
	IEntityPtr userPtr)
{
	OnButtonDown(buttonId, cursorPos, userPtr);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnButtonUp(
	int buttonId,
	const Vec3_tpl<float>& cursorPos,
	IEntityPtr userPtr)
{
	m_handleOffset = 0.0f;
	UpdateBooleanField(EBuildingBlocksBooleanField::ParamInput0, false);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnMouseWheel(float scrollVal, IEntityPtr userPtr)
{
	if (m_pScrollBarListener == nullptr)
	{
		return;
	}

	const float scrollRange = 1.0f - m_windowSize;
	if (scrollRange <= FLT_EPSILON)
	{
		return;
	}

	m_pScrollBarListener->IncrementScrollPosition((scrollVal > 0.0f) ? -1 : 1);

	const float scrollRatio = (GetNormalizedPos() + m_handleOffset) / scrollRange;
	if (m_scrollPositionURL.m_variableID != -1)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_scrollPositionURL, userPtr, scrollRatio);
		}
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnSizeChange(const Vec3_tpl<float>& originalSize)
{
	if (m_pScrollBarListener != nullptr)
	{
		m_pScrollBarListener->UpdateSize();
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnRevived()
{
	RequestProcessPreparePhase(1u);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::RegisterScrollBarListener(IBuildingBlocksScrollBarListener* pListener)
{
	m_pScrollBarListener = pListener;
}

void CBuildingBlocks_ScrollBarComponentSceneNode::UnregisterScrollBarListener(IBuildingBlocksScrollBarListener* pListener)
{
	if (m_pScrollBarListener == pListener)
	{
		m_pScrollBarListener = nullptr;
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::UpdateWindowSize(float ratio)
{
	const float clampedRatio = clamp_tpl(ratio, 0.0f, 1.0f);
	if (std::fabs(static_cast<double>(m_windowSize - clampedRatio)) <= static_cast<double>(FLT_EPSILON))
	{
		return;
	}

	if (GetIsLeftClicked())
	{
		m_recalculateHandle = true;
	}

	m_windowSize = clampedRatio;
	UpdateBooleanField(EBuildingBlocksBooleanField::ParamInput1, m_windowSize < 1.0f);
	SetField(EBuildingBlocksNumberField::ParamInput1, m_windowSize, static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_ScrollBarComponentSceneNode::UpdateWindowPosition(float ratio)
{
	m_windowPos = clamp_tpl(ratio, 0.0f, 1.0f);
	if (m_recalculateHandle)
	{
		m_recalculateHandle = false;
		m_handleOffset = (1.0f - m_windowSize) * m_windowPos - GetNormalizedPos();
	}

	SetField(
		EBuildingBlocksNumberField::ParamInput0,
		(1.0f - m_windowSize) * m_windowPos,
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_ScrollBarComponentSceneNode::OnInitializeIntrinsicInputs()
{
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput0, false);
	InitializeBooleanParamField(EBuildingBlocksComponentParameter::ParamInput1, false);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput0, (1.0f - m_windowSize) * m_windowPos);
	InitializeNumberParamField(EBuildingBlocksComponentParameter::ParamInput1, m_windowSize);
}

void CBuildingBlocks_ScrollBarComponentSceneNode::NotifyScrollChange(IEntityPtr userPtr, float newRatio)
{
	if (m_scrollPositionURL.m_variableID != -1 && m_pScrollBarListener != nullptr)
	{
		if (1.0f - m_windowSize > FLT_EPSILON)
		{
			if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
			{
				pVariableService->RequestModifyVariable(m_scrollPositionURL, userPtr, newRatio);
			}
		}
	}
}

void CBuildingBlocks_ScrollBarComponentSceneNode::SendScrollPosition(IEntityPtr userPtr)
{
	if (m_pScrollBarListener == nullptr)
	{
		return;
	}

	const float scrollRange = 1.0f - m_windowSize;
	if (scrollRange <= FLT_EPSILON)
	{
		return;
	}

	const float scrollRatio = (GetNormalizedPos() + m_handleOffset) / scrollRange;
	m_pScrollBarListener->SetScrollPosition(scrollRatio);

	if (m_scrollPositionURL.m_variableID != -1)
	{
		if (IBindingsVariableService* const pVariableService = GetEnvironment()->GetVariableService())
		{
			pVariableService->RequestModifyVariable(m_scrollPositionURL, userPtr, scrollRatio);
		}
	}
}

float CBuildingBlocks_ScrollBarComponentSceneNode::GetNormalizedPos() const
{
	if (m_pMouseAreaProxy != nullptr)
	{
		const Vec2_tpl<float> normalizedPos = m_pMouseAreaProxy->GetNormalisedCursorPos();
		return (m_rComponentDef->m_direction == EBuildingBlocks_AxisDirection::Vertical)
			? normalizedPos.y
			: normalizedPos.x;
	}
	return 0.0f;
}

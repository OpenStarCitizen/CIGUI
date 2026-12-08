#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LineListSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LineListFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_LineListPaintRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/ISystem.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_LineListSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_LineListSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_LineListSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_LineListSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_LineListSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_LineListSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_LineListSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_LineListSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineListSceneNode.cpp:54;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LineListSceneNode.cpp:55;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		static SRecordCreator<SBuildingBlocks_WidgetLineListDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("urlContainer", offsetof(SBuildingBlocks_WidgetLineListDef, m_urlContainer)),
			SDataCoreFieldDesc::Create<DCString>("urlPosX", offsetof(SBuildingBlocks_WidgetLineListDef, m_urlPosX)),
			SDataCoreFieldDesc::Create<DCString>("urlPosY", offsetof(SBuildingBlocks_WidgetLineListDef, m_urlPosY)),
			SDataCoreFieldDesc::Create<DCString>("urlCurveX", offsetof(SBuildingBlocks_WidgetLineListDef, m_urlCurveX)),
			SDataCoreFieldDesc::Create<DCString>("urlCurveY", offsetof(SBuildingBlocks_WidgetLineListDef, m_urlCurveY)),
			SDataCoreFieldDesc::Create<float>("strokeWidth", offsetof(SBuildingBlocks_WidgetLineListDef, m_strokeWidth)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("strokeColor", offsetof(SBuildingBlocks_WidgetLineListDef, m_strokeColor)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetLineListDef::TypeName(),
			&creator,
			defs,
			7u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			false,
			sizeof(SBuildingBlocks_WidgetLineListDef));
	}
};

static _CBuildingBlocks_LineListSceneNode_AutoRegister s___CBuildingBlocks_LineListSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetLineListDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_LineListSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetLineListDef::Development_GetURLDescriptor(size_t index) const
{
	const DCString* const urlFields[5] =
	{
		&m_urlContainer,
		&m_urlPosX,
		&m_urlPosY,
		&m_urlCurveX,
		&m_urlCurveY
	};
	if (index < 5)
	{
		return urlFields[index]->c_str();
	}
	return SBuildingBlocks_WidgetDisplayBaseDef::Development_GetURLDescriptor(index - 5);
}

void CBuildingBlocks_LineListSceneNode::StaticInitialize()
{
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::StrokeWidth] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LineListSceneNode, m_localStrokeWidth), 0x80uLL, 0, 0, 0, 0, 0);

	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_LineListSceneNode, m_localStrokeColor), 0x80uLL, 0, 0, 0, 0, 0);
}

CBuildingBlocks_LineListSceneNode::CBuildingBlocks_LineListSceneNode(
	const SBuildingBlocks_WidgetLineListDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rLineListDef(&rDef)
	, m_localStrokeColor(BuildingBlocks_GetColorFromDef(rDef.m_strokeColor, rEnvironment))
	, m_localStrokeWidth(rDef.m_strokeWidth)
	, m_prevElementCount(0)
{
}

const Vec2& CBuildingBlocks_LineListSceneNode::GetVertex(uint16 index) const
{
	return m_data[index].m_pos;
}

const Vec2& CBuildingBlocks_LineListSceneNode::GetCurveVertex(uint16 index) const
{
	if (m_data[index].m_curve.has_value())
	{
		return *m_data[index].m_curve;
	}
	return m_data[index].m_pos;
}

bool CBuildingBlocks_LineListSceneNode::HasCurves() const
{
	for (const SBuildingBlocks_LineListElement& elem : m_data)
	{
		if (elem.m_curve.has_value())
		{
			return true;
		}
	}
	return false;
}

void CBuildingBlocks_LineListSceneNode::OnPostInitialize()
{
	CBuildingBlocks_SceneNode::OnPostInitialize();

	if (!m_rLineListDef->m_urlContainer.empty())
	{
		if (AddAsListener(m_rLineListDef->m_urlContainer.c_str(), m_containerURL))
		{
			if (IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
			{
				if (const IBindingsVariable* const pContainerVar = pVariableService->GetVariable(m_containerURL))
				{
					RebuildElementListeners(pContainerVar->GetArraySize());
				}
			}
		}
	}
}

void CBuildingBlocks_LineListSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	CBuildingBlocks_SceneNode::OnVariableUpdatedImpl(rVariable, rStaticURL);

	if (rStaticURL == m_containerURL)
	{
		RebuildElementListeners(rVariable.GetArraySize());
		SetDirty(0x80uLL);
		return;
	}

	const std::map<CBindingsURL, SBuildingBlocks_LineListIndex>::const_iterator it = m_dataRef.find(rStaticURL);
	if (it != m_dataRef.end())
	{
		UpdateElementDataFromVariable(it->second.m_index, it->second.m_type, rVariable);
		SetDirty(0x80uLL);
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_LineListSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return new CBuildingBlocks_LineListFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_LineListSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return new CBuildingBlocks_LineListPaintRenderer(*this, rRenderNode);
}

uint8 CBuildingBlocks_LineListSceneNode::GetSupportedRenderers() const
{
	return 12u;
}

void CBuildingBlocks_LineListSceneNode::RebuildElementListeners(size_t elementCount)
{
	IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr;
	if (pVariableService == nullptr)
	{
		return;
	}

	for (const std::pair<const CBindingsURL, SBuildingBlocks_LineListIndex>& entry : m_dataRef)
	{
		pVariableService->RemoveListener(this, entry.first);
	}
	m_dataRef.clear();

	m_data.resize(elementCount);
	m_prevElementCount = static_cast<uint16>(elementCount);

	const char* const baseContainerStr = m_rLineListDef->m_urlContainer.c_str();
	for (size_t i = 0; i < elementCount; ++i)
	{
		const uint16 idx = static_cast<uint16>(i);

		if (!m_rLineListDef->m_urlPosX.empty())
		{
			CryStackStringT<char, 256> elemUrlStr;
			elemUrlStr.Format("%s[%zu].%s", baseContainerStr, i, m_rLineListDef->m_urlPosX.c_str());
			CBindingsURL staticUrl;
			if (AddAsListener(elemUrlStr.c_str(), staticUrl, pVariableService))
			{
				SBuildingBlocks_LineListIndex info;
				info.m_index = idx;
				info.m_type = EBuildingBlocks_LineListELementType::XPOS;
				m_dataRef[staticUrl] = info;
				if (const IBindingsVariable* const pVar = pVariableService->GetVariable(staticUrl))
				{
					UpdateElementDataFromVariable(idx, EBuildingBlocks_LineListELementType::XPOS, *pVar);
				}
			}
		}

		if (!m_rLineListDef->m_urlPosY.empty())
		{
			CryStackStringT<char, 256> elemUrlStr;
			elemUrlStr.Format("%s[%zu].%s", baseContainerStr, i, m_rLineListDef->m_urlPosY.c_str());
			CBindingsURL staticUrl;
			if (AddAsListener(elemUrlStr.c_str(), staticUrl, pVariableService))
			{
				SBuildingBlocks_LineListIndex info;
				info.m_index = idx;
				info.m_type = EBuildingBlocks_LineListELementType::YPOS;
				m_dataRef[staticUrl] = info;
				if (const IBindingsVariable* const pVar = pVariableService->GetVariable(staticUrl))
				{
					UpdateElementDataFromVariable(idx, EBuildingBlocks_LineListELementType::YPOS, *pVar);
				}
			}
		}

		if (!m_rLineListDef->m_urlCurveX.empty())
		{
			CryStackStringT<char, 256> elemUrlStr;
			elemUrlStr.Format("%s[%zu].%s", baseContainerStr, i, m_rLineListDef->m_urlCurveX.c_str());
			CBindingsURL staticUrl;
			if (AddAsListener(elemUrlStr.c_str(), staticUrl, pVariableService))
			{
				SBuildingBlocks_LineListIndex info;
				info.m_index = idx;
				info.m_type = EBuildingBlocks_LineListELementType::XCURVE;
				m_dataRef[staticUrl] = info;
				if (const IBindingsVariable* const pVar = pVariableService->GetVariable(staticUrl))
				{
					UpdateElementDataFromVariable(idx, EBuildingBlocks_LineListELementType::XCURVE, *pVar);
				}
			}
		}

		if (!m_rLineListDef->m_urlCurveY.empty())
		{
			CryStackStringT<char, 256> elemUrlStr;
			elemUrlStr.Format("%s[%zu].%s", baseContainerStr, i, m_rLineListDef->m_urlCurveY.c_str());
			CBindingsURL staticUrl;
			if (AddAsListener(elemUrlStr.c_str(), staticUrl, pVariableService))
			{
				SBuildingBlocks_LineListIndex info;
				info.m_index = idx;
				info.m_type = EBuildingBlocks_LineListELementType::YCURVE;
				m_dataRef[staticUrl] = info;
				if (const IBindingsVariable* const pVar = pVariableService->GetVariable(staticUrl))
				{
					UpdateElementDataFromVariable(idx, EBuildingBlocks_LineListELementType::YCURVE, *pVar);
				}
			}
		}
	}
}

void CBuildingBlocks_LineListSceneNode::UpdateElementDataFromVariable(
	uint16 index,
	EBuildingBlocks_LineListELementType::Enum type,
	const IBindingsVariable& rVariable)
{
	if (index >= m_data.size())
	{
		return;
	}

	float value = 0.0f;
	if (!rVariable.TryGetValue(value))
	{
		int intValue = 0;
		if (rVariable.TryGetValue(intValue))
		{
			value = static_cast<float>(intValue);
		}
	}

	SBuildingBlocks_LineListElement& rElem = m_data[index];
	switch (type)
	{
	case EBuildingBlocks_LineListELementType::XPOS:
		rElem.m_pos.x = value;
		break;
	case EBuildingBlocks_LineListELementType::YPOS:
		rElem.m_pos.y = value;
		break;
	case EBuildingBlocks_LineListELementType::XCURVE:
		if (!rElem.m_curve.has_value())
		{
			rElem.m_curve = Vec2_tpl<float>(0.0f, 0.0f);
		}
		rElem.m_curve->x = value;
		break;
	case EBuildingBlocks_LineListELementType::YCURVE:
		if (!rElem.m_curve.has_value())
		{
			rElem.m_curve = Vec2_tpl<float>(0.0f, 0.0f);
		}
		rElem.m_curve->y = value;
		break;
	default:
		break;
	}
}

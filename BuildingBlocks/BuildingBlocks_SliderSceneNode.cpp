#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_SliderSceneNode.h"

#include "CIGUICVars.h"
#include <Bindings/BindingsDynamicURL.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <map>

SStaticFieldUpdaterSettings CBuildingBlocks_SliderSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_SliderSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_SliderSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_SliderSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_SliderSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_SliderSceneNode::s_kColorFieldUpdaterSettings[27];

const CStringHash SBuildingBlocks_WidgetSliderDef::TypeNameHash()
{
	static uint32 hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash(TypeName());
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

void SBuildingBlocks_WidgetSliderDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetSliderDef> creator;
	static SDataCoreFieldDesc defs[7] =
	{
		SDataCoreFieldDesc::Create<DCString>("variableName", offsetof(SBuildingBlocks_WidgetSliderDef, m_variableName)),
		SDataCoreFieldDesc::Create<float>("minimum", offsetof(SBuildingBlocks_WidgetSliderDef, m_minimum)),
		SDataCoreFieldDesc::Create<float>("maximum", offsetof(SBuildingBlocks_WidgetSliderDef, m_maximum)),
		SDataCoreFieldDesc::Create<EBuildingBlocks_SliderMode::Enum>("sliderMode", offsetof(SBuildingBlocks_WidgetSliderDef, m_sliderMode)),
		SDataCoreFieldDesc::Create<int>("markerIncrementProportion", offsetof(SBuildingBlocks_WidgetSliderDef, m_markerIncrementProportion)),
		SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("graphicDef", offsetof(SBuildingBlocks_WidgetSliderDef, m_graphicDef)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		6u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetSliderDef));
}

const char* SBuildingBlocks_WidgetSliderDef::GetTypeName() const
{
	return TypeName();
}

const CStringHash SBuildingBlocks_WidgetSliderDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetSliderDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_SliderSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_WidgetSliderDef::DebugGUI_GetTypeName() const
{
	return "Element - Slider";
}

void SBuildingBlocks_WidgetSliderDef::ClearCloneTarget()
{
	m_graphicDef = DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>();
}

void SBuildingBlocks_WidgetSliderDef::GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const
{
	rTargets.push_back(m_graphicDef.GetPtr());
}

const char* SBuildingBlocks_WidgetSliderDef::Development_GetURLDescriptor(size_t index) const
{
	return index == 0 ? m_variableName.c_str() : nullptr;
}

class _CBuildingBlocks_SliderSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_SliderSceneNode::s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::SliderMode] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_SliderSceneNode, m_localSliderMode), 0, 0, 0, 0, 26, 0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"982;Datacore Enums must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:983"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		static std::map<CryStringT<char>, int> values =
		{
			{ "HorizontalBar", 0 },
			{ "VerticalBar", 1 },
			{ "HorizontalMarker", 2 },
			{ "VerticalMarker", 3 },
			{ "UNDEFINED", 4 }
		};

		IDataCore* const pDC = pSystem->GetIDataCore();
		pDC->RegisterEnumerable("BB_SliderMode", 4u, &values, "EBuildingBlocks_SliderMode");
		SBuildingBlocks_WidgetSliderDef::Register(SBuildingBlocks_WidgetSliderDef::TypeName(), pDC, false);
	}
};

static _CBuildingBlocks_SliderSceneNode_AutoRegister s___CBuildingBlocks_SliderSceneNode_AutoRegister;

CBuildingBlocks_SliderSceneNode::CBuildingBlocks_SliderSceneNode(
	const SBuildingBlocks_WidgetSliderDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localSliderMode(static_cast<int64>(rDef.m_sliderMode))
	, m_rSliderDef(&rDef)
	, m_pGraphicSceneNode(nullptr)
	, m_variableRange(rDef.m_maximum - rDef.m_minimum)
	, m_currentLeftGrabOffset(0.0f)
	, m_currentRightGrabOffset(0.0f)
	, m_variableValue(0.0f)
	, m_bCursorOverMarker(false)
{
	if (m_variableRange <= FLT_EPSILON)
	{
		cigHandleCodeAssertStaticMessage(
			"m_variableRange > 1.192092896e-07F;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SliderSceneNode.cpp:73;[BuildingBlocks] Error - Slider has invalid Min / Max values - defaulting to a range of 1");
	}
	if (m_variableRange < FLT_EPSILON)
	{
		m_variableRange = 1.0f;
	}
}

bool CBuildingBlocks_SliderSceneNode::IsMarkerMode() const
{
	if (m_localSliderMode < 0 || m_localSliderMode >= 4)
	{
		cigHandleCodeAssertStaticMessage(
			"m_localSliderMode >= 0 && m_localSliderMode < EBuildingBlocks_SliderMode::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SliderSceneNode.cpp:82;EBuildingBlocks_SliderMode : Type out of bounds");
	}
	return m_localSliderMode == EBuildingBlocks_SliderMode::HorizontalMarker
		|| m_localSliderMode == EBuildingBlocks_SliderMode::VerticalMarker;
}

bool CBuildingBlocks_SliderSceneNode::IsVerticalMode() const
{
	const int64 sliderMode = GetField(EBuildingBlocksIntegerField::SliderMode);
	return std::abs(sliderMode) % 2 == 1;
}

void CBuildingBlocks_SliderSceneNode::RequestSliderValueChange(float newValue, IEntityPtr userPtr) const
{
	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		pVariableService->RequestModifyVariable(m_variableURL, userPtr, newValue);
		if (g_pCIGUICVars->ui_buildingBlocks.logVerbosity == 1)
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_LOG,
				"[BuildingBlocks] Slider '%s' requested changing '%s' to %f",
				m_rDef->m_name.c_str(),
				m_variableURL.m_debugName.c_str(),
				static_cast<double>(newValue));
		}
	}
}

void CBuildingBlocks_SliderSceneNode::OnCallFunction(uint8 funcId)
{
	if (funcId == 26)
	{
		RecalculateGraphicPosOrSize();
	}
	else
	{
		CBuildingBlocks_SceneNode::OnCallFunction(funcId);
	}
}

void CBuildingBlocks_SliderSceneNode::OnPostInitialize()
{
	SetupNode();
}

void CBuildingBlocks_SliderSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	if (rStaticURL.m_variableID == m_variableURL.m_variableID)
	{
		m_variableValue = rVariable.AsNumber();
		RecalculateGraphicPosOrSize();
	}
}

void CBuildingBlocks_SliderSceneNode::OnClearNamespace()
{
	if (m_variableURL.m_variableID != -1)
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			pVariableService->RemoveVariableListener(m_variableURL, *this, true);
			m_variableURL.Reset();
		}
	}
}

void CBuildingBlocks_SliderSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	if (m_pGraphicSceneNode == nullptr)
	{
		return;
	}

	m_pGraphicSceneNode->m_namespaceURL = rNamespaceURL;
	m_pGraphicSceneNode->OnSetNamespace(rNamespaceURL);
	for (CBuildingBlocks_SceneNode* pChild = m_pGraphicSceneNode->m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		pChild->SetNamespace(rNamespaceURL, true);
	}

	if (!m_rSliderDef->m_variableName.empty())
	{
		if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
		{
			const CBindingsDynamicURL dynamicURL(rNamespaceURL, m_rSliderDef->m_variableName.c_str());
			m_variableURL = dynamicURL.GetStaticURL();
			pVariableService->AddVariableListener(dynamicURL, *this);
		}
	}
}

ECursor CBuildingBlocks_SliderSceneNode::OnGetHeldCursor() const
{
	return static_cast<ECursor>(114);
}

ECursor CBuildingBlocks_SliderSceneNode::OnGetHoverCursor() const
{
	return static_cast<ECursor>(112);
}

void CBuildingBlocks_SliderSceneNode::OnPreCullChildrenNodes()
{
	m_pGraphicSceneNode = nullptr;
	OnClearNamespace();
}

void CBuildingBlocks_SliderSceneNode::OnUncullChildrenNodes()
{
	if (m_pGraphicSceneNode == nullptr)
	{
		SetupNode();
	}
}

void CBuildingBlocks_SliderSceneNode::SetupNode()
{
	if (const SBuildingBlocks_WidgetBaseDef* const pGraphicDef = m_rSliderDef->m_graphicDef.GetPtr())
	{
		if (m_pGraphicSceneNode != nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"m_pGraphicSceneNode == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_SliderSceneNode.cpp:180;");
		}
		m_pGraphicSceneNode = m_pEnvironment->CreateNode(*pGraphicDef, this, m_namespaceURL, true);
		OnSetNamespace(m_namespaceURL);
	}
}

void CBuildingBlocks_SliderSceneNode::RecalculateGraphicPosOrSize()
{
	if (m_pGraphicSceneNode == nullptr)
	{
		return;
	}

	const float ratio = std::min(std::max((m_variableValue - m_rSliderDef->m_minimum) / m_variableRange, 0.0f), 1.0f);
	const bool isVertical = IsVerticalMode();
	if (IsMarkerMode())
	{
		const float parentSpan = isVertical ? m_contentSize.y : m_contentSize.x;
		const Vec3 graphicSize = m_pGraphicSceneNode->GetSize();
		const float graphicSpan = isVertical ? graphicSize.y : graphicSize.x;
		const float pos = (parentSpan * ratio) - (graphicSpan * ratio);
		const EBuildingBlocksNumberField::Enum posField = static_cast<EBuildingBlocksNumberField::Enum>(isVertical ? 95 : 94);
		m_pGraphicSceneNode->SetField(posField, pos, static_cast<EFieldModifyReason::Enum>(1));
	}
	else
	{
		const EBuildingBlocks_SizeBehavior::Enum sizeBehavior = isVertical
			? m_pGraphicSceneNode->GetHeightBehaviorAsEnum()
			: m_pGraphicSceneNode->GetWidthBehaviorAsEnum();
		float sizeValue = ratio;
		if (sizeBehavior != static_cast<EBuildingBlocks_SizeBehavior::Enum>(1))
		{
			const float contentSpan = isVertical ? m_contentSize.y : m_contentSize.x;
			sizeValue = contentSpan * ratio;
		}
		const EBuildingBlocksNumberField::Enum sizeField = static_cast<EBuildingBlocksNumberField::Enum>(isVertical ? 106 : 105);
		m_pGraphicSceneNode->SetField(sizeField, sizeValue, static_cast<EFieldModifyReason::Enum>(1));
	}
}

void CBuildingBlocks_SliderSceneNode::OnPostUpdate()
{
	if ((GetDirtyFlags() & 0x200ull) != 0)
	{
		RecalculateGraphicPosOrSize();
	}
}

void CBuildingBlocks_SliderSceneNode::OnButtonDown(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
{
	if ((m_buttonDown & (1 << buttonId)) == 0)
	{
		return;
	}

	const bool isVertical = IsVerticalMode();
	if (!IsMarkerMode())
	{
		const float cursorCoord = isVertical ? m_normalisedCursorPos.y : m_normalisedCursorPos.x;
		const float clampedRatio = std::min(std::max(cursorCoord, 0.0f), 1.0f);
		const float newValue = (m_rSliderDef->m_maximum - m_rSliderDef->m_minimum) * clampedRatio + m_rSliderDef->m_minimum;
		RequestSliderValueChange(newValue, userPtr);
		return;
	}

	const float range = m_rSliderDef->m_maximum - m_rSliderDef->m_minimum;
	if (m_bCursorOverMarker)
	{
		const float ratio = range > FLT_EPSILON ? (m_variableValue - m_rSliderDef->m_minimum) / range : 1.0f;
		const float graphicSize = isVertical
			? (m_pGraphicSceneNode->GetSize().y / m_contentSize.y)
			: (m_pGraphicSceneNode->GetSize().x / m_contentSize.x);
		const float markerLeft = ratio - (graphicSize * ratio);
		const float cursorCoord = isVertical ? m_normalisedCursorPos.y : m_normalisedCursorPos.x;
		m_currentLeftGrabOffset = cursorCoord - markerLeft;
		m_currentRightGrabOffset = graphicSize - (cursorCoord - markerLeft);
	}
	else if (m_rSliderDef->m_markerIncrementProportion >= 1)
	{
		const float ratio = range > FLT_EPSILON ? (m_variableValue - m_rSliderDef->m_minimum) / range : 1.0f;
		const float cursorCoord = isVertical ? m_normalisedCursorPos.y : m_normalisedCursorPos.x;
		const float step = range / static_cast<float>(m_rSliderDef->m_markerIncrementProportion);
		if (cursorCoord > ratio)
		{
			const float delta = std::min(m_rSliderDef->m_maximum - m_variableValue, step);
			RequestSliderValueChange(m_variableValue + delta, userPtr);
		}
		else if (cursorCoord < ratio)
		{
			const float delta = std::min(m_variableValue - m_rSliderDef->m_minimum, step);
			RequestSliderValueChange(m_variableValue - delta, userPtr);
		}
	}
}

void CBuildingBlocks_SliderSceneNode::OnCursorMove(const Vec3& rPos, IEntityPtr userPtr)
{
	if (IsMarkerMode())
	{
		if (m_pGraphicSceneNode == nullptr)
		{
			return;
		}
		if (IsVerticalMode() && m_pGraphicSceneNode->GetSize().y <= FLT_EPSILON)
		{
			return;
		}
		if (!IsVerticalMode() && m_pGraphicSceneNode->GetSize().x <= FLT_EPSILON)
		{
			return;
		}
	}

	const bool isVertical = IsVerticalMode();
	float ratio = isVertical ? m_normalisedCursorPos.y : m_normalisedCursorPos.x;
	const bool isLeftMouseDown = (m_buttonDown & 1) != 0;
	if (IsMarkerMode() && isLeftMouseDown)
	{
		const float range = m_rSliderDef->m_maximum - m_rSliderDef->m_minimum;
		const float currentRatio = range > FLT_EPSILON ? (m_variableValue - m_rSliderDef->m_minimum) / range : 1.0f;
		ratio = std::min(std::max(ratio + (currentRatio * m_currentRightGrabOffset) - ((1.0f - currentRatio) * m_currentLeftGrabOffset), 0.0f), 1.0f);
	}

	if (IsMarkerMode() && m_pGraphicSceneNode != nullptr && !isLeftMouseDown)
	{
		const float range = m_rSliderDef->m_maximum - m_rSliderDef->m_minimum;
		const float currentRatio = range > FLT_EPSILON ? (m_variableValue - m_rSliderDef->m_minimum) / range : 1.0f;
		const float graphicRatio = isVertical
			? (m_pGraphicSceneNode->GetSize().y / m_contentSize.y)
			: (m_pGraphicSceneNode->GetSize().x / m_contentSize.x);
		const float center = ratio + ((currentRatio - 0.5f) * graphicRatio);
		const float halfSpan = graphicRatio * 0.5f;
		m_bCursorOverMarker = (center >= currentRatio - halfSpan) && (center <= currentRatio + halfSpan);
		return;
	}

	if (!isLeftMouseDown)
	{
		return;
	}

	if (IsMarkerMode() && !m_bCursorOverMarker)
	{
		return;
	}

	const float newValue = (m_rSliderDef->m_maximum - m_rSliderDef->m_minimum) * ratio + m_rSliderDef->m_minimum;
	RequestSliderValueChange(newValue, userPtr);
}

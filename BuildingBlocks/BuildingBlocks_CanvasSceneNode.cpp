#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_FieldUpdater.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_VariableService.h"
#include "BuildingBlocks/Policies/BuildingBlocks_OverflowPolicy.h"
#include "Defs/BindingsOperationsParameters_def.inl"
#include "Defs/BuildingBlocksCanvas_def.inl"
#include "Defs/BuildingBlocksComponentParameterInputs_def.inl"
#include "Defs/BuildingBlocksStyles_def.inl"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include "BuildingBlocks/BuildingBlocks_JobManager.h"
#include "BuildingBlocks/BuildingBlocks_PreviewSceneService.h"
#include <Bindings/BindingsServiceVariable.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/Memory/TempAllocator.h>
#include <CryDataCore/IDataCore.h>
#include <CryEntitySystem/IEntity.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <CrySystem/Profiling/CigProfile.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <ICIGUI/IBuildingBlocksPolicyBase.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <map>
#include <utility>

SStaticFieldUpdaterSettings CBuildingBlocks_CanvasSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CanvasSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CanvasSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CanvasSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_CanvasSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CanvasSceneNode::s_kColorFieldUpdaterSettings[27];

std::unordered_map<EBuildingBlocksBooleanField::Enum, EBuildingBlocksComponentParameter::Enum> CBuildingBlocks_CanvasSceneNode::s_kBooleanFieldParamMapping;
std::unordered_map<EBuildingBlocksIntegerField::Enum, EBuildingBlocksComponentParameter::Enum> CBuildingBlocks_CanvasSceneNode::s_kIntegerFieldParamMapping;
std::unordered_map<EBuildingBlocksNumberField::Enum, EBuildingBlocksComponentParameter::Enum> CBuildingBlocks_CanvasSceneNode::s_kNumberFieldParamMapping;
std::unordered_map<EBuildingBlocksStringField::Enum, EBuildingBlocksComponentParameter::Enum> CBuildingBlocks_CanvasSceneNode::s_kStringFieldParamMapping;
std::unordered_map<EBuildingBlocksLocalizationField::Enum, EBuildingBlocksComponentParameter::Enum> CBuildingBlocks_CanvasSceneNode::s_kLocalizationFieldParamMapping;
std::unordered_map<EBuildingBlocksColorField::Enum, EBuildingBlocksComponentParameter::Enum> CBuildingBlocks_CanvasSceneNode::s_kColorFieldParamMapping;

std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksBooleanField::Enum> CBuildingBlocks_CanvasSceneNode::s_kBooleanFieldParamMappingInverse;
std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksIntegerField::Enum> CBuildingBlocks_CanvasSceneNode::s_kIntegerFieldParamMappingInverse;
std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksNumberField::Enum> CBuildingBlocks_CanvasSceneNode::s_kNumberFieldParamMappingInverse;
std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksStringField::Enum> CBuildingBlocks_CanvasSceneNode::s_kStringFieldParamMappingInverse;
std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksLocalizationField::Enum> CBuildingBlocks_CanvasSceneNode::s_kLocalizationFieldParamMappingInverse;
std::unordered_map<EBuildingBlocksComponentParameter::Enum, EBuildingBlocksColorField::Enum> CBuildingBlocks_CanvasSceneNode::s_kColorFieldParamMappingInverse;

class _CBuildingBlocks_CanvasSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CanvasSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"982;Datacore Enums must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:983"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();

		static std::map<CryStringT<char>, int> sizingMethodValues =
		{
			{ CryStringT<char>("Size"), 0 },
			{ CryStringT<char>("Scale"), 1 },
			{ CryStringT<char>("UNDEFINED"), 2 }
		};
		pDC->RegisterEnumerable(
			"BB_CanvasWidgetSizingMethod",
			4u,
			sizingMethodValues,
			"EBuildingBlocks_CanvasWidgetSizingMethod");

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		if (gEnv == nullptr || gEnv->pSystem == nullptr || gEnv->pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		SBuildingBlocks_WidgetCanvasDef::Register(
			SBuildingBlocks_WidgetCanvasDef::TypeName(),
			gEnv->pSystem->GetIDataCore(),
			false);
	}
};

static _CBuildingBlocks_CanvasSceneNode_AutoRegister s___CBuildingBlocks_CanvasSceneNode_AutoRegister;

IEntityComponentUIBindingsConsumer* Bindings_GetConsumerOrigin(
	const CBindingsURL& rOriginURL,
	IEntityComponentUIBindingsConsumer* const pHostConsumer)
{
	if (!rOriginURL.IsValid())
	{
		return pHostConsumer;
	}

	if (pHostConsumer == nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"pHostConsumer;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp:"
			"135;[BuildingBlocks] Attempting to find Linked Consumer @ '%s' without a host",
			rOriginURL.GetDebugString());
		return pHostConsumer;
	}

	const TComponentPtr<IEntityComponentUIBindingsConsumer> linkedConsumer = pHostConsumer->GetLinkedConsumer(rOriginURL);
	return linkedConsumer ? linkedConsumer.get() : nullptr;
}

SBuildingBlocksCanvasClonerEnvironment::SBuildingBlocksCanvasClonerEnvironment(
	const SBuildingBlocks_WidgetBaseDef& rDef,
	IBuildingBlocksCanvasEnvironment& rParentEnvironment,
	const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& pCanvasRef,
	const DataCoreRecordRef<SBuildingBlocks_StyleDef>& pStylesheetOverrideRef,
	const CBindingsURL& rOriginURL,
	const CBindingsURL& rNamespaceURL)
	: SBuildingBlocks_BaseEnvironment(rParentEnvironment, rDef.m_layer)
	, m_pProxyEnvironment(nullptr)
	, m_pClonedCanvasDef(pCanvasRef)
	, m_pStylesheetOverrideDef(pStylesheetOverrideRef)
	, m_rOriginURL(rOriginURL)
	, m_rNamespaceURL(rNamespaceURL)
{
	if (SBuildingBlocks_CanvasDef* const pCanvasDef = const_cast<SBuildingBlocks_CanvasDef*>(m_pClonedCanvasDef.GetRootStruct()))
	{
		if (pCanvasDef->GetStaticVariableCount() != 0
			|| pCanvasDef->GetStaticArrayCount() != 0
			|| m_rOriginURL.IsValid())
		{
			ObtainVariableService();
		}

		pCanvasDef->CreatePreviewScenes(m_rParentEnvironment->GetPreviewSceneService(), *m_rParentEnvironment);
	}

	BuildingBlocks_BuildStyleEntryElements(*this, m_styleEntryElements);
}

void SBuildingBlocksCanvasClonerEnvironment::Reset(
	const DataCoreRecordRef<SBuildingBlocks_CanvasDef>& pCanvasRef,
	const CBindingsURL& rNamespaceURL,
	const CBindingsURL& rOriginURL)
{
	if (pCanvasRef != m_pClonedCanvasDef)
	{
		if (SBuildingBlocks_CanvasDef* const pOldCanvasDef = const_cast<SBuildingBlocks_CanvasDef*>(m_pClonedCanvasDef.GetRootStruct()))
		{
			pOldCanvasDef->DestroyPreviewScenes(m_rParentEnvironment->GetPreviewSceneService(), *m_rParentEnvironment);
		}

		const SBuildingBlocks_CanvasDef* const pNewCanvasDef = pCanvasRef.GetRootStruct();
		if (pNewCanvasDef->GetStaticVariableCount() != 0
			|| pNewCanvasDef->GetStaticArrayCount() != 0
			|| rOriginURL.IsValid())
		{
			IEntityComponentUIBindingsConsumer* const pConsumerOrigin = Bindings_GetConsumerOrigin(
				rOriginURL,
				m_rParentEnvironment->GetBindingsConsumer());
			IBindingsVariableService* pParentVarService = m_rParentEnvironment->GetVariableService();
			if (pParentVarService == static_cast<IBindingsVariableService*>(m_rParentEnvironment->GetBindingsConsumer()))
			{
				pParentVarService = pConsumerOrigin;
			}

			m_pVariableService = std::make_unique<CBuildingBlocks_VariableService>(
				pConsumerOrigin,
				m_pClonedCanvasDef.GetRootStruct(),
				pParentVarService,
				rNamespaceURL);
		}

		if (SBuildingBlocks_CanvasDef* const pClonedCanvasDef = const_cast<SBuildingBlocks_CanvasDef*>(m_pClonedCanvasDef.GetRootStruct()))
		{
			pClonedCanvasDef->CreatePreviewScenes(m_rParentEnvironment->GetPreviewSceneService(), *m_rParentEnvironment);
		}

		BuildingBlocks_BuildStyleEntryElements(*this, m_styleEntryElements);
		m_pClonedCanvasDef = pCanvasRef;
	}
	else if (m_pVariableService != nullptr)
	{
		for (int i = 0; i < EBuildingBlocksComponentParameter::COUNT; ++i)
		{
			const EBuildingBlocksComponentParameter::Enum param = static_cast<EBuildingBlocksComponentParameter::Enum>(i);
			m_pVariableService->RemoveServiceVariable(Bindings_GetParameterURL<bool>(param));
			m_pVariableService->RemoveServiceVariable(Bindings_GetParameterURL<int64>(param));
			m_pVariableService->RemoveServiceVariable(Bindings_GetParameterURL<float>(param));
			m_pVariableService->RemoveServiceVariable(Bindings_GetParameterURL<CryStringT<char>>(param));
			m_pVariableService->RemoveServiceVariable(Bindings_GetParameterURL<CLocString>(param));
			m_pVariableService->RemoveServiceVariable(Bindings_GetParameterURL<ColorB>(param));
		}
	}
}

const SBuildingBlocks_CanvasDef& SBuildingBlocksCanvasClonerEnvironment::GetCanvasDef() const
{
	return *m_pClonedCanvasDef.GetRootStruct();
}

const SBuildingBlocks_StyleDef* SBuildingBlocksCanvasClonerEnvironment::GetStyleDef() const
{
	if (m_pStylesheetOverrideDef.GetRootStruct() != nullptr)
	{
		return m_pStylesheetOverrideDef.GetRootStruct();
	}
	if (m_pProxyEnvironment != nullptr)
	{
		return m_pProxyEnvironment->GetStyleDef();
	}
	if (m_rParentEnvironment != nullptr)
	{
		return m_rParentEnvironment->GetStyleDef();
	}
	return nullptr;
}

const CryGUID SBuildingBlocksCanvasClonerEnvironment::GetStyleDefGUID() const
{
	if (m_pStylesheetOverrideDef.GetRootStruct() != nullptr)
	{
		return m_pStylesheetOverrideDef.GetGUID();
	}
	if (m_pProxyEnvironment != nullptr)
	{
		return m_pProxyEnvironment->GetStyleDefGUID();
	}
	if (m_rParentEnvironment != nullptr)
	{
		return m_rParentEnvironment->GetStyleDefGUID();
	}
	return CryGUID();
}

const std::vector<SBuildingBlocks_StyleEntryElement>& SBuildingBlocksCanvasClonerEnvironment::GetStyleEntryElements() const
{
	return m_styleEntryElements;
}

const DataCoreArray<SBuildingBlocks_StyleEntryDef>& SBuildingBlocksCanvasClonerEnvironment::GetEmbeddedStyles() const
{
	return m_pClonedCanvasDef.GetRootStruct()->m_embeddedStyles;
}

const SBuildingBlocks_DefaultStylesDef& SBuildingBlocksCanvasClonerEnvironment::GetDefaultStyles() const
{
	return m_pClonedCanvasDef.GetRootStruct()->m_defaultStyles;
}

const DataCoreArray<SBuildingBlocks_BrandStylesDef>& SBuildingBlocksCanvasClonerEnvironment::GetBrandStyles() const
{
	return m_pClonedCanvasDef.GetRootStruct()->m_brandStyles;
}

IBuildingBlocksCanvasEnvironment* SBuildingBlocksCanvasClonerEnvironment::GetParentEnvironment() const
{
	if (m_pProxyEnvironment != nullptr)
	{
		return m_pProxyEnvironment;
	}
	return m_rParentEnvironment;
}

IBindingsVariableService* SBuildingBlocksCanvasClonerEnvironment::GetVariableService() const
{
	if (m_pVariableService != nullptr)
	{
		return m_pVariableService.get();
	}
	if (m_pProxyEnvironment != nullptr)
	{
		return m_pProxyEnvironment->GetVariableService();
	}
	if (m_rParentEnvironment != nullptr)
	{
		return m_rParentEnvironment->GetVariableService();
	}
	return m_rRootEnvironment->GetBindingsConsumer();
}

void SBuildingBlocksCanvasClonerEnvironment::ProcessVariableTokens(CryStackStringT<char, 512>& bindingVariableName) const
{
	if (m_pProxyEnvironment != nullptr)
	{
		m_pProxyEnvironment->ProcessVariableTokens(bindingVariableName);
	}
	else if (m_rParentEnvironment != nullptr)
	{
		m_rParentEnvironment->ProcessVariableTokens(bindingVariableName);
	}

	for (const std::pair<CryStringT<char>, CryStringT<char>>& rTokenValue : m_variableTokenValues)
	{
		bindingVariableName.replace(rTokenValue.first.c_str(), rTokenValue.second.c_str());
	}
}

IBindingsVariableService* SBuildingBlocksCanvasClonerEnvironment::ObtainVariableService()
{
	if (m_pVariableService == nullptr)
	{
		IEntityComponentUIBindingsConsumer* const pConsumerOrigin = Bindings_GetConsumerOrigin(
			m_rOriginURL,
			m_rParentEnvironment->GetBindingsConsumer());
		IBindingsVariableService* pParentVarService = m_rParentEnvironment->GetVariableService();
		if (pParentVarService == static_cast<IBindingsVariableService*>(m_rParentEnvironment->GetBindingsConsumer()))
		{
			pParentVarService = pConsumerOrigin;
		}

		m_pVariableService = std::make_unique<CBuildingBlocks_VariableService>(
			pConsumerOrigin,
			m_pClonedCanvasDef.GetRootStruct(),
			pParentVarService,
			m_rNamespaceURL);
	}

	return m_pVariableService.get();
}

CBuildingBlocks_CanvasSceneNode::CBuildingBlocks_CanvasSceneNode(
	const SBuildingBlocks_WidgetCanvasDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rCanvasDef(&rDef)
{
	m_localBooleanParamInputs.fill(false);
	m_localIntegerParamInputs.fill(0);
	m_localNumberParamInputs.fill(0.0f);
	m_localColorParamInputs.fill(ColorB(0xFFFF42FFu));

	const char* urlPrefix = m_rCanvasDef->m_urlPostfix.c_str();
	if (*urlPrefix != '\0' && *urlPrefix != CBindingsURL::GetPathDelineatorChar())
	{
		int scannedChars = 0;
		const char* pCursor = urlPrefix;
		while (*pCursor != '\0')
		{
			if (*pCursor == CBindingsURL::GetOriginDelinatorChar())
			{
				const CryStackStringT<char, 10> originName(urlPrefix, static_cast<size_t>(pCursor - urlPrefix));
				m_urlOrigin = CBindingsURL(originName.c_str());
				urlPrefix = pCursor + 1;
				break;
			}
			++pCursor;
			if (++scannedChars >= 10)
			{
				m_urlOrigin.Reset();
				break;
			}
		}
		if (*pCursor == '\0')
		{
			m_urlOrigin.Reset();
		}
	}
	else
	{
		m_urlOrigin.Reset();
	}

	m_localURLPrefix = urlPrefix;
	m_localURLOptional = m_rCanvasDef->m_urlOptional.c_str();

	if (m_rCanvasDef->m_pCanvas.GetRootStruct() != nullptr)
	{
		m_localCanvasRecordGUID = m_rCanvasDef->m_pCanvas.GetGUIDString().c_str();
		m_previousCanvasRefGUID = m_localCanvasRecordGUID;
	}

	if (m_rCanvasDef->m_pStylesheetOverride.GetRootStruct() != nullptr)
	{
		m_localStylesheetOverrideRecordGUID = m_rCanvasDef->m_pStylesheetOverride.GetGUIDString().c_str();
	}

	m_localInstantiated = m_rCanvasDef->m_instantiated;
	m_localSizingMethod = static_cast<int64>(m_rCanvasDef->m_sizingMethod);
}

CBuildingBlocks_CanvasSceneNode::~CBuildingBlocks_CanvasSceneNode()
{
	RemoveClonerObserver();

	if (m_pClonerEnvironment != nullptr)
	{
		delete m_pClonerEnvironment;
		m_pClonerEnvironment = nullptr;
	}

	if (m_urlPrefixStatic.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RemoveVariableListener(m_urlPrefixStatic, this, true);
		}
	}
}

void CBuildingBlocks_CanvasSceneNode::AddNumberTransition(
	EBuildingBlocksNumberField::Enum field,
	float duration,
	float delay,
	bool timescaleIndependent,
	const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::AddNumberTransition(field, duration, delay, timescaleIndependent, rTimingFunction);
	}
}

void CBuildingBlocks_CanvasSceneNode::AddColorTransition(
	EBuildingBlocksColorField::Enum field,
	float duration,
	float delay,
	bool timescaleIndependent,
	const SBuildingBlocks_TimingFunctionBaseDef& rTimingFunction)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::AddColorTransition(field, duration, delay, timescaleIndependent, rTimingFunction);
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeNumberTransition(EBuildingBlocksNumberField::Enum field)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::InitializeNumberTransition(field);
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeColorTransition(EBuildingBlocksColorField::Enum field)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::InitializeColorTransition(field);
	}
}

void CBuildingBlocks_CanvasSceneNode::ClearTransitions()
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::ClearTransitions();
	}
}

void CBuildingBlocks_CanvasSceneNode::AddAnimation(const SBuildingBlocks_Animation& rAnimation)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::AddAnimation(rAnimation);
	}
}

void CBuildingBlocks_CanvasSceneNode::ClearAnimation(const SBuildingBlocks_Animation& rAnimation)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::ClearAnimation(rAnimation);
	}
}

void CBuildingBlocks_CanvasSceneNode::StaticInitialize()
{
	SStaticFieldUpdaterSettings updaterSettings;

	for (int i = 0; i < EBuildingBlocksComponentParameter::COUNT; ++i)
	{
		const EBuildingBlocksComponentParameter::Enum param = static_cast<EBuildingBlocksComponentParameter::Enum>(i);
		const uint8 baseFuncId = static_cast<uint8>(33 + (i * 6));

		const EBuildingBlocksBooleanField::Enum boolField = static_cast<EBuildingBlocksBooleanField::Enum>(75 + i);
		s_kBooleanFieldParamMapping[boolField] = param;
		s_kBooleanFieldParamMappingInverse[param] = boolField;
		updaterSettings = SStaticFieldUpdaterSettings(
			static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localBooleanParamInputs) + (static_cast<size_t>(i) * sizeof(bool))),
			0,
			0,
			0,
			baseFuncId,
			0,
			0);
		s_kBooleanFieldUpdaterSettings[boolField] = updaterSettings;

		const EBuildingBlocksIntegerField::Enum intField = static_cast<EBuildingBlocksIntegerField::Enum>(57 + i);
		s_kIntegerFieldParamMapping[intField] = param;
		s_kIntegerFieldParamMappingInverse[param] = intField;
		updaterSettings = SStaticFieldUpdaterSettings(
			static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localIntegerParamInputs) + (static_cast<size_t>(i) * sizeof(int64))),
			0,
			0,
			0,
			static_cast<uint8>(baseFuncId + 1u),
			0,
			0);
		s_kIntegerFieldUpdaterSettings[intField] = updaterSettings;

		const EBuildingBlocksNumberField::Enum numField = static_cast<EBuildingBlocksNumberField::Enum>(138 + i);
		s_kNumberFieldParamMapping[numField] = param;
		s_kNumberFieldParamMappingInverse[param] = numField;
		updaterSettings = SStaticFieldUpdaterSettings(
			static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localNumberParamInputs) + (static_cast<size_t>(i) * sizeof(float))),
			0,
			0,
			0,
			static_cast<uint8>(baseFuncId + 2u),
			0,
			0);
		s_kNumberFieldUpdaterSettings[numField] = updaterSettings;

		const EBuildingBlocksStringField::Enum strField = static_cast<EBuildingBlocksStringField::Enum>(EBuildingBlocksStringField::ParamInput0 + i);
		s_kStringFieldParamMapping[strField] = param;
		s_kStringFieldParamMappingInverse[param] = strField;
		updaterSettings = SStaticFieldUpdaterSettings(
			static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localStringParamInputs) + (static_cast<size_t>(i) * sizeof(CryStringT<char>))),
			0,
			0,
			0,
			static_cast<uint8>(baseFuncId + 3u),
			0,
			0);
		s_kStringFieldUpdaterSettings[strField] = updaterSettings;

		const EBuildingBlocksLocalizationField::Enum locField = static_cast<EBuildingBlocksLocalizationField::Enum>(3 + i);
		s_kLocalizationFieldParamMapping[locField] = param;
		s_kLocalizationFieldParamMappingInverse[param] = locField;
		updaterSettings = SStaticFieldUpdaterSettings(
			static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localLocalizationParamInputs) + (static_cast<size_t>(i) * sizeof(CLocString))),
			0,
			0,
			0,
			static_cast<uint8>(baseFuncId + 4u),
			0,
			0);
		s_kLocalizationFieldUpdaterSettings[locField] = updaterSettings;

		const EBuildingBlocksColorField::Enum colField = static_cast<EBuildingBlocksColorField::Enum>(18 + i);
		s_kColorFieldParamMapping[colField] = param;
		s_kColorFieldParamMappingInverse[param] = colField;
		updaterSettings = SStaticFieldUpdaterSettings(
			static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localColorParamInputs) + (static_cast<size_t>(i) * sizeof(ColorB))),
			0,
			0,
			0,
			static_cast<uint8>(baseFuncId + 5u),
			0,
			0);
		s_kColorFieldUpdaterSettings[colField] = updaterSettings;
	}

	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::Instantiated] = SStaticFieldUpdaterSettings(
		static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localInstantiated)),
		0,
		0,
		512,
		0,
		0,
		0);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::CanvasWidgetSizingMethod] = SStaticFieldUpdaterSettings(
		static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localSizingMethod)),
		0,
		0,
		0,
		32,
		0,
		0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::CanvasReferenceRecord] = SStaticFieldUpdaterSettings(
		static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localCanvasRecordGUID)),
		0,
		0,
		256,
		0,
		0,
		0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::StyleReferenceRecord] = SStaticFieldUpdaterSettings(
		static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localStylesheetOverrideRecordGUID)),
		0,
		0,
		2048,
		0,
		0,
		0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::URLOptional] = SStaticFieldUpdaterSettings(
		static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localURLOptional)),
		0,
		0,
		1024,
		0,
		0,
		0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::URLPostfix] = SStaticFieldUpdaterSettings(
		static_cast<int>(offsetof(CBuildingBlocks_CanvasSceneNode, m_localURLPrefix)),
		0,
		0,
		512,
		0,
		0,
		0);
}

void CBuildingBlocks_CanvasSceneNode::OnCallFunction(uint8 functionID)
{
	if (functionID == 32)
	{
		UpdateSizingMethod();
		return;
	}

	if (functionID >= 33 && functionID <= 86)
	{
		const int offset = static_cast<int>(functionID) - 33;
		const EBuildingBlocksComponentParameter::Enum paramId = static_cast<EBuildingBlocksComponentParameter::Enum>(offset / 6);
		const int typeIndex = offset % 6;
		const uint16 bit = static_cast<uint16>(1u << paramId);

		switch (typeIndex)
		{
		case 0:
			m_activeBooleanParamInputs |= bit;
			break;
		case 1:
			m_activeIntegerParamInputs |= bit;
			break;
		case 2:
			m_activeNumberParamInputs |= bit;
			break;
		case 3:
			m_activeStringParamInputs |= bit;
			break;
		case 4:
			m_activeLocalizationParamInputs |= bit;
			break;
		case 5:
			m_activeColorParamInputs |= bit;
			break;
		default:
			break;
		}

		if (m_pClonerEnvironment != nullptr)
		{
			CBuildingBlocks_VariableService* const pVarService = static_cast<CBuildingBlocks_VariableService*>(m_pClonerEnvironment->ObtainVariableService());
			CBindingsURL paramURL;
			bool found = false;

			switch (typeIndex)
			{
			case 0:
			{
				const SBindingsServiceVariable serviceVariable(GetField(s_kBooleanFieldParamMappingInverse[paramId]));
				paramURL = Bindings_GetParameterURL<bool>(paramId);
				found = pVarService->ChangeServiceVariable(paramURL, serviceVariable);
				break;
			}
			case 1:
			{
				const SBindingsServiceVariable serviceVariable(GetField(s_kIntegerFieldParamMappingInverse[paramId]));
				paramURL = Bindings_GetParameterURL<int64>(paramId);
				found = pVarService->ChangeServiceVariable(paramURL, serviceVariable);
				break;
			}
			case 2:
			{
				const SBindingsServiceVariable serviceVariable(GetField(s_kNumberFieldParamMappingInverse[paramId]));
				paramURL = Bindings_GetParameterURL<float>(paramId);
				found = pVarService->ChangeServiceVariable(paramURL, serviceVariable);
				break;
			}
			case 3:
			{
				const SBindingsServiceVariable serviceVariable(GetField(s_kStringFieldParamMappingInverse[paramId]));
				paramURL = Bindings_GetParameterURL<CryStringT<char>>(paramId);
				found = pVarService->ChangeServiceVariable(paramURL, serviceVariable);
				break;
			}
			case 4:
			{
				const SBindingsServiceVariable serviceVariable(GetField(s_kLocalizationFieldParamMappingInverse[paramId]));
				paramURL = Bindings_GetParameterURL<CLocString>(paramId);
				found = pVarService->ChangeServiceVariable(paramURL, serviceVariable);
				break;
			}
			case 5:
			{
				const SBindingsServiceVariable serviceVariable(GetField(s_kColorFieldParamMappingInverse[paramId]));
				paramURL = Bindings_GetParameterURL<ColorB>(paramId);
				found = pVarService->ChangeServiceVariable(paramURL, serviceVariable);
				break;
			}
			default:
				break;
			}

			if (!found)
			{
				cigHandleDataAssertDynamicMessageImpl(
					Development_GetAssetName(),
					UITech,
					"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp:479;Service variable '%s' not found for node '%s'",
					paramURL.GetDebugString(),
					m_rDef->m_name.c_str());
			}
		}
		return;
	}

	CBuildingBlocks_SceneNode::OnCallFunction(functionID);
}

void CBuildingBlocks_CanvasSceneNode::OnPostInitialize()
{
	m_defChildNodes.clear();

	if (m_childNode != nullptr)
	{
		std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> sceneNodes;
		for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
		{
			sceneNodes.push_back(pChild);
		}

		if (!sceneNodes.empty())
		{
			m_defChildNodes.reserve(sceneNodes.size());
			for (CBuildingBlocks_SceneNode* pChild : sceneNodes)
			{
				m_defChildNodes.push_back(pChild);
			}
		}
	}

	if (GetField(EBuildingBlocksBooleanField::Instantiated) && m_childNode == nullptr)
	{
		m_doInstantiate = true;
	}
}

void CBuildingBlocks_CanvasSceneNode::PostCreateBindingsOperations()
{
	if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
	{
		const CryStringT<char>& rUrlOptional = GetField(EBuildingBlocksStringField::URLOptional);
		if (!rUrlOptional.empty())
		{
			AddAsListener(rUrlOptional, m_urlOptional, pVarService);
			m_doInstantiate = true;
		}
	}

	if (m_doInstantiate && !HasBoolFlag(ePreCulled))
	{
		InstantiateCanvas();
		m_doInstantiate = false;
	}

	if (m_updatePhaseEnabledFlags & 1)
	{
		m_updatePhaseEnabledFlags &= ~1u;
		m_pEnvironment->UnregisterForProcess(Prepare, *this);
	}
}

void CBuildingBlocks_CanvasSceneNode::ClearProxyEnvironment()
{
	if (m_pClonerEnvironment != nullptr)
	{
		m_pClonerEnvironment->m_pProxyEnvironment = nullptr;
	}
	m_pProxyEnvironment = nullptr;
}

void CBuildingBlocks_CanvasSceneNode::SetProxyEnvironment(IBuildingBlocksCanvasEnvironment& rEnvironment)
{
	m_pProxyEnvironment = &rEnvironment;
	if (m_pClonerEnvironment != nullptr)
	{
		m_pClonerEnvironment->m_pProxyEnvironment = &rEnvironment;
	}
}

void CBuildingBlocks_CanvasSceneNode::OnPrepareUpdatePostStyle(bool isPrepareUpdatePhase)
{
	if ((m_processPrepareFlags & 0x400u) != 0)
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			if (m_urlOptional.IsValid())
			{
				pVarService->RemoveVariableListener(m_urlOptional, this, true);
				m_urlOptional.Reset();
				m_doInstantiate = true;
				m_optionalValid = true;
			}

			const CryStringT<char>& rUrlOptional = GetField(EBuildingBlocksStringField::URLOptional);
			if (!rUrlOptional.empty())
			{
				AddAsListener(rUrlOptional, m_urlOptional, pVarService);
				m_doInstantiate = true;
			}
		}
	}

	if ((m_processPrepareFlags & 0x200u) != 0
		|| (m_processPrepareFlags & 0x800u) != 0
		|| ((m_processPrepareFlags & 0x100u) != 0
			&& GetField(EBuildingBlocksStringField::CanvasReferenceRecord) != m_previousCanvasRefGUID))
	{
		m_doInstantiate = true;
	}

	if (m_doInstantiate && isPrepareUpdatePhase)
	{
		InstantiateCanvas();
		m_doInstantiate = false;
	}
}

void CBuildingBlocks_CanvasSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnPostInitialize();
	CBuildingBlocks_SceneNode::PostCreateBindingsOperations();
}

void CBuildingBlocks_CanvasSceneNode::OnPreCullChildrenNodes()
{
	RemoveClonerObserver();
	DetachDefChildNodes();
	m_defChildNodes.clear();
	m_pRootNode = nullptr;
}

void CBuildingBlocks_CanvasSceneNode::OnPostUpdate()
{
	if (IsDirty(0x200u))
	{
		SetContentScale();
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_CanvasSceneNode::CreateRenderer()
{
	if (CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = QueryPolicy<CBuildingBlocks_OverflowPolicy>())
	{
		if (pOverflowPolicy->GetOverflowBehavior() == EBuildingBlocks_OverflowBehavior::Clip)
		{
			IBuildingBlocksCanvasEnvironment* const pEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
			if (GetRendererType() == EBuildingBlocks_RendererType::Paint)
			{
				if (IEntityComponentUIPaintRenderNode* const pPaintService = pEnv->GetPaintService())
				{
					return CreatePaintRenderer(*pPaintService);
				}
			}
			if (IBuildingBlocksFlashService* const pFlashService = pEnv->GetFlashService())
			{
				return CreateFlashRenderer(*pFlashService);
			}
		}
	}

	return CBuildingBlocks_SceneNode::CreateRenderer();
}

uint8 CBuildingBlocks_CanvasSceneNode::GetSupportedRenderers() const
{
	ShouldCreate2DRenderer();
	return 12;
}

uint16 CBuildingBlocks_CanvasSceneNode::GetInitialClearedProcessPreparePhaseFlags() const
{
	return 2816;
}

void CBuildingBlocks_CanvasSceneNode::OnVariableUpdatedImpl(
	const IBindingsVariable& rVariable,
	const CBindingsURL& rStaticURL)
{
	if (rStaticURL == m_urlOptional)
	{
		if ((rVariable.GetTransformFlags() & 1) != 0)
		{
			const bool bNewOptionalValid = rVariable.AsBoolean();
			m_doInstantiate = m_doInstantiate || (m_optionalValid != bNewOptionalValid);
			m_optionalValid = bNewOptionalValid;
		}
		else
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_ERROR,
				"[BuildingBlocks] Cannot convert '%s' to Boolean for element '%s'",
				rVariable.GetURL().GetDebugString(),
				m_rDef->m_name.c_str());
		}
	}
	else if (rStaticURL == m_urlPrefixStatic)
	{
		RequestProcessPreparePhase(0x200u);
	}
}

void CBuildingBlocks_CanvasSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
	{
		const CryStringT<char>& rUrlOptional = GetField(EBuildingBlocksStringField::URLOptional);
		if (m_urlOptional.IsValid())
		{
			pVarService->RemoveVariableListener(m_urlOptional, this, true);
			m_urlOptional.Reset();
			m_optionalValid = true;
		}
		if (!rUrlOptional.empty())
		{
			AddAsListener(rUrlOptional, m_urlOptional, pVarService);
		}
	}

	if (m_pClonerEnvironment != nullptr && m_pClonerEnvironment->m_pVariableService != nullptr)
	{
		m_pClonerEnvironment->m_pVariableService->ChangeNamespace(rNamespaceURL);
	}

	const CryStringT<char>& rUrlPrefix = GetField(EBuildingBlocksStringField::URLPostfix);
	const CBindingsURL clonedUrl(rNamespaceURL, rUrlPrefix.c_str());
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		const CBindingsURL& rTargetURL = (pChild == m_pRootNode) ? clonedUrl : rNamespaceURL;
		pChild->ChangeNamespace(rTargetURL);
	}
}

void CBuildingBlocks_CanvasSceneNode::OnKilled()
{
	if (m_urlPrefixStatic.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RemoveVariableListener(m_urlPrefixStatic, this, true);
		}
	}
}

void CBuildingBlocks_CanvasSceneNode::OnRevived()
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> nodeStorage;
	const CigFunction<bool(CBuildingBlocks_SceneNode*)> collector(
		[&nodeStorage](CBuildingBlocks_SceneNode* pNode) -> bool
		{
			nodeStorage.push_back(pNode);
			return pNode->m_rDef->GetWidgetType() != eWT_Canvas;
		});

	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (collector(pChild))
		{
			pChild->ForEachChild(collector, true);
		}
	}

	for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = nodeStorage.rbegin(); it != nodeStorage.rend(); ++it)
	{
		CBuildingBlocks_SceneNode* const pNode = *it;
		if (pNode != nullptr)
		{
			pNode->SetEnvironment(m_pEnvironment);
			pNode->Revive();
		}
	}

	UpdateSizingMethod();
}

void CBuildingBlocks_CanvasSceneNode::ReserveVariableTokenCount(size_t count)
{
	if (m_pClonerEnvironment != nullptr)
	{
		m_pClonerEnvironment->m_variableTokenValues.reserve(count);
	}
}

void CBuildingBlocks_CanvasSceneNode::SetVariableToken(const char* token, const char* value)
{
	if (m_pClonerEnvironment != nullptr && token != nullptr && *token != '\0')
	{
		m_pClonerEnvironment->m_variableTokenValues.emplace_back(CryStringT<char>(token), CryStringT<char>(value));
	}
}

SBuildingBlocksCanvasClonerEnvironment* CBuildingBlocks_CanvasSceneNode::GetClonerEnvironment() const
{
	return m_pClonerEnvironment;
}

void CBuildingBlocks_CanvasSceneNode::UpdateBooleanField(EBuildingBlocksBooleanField::Enum field, bool value)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::UpdateBooleanField(field, value);
		return;
	}

	if (static_cast<uint32>(field) > 83u)
	{
		cigHandleCodeAssertStaticMessage(
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":754;EBuildingBlocksBooleanField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	const std::unordered_map<EBuildingBlocksBooleanField::Enum, EBuildingBlocksComponentParameter::Enum>::const_iterator it = s_kBooleanFieldParamMapping.find(field);
	if (it != s_kBooleanFieldParamMapping.end())
	{
		if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pUpdater = GetFieldUpdater(field, false))
		{
			const uint16 bit = static_cast<uint16>(1u << it->second);
			if ((m_updatedBooleanParamInputs & bit) != 0)
			{
				pUpdater->m_isPostUpdateSuspended = true;
			}
			else
			{
				m_updatedBooleanParamInputs |= bit;
			}
		}

		CBuildingBlocks_SceneNode::UpdateBooleanField(field, value);
	}
}

void CBuildingBlocks_CanvasSceneNode::UpdateIntegerField(EBuildingBlocksIntegerField::Enum field, int64 value)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::UpdateIntegerField(field, value);
		return;
	}

	if (static_cast<uint32>(field) > 65u)
	{
		cigHandleCodeAssertStaticMessage(
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":783;EBuildingBlocksIntegerField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	const std::unordered_map<EBuildingBlocksIntegerField::Enum, EBuildingBlocksComponentParameter::Enum>::const_iterator it = s_kIntegerFieldParamMapping.find(field);
	if (it != s_kIntegerFieldParamMapping.end())
	{
		if (CBuildingBlocksIntegerFieldUpdater* const pUpdater = GetFieldUpdater(field, false))
		{
			const uint16 bit = static_cast<uint16>(1u << it->second);
			if ((m_updatedIntegerParamInputs & bit) != 0)
			{
				pUpdater->m_isPostUpdateSuspended = true;
			}
			else
			{
				m_updatedIntegerParamInputs |= bit;
			}
		}

		CBuildingBlocks_SceneNode::UpdateIntegerField(field, value);
	}
}

void CBuildingBlocks_CanvasSceneNode::UpdateNumberField(EBuildingBlocksNumberField::Enum field, float value)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::UpdateNumberField(field, value);
		return;
	}

	if (static_cast<uint32>(field) > 146u)
	{
		cigHandleCodeAssertStaticMessage(
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":812;EBuildingBlocksNumberField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	const std::unordered_map<EBuildingBlocksNumberField::Enum, EBuildingBlocksComponentParameter::Enum>::const_iterator it = s_kNumberFieldParamMapping.find(field);
	if (it != s_kNumberFieldParamMapping.end())
	{
		if (CBuildingBlocksNumberFieldUpdater* const pUpdater = GetFieldUpdater(field, false))
		{
			const uint16 bit = static_cast<uint16>(1u << it->second);
			if ((m_updatedNumberParamInputs & bit) != 0)
			{
				pUpdater->m_isPostUpdateSuspended = true;
			}
			else
			{
				m_updatedNumberParamInputs |= bit;
			}
		}

		CBuildingBlocks_SceneNode::UpdateNumberField(field, value);
	}
}

void CBuildingBlocks_CanvasSceneNode::UpdateStringField(EBuildingBlocksStringField::Enum field, const CryStringT<char>& rValue)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::UpdateStringField(field, rValue);
		return;
	}

	if (static_cast<uint32>(field) > 56u)
	{
		cigHandleCodeAssertStaticMessage(
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":841;EBuildingBlocksStringField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	const std::unordered_map<EBuildingBlocksStringField::Enum, EBuildingBlocksComponentParameter::Enum>::const_iterator it = s_kStringFieldParamMapping.find(field);
	if (it != s_kStringFieldParamMapping.end())
	{
		if (CBuildingBlocksStringFieldUpdater* const pUpdater = GetFieldUpdater(field, false))
		{
			const uint16 bit = static_cast<uint16>(1u << it->second);
			if ((m_updatedStringParamInputs & bit) != 0)
			{
				pUpdater->m_isPostUpdateSuspended = true;
			}
			else
			{
				m_updatedStringParamInputs |= bit;
			}
		}

		CBuildingBlocks_SceneNode::UpdateStringField(field, rValue);
	}
}

void CBuildingBlocks_CanvasSceneNode::UpdateLocalizationField(EBuildingBlocksLocalizationField::Enum field, const CLocString& rValue)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::UpdateLocalizationField(field, rValue);
		return;
	}

	if (static_cast<uint32>(field) > 11u)
	{
		cigHandleCodeAssertStaticMessage(
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":870;EBuildingBlocksLocalizationField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	const std::unordered_map<EBuildingBlocksLocalizationField::Enum, EBuildingBlocksComponentParameter::Enum>::const_iterator it = s_kLocalizationFieldParamMapping.find(field);
	if (it != s_kLocalizationFieldParamMapping.end())
	{
		if (CBuildingBlocksUninterpolatedFieldReferenceUpdater<CLocString>* const pUpdater = GetFieldUpdater(field, false))
		{
			const uint16 bit = static_cast<uint16>(1u << it->second);
			if ((m_updatedLocalizationParamInputs & bit) != 0)
			{
				pUpdater->m_isPostUpdateSuspended = true;
			}
			else
			{
				m_updatedLocalizationParamInputs |= bit;
			}
		}

		CBuildingBlocks_SceneNode::UpdateLocalizationField(field, rValue);
	}
}

void CBuildingBlocks_CanvasSceneNode::UpdateColorField(EBuildingBlocksColorField::Enum field, const ColorB& rValue)
{
	if (!m_restrictParamUpdates)
	{
		CBuildingBlocks_SceneNode::UpdateColorField(field, rValue);
		return;
	}

	if (static_cast<uint32>(field) > 26u)
	{
		cigHandleCodeAssertStaticMessage(
			"bbFieldIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":899;EBuildingBlocksColorField : Field out of bounds. Check data to ensure a valid field is set");
		return;
	}

	const std::unordered_map<EBuildingBlocksColorField::Enum, EBuildingBlocksComponentParameter::Enum>::const_iterator it = s_kColorFieldParamMapping.find(field);
	if (it != s_kColorFieldParamMapping.end())
	{
		if (CBuildingBlocksColorFieldUpdater* const pUpdater = GetFieldUpdater(field, false))
		{
			const uint16 bit = static_cast<uint16>(1u << it->second);
			if ((m_updatedColorParamInputs & bit) != 0)
			{
				pUpdater->m_isPostUpdateSuspended = true;
			}
			else
			{
				m_updatedColorParamInputs |= bit;
			}
		}

		CBuildingBlocks_SceneNode::UpdateColorField(field, rValue);
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeBooleanParamField(EBuildingBlocksComponentParameter::Enum parameter, bool value)
{
	if (static_cast<uint32>(parameter) >= static_cast<uint32>(EBuildingBlocksComponentParameter::COUNT))
	{
		cigHandleCodeAssertStaticMessage(
			"bbParamIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":926;EBuildingBlocksComponentParameter : Param-field mapping - requested value is out of bounds.");
		return;
	}

	const uint16 bit = static_cast<uint16>(1u << parameter);
	if ((m_activeBooleanParamInputs & bit) == 0)
	{
		const EBuildingBlocksBooleanField::Enum field = s_kBooleanFieldParamMappingInverse[parameter];
		CBuildingBlocks_SceneNode::UpdateBooleanField(field, value);
		DebugGUI_ApplyFieldModificationReason(BuildingBlocks_GetSequentialFieldFromType(field), static_cast<EFieldModifyReason::Enum>(1));
		m_activeBooleanParamInputs |= bit;
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeIntegerParamField(EBuildingBlocksComponentParameter::Enum parameter, int64 value)
{
	if (static_cast<uint32>(parameter) >= static_cast<uint32>(EBuildingBlocksComponentParameter::COUNT))
	{
		cigHandleCodeAssertStaticMessage(
			"bbParamIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":938;EBuildingBlocksComponentParameter : Param-field mapping - requested value is out of bounds.");
		return;
	}

	const uint16 bit = static_cast<uint16>(1u << parameter);
	if ((m_activeIntegerParamInputs & bit) == 0)
	{
		const EBuildingBlocksIntegerField::Enum field = s_kIntegerFieldParamMappingInverse[parameter];
		CBuildingBlocks_SceneNode::UpdateIntegerField(field, value);
		DebugGUI_ApplyFieldModificationReason(BuildingBlocks_GetSequentialFieldFromType(field), static_cast<EFieldModifyReason::Enum>(1));
		m_activeIntegerParamInputs |= bit;
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeNumberParamField(EBuildingBlocksComponentParameter::Enum parameter, float value)
{
	if (static_cast<uint32>(parameter) >= static_cast<uint32>(EBuildingBlocksComponentParameter::COUNT))
	{
		cigHandleCodeAssertStaticMessage(
			"bbParamIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":950;EBuildingBlocksComponentParameter : Param-field mapping - requested value is out of bounds.");
		return;
	}

	const uint16 bit = static_cast<uint16>(1u << parameter);
	if ((m_activeNumberParamInputs & bit) == 0)
	{
		const EBuildingBlocksNumberField::Enum field = s_kNumberFieldParamMappingInverse[parameter];
		CBuildingBlocks_SceneNode::UpdateNumberField(field, value);
		DebugGUI_ApplyFieldModificationReason(BuildingBlocks_GetSequentialFieldFromType(field), static_cast<EFieldModifyReason::Enum>(1));
		m_activeNumberParamInputs |= bit;
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeStringParamField(EBuildingBlocksComponentParameter::Enum parameter, const CryStringT<char>& value)
{
	if (static_cast<uint32>(parameter) >= static_cast<uint32>(EBuildingBlocksComponentParameter::COUNT))
	{
		cigHandleCodeAssertStaticMessage(
			"bbParamIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":962;EBuildingBlocksComponentParameter : Param-field mapping - requested value is out of bounds.");
		return;
	}

	const uint16 bit = static_cast<uint16>(1u << parameter);
	if ((m_activeStringParamInputs & bit) == 0)
	{
		const EBuildingBlocksStringField::Enum field = s_kStringFieldParamMappingInverse[parameter];
		CBuildingBlocks_SceneNode::UpdateStringField(field, CryStringT<char>(value));
		DebugGUI_ApplyFieldModificationReason(BuildingBlocks_GetSequentialFieldFromType(field), static_cast<EFieldModifyReason::Enum>(1));
		m_activeStringParamInputs |= bit;
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeLocalizationParamField(EBuildingBlocksComponentParameter::Enum parameter, const CLocString& value)
{
	if (static_cast<uint32>(parameter) >= static_cast<uint32>(EBuildingBlocksComponentParameter::COUNT))
	{
		cigHandleCodeAssertStaticMessage(
			"bbParamIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":974;EBuildingBlocksComponentParameter : Param-field mapping - requested value is out of bounds.");
		return;
	}

	const uint16 bit = static_cast<uint16>(1u << parameter);
	if ((m_activeLocalizationParamInputs & bit) == 0)
	{
		const EBuildingBlocksLocalizationField::Enum field = s_kLocalizationFieldParamMappingInverse[parameter];
		CBuildingBlocks_SceneNode::UpdateLocalizationField(field, value);
		DebugGUI_ApplyFieldModificationReason(BuildingBlocks_GetSequentialFieldFromType(field), static_cast<EFieldModifyReason::Enum>(1));
		m_activeLocalizationParamInputs |= bit;
	}
}

void CBuildingBlocks_CanvasSceneNode::InitializeColorParamField(EBuildingBlocksComponentParameter::Enum parameter, const ColorB& value)
{
	if (static_cast<uint32>(parameter) >= static_cast<uint32>(EBuildingBlocksComponentParameter::COUNT))
	{
		cigHandleCodeAssertStaticMessage(
			"bbParamIsValid;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CanvasSceneNode.cpp"
			":986;EBuildingBlocksComponentParameter : Param-field mapping - requested value is out of bounds.");
		return;
	}

	const uint16 bit = static_cast<uint16>(1u << parameter);
	if ((m_activeColorParamInputs & bit) == 0)
	{
		const EBuildingBlocksColorField::Enum field = s_kColorFieldParamMappingInverse[parameter];
		CBuildingBlocks_SceneNode::UpdateColorField(field, value);
		DebugGUI_ApplyFieldModificationReason(BuildingBlocks_GetSequentialFieldFromType(field), static_cast<EFieldModifyReason::Enum>(1));
		m_activeColorParamInputs |= bit;
	}
}

EBuildingBlocks_CanvasWidgetSizingMethod::Enum CBuildingBlocks_CanvasSceneNode::GetSizingMethodAsEnum() const
{
	const int64 value = GetField(EBuildingBlocksIntegerField::CanvasWidgetSizingMethod);
	if (value < 0 || value >= 2)
	{
		cigHandleCodeAssertStaticMessage(
			"GetField(EInteger::CanvasWidgetSizingMethod) >= 0 && GetField(EInteger::CanvasWidgetSizingMethod) < EBuildingBlocks_"
			"CanvasWidgetSizingMethod::COUNT;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_"
			"CanvasSceneNode.cpp:998;EBuildingBlocks_CanvasWidgetSizingMethod : Type out of bounds");
	}
	return static_cast<EBuildingBlocks_CanvasWidgetSizingMethod::Enum>(value);
}

void CBuildingBlocks_CanvasSceneNode::DebugGUI_FetchInfo(DebugGuiUser::SBuildingBlocks_SceneNodeInfo& rResult) const
{
	CBuildingBlocks_SceneNode::DebugGUI_FetchInfo(rResult);

	const char* const szCanvasRecordGUID = GetField(EBuildingBlocksStringField::CanvasReferenceRecord).c_str();
	IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
	const char* const szRecordName = pDataCore->GetRecordNameFromGUID(CryGUID::Construct(szCanvasRecordGUID));
	const DataCoreRecordRef<SBuildingBlocks_CanvasDef> canvasRef = pDataCore->GetRecord<SBuildingBlocks_CanvasDef>(szRecordName);

	if (canvasRef.GetRootStruct() != nullptr)
	{
		const CryStringT<char>& rRecordFullName = canvasRef.GetName();
		rResult.m_hostCanvas = (rRecordFullName.length() <= 21u) ? "" : (rRecordFullName.c_str() + 22);
	}
	else
	{
		rResult.m_hostCanvas = szCanvasRecordGUID;
	}
}

void CBuildingBlocks_CanvasSceneNode::SetContentScale()
{
	if (m_pRootNode == nullptr || static_cast<int>(GetSizingMethodAsEnum()) != 1 || m_pClonerEnvironment == nullptr)
	{
		return;
	}

	const SBuildingBlocks_CanvasDef* const pCanvasDef = m_pClonerEnvironment->m_pClonedCanvasDef.GetRootStruct();
	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum depthBehavior = GetDepthBehaviorAsEnum();

	const float eps = std::numeric_limits<float>::epsilon();
	const float aspectRatio = (m_calculatedSize.y <= eps) ? 1.0f : (m_calculatedSize.x / m_calculatedSize.y);

	int coordinateMethod = static_cast<int>(pCanvasDef->m_coordinateMethod);
	if (coordinateMethod == 3)
	{
		coordinateMethod = (aspectRatio > 1.0f) ? 2 : 1;
	}
	else if (coordinateMethod == 4)
	{
		coordinateMethod = (pCanvasDef->m_size.x > pCanvasDef->m_size.y) ? 2 : 1;
	}

	float rootWidth = pCanvasDef->m_size.x;
	float rootHeight = pCanvasDef->m_size.y;
	const float rootDepth = pCanvasDef->m_size.z;

	if (coordinateMethod == 1)
	{
		if (static_cast<int>(widthBehavior) != 5)
		{
			rootWidth = aspectRatio * rootHeight;
			m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::SizeX, rootWidth);
			m_pRootNode->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeX),
				static_cast<EFieldModifyReason::Enum>(1));
		}
	}
	else if (coordinateMethod == 2)
	{
		if (static_cast<int>(heightBehavior) != 5)
		{
			rootHeight = rootWidth / aspectRatio;
			m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::SizeY, rootHeight);
			m_pRootNode->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeY),
				static_cast<EFieldModifyReason::Enum>(1));
		}
	}

	const float scaleX = (static_cast<int>(widthBehavior) == 5 || rootWidth < eps) ? 1.0f : (m_calculatedSize.x / rootWidth);
	const float scaleY = (static_cast<int>(heightBehavior) == 5 || rootHeight < eps) ? 1.0f : (m_calculatedSize.y / rootHeight);
	const float scaleZ = (static_cast<int>(depthBehavior) == 5 || rootDepth < eps) ? 1.0f : (m_calculatedSize.z / rootDepth);

	m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::ScaleX, scaleX);
	m_pRootNode->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleX),
		static_cast<EFieldModifyReason::Enum>(1));
	m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::ScaleY, scaleY);
	m_pRootNode->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleY),
		static_cast<EFieldModifyReason::Enum>(1));
	m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::ScaleZ, scaleZ);
	m_pRootNode->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleZ),
		static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_CanvasSceneNode::InstantiateCanvas()
{
	IBuildingBlocksCanvasEnvironment* const pRootEnv = m_pEnvironment->GetRootEnvironment();
	if (pRootEnv->GetCanvasInstantiationMode() == CanvasDeferred)
	{
		pRootEnv->GetJobManager()->QueueInstantiationJob(
			this,
			CigFunction<void()>(
				[this]() -> void
				{
					InstantiateCanvasImpl();
				}));
	}
	else
	{
		InstantiateCanvasImpl();
	}
}

void CBuildingBlocks_CanvasSceneNode::InstantiateCanvasImpl()
{
	if (HasBoolFlag(ePreCulled))
	{
		return;
	}

	RemoveClonerObserver();
	DetachDefChildNodes();
	m_pEnvironment->DestroyNode(m_pRootNode);

	if (!m_pEnvironment->IsNodeCachingEnabled())
	{
		if (m_pClonerEnvironment != nullptr)
		{
			delete m_pClonerEnvironment;
			m_pClonerEnvironment = nullptr;
		}
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		pFlashService->FlushDestroyList();
	}

	if (GetField(EBuildingBlocksBooleanField::Instantiated) && m_optionalValid)
	{
		const CryStringT<char>& rCanvasGUIDStr = GetField(EBuildingBlocksStringField::CanvasReferenceRecord);
		if (!rCanvasGUIDStr.empty())
		{
			IDataCore* const pDataCore = gEnv->pSystem->GetIDataCore();
			const char* const szCanvasRecordName = pDataCore->GetRecordNameFromGUID(CryGUID::Construct(rCanvasGUIDStr.c_str()));
			const DataCoreRecordRef<SBuildingBlocks_CanvasDef> canvasRef = pDataCore->GetRecord<SBuildingBlocks_CanvasDef>(szCanvasRecordName);

			if (canvasRef.GetRootStruct() != nullptr)
			{
				IBuildingBlocksCanvasEnvironment* const pProfileEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
				CIG_PROFILE_FUNCTION(
					pProfileEnv->GetHostProfileHandle(),
					"%s",
					gEnv->pDataCore->GetNameFromRecordStruct_Development(canvasRef.GetRootStruct()));

				CBindingsURL resolvedPrefixURL;
				ResolveAndRegisterDynamicURL(GetField(EBuildingBlocksStringField::URLPostfix), resolvedPrefixURL, &m_urlPrefixStatic);

				DataCoreRecordRef<SBuildingBlocks_StyleDef> stylesheetOverrideRef;
				const CryStringT<char>& rStyleGUIDStr = GetField(EBuildingBlocksStringField::StyleReferenceRecord);
				if (!rStyleGUIDStr.empty())
				{
					const char* const szStyleName = pDataCore->GetRecordNameFromGUID(CryGUID::Construct(rStyleGUIDStr.c_str()));
					stylesheetOverrideRef = pDataCore->GetRecord<SBuildingBlocks_StyleDef>(szStyleName);
				}

				for (const DataCoreOptional<SBuildingBlocks_ComponentParameterInputBaseDef>& rParamInput : m_rCanvasDef->m_paramInputValues)
				{
					if (const SBuildingBlocks_ComponentParameterInputBaseDef* const pInput = rParamInput.get())
					{
						pInput->InitializeInputValue(*this);
					}
				}

				OnInitializeIntrinsicInputs();
				canvasRef.GetRootStruct()->InitializeParamFields(*this);

				if (m_pClonerEnvironment != nullptr)
				{
					m_pClonerEnvironment->Reset(canvasRef, resolvedPrefixURL, m_urlOrigin);
				}
				else
				{
					m_pClonerEnvironment = new SBuildingBlocksCanvasClonerEnvironment(
						*m_rDef,
						*m_pEnvironment,
						canvasRef,
						stylesheetOverrideRef,
						m_urlOrigin,
						resolvedPrefixURL);
				}

				const size_t activeParamCount = static_cast<size_t>(
					__popcnt(m_activeBooleanParamInputs & 0x1FFu)
					+ __popcnt(m_activeIntegerParamInputs & 0x1FFu)
					+ __popcnt(m_activeNumberParamInputs & 0x1FFu)
					+ __popcnt(m_activeStringParamInputs & 0x1FFu)
					+ __popcnt(m_activeLocalizationParamInputs & 0x1FFu)
					+ __popcnt(m_activeColorParamInputs & 0x1FFu));

				if (activeParamCount != 0)
				{
					CBuildingBlocks_VariableService* const pVarService = static_cast<CBuildingBlocks_VariableService*>(m_pClonerEnvironment->ObtainVariableService());
					pVarService->m_serviceVariables.reserve(pVarService->m_serviceVariables.size() + activeParamCount);

					for (size_t i = 0; i < 9u; ++i)
					{
						const EBuildingBlocksComponentParameter::Enum param = static_cast<EBuildingBlocksComponentParameter::Enum>(i);
						const uint16 bit = static_cast<uint16>(1u << i);

						if ((m_activeBooleanParamInputs & bit) != 0)
						{
							const SBindingsServiceVariable serviceVar(GetField(s_kBooleanFieldParamMappingInverse[param]));
							pVarService->AddServiceVariable(Bindings_GetParameterURL<bool>(param), serviceVar);
						}
						if ((m_activeIntegerParamInputs & bit) != 0)
						{
							const SBindingsServiceVariable serviceVar(GetField(s_kIntegerFieldParamMappingInverse[param]));
							pVarService->AddServiceVariable(Bindings_GetParameterURL<int64>(param), serviceVar);
						}
						if ((m_activeNumberParamInputs & bit) != 0)
						{
							const SBindingsServiceVariable serviceVar(GetField(s_kNumberFieldParamMappingInverse[param]));
							pVarService->AddServiceVariable(Bindings_GetParameterURL<float>(param), serviceVar);
						}
						if ((m_activeStringParamInputs & bit) != 0)
						{
							const SBindingsServiceVariable serviceVar(GetField(s_kStringFieldParamMappingInverse[param]));
							pVarService->AddServiceVariable(Bindings_GetParameterURL<CryStringT<char>>(param), serviceVar);
						}
						if ((m_activeLocalizationParamInputs & bit) != 0)
						{
							const SBindingsServiceVariable serviceVar(GetField(s_kLocalizationFieldParamMappingInverse[param]));
							pVarService->AddServiceVariable(Bindings_GetParameterURL<CLocString>(param), serviceVar);
						}
						if ((m_activeColorParamInputs & bit) != 0)
						{
							const SBindingsServiceVariable serviceVar(GetField(s_kColorFieldParamMappingInverse[param]));
							pVarService->AddServiceVariable(Bindings_GetParameterURL<ColorB>(param), serviceVar);
						}
					}
				}

				if (m_pProxyEnvironment != nullptr)
				{
					m_pClonerEnvironment->m_pProxyEnvironment = m_pProxyEnvironment;
				}

				OnSetupVariableTokens();
				AddClonerObserver();

				if (SBuildingBlocks_WidgetBaseDef* const pRootWidget = canvasRef.GetRootStruct()->GetRootWidget())
				{
					IBuildingBlocksCanvasEnvironment* const pProfileEnvInner = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
					CIG_PROFILE_FUNCTION(
						pProfileEnvInner->GetHostProfileHandle(),
						"%s",
						gEnv->pDataCore->GetNameFromRecordStruct_Development(canvasRef.GetRootStruct()));

					CBuildingBlocks_SceneNode* pCachedNode = nullptr;
					if (m_pClonerEnvironment->RemoveNodeFromCache(pRootWidget, m_pClonerEnvironment, this, resolvedPrefixURL, pCachedNode))
					{
						m_pRootNode = pCachedNode;
					}
					else if (m_pClonerEnvironment->GetRootEnvironment()->GetCanvasInstantiationMode() == CanvasDeferred)
					{
						m_pRootNode = pRootWidget->BeginInstantiate(*m_pClonerEnvironment, this, resolvedPrefixURL);
					}
					else
					{
						m_pRootNode = pRootWidget->Instantiate(*m_pClonerEnvironment, this, resolvedPrefixURL);
					}

					if (m_pRootNode != nullptr)
					{
						if (canvasRef.GetRootStruct()->GetUsesProxyRootNode())
						{
							const STag proxyRootTag = gEnv->pTagDatabase->GetTagFromGUID("21788313-6aff-45b4-a3ad-fdc62b1cf849");
							m_pRootNode->AddTag(proxyRootTag);
						}

						if (!m_defChildNodes.empty())
						{
							CBuildingBlocks_SceneNode* const pTargetParent = (m_pRootNode != nullptr) ? m_pRootNode : this;
							if (pTargetParent != nullptr && m_pClonerEnvironment != nullptr)
							{
								for (CBuildingBlocks_SceneNode* const pDefChild : m_defChildNodes)
								{
									pDefChild->SetParent(pTargetParent);
									pDefChild->CalculateIsActive();
									pDefChild->SetProxyEnvironment(*m_pClonerEnvironment);
									if (!pDefChild->HasBoolFlag(eRendererRegistered))
									{
										if (pDefChild->m_pRenderer != nullptr)
										{
											pDefChild->m_pRenderer->Register();
										}
										pDefChild->SetBoolFlag(eRendererRegistered, true);
										if (g_pCIGUICVars->ui_buildingBlocks.cullingFlags == 0)
										{
											pDefChild->ActivateRenderer();
										}
									}
									if (pDefChild->HasBoolFlag(eCalculatedIsActive))
									{
										pDefChild->EnableUpdatePhase(Update);
										pDefChild->EnableUpdatePhase(Prepare);
									}
									pDefChild->SetDirty(4u, false);
								}
							}
						}

						m_restrictParamUpdates = true;
						SBuildingBlocks_StyleDef::ApplyStyles(*this, nullptr);
						m_restrictParamUpdates = false;

						for (CBindingsFieldModifierNode& rFieldModifier : m_fieldModifiers)
						{
							if (rFieldModifier.GetValue().DetermineVariantType() != eBVT_None)
							{
								OnVariableUpdated(rFieldModifier.GetValue(), rFieldModifier.GetURL());
							}
						}

						UpdateSizingMethod();
					}
				}
			}
		}
	}

	m_previousCanvasRefGUID = GetField(EBuildingBlocksStringField::CanvasReferenceRecord);
}

void CBuildingBlocks_CanvasSceneNode::AddClonerObserver()
{
	if (m_pClonerEnvironment == nullptr)
	{
		return;
	}

	m_pEnvironment->AddRecordObserver(m_pClonerEnvironment->m_pClonedCanvasDef.GetName());

	const CryGUID styleDefGUID = m_pEnvironment->GetStyleDefGUID();
	const SBuildingBlocks_CanvasDef* const pCanvasDef = m_pClonerEnvironment->m_pClonedCanvasDef.GetRootStruct();
	const DataCoreRecordRef<SBuildingBlocks_StyleDef>* pStyleRef = &pCanvasDef->m_defaultStyles.m_defaultStyle;

	if (styleDefGUID != CryGUID())
	{
		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pCanvasDef->m_brandStyles;
		for (int i = rBrandStyles.Count() - 1; i >= 0; --i)
		{
			const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i];
			if (rBrandStyle.m_brand.GetRootStruct() != nullptr && rBrandStyle.m_brand.GetGUID() == styleDefGUID)
			{
				pStyleRef = &rBrandStyle.m_style;
				break;
			}
		}
	}

	if (pStyleRef->GetRootStruct() != nullptr)
	{
		m_pEnvironment->AddRecordObserver(pStyleRef->GetName());
	}
}

void CBuildingBlocks_CanvasSceneNode::RemoveClonerObserver()
{
	if (m_pClonerEnvironment == nullptr)
	{
		return;
	}

	m_pEnvironment->RemoveRecordObserver(m_pClonerEnvironment->m_pClonedCanvasDef.GetName());

	const CryGUID styleDefGUID = m_pEnvironment->GetStyleDefGUID();
	const SBuildingBlocks_CanvasDef* const pCanvasDef = m_pClonerEnvironment->m_pClonedCanvasDef.GetRootStruct();
	const DataCoreRecordRef<SBuildingBlocks_StyleDef>* pStyleRef = &pCanvasDef->m_defaultStyles.m_defaultStyle;

	if (styleDefGUID != CryGUID())
	{
		const DataCoreArray<SBuildingBlocks_BrandStylesDef>& rBrandStyles = pCanvasDef->m_brandStyles;
		for (int i = rBrandStyles.Count() - 1; i >= 0; --i)
		{
			const SBuildingBlocks_BrandStylesDef& rBrandStyle = rBrandStyles[i];
			if (rBrandStyle.m_brand.GetRootStruct() != nullptr && rBrandStyle.m_brand.GetGUID() == styleDefGUID)
			{
				pStyleRef = &rBrandStyle.m_style;
				break;
			}
		}
	}

	if (pStyleRef->GetRootStruct() != nullptr)
	{
		m_pEnvironment->RemoveRecordObserver(pStyleRef->GetName());
	}
}

void CBuildingBlocks_CanvasSceneNode::UpdateSizingMethod()
{
	if (m_pRootNode == nullptr)
	{
		return;
	}

	const int sizingMethod = static_cast<int>(GetSizingMethodAsEnum());
	const int64 childSizeBehavior = (sizingMethod != 1) ? 1 : 0;
	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum depthBehavior = GetDepthBehaviorAsEnum();

	if (sizingMethod == 1)
	{
		if (CBuildingBlocksNumberFieldUpdater* const pWidthUpdater = m_pRootNode->GetFieldUpdater(EBuildingBlocksNumberField::SizeX, false))
		{
			pWidthUpdater->UpdateValue(pWidthUpdater->GetDefaultValue());
		}
		if (CBuildingBlocksNumberFieldUpdater* const pHeightUpdater = m_pRootNode->GetFieldUpdater(EBuildingBlocksNumberField::SizeY, false))
		{
			pHeightUpdater->UpdateValue(pHeightUpdater->GetDefaultValue());
		}
	}
	else if (sizingMethod == 0)
	{
		if (CBuildingBlocksNumberFieldUpdater* const pScaleXUpdater = m_pRootNode->GetFieldUpdater(EBuildingBlocksNumberField::ScaleX, false))
		{
			pScaleXUpdater->UpdateValue(pScaleXUpdater->GetDefaultValue());
		}
		if (CBuildingBlocksNumberFieldUpdater* const pScaleYUpdater = m_pRootNode->GetFieldUpdater(EBuildingBlocksNumberField::ScaleY, false))
		{
			pScaleYUpdater->UpdateValue(pScaleYUpdater->GetDefaultValue());
		}

		m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::SizeX, 1.0f);
		m_pRootNode->DebugGUI_ApplyFieldModificationReason(
			BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeX),
			static_cast<EFieldModifyReason::Enum>(1));
		m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::SizeY, 1.0f);
		m_pRootNode->DebugGUI_ApplyFieldModificationReason(
			BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeY),
			static_cast<EFieldModifyReason::Enum>(1));
		m_pRootNode->UpdateNumberField(EBuildingBlocksNumberField::SizeZ, 1.0f);
		m_pRootNode->DebugGUI_ApplyFieldModificationReason(
			BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeZ),
			static_cast<EFieldModifyReason::Enum>(1));
	}

	const int64 rootWidthBehavior = (static_cast<int>(widthBehavior) == 5) ? 5 : childSizeBehavior;
	m_pRootNode->UpdateIntegerField(EBuildingBlocksIntegerField::WidthBehavior, rootWidthBehavior);
	m_pRootNode->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::WidthBehavior),
		static_cast<EFieldModifyReason::Enum>(1));

	const int64 rootHeightBehavior = (static_cast<int>(heightBehavior) == 5) ? 5 : childSizeBehavior;
	m_pRootNode->UpdateIntegerField(EBuildingBlocksIntegerField::HeightBehavior, rootHeightBehavior);
	m_pRootNode->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::HeightBehavior),
		static_cast<EFieldModifyReason::Enum>(1));

	const int64 rootDepthBehavior = (static_cast<int>(depthBehavior) == 5) ? 5 : childSizeBehavior;
	m_pRootNode->UpdateIntegerField(EBuildingBlocksIntegerField::DepthBehavior, rootDepthBehavior);
	m_pRootNode->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::DepthBehavior),
		static_cast<EFieldModifyReason::Enum>(1));

	const STag wAutoTag = gEnv->pTagDatabase->GetTagFromGUID("b41d5b3c-a4ad-4560-92e6-9e7c1d38f9d6");
	const STag hAutoTag = gEnv->pTagDatabase->GetTagFromGUID("a91b28c2-54f6-4935-ba90-090f6e6cf660");
	const STag dAutoTag = gEnv->pTagDatabase->GetTagFromGUID("110147f8-f55a-44ba-aa74-9066b00bc78f");

	const bool hasWAutoTag = m_pRootNode->GetStyleTags().HasTag(wAutoTag);
	const bool hasHAutoTag = m_pRootNode->GetStyleTags().HasTag(hAutoTag);
	const bool hasDAutoTag = m_pRootNode->GetStyleTags().HasTag(dAutoTag);

	if (static_cast<int>(widthBehavior) == 5)
	{
		if (!hasWAutoTag)
		{
			m_pRootNode->AddTag(wAutoTag);
		}
	}
	else if (hasWAutoTag)
	{
		m_pRootNode->RemoveTag(wAutoTag);
	}

	if (static_cast<int>(heightBehavior) == 5)
	{
		if (!hasHAutoTag)
		{
			m_pRootNode->AddTag(hAutoTag);
		}
	}
	else if (hasHAutoTag)
	{
		m_pRootNode->RemoveTag(hAutoTag);
	}

	if (static_cast<int>(depthBehavior) == 5)
	{
		if (!hasDAutoTag)
		{
			m_pRootNode->AddTag(dAutoTag);
		}
	}
	else if (hasDAutoTag)
	{
		m_pRootNode->RemoveTag(dAutoTag);
	}

	SetContentScale();
}

void CBuildingBlocks_CanvasSceneNode::DetachDefChildNodes()
{
	for (CBuildingBlocks_SceneNode* const pDefChild : m_defChildNodes)
	{
		pDefChild->SetParent(this);
		pDefChild->CalculateIsActive();
		pDefChild->ClearProxyEnvironment();
		if (!pDefChild->HasBoolFlag(eRendererRegistered))
		{
			if (pDefChild->m_pRenderer != nullptr)
			{
				pDefChild->m_pRenderer->Register();
			}
			pDefChild->SetBoolFlag(eRendererRegistered, true);
			if (g_pCIGUICVars->ui_buildingBlocks.cullingFlags == 0)
			{
				pDefChild->ActivateRenderer();
			}
		}
		if (pDefChild->HasBoolFlag(eCalculatedIsActive))
		{
			pDefChild->EnableUpdatePhase(Update);
			pDefChild->EnableUpdatePhase(Prepare);
		}
		pDefChild->SetDirty(4u, false);
	}
}

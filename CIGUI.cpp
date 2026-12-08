#include "StdAfx.h"
#include "CIGUI.h"

#include "AssetManager.h"
#include "BindingsHelpers.h"
#include "BindingsOperations.h"
#include "BinkVideoManager.h"
#include "BuildingBlocks/BuildingBlocks_CanvasDecalManager.h"
#include "BuildingBlocks/BuildingBlocks_SVGParser.h"
#include "CIGUICVars.h"
#include "FontMetricsProvider.h"
#include "InputFocusManager.h"
#include "Instances/BuildingBlocksInstance.h"
#include "PaintManager.h"
#include "PaintSVGParser.h"
#include "PrimitiveRenderNode.h"
#include <CryAction/IActionMapManager.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/DataCoreArray.h>
#include <CryDataCore/DataCoreRecordRef.h>
#include <CryDataCore/IDataCore.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryInput/IHardwareMouse.h>
#include <CrySystem/ISystem.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksContextMenuEnvironment.h>
#include <ICIGUI/IBuildingBlocksTooltipEnvironment.h>
#include <cctype>
#include <cstddef>
#include <iterator>
#include <map>
#include <shellapi.h>

struct SGeomFont_LetterNodeDef : public IDataCoreStructure
{
	DCString m_sName;
	uint16 m_uCode = 0;

	virtual ~SGeomFont_LetterNodeDef() override = default;

	static const char* TypeName()
	{
		return "GeomFont_LetterNode";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SGeomFont_LetterNodeDef> creator;
		static SDataCoreFieldDesc defs[3] =
		{
			SDataCoreFieldDesc::Create<DCString>("name", offsetof(SGeomFont_LetterNodeDef, m_sName)),
			SDataCoreFieldDesc::Create<uint16>("code", offsetof(SGeomFont_LetterNodeDef, m_uCode)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 2u, nullptr, bDoPostLoad, sizeof(SGeomFont_LetterNodeDef));
	}
};

struct SGeomFont_ConfigDef : public IDataCoreStructure
{
	DCString m_sGeometryFile;
	DCString m_sMetricsFile;
	DCString m_sRootNode;
	DataCoreArray<SGeomFont_LetterNodeDef> m_LetterNodes;

	virtual ~SGeomFont_ConfigDef() override = default;

	static const char* TypeName()
	{
		return "GeomFont_Config";
	}

	static const CStringHash TypeNameHash()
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

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	static const SGeomFont_ConfigDef* GetDefaultRecord()
	{
		if (IDataCore* const pDC = gEnv->pSystem->GetIDataCore())
		{
			const DataCoreRecordRef<SGeomFont_ConfigDef> recordRef = pDC->GetRecordByName<SGeomFont_ConfigDef>("GeomFont_Config.Orbitron");
			return recordRef.GetRootStruct();
		}
		return nullptr;
	}

	const char* GetStatObjName(wchar_t uChar) const
	{
		const std::map<wchar_t, CryStringT<char>>::const_iterator it = m_characterToStatObjName.find(uChar);
		return (it != m_characterToStatObjName.end()) ? it->second.c_str() : nullptr;
	}

	virtual void PostLoad() override
	{
		if (!m_characterToStatObjName.empty())
		{
			return;
		}

		const CryStringT<char> lowercasePrefix("lowercase ");
		for (wchar_t ch = L'A'; ch <= L'Z'; ++ch)
		{
			const char upperChar = static_cast<char>(ch);
			m_characterToStatObjName[ch] = CryStringT<char>(&upperChar, 1);

			const wchar_t lowerWChar = static_cast<wchar_t>(std::tolower(static_cast<unsigned char>(upperChar)));
			const char lowerChar = static_cast<char>(lowerWChar);
			CryStringT<char> lowerName(lowercasePrefix);
			lowerName.append(&lowerChar, 1);
			m_characterToStatObjName[lowerWChar] = lowerName;
		}

		for (wchar_t ch = L'0'; ch <= L'9'; ++ch)
		{
			const char digitChar = static_cast<char>(ch);
			m_characterToStatObjName[ch] = CryStringT<char>(&digitChar, 1);
		}

		for (uint32 i = 0; i < m_LetterNodes.m_Count; ++i)
		{
			const SGeomFont_LetterNodeDef& node = m_LetterNodes[i];
			m_characterToStatObjName[static_cast<wchar_t>(node.m_uCode)] = node.m_sName.c_str();
		}
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
	{
		static SRecordCreator<SGeomFont_ConfigDef> creator;
		static SDataCoreFieldDesc defs[5] =
		{
			SDataCoreFieldDesc::Create<DCString>("geometryFile", offsetof(SGeomFont_ConfigDef, m_sGeometryFile)),
			SDataCoreFieldDesc::Create<DCString>("metricsFile", offsetof(SGeomFont_ConfigDef, m_sMetricsFile)),
			SDataCoreFieldDesc::Create<DCString>("rootNode", offsetof(SGeomFont_ConfigDef, m_sRootNode)),
			SDataCoreFieldDesc::Create<DataCoreArray<SGeomFont_LetterNodeDef>>("letterNodes", offsetof(SGeomFont_ConfigDef, m_LetterNodes)),
			{}
		};
		pDC->RegisterStruct(typeName, &creator, defs, 4u, nullptr, bDoPostLoad, sizeof(SGeomFont_ConfigDef));
	}

private:
	std::map<wchar_t, CryStringT<char>> m_characterToStatObjName;
};

DC_DECLARE_AUTO_REGISTER(ICIGUI)
{
	DC_REGISTER_STRUCT("GeomFont_LetterNode", SGeomFont_LetterNodeDef);
	DC_REGISTER_STRUCT_EX("GeomFont_Config", SGeomFont_ConfigDef, true);
}

ICIGUI* InitializeModule_CIGUI(ISystem* pSystem, const SSystemInitParams& initParams)
{
	RegisterPerModuleGlobalsInCrySystem(pSystem, "CIGUI", CIGUI, false);
	g_pCIGUI = new CUISystem();
	CBuildingBlocks_SVGParser::Init();

	if (gEnv->pDevTools != nullptr)
	{
		for (int i = 0; i < 9; ++i)
		{
			if (i == 4)
			{
				DebugGuiUser::IBuildingBlocksHostMonitor* pHostMonitor = static_cast<DebugGuiUser::IBuildingBlocksHostMonitor*>(
					gEnv->pDevTools->GetDebugGuiUser(static_cast<EDebugGuiUserID>(CIGUI_Bindings + i)));
				if (pHostMonitor != nullptr)
				{
					pHostMonitor->Register();
				}
			}
			else
			{
				IDebugGuiUser* pUser = gEnv->pDevTools->GetDebugGuiUser(static_cast<EDebugGuiUserID>(CIGUI_Bindings + i));
				if (pUser != nullptr)
				{
					pUser->Register();
				}
			}
		}
	}

	return g_pCIGUI;
}

CUISystem::CUISystem()
	: m_pSystemViewInstance(nullptr)
	, m_pCanvasDecalManager(nullptr)
	, m_pInputFocusManager(nullptr)
	, m_pFontMetricsProvider(nullptr)
	, m_pAssetManager(nullptr)
	, m_fullscreenMouseEnabledCount(0)
{
	m_jobHandler.m_batchIds.Init(0x1000000u, "", -1);

	g_pCIGUICVars = new CCIGUICVars();
	if (g_pCIGUICVars != nullptr)
	{
		g_pCIGUICVars->RegisterConsoleCommandsAndVars();
	}

	m_pCanvasDecalManager = new CBuildingBlocks_CanvasDecalManager();
	m_pInputFocusManager = new CInputFocusManager();
	m_pFontMetricsProvider = new CFontMetricsProvider();
	m_pAssetManager = new CAssetManager();
	Bindings_StaticInitialize();
}

CUISystem::~CUISystem()
{
	if (g_pCIGUICVars != nullptr)
	{
		g_pCIGUICVars->UnregisterConsoleCommandsAndVars();
		delete g_pCIGUICVars;
	}

	CBuildingBlocks_SVGParser::ShutDown();
	CBinkVideoManager::Shutdown();
	CPaintManager::Shutdown();
	CPaintSVGParser::ShutDown();

	SAFE_DELETE(m_pCanvasDecalManager);
	SAFE_DELETE(m_pInputFocusManager);
	SAFE_DELETE(m_pFontMetricsProvider);
	SAFE_DELETE(m_pAssetManager);
}

void CUISystem::Update()
{
	CIG_PROFILE_FUNCTION(PROFILE_UI_TECH);

	m_pCanvasDecalManager->Update();

	if (m_pInputFocusManager->m_currentInputFocusState == eIFS_Cursor && (gEnv->bEditorGameMode || !gEnv->bEditor))
	{
		IHardwareMouse* pHardwareMouse = gEnv->pHardwareMouse;
		if (pHardwareMouse != nullptr && pHardwareMouse->GetCounter() != 0)
		{
			ECursor selectedCursor = m_pInputFocusManager->m_selectedCursor;
			const IBuildingBlocksCanvasEnvironment* pSystemView = g_pCIGUI->GetSystemViewInstance();
			if (pSystemView != nullptr)
			{
				const IEntityPtr hostPtr = const_cast<IBuildingBlocksCanvasEnvironment*>(pSystemView)->GetHostPtr();
				if (hostPtr && !hostPtr->IsHidden())
				{
					IActionMapManager* pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager();
					if (pActionMapManager != nullptr && pActionMapManager->IsEnabled())
					{
						selectedCursor = static_cast<ECursor>(124);
					}
				}
			}

			const ECursor systemCursor = gEnv->bEditor ? static_cast<ECursor>(selectedCursor + 35416) : selectedCursor;
			gEnv->pHardwareMouse->SetSystemCursor(systemCursor);
		}
	}

	m_pAssetManager->DrawDebug();
	CPaintManager::ref()->Update();
	CBinkVideoManager::ref()->Update();

	if (gEnv->pDevTools != nullptr)
	{
		for (int i = 0; i < 9; ++i)
		{
			if (i == 4)
			{
				DebugGuiUser::IBuildingBlocksHostMonitor* pHostMonitor = static_cast<DebugGuiUser::IBuildingBlocksHostMonitor*>(
					gEnv->pDevTools->GetDebugGuiUser(static_cast<EDebugGuiUserID>(CIGUI_Bindings + i)));
				if (pHostMonitor != nullptr)
				{
					pHostMonitor->Update();
				}
			}
			else
			{
				IDebugGuiUser* pUser = gEnv->pDevTools->GetDebugGuiUser(static_cast<EDebugGuiUserID>(CIGUI_Bindings + i));
				if (pUser != nullptr)
				{
					pUser->Update();
				}
			}
		}
	}

	if (!m_systemFunction.m_operation.empty())
	{
		ShellExecuteA(
			nullptr,
			m_systemFunction.m_operation.c_str(),
			m_systemFunction.m_parameters.c_str(),
			nullptr,
			nullptr,
			SW_SHOWDEFAULT);
		m_systemFunction.m_operation.clear();
		m_systemFunction.m_parameters.clear();
	}
}

ICanvasDecalManager& CUISystem::GetCanvasDecalManager() const
{
	return *m_pCanvasDecalManager;
}

IInputFocusManager& CUISystem::GetInputFocusManager() const
{
	return *m_pInputFocusManager;
}

IFontMetricsProvider& CUISystem::GetFontMetricsProvider() const
{
	return *m_pFontMetricsProvider;
}

IAssetManager* CUISystem::GetAssetManager() const
{
	return m_pAssetManager;
}

IContextComponentInstance* CUISystem::ConstructComponentInstance(
	const IBaseContextComponent& rBaseContextComponent,
	const SCtxGraph_ComponentDef* pDef) const
{
	if (pDef == nullptr)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[CIGUI] ConstructComponentInstance : null component definition passed");
		return nullptr;
	}
	return new CBuildingBlocksInstance(&rBaseContextComponent, pDef);
}

void CUISystem::DestructComponentInstance(IContextComponentInstance*& pInstance) const
{
	if (pInstance != nullptr)
	{
		delete static_cast<CBuildingBlocksInstance*>(pInstance);
		pInstance = nullptr;
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[CIGUI] DestructComponentInstance : null Instance passed");
	}
}

IPrimitiveRenderNode* CUISystem::ConstructPrimitiveRenderNode(
	const AsyncSpawnDespawnState& rAsyncSpawnDespawnState,
	const AABB_tpl<float>& localBounds,
	float fMaxViewDistance,
	ZoneID nZoneID) const
{
	return new CPrimitiveRenderNode(rAsyncSpawnDespawnState, localBounds, fMaxViewDistance, nZoneID, false);
}

void CUISystem::DestructPrimitiveRenderNode(IPrimitiveRenderNode*& pRenderNode) const
{
	if (pRenderNode != nullptr)
	{
		CPrimitiveRenderNode* pNode = static_cast<CPrimitiveRenderNode*>(pRenderNode);
		gEnv->pZoneSystem->ToggleAsyncSpawnDespawnState(RENDERNODE, pNode->m_asyncSpawnDespawnState, true, false);
		delete pNode;
		pRenderNode = nullptr;
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[CIGUI] DestructPrimitiveRenderNode null RenderNode passed");
	}
}

IBindingsNode* CUISystem::ConstructBindingsOp_BooleanFromNumber(EBindingsComparisonType::Enum comparisionType, float number) const
{
	return ::ConstructBindingsOp_BooleanFromNumber(comparisionType, number);
}

IBindingsNode* CUISystem::ConstructBindingsOp_NumberArithmatic(EBindingsArithmeticType::Enum type, float amount) const
{
	return ::ConstructBindingsOp_NumberArithmatic(type, amount);
}

IBindingsNode* CUISystem::ConstructBindingsOp_NumberFunction(EBindingsNumberFunctionType::Enum functionType) const
{
	return ::ConstructBindingsOp_NumberFunction(functionType);
}

IBindingsNode* CUISystem::ConstructBindingsOp_NumberRound(uint8 amount) const
{
	return ::ConstructBindingsOp_NumberRound(amount);
}

IBindingsNode* CUISystem::ConstructBindingsOp_StringFromBoolean(const char* pTrue, const char* pFalse) const
{
	return ::ConstructBindingsOp_StringFromBoolean(pTrue, pFalse);
}

IBindingsNode* CUISystem::ConstructBindingsOp_LocalizationFromNumber(
	uint8 numDecimalPlaces,
	uint8 numLeadingZeros,
	bool withSeparators,
	bool withTrailingZeros,
	const CLocString& prefix,
	const CLocString& postfix) const
{
	return ::ConstructBindingsOp_LocalizationFromNumber(numDecimalPlaces, numLeadingZeros, withSeparators, withTrailingZeros, prefix, postfix);
}

IBindingsNode* CUISystem::ConstructBindingsOp_LocalizationFromInteger(
	uint8 numLeadingZeros,
	bool withSeparators,
	const CLocString& prefix,
	const CLocString& postfix) const
{
	return ::ConstructBindingsOp_LocalizationFromInteger(numLeadingZeros, withSeparators, prefix, postfix);
}

void CUISystem::DestructBindingsOp(IBindingsNode*& pNode) const
{
	if (pNode != nullptr)
	{
		delete pNode;
		pNode = nullptr;
	}
}

void CUISystem::SetEnableFullScreenMouse(bool bValue)
{
	if (bValue)
	{
		++m_fullscreenMouseEnabledCount;
	}
	else
	{
		CRY_ASSERT_MESSAGE(m_fullscreenMouseEnabledCount, "[CIGUI] Full-screen mouse Enabled reference count error");
		--m_fullscreenMouseEnabledCount;
	}
}

bool CUISystem::IsFullscreenMouseEnabled() const
{
	return m_fullscreenMouseEnabledCount > 0;
}

void CUISystem::SetSystemViewInstance(IBuildingBlocksCanvasEnvironment& _rNewSystemViewInstance)
{
	CRY_ASSERT_MESSAGE(m_pSystemViewInstance == nullptr, "[CIGUI] New System View Instance being registered when one is already registered");
	CryAutoLock<CIGCriticalSection> lock(m_systemViewCriticalSection);
	m_pSystemViewInstance = &_rNewSystemViewInstance;
}

IBuildingBlocksCanvasEnvironment* CUISystem::GetSystemViewInstance() const
{
	return m_pSystemViewInstance;
}

void CUISystem::ClearSystemViewInstance()
{
	CRY_ASSERT_MESSAGE(m_pSystemViewInstance != nullptr, "[CIGUI] System View Instance being cleared when none are registered");
	CryAutoLock<CIGCriticalSection> lock(m_systemViewCriticalSection);
	m_pSystemViewInstance = nullptr;
}

void CUISystem::RequestOpenExternalTooltip(SQueuedExternalTooltip* pNewTooltip)
{
	CryAutoLock<CIGCriticalSection> lock(m_systemViewCriticalSection);
	if (m_pSystemViewInstance != nullptr)
	{
		IBuildingBlocksTooltipEnvironment* pTooltipEnv = m_pSystemViewInstance->GetTooltipEnvironment();
		if (pTooltipEnv != nullptr)
		{
			pTooltipEnv->QueueExternalTooltip(pNewTooltip);
		}
	}
	else if (pNewTooltip != nullptr)
	{
		delete pNewTooltip;
	}
}

void CUISystem::RequestCloseExternalTooltip()
{
	CryAutoLock<CIGCriticalSection> lock(m_systemViewCriticalSection);
	if (m_pSystemViewInstance != nullptr)
	{
		IBuildingBlocksTooltipEnvironment* pTooltipEnv = m_pSystemViewInstance->GetTooltipEnvironment();
		if (pTooltipEnv != nullptr)
		{
			pTooltipEnv->RequestCloseExternalTooltip();
		}
	}
}

void CUISystem::RequestOpenExternalContextMenu(
	const SBuildingBlocks_ContextMenuPolicyDef& rPolicy,
	const CBindingsURL& rNamespace,
	IEntityPtr pRemoteHost,
	Vec3_tpl<double> mouseWorldIntersect,
	TComponentPtr<IEntityComponentUIBindingsConsumer> pSourceConsumer)
{
	CryAutoLock<CIGCriticalSection> lock(m_systemViewCriticalSection);
	if (m_pSystemViewInstance != nullptr)
	{
		IBuildingBlocksContextMenuEnvironment* pContextMenuEnv = m_pSystemViewInstance->GetContextMenuEnvironment();
		if (pContextMenuEnv != nullptr)
		{
			pContextMenuEnv->QueueExternalContextMenu(new SQueuedExternalContextMenu(&rPolicy, rNamespace, pSourceConsumer, pRemoteHost, mouseWorldIntersect));
		}
	}
}

JobManager::EBatchID CUISystem::PushJobToList(SBatchJobBase& job)
{
	const JobManager::EBatchID batchId = gEnv->pJobManager->QueueBatchJob(job);
	m_jobHandler.m_batchIds.PushBack(batchId);
	return batchId;
}

void CUISystem::SyncAllJobs()
{
	CIG_PROFILE_SCOPE("CUISystem::SUIInstanceJobHandler::SyncJobsToMain", PROFILE_UI_TECH);

	JobManager::EBatchID* pFirst = m_jobHandler.m_batchIds.Data();
	const size_t count = m_jobHandler.m_batchIds.Size();
	std::vector<JobManager::EBatchID, TempAllocator<JobManager::EBatchID>> batchIds(
		std::make_move_iterator(pFirst),
		std::make_move_iterator(pFirst + count));

	gEnv->pJobManager->SyncBatchJobs(batchIds);
	m_jobHandler.m_batchIds.Reset();
}

void CUISystem::CallSystemFunction(const CryStringT<char>& operationName, const CryStringT<char>& parametersName)
{
	CRY_ASSERT_MESSAGE(m_systemFunction.m_operation.empty(), "Already queued");
	m_systemFunction.m_operation = operationName;
	m_systemFunction.m_parameters = parametersName;
}

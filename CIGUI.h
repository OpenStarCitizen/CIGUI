#pragma once

#include <CryCore/CryString.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/Math/Cry_Vector3.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryEntitySystem/IEntity.h>
#include <CryThreading/CigCriticalSection.h>
#include <CryThreading/CigThreadSafeContainer.h>
#include <CryThreading/IJobManager.h>
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <vector>

class CAssetManager;
class CBuildingBlocks_CanvasDecalManager;
class CFontMetricsProvider;
class CInputFocusManager;
class CBindingsURL;
struct IAssetManager;
struct IBaseContextComponent;
struct IBindingsNode;
struct IBuildingBlocksCanvasEnvironment;
struct ICanvasDecalManager;
struct IContextComponentInstance;
struct IFontMetricsProvider;
struct IInputFocusManager;
struct IPrimitiveRenderNode;
struct ISystem;
struct SBatchJobBase;
struct SBuildingBlocks_ContextMenuPolicyDef;
struct SCtxGraph_ComponentDef;
struct SQueuedExternalTooltip;
struct SSystemInitParams;
class AsyncSpawnDespawnState;

class CUISystem final : public ICIGUI
{
public:
	struct SSystemFunction
	{
		CryStringT<char> m_operation;
		CryStringT<char> m_parameters;
	};

	struct SUIInstanceJobHandler
	{
		CIGThreadSafeObjectContainer<JobManager::EBatchID> m_batchIds;
	};

	CUISystem();
	virtual ~CUISystem() override;

	virtual void Update() override;
	virtual ICanvasDecalManager& GetCanvasDecalManager() const override;
	virtual IInputFocusManager& GetInputFocusManager() const override;
	virtual IFontMetricsProvider& GetFontMetricsProvider() const override;
	virtual IAssetManager* GetAssetManager() const override;

	virtual IContextComponentInstance* ConstructComponentInstance(const IBaseContextComponent& rBaseContextComponent, const SCtxGraph_ComponentDef* pDef) const override;
	virtual void DestructComponentInstance(IContextComponentInstance*& pInstance) const override;

	virtual IPrimitiveRenderNode* ConstructPrimitiveRenderNode(const AsyncSpawnDespawnState& rAsyncSpawnDespawnState, const AABB_tpl<float>& localBounds, float fMaxViewDistance, ZoneID nZoneID) const override;
	virtual void DestructPrimitiveRenderNode(IPrimitiveRenderNode*& pRenderNode) const override;

	virtual IBindingsNode* ConstructBindingsOp_BooleanFromNumber(EBindingsComparisonType::Enum comparisionType, float number) const override;
	virtual IBindingsNode* ConstructBindingsOp_NumberArithmatic(EBindingsArithmeticType::Enum type, float amount) const override;
	virtual IBindingsNode* ConstructBindingsOp_NumberFunction(EBindingsNumberFunctionType::Enum functionType) const override;
	virtual IBindingsNode* ConstructBindingsOp_NumberRound(uint8 amount) const override;
	virtual IBindingsNode* ConstructBindingsOp_StringFromBoolean(const char* pTrue, const char* pFalse) const override;
	virtual IBindingsNode* ConstructBindingsOp_LocalizationFromNumber(uint8 numDecimalPlaces, uint8 numLeadingZeros, bool withSeparators, bool withTrailingZeros, const CLocString& prefix, const CLocString& postfix) const override;
	virtual IBindingsNode* ConstructBindingsOp_LocalizationFromInteger(uint8 numLeadingZeros, bool withSeparators, const CLocString& prefix, const CLocString& postfix) const override;
	virtual void DestructBindingsOp(IBindingsNode*& pNode) const override;

	virtual void SetEnableFullScreenMouse(bool bValue) override;
	virtual bool IsFullscreenMouseEnabled() const override;

	virtual void SetSystemViewInstance(IBuildingBlocksCanvasEnvironment& _rNewSystemViewInstance) override;
	virtual IBuildingBlocksCanvasEnvironment* GetSystemViewInstance() const override;
	virtual void ClearSystemViewInstance() override;

	virtual void RequestOpenExternalTooltip(SQueuedExternalTooltip* pNewTooltip) override;
	virtual void RequestCloseExternalTooltip() override;
	virtual void RequestOpenExternalContextMenu(
		const SBuildingBlocks_ContextMenuPolicyDef& rPolicy,
		const CBindingsURL& rNamespace,
		IEntityPtr pRemoteHost,
		Vec3_tpl<double> mouseWorldIntersect,
		TComponentPtr<IEntityComponentUIBindingsConsumer> pSourceConsumer) override;

	virtual JobManager::EBatchID PushJobToList(SBatchJobBase& job) override;
	virtual void SyncAllJobs() override;

	virtual void CallSystemFunction(const CryStringT<char>& operationName, const CryStringT<char>& parametersName) override;

private:
	CIGCriticalSection m_systemViewCriticalSection;
	IBuildingBlocksCanvasEnvironment* m_pSystemViewInstance;
	CBuildingBlocks_CanvasDecalManager* m_pCanvasDecalManager;
	CInputFocusManager* m_pInputFocusManager;
	CFontMetricsProvider* m_pFontMetricsProvider;
	CAssetManager* m_pAssetManager;
	int m_fullscreenMouseEnabledCount;
	SSystemFunction m_systemFunction;
	SUIInstanceJobHandler m_jobHandler;
};

extern "C" DLL_EXPORT ICIGUI* InitializeModule_CIGUI(ISystem* pSystem, const SSystemInitParams& initParams);

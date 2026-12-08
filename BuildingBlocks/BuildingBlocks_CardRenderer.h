#pragma once

#include "BuildingBlocks/BuildingBlocks_BasePrimitiveRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_RenderToTextureOwnerBase.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryCore/Math/Cry_Camera.h>
#include <CryCore/Math/Cry_Vector2.h>
#include <CryCore/SmartPtr.h>
#include <CryRenderer/IRenderToTexture.h>
#include <memory>
#include <vector>

class CBuildingBlocks_CardSceneNode;
class CPickableObjectRenderPrimitive;
struct IDebugGUI;
struct IEntityComponentUIPrimitiveRenderNode;
struct IMaterial;
struct IPickableObject;
struct IRenderNode;
struct IRenderToTextureObject;
struct SPrimitiveSegmentedQuad;

class CBuildingBlocks_CardRTTOwner : public CBuildingBlocks_RenderToTextureOwnerBase
{
public:
	CBuildingBlocks_CardRTTOwner() = default;
	virtual ~CBuildingBlocks_CardRTTOwner() override = default;

	virtual void AddRenderNode(
		IRenderNode& rRenderNode,
		const _smart_ptr<IMaterial>& overrideMaterial,
		bool isLight) override;
	virtual void RemoveRenderNode(IRenderNode& rRenderNode, bool isLight) override;
	virtual void UpdateMaterial(
		IRenderNode& rRenderNode,
		const _smart_ptr<IMaterial>& overrideMaterial) override;
	virtual const CCamera* GetRenderCamera() const override
	{
		return &m_rttCamera;
	}
	virtual float GetRenderAspectRatio() const override;
	virtual IPickableObject* QueryOrCreatePickableObject() override
	{
		return nullptr;
	}
	virtual const IRenderToTextureObject* GetRenderToTextureObject() const override
	{
		return m_pRTTObject;
	}

	void SetCamera(bool enable, float fov);

	IRenderToTextureObject* m_pRTTObject = nullptr;
	CCamera m_rttCamera;
};

class CBuildingBlocks_CardRenderer : public CBuildingBlocks_BasePrimitiveRenderer
{
public:
	enum class EHiddenReason : uint8
	{
		eHR_Hidden = 0
	};

	CBuildingBlocks_CardRenderer(
		CBuildingBlocks_CardSceneNode& rCardNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService);
	virtual ~CBuildingBlocks_CardRenderer() override;

	static uint32 GetTypeStatic()
	{
		return 1297105987u;
	}

	virtual uint32 GetType() const override
	{
		return 1297105987u;
	}

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return static_cast<EBuildingBlocks_RendererType::Enum>(4);
	}

	virtual const char* DebugGUI_GetName() const override
	{
		return "CardRenderer";
	}

	virtual void PrepareUpdate() override;
	virtual void Update() override;
	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) override;

	void OnNodeRegistered();
	void OnNodeUnregistered();
	void SyncGhostPrimCount();
	void RenderDebugHelpers(IDebugGUI& rDebugGUI);

	CBuildingBlocks_CardRTTOwner* GetRTTOwner() const
	{
		return m_pRTTOwner.get();
	}

	Vec2i GetLastRequestedResolution() const;

	uint32 GetSlot() const
	{
		return m_slot;
	}

protected:
	virtual void OnActivate() override;
	virtual void OnDeactivate() override;
	virtual void OnUpdate() override;
	virtual void OnRefreshUVs() override;

private:
	void RemovePrimsFromService();

	CBuildingBlocks_CardSceneNode* m_rCardNode = nullptr;
	std::vector<SPrimitiveSegmentedQuad*> m_ghostPrims;
	std::unique_ptr<CBuildingBlocks_CardRTTOwner> m_pRTTOwner;
	CPickableObjectRenderPrimitive* m_pPickableObject = nullptr;
	SPrimitiveSegmentedQuad* m_pPrim = nullptr;
	bool m_addedToService = false;
};

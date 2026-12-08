#pragma once

#include <ICIGUI/IPrimitiveRenderNode.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryMath/Cry_Geo.h>
#include <CryMultithreading/CigCriticalSection.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/RenderElements/CRenderToTextureLinks.h>
#include <CryRenderer/SVisualState.h>
#include <CryCore/SmartPtr.h>
#include <memory>
#include <vector>

class CCamera;
class CShaderOptionalParams;
struct CShaderOptionalParamsDeleter;
struct IGPUMaterialPermutationCache;
struct IMaterial;
struct IRenderPrimitive;
struct SPrimitiveDrawEnvironment;

struct SScreenSpaceResolutionHelper
{
	bool Calculate(size_t startVertex, Vec2_tpl<float>& rMaxResolution) const;

	const std::vector<SVF_P3F_C4B_T2F, TempAllocator<SVF_P3F_C4B_T2F>>* m_rVertices;
	const CCamera* m_rCamera;
	const Matrix34_tpl<double> m_matWorld;
	const Matrix44_tpl<double> m_matCamWorld;
	const Vec2_tpl<float> m_renderSize;
};

class CPrimitiveRenderNode : public IPrimitiveRenderNode
{
public:
	CPrimitiveRenderNode(
		AsyncSpawnDespawnState asyncSpawnDespawnState,
		const AABB_tpl<float>& minimumBounds,
		float fMaxViewDistance,
		ZoneID zoneId,
		uint8 renderLayer);
	virtual ~CPrimitiveRenderNode() override;

	virtual const CRenderToTextureLinks* GetRenderToTextureLinks() const override { return m_pRTTLinks.get(); }
	virtual CRenderToTextureLinks* GetRenderToTextureLinks() override { return m_pRTTLinks.get(); }
	virtual CRenderToTextureLinks* GetOrCreateRenderToTextureLinks() override { return m_pRTTLinks.getOrCreate(); }
	virtual void SetMatrix(const Matrix34_tpl<double>& mat, ZoneSystem::ESpace space) override {}
	virtual const char* GetName() const override { return "Primitive"; }
	virtual const char* GetEntityClassName() const override { return "Primitive"; }
	virtual AABB_tpl<float> GetLocalBounds() const override;
	virtual Vec3_tpl<double> GetPos(const ECUSAccessType accessType = eECUSA_Default) const override;
	virtual AABB_tpl<double> GetBBox(uint32 nMainFrameID) const override;
	virtual AABB_tpl<double> GetBBox() const override;
	virtual void Render_Gen12(const SRenderingParams_IRenderNode& rRenderNodeRenderingParams, const SRenderingPassInfo& passInfo) const override;
	virtual void GetContentPathsForResourceType(ERenderNodeStreamableResourceType type, std::vector<CryStringT<char>>& paths) const override;
	virtual IPhysicalEntityPtr GetPhysics() const override { return nullptr; }
	virtual void SetPhysics(IPhysicalEntityPtr pPhys) override {}
	virtual void SetMaterial(const _smart_ptr<IMaterial>& pMat) override;
	virtual _smart_ptr<IMaterial> GetMaterial() const override { return m_pMaterial; }
	virtual _smart_ptr<IMaterial> GetMaterialOverride() const override { return m_pMaterial; }
	virtual float GetMaxViewDist() const override;
	virtual EERType GetRenderNodeType() const override { return eERType_UIPrimitive; }
	virtual void UnregisterRenderNodeFromExternalSystems() override;
	virtual void MoveToZone(IZone* pZone, const QuatT_tpl<double>& tm, bool bForce, std::vector<SZoneSystemEnterLeaveEvent, TempAllocator<SZoneSystemEnterLeaveEvent>>* pEvents) override;

	virtual QuatTS_tpl<double> GetWorldTM() const override;
	virtual void SetWorldTM(const QuatTS_tpl<double>& qtsWorldTM) override;
	virtual void SetZoneTM(const QuatTS_tpl<double>& qtsZoneTM) override;
	virtual void SetSortDistance(float distanceOverride) override;
	virtual void SetFixedScaleLimits(float fixedScaleMin, float fixedScaleMax) override;
	virtual void AddPrimitive(const IRenderPrimitive* pPrim) override;
	virtual void RemovePrimitive(const IRenderPrimitive* pPrim) override;
	virtual const IRenderPrimitive* GetPrimitive(size_t index) const override;
	virtual void SetRenderRadius(double renderRadius) override;
	virtual void PopulateDrawEnvironment(SPrimitiveDrawEnvironment& rEnv, const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform) const override;
	virtual size_t GetPrimCount() const override { return m_primitives.size(); }
	virtual void ForEachPrimitive(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform, const CigFunction<void(const IRenderPrimitive&, const Vec3_tpl<float>&, float, const Vec3_tpl<double>&)>& cb) override;
	virtual bool& DebugGUI_GetShouldRender() override;
	virtual SVisualState& GetVisualState() override;
	virtual void SetOptionalShaderParam(ERenderObjectParams param, const Vec4_tpl<float>& data) override;
	virtual Vec4_tpl<float> GetOptionalShaderParam(ERenderObjectParams param) const override;

	bool UpdateBounds(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform);
	void UpdatePrimOffset(const QuatTS_tpl<double>& qtZone);
	void DepthSortPrimitives(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform);
	void SetFacingOrientation(const QuatTS_tpl<float>& q);
	void ClearFacingOrientation();
	float GetSortDistance() const { return m_fSortDistanceOverride; }
	uint8 GetRenderLayer() const { return m_renderLayer; }

private:
	void RenderDebug(const Matrix34_tpl<double>& rMatrix, const SRenderingPassInfo& passInfo, float distance, float depth) const;

	std::unique_ptr<QuatTS_tpl<float>> m_pForwardOrientation;
	std::vector<const IRenderPrimitive*> m_primitives;
	CRenderToTextureLinksPtr m_pRTTLinks;
	AABB_tpl<float> m_localBounds;
	AABB_tpl<float> m_minimumBounds;
	SVisualState m_visualState;
	_smart_ptr<IMaterial> m_pMaterial;
	_smart_ptr<IGPUMaterialPermutationCache> m_pGPUMaterialPermutationCache;
	mutable CIGCriticalSection m_RenderLock;
	Vec3_tpl<float> m_posOffset;
	float m_fRenderRadius;
	float m_fViewDistance;
	float m_fSortDistanceOverride;
	float m_fFixedScaleMin;
	float m_fFixedScaleMax;
	bool m_DebugGUIShouldRender;
	const uint8 m_renderLayer;
	std::unique_ptr<CShaderOptionalParams, CShaderOptionalParamsDeleter> m_pShaderOptionalParams;
};

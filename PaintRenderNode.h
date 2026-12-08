#pragma once

#include "Interfaces/IPaintRenderNode.h"
#include <CryCore/Containers/CigFunction.h>
#include <CryCore/smartptr.h>
#include <CryMath/Cry_Geo.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/RenderElements/CRenderToTextureLinks.h>
#include <CryRenderer/SVisualState.h>
#include <CryRenderer/VertexFormats.h>
#include <CryThreading/CigCriticalSection.h>
#include <memory>
#include <vector>

class CCamera;
class CShaderOptionalParams;
struct CShaderOptionalParamsDeleter;
struct IGPUMaterialPermutationCache;
struct IMaterial;
struct IPaintRenderObject;
struct SPrimitiveDrawEnvironment;
struct SSlugTextureData;

class CPaintRenderNode : public IPaintRenderNode
{
public:
	CPaintRenderNode(
		AsyncSpawnDespawnState asyncSpawnDespawnState,
		const AABB_tpl<float>& localBounds,
		float fMaxViewDistance,
		ZoneID zoneId,
		uint8 renderLayer);
	~CPaintRenderNode() override = default;

	const CRenderToTextureLinks* GetRenderToTextureLinks() const override;
	CRenderToTextureLinks* GetRenderToTextureLinks() override;
	CRenderToTextureLinks* GetOrCreateRenderToTextureLinks() override;
	const char* GetName() const override { return "CPaintRenderNode"; }
	const char* GetEntityClassName() const override { return "CPaintRenderNode"; }
	AABB_tpl<float> GetLocalBounds() const override;
	Vec3_tpl<double> GetPos(const ECUSAccessType eECUSAccessType = eECUSA_Default) const override;
	AABB_tpl<double> GetBBox(uint32 nMainFrameID) const override;
	AABB_tpl<double> GetBBox() const override;
	void Render_Gen12(const SRenderingParams_IRenderNode& rRenderNodeRenderingParams, const SRenderingPassInfo& passInfo) const override;
	void SetPhysics(IPhysicalEntityPtr) override {}
	void SetMaterial(const _smart_ptr<IMaterial>& pMat) override;
	_smart_ptr<IMaterial> GetMaterial() const override;
	_smart_ptr<IMaterial> GetMaterialOverride() const override;
	float GetMaxViewDist() const override;
	EERType GetRenderNodeType() const override { return eERType_UIPaint; }
	void UnregisterRenderNodeFromExternalSystems() override;
	void MoveToZone(IZone* pTargetZone, const QuatT_tpl<double>& rCurrentToNewZoneTransform, bool bMoveAttachedObjects, std::vector<SZoneSystemEnterLeaveEvent, TempAllocator<SZoneSystemEnterLeaveEvent>>* pExternalQueuedZoneEvents) override;

	QuatTS_tpl<double> GetWorldTM() const override;
	void SetWorldTM(const QuatTS_tpl<double>& qtsWorldTM) override;
	void SetZoneTM(const QuatTS_tpl<double>& qtsZoneTM) override;
	void SetSortDistance(float distanceOverride) override;
	float GetSortDistanceOverride() const override;
	void SetFixedScaleLimits(float min, float max) override;
	void EnableDepthTest(bool isEnabled) override;
	void CalculateDepthDistance(const QuatTS_tpl<double>& rWorldTransform, const CCamera& rCamera, float& rOUT_distance, float& rOUT_depth) const override;
	bool AddPaintObject(const IPaintRenderObject* paintPtr) override;
	bool RemovePaintObject(const IPaintRenderObject* paintPtr) override;
	void SetRenderRadius(double renderRadius) override;
	void SetTextureData(const SSlugTextureData* pTextureData) override;
	const char* GetTextureName() const override;
	void PopulateDrawEnvironment(SPrimitiveDrawEnvironment& rEnv, const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform) const override;
	size_t GetObjectCount() const override;
	void ForEachPaintObject(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform, const CigFunction<void(const IPaintRenderObject&, const Vec3_tpl<float>&, float, const Vec3_tpl<double>&)>& cb) override;
	void DebugGUI_SetShouldRender(bool shouldRender) override;

	bool UpdateBounds(const CCamera& rCamera, const QuatTS_tpl<double>& rWorldTransform);

private:
	void RenderDebug(const Matrix34_tpl<double>& mMatrixWS, const SRenderingPassInfo& passInfo, float distance, float depth) const;
	void SubmitPolygons_Gen12(
		const SRenderingParams_IRenderNode& rRenderNodeRenderingParams,
		std::vector<SVF_SLUG, TempAllocator<SVF_SLUG>>& vertices,
		std::vector<Vec4f16, TempAllocator<Vec4f16>>& aaCoords,
		std::vector<uint16, TempAllocator<uint16>>& indicies,
		const SRenderingPassInfo& passInfo,
		const CCamera& camera,
		const Matrix34_tpl<double>& rMatrixWS,
		const Matrix34_tpl<float>& rMatrixLocal,
		float sortValue,
		bool hasRTTObject,
		const Vec2_tpl<float>& vMinResolution,
		const Vec2_tpl<float>& vMaxResolution) const;

	std::unique_ptr<QuatTS_tpl<float>> m_pForwardOrientation;
	std::vector<const IPaintRenderObject*> m_paintObjects;
	CRenderToTextureLinksPtr m_pRTTLinks;
	AABB_tpl<float> m_localBounds;
	AABB_tpl<float> m_minimumBounds;
	SVisualState m_visualState;
	_smart_ptr<IMaterial> m_pMaterial;
	const SSlugTextureData* m_pTextureData;
	_smart_ptr<IGPUMaterialPermutationCache> m_pGPUMaterialPermutationCache;
	mutable CIGCriticalSection m_RenderLock;
	Vec3_tpl<float> m_posOffset;
	float m_fRenderRadius;
	float m_fViewDistance;
	float m_fSortDistanceOverride;
	float m_fFixedScaleMin;
	float m_fFixedScaleMax;
	bool m_isDepthTested;
	bool m_DebugGUIShouldRender;
	const uint8 m_renderLayer;
	std::unique_ptr<CShaderOptionalParams, CShaderOptionalParamsDeleter> m_pShaderOptionalParams;
	uint32 m_uniqueObjectCount;
	mutable CIGCriticalSection m_lock;
};

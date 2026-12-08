#pragma once

#include <Cry3DEngine/IRenderNode.h>
#include <CryCore/Containers/CigFunction.h>
#include <CryMath/Cry_Geo.h>

class CCamera;
struct IPaintRenderObject;
struct SPrimitiveDrawEnvironment;
struct SSlugTextureData;

struct IPaintRenderNode : public IRenderNode
{
	virtual ~IPaintRenderNode() override = default;
	virtual QuatTS_tpl<double> GetWorldTM() const = 0;
	virtual void SetWorldTM(const QuatTS_tpl<double>& worldTM) = 0;
	virtual void SetZoneTM(const QuatTS_tpl<double>& zoneTM) = 0;
	virtual void SetSortDistance(float distance) = 0;
	virtual float GetSortDistanceOverride() const = 0;
	virtual void SetFixedScaleLimits(float minScale, float maxScale) = 0;
	virtual void EnableDepthTest(bool enable) = 0;
	virtual void CalculateDepthDistance(const QuatTS_tpl<double>& tm, const CCamera* pCamera, float* pOutMinDist, float* pOutMaxDist) const = 0;
	virtual bool AddPaintObject(const IPaintRenderObject* pObject) = 0;
	virtual bool RemovePaintObject(const IPaintRenderObject* pObject) = 0;
	virtual void SetRenderRadius(double radius) = 0;
	virtual void SetTextureData(const SSlugTextureData* pTextureData) = 0;
	virtual const char* GetTextureName() const = 0;
	virtual void PopulateDrawEnvironment(SPrimitiveDrawEnvironment* pDrawEnv, const CCamera* pCamera, const QuatTS_tpl<double>* pWorldTM) const = 0;
	virtual size_t GetObjectCount() const = 0;
	virtual void ForEachPaintObject(const CCamera* pCamera, const QuatTS_tpl<double>* pWorldTM, const CigFunction<void(const IPaintRenderObject&, const Vec3_tpl<float>&, float, const Vec3_tpl<double>&)>& callback) const = 0;
	virtual void DebugGUI_SetShouldRender(bool shouldRender) = 0;
};

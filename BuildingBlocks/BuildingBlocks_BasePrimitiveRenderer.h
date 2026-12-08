#pragma once

#include "BuildingBlocks/BuildingBlocks_BaseRenderer.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/BaseTypes.h>
#include <CryMath/Cry_Geo.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>

class CBuildingBlocks_SceneNode;
struct IDebugGUI;
struct IEntityComponentUIPrimitiveRenderNode;
struct SPrimitiveSegmentedBox;
struct SPrimitiveSegmentedQuad;

class CBuildingBlocks_BasePrimitiveRenderer : public CBuildingBlocks_BaseRenderer
{
public:
	CBuildingBlocks_BasePrimitiveRenderer(
		CBuildingBlocks_SceneNode& rSceneNode,
		IEntityComponentUIPrimitiveRenderNode& rPrimitiveService,
		bool useUniqueSlot)
		: CBuildingBlocks_BaseRenderer(rSceneNode)
		, m_rSceneNode(&rSceneNode)
		, m_rPrimitiveService(&rPrimitiveService)
		, m_pClippingParent(nullptr)
		, m_slot(0u)
		, m_useUniqueSlot(useUniqueSlot)
	{
	}

	virtual ~CBuildingBlocks_BasePrimitiveRenderer() override = default;

	virtual void Register() override;
	virtual void Update() override;

	virtual const char* DebugGUI_GetName() const override
	{
		return "Primitive";
	}

	virtual void DebugGUI_OnDraw(IDebugGUI& rDebugGUI) override;

	virtual EBuildingBlocks_RendererType::Enum GetBaseRendererType() const override
	{
		return EBuildingBlocks_RendererType::Primitive;
	}

	virtual uint32 GetType() const override
	{
		return 1297105218u;
	}

	virtual void OnUpdate() {}
	virtual void OnRefreshUVs() {}

protected:
	bool IsPrimVisible() const;
	SPrimitiveColorN<1> MakeColorF1() const;

	void MakeColorF1(SPrimitiveColorN<1>& rOutColor) const
	{
		rOutColor = MakeColorF1();
	}

	SPrimitiveColorN<4> MakeColorF4() const;
	void UpdateBox(SPrimitiveSegmentedBox& rPrim);
	void UpdateQuad(SPrimitiveSegmentedQuad& rPrim);
	void ClipQuadPrimitive(
		const CBuildingBlocks_SceneNode& clippingParent,
		Vec3_tpl<float>& rINOUT_translation,
		const Vec3_tpl<float>& scale,
		SPrimitiveSegmentedQuad& rOUT_Prim,
		Vec3_tpl<float>& rOUT_size);

	Vec3_tpl<float> ClipQuadPrimitive(
		const CBuildingBlocks_SceneNode& clippingParent,
		const Vec3_tpl<float>& translation,
		const Vec3_tpl<float>& scale,
		SPrimitiveSegmentedQuad& rOUT_Prim,
		Vec3_tpl<float>& rOUT_size)
	{
		Vec3_tpl<float> adjustedTranslation = translation;
		ClipQuadPrimitive(clippingParent, adjustedTranslation, scale, rOUT_Prim, rOUT_size);
		return adjustedTranslation;
	}

	void SetupSimpleQuadTransform(
		SPrimitiveSegmentedQuad& rPrim,
		const Matrix34_tpl<float>& rMat,
		const Vec3_tpl<float>& rSize,
		float zPosOffset,
		float sizeScalar);
	void SetupCurvedQuadTransform(
		SPrimitiveSegmentedQuad& rPrim,
		const Matrix34_tpl<float>& rMat,
		const Vec3_tpl<float>& rSize,
		EBuildingBlocks_CurvatureAxis::Enum curvatureAxis,
		size_t vertexPairs,
		float conicSlantFactor,
		float radiusPosOffset,
		float sizeScalar);
	void SetupCurvedBoxTransform(
		SPrimitiveSegmentedBox& rPrim,
		const Matrix34_tpl<float>& rMat,
		const Vec3_tpl<float>& rSize,
		EBuildingBlocks_CurvatureAxis::Enum curvatureAxis,
		size_t vertexQuartets,
		float conicSlantFactor);
	const char* GetMaterialPath() const;
	void UpdatePrimitiveEffect();

	const CBuildingBlocks_SceneNode* m_rSceneNode;
	IEntityComponentUIPrimitiveRenderNode* m_rPrimitiveService;
	const CBuildingBlocks_SceneNode* m_pClippingParent;
	uint32 m_slot;
	bool m_useUniqueSlot;
};

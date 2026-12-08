#include "StdAfx.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include "CIGUICVars.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>
#include <ICIGUI/IPrimitiveRenderNode.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <Cry3DEngine/IRenderToTextureObject.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryMath/Cry_Math.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/VertexFormats.h>
#include <CrySystem/ISystem.h>

CPickableObjectRenderPrimitive::CPickableObjectRenderPrimitive(const SPickableCreate_RenderPrimitive& rCreateParams)
	: CPickableObjectBase3D(rCreateParams.m_solidType, rCreateParams.m_collisionType, false)
	, m_rPrim(rCreateParams.m_rPrim)
	, m_rRenderNode(rCreateParams.m_rRenderNode)
{
	m_debugInfo.m_debugColor = ColorB(static_cast<uint32>(-48385));
	m_debugInfo.m_hitTick = 0;
	m_debugInfo.m_hitPos = Vec2(0.0f, 0.0f);
	m_tag = rCreateParams.m_tag;
	static ColorGeneratorF s_debugColorGenerator(ColorF::FromHSV(0.0f, 0.9f, 0.99f));
	const ColorF generatedColor = s_debugColorGenerator.GenerateColor();
	m_debugInfo.m_debugColor.r = static_cast<uint8>(generatedColor.r * 255.0f);
	m_debugInfo.m_debugColor.g = static_cast<uint8>(generatedColor.g * 255.0f);
	m_debugInfo.m_debugColor.b = static_cast<uint8>(generatedColor.b * 255.0f);
	m_debugInfo.m_debugColor.a = static_cast<uint8>(generatedColor.a * 255.0f);
}

bool CPickableObjectRenderPrimitive::IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const
{
	const Vec3d dir = wsEnd - wsStart;
	SPrimitiveDrawEnvironment env;
	const QuatTSd tm = m_rRenderNode->GetWorldTM();
	m_rRenderNode->PopulateDrawEnvironment(env, gEnv->pSystem->GetViewCamera(), tm);
	const float hitBoxScale = IsHeld() ? g_pCIGUICVars->ui_buildingBlocks.heldHitBoxScale : 1.0f;
	DebugGuiUser::SPrimitive_Info primInfo;
	m_rPrim->DebugGUI_FetchInfo(primInfo);
	if (g_pCIGUICVars->ui_buildingBlocks.displayIntersectionPrimtives > 0)
	{
		std::vector<SVF_P3F_C4B_T2F, TempAllocator<SVF_P3F_C4B_T2F>> verts;
		std::vector<uint16, TempAllocator<uint16>> inds;
		std::vector<Vec4f16, TempAllocator<Vec4f16>> aaUnusued;
		m_rPrim->AddTriangles(env, verts, inds, aaUnusued);
		const QuatTSd worldTM = m_rRenderNode->GetWorldTM();
		const ColorB debugColor = m_pickedObjects.empty() ? m_debugInfo.m_debugColor : ColorB(static_cast<uint32>(-1));
		IRenderAuxGeom* pAuxGeom = gEnv->pRenderer->GetIRenderAuxGeom();
		for (size_t i = 0; i < inds.size(); i += 3)
		{
			const Vec3d v1 = worldTM * Vec3d(verts[inds[i]].xyz);
			const Vec3d v2 = worldTM * Vec3d(verts[inds[i + 1]].xyz);
			const Vec3d v3 = worldTM * Vec3d(verts[inds[i + 2]].xyz);
			if (g_pCIGUICVars->ui_buildingBlocks.displayIntersectionPrimtives != 2)
			{
				pAuxGeom->DrawTriangle(v1, debugColor, v2, debugColor, v3, debugColor);
			}
			const int displayMode = g_pCIGUICVars->ui_buildingBlocks.displayIntersectionPrimtives;
			if (displayMode > 1)
			{
				const ColorB lineColor = (displayMode <= 3) ? debugColor : ColorB(static_cast<uint32>(-16777216));
				pAuxGeom->DrawLine(v1, lineColor, v2, lineColor, 1.0f);
				pAuxGeom->DrawLine(v2, lineColor, v3, lineColor, 1.0f);
				pAuxGeom->DrawLine(v3, lineColor, v1, lineColor, 1.0f);
			}
		}
	}
	const Vec3d dirNorm = dir.GetNormalizedSafe();
	return m_rPrim->IntersectRay(env, wsStart, dirNorm, outResult, outLineResult.m_UV, hitBoxScale);
}

bool CPickableObjectRenderPrimitive::TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult)
{
	IPickableObject::SIntersectsLineResult outHitUV;
	outHitUV.m_UV = Vec2(NAN, NAN);
	outHitUV.m_calculatedLine.start = Vec3d(NAN, NAN, NAN);
	outHitUV.m_calculatedLine.end = Vec3d(NAN, NAN, NAN);
	if (!IntersectsLine(osStart, osEnd, outResult, outHitUV))
	{
		ClearPickedObject();
		return false;
	}
	m_pickableScratchStorage.clear();
	bool hit = false;
	if (IsHeld())
	{
		const float scale = g_pCIGUICVars->ui_buildingBlocks.heldHitBoxScale;
		const float offset = (scale - 1.0f) * 0.5f;
		const Vec2 uvStart = m_rPrim->GetUVStart();
		const Vec2 uvSize = m_rPrim->GetUVSize();
		const float transformedX = (((outHitUV.m_UV.x - uvStart.x) / uvSize.x) * scale - offset) * uvSize.x + uvStart.x;
		const float transformedY = (((outHitUV.m_UV.y - uvStart.y) / uvSize.y) * scale - offset) * uvSize.y + uvStart.y;
		Vec2 transformedUVClamped;
		transformedUVClamped.x = clamp_tpl(transformedX, uvStart.x, uvStart.x + uvSize.x);
		transformedUVClamped.y = clamp_tpl(transformedY, uvStart.y, uvStart.y + uvSize.y);
		m_debugInfo.m_hitTick = gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
		m_debugInfo.m_hitPos = transformedUVClamped;
		hit = TracePointChildren(transformedUVClamped, m_pickableScratchStorage, true);
	}
	else
	{
		m_debugInfo.m_hitTick = gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
		m_debugInfo.m_hitPos = outHitUV.m_UV;
		hit = TracePointChildren(outHitUV.m_UV, m_pickableScratchStorage, true);
	}
	return hit && m_collisionType != EPickableCollision::Transparent;
}

Vec3d CPickableObjectRenderPrimitive::GetPosition() const
{
	SPrimitiveDrawEnvironment env;
	const QuatTSd tm = m_rRenderNode->GetWorldTM();
	m_rRenderNode->PopulateDrawEnvironment(env, gEnv->pSystem->GetViewCamera(), tm);
	const AABB bbox = m_rPrim->GetBBox(env);
	return Vec3d((bbox.min + bbox.max) * 0.5f);
}

void CPickableObjectRenderPrimitive::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	const bool isOver = m_debugInfo.m_hitTick == gEnv->pCIGUI->GetInputFocusManager()->DebugGUI_GetMoveTick();
	rResult.m_isOver = isOver;
	if (isOver)
	{
		rResult.m_name.Format("UV=(%.3f:%.3f)", m_debugInfo.m_hitPos.x, m_debugInfo.m_hitPos.y);
	}
	DebugGuiUser::SPrimitive_Info primResult;
	m_rPrim->DebugGUI_FetchInfo(primResult);
	rResult.m_type.Format("Prim:%s [%s] [%s]", m_rPrim->GetName().c_str(), primResult.m_type.c_str(), primResult.m_description.c_str());
	rResult.m_is3D = true;
	rResult.m_hasChildren2D = !m_childPickable.empty();
}

Vec2i CPickableObjectRenderPrimitive::GetLastRequestedResolution() const
{
	if (CRenderToTextureLinks* pRTTLinks = const_cast<IPrimitiveRenderNode*>(m_rRenderNode)->GetRenderToTextureLinks())
	{
		if (IRenderToTextureObject* pRTTObject = pRTTLinks->GetRTTObject(eDefault))
		{
			Vec2i res;
			pRTTObject->MT_GetLastRequestedResolution(res);
			return res;
		}
	}
	return Vec2i(0, 0);
}

void CPickableObjectRenderPrimitive::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	std::vector<SNavigableElement> tempElements;
	CPickableObjectBase::GetNavigableElements(tempElements);
	rOUT_elements.reserve(rOUT_elements.size() + tempElements.size());
	SPrimitiveDrawEnvironment env;
	const QuatTSd tm = m_rRenderNode->GetWorldTM();
	m_rRenderNode->PopulateDrawEnvironment(env, gEnv->pSystem->GetViewCamera(), tm);
	Vec3 pos(0.0f, 0.0f, 0.0f);
	for (const SNavigableElement& element : tempElements)
	{
		const Vec2 uv(static_cast<float>(element.m_position.x), static_cast<float>(element.m_position.y));
		m_rPrim->GetUVToWorld(env, uv, pos);
		rOUT_elements.emplace_back(pos, element.m_node);
	}
}

Vec3d CPickableObjectRenderPrimitive::OnTransformObjectPosition(Vec3d objectPosition) const
{
	SPrimitiveDrawEnvironment env;
	const QuatTSd tm = m_rRenderNode->GetWorldTM();
	m_rRenderNode->PopulateDrawEnvironment(env, gEnv->pSystem->GetViewCamera(), tm);
	Vec3 pos(0.0f, 0.0f, 0.0f);
	const Vec2 uv(static_cast<float>(objectPosition.x), static_cast<float>(objectPosition.y));
	m_rPrim->GetUVToWorld(env, uv, pos);
	return Vec3d(static_cast<double>(pos.x), static_cast<double>(pos.y), static_cast<double>(pos.z));
}

#include "StdAfx.h"
#include "PickableObjects/PickableObjectStaticGeometry.h"

#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IInputFocusManager.h>

#include <algorithm>
#include <cmath>

namespace
{
bool ValidateTriangleCount(int triangleCount, const char* pStatObjName, int triCountWarning, int triCountError)
{
	if (triangleCount < 1024)
	{
		if (triangleCount >= 256)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] PickableObject: Consider simplifying '%s' because a triangle count of:%d is going to be slow, please keep it under 256", pStatObjName, triangleCount);
		}
		return true;
	}

	CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] PickableObject: '%s' has too many triangles for interactions (%d), please simplify the geometry for interactions", pStatObjName, triangleCount);
	return false;
}

EFindRenderToTextureGeometryState FindRenderToTextureGeometry(IEntityPtr entityPtr, int triCountWarning, int triCountError, int& rObjectIndex, unsigned int& rTriCount)
{
	if (!entityPtr)
	{
		return static_cast<EFindRenderToTextureGeometryState>(0);
	}

	bool bHasAnyMissing = true;
	TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
	if (!pRenderProxy)
	{
		return EFindRenderToTextureGeometryState::Retry;
	}

	_smart_ptr<IMaterial> pProxyMaterial = pRenderProxy->GetRenderMaterial(0);
	IRenderNode* pRenderNode = pRenderProxy->GetRenderNode();
	if (pRenderNode == nullptr)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "FindRenderToTextureGeometry Entity (%s) has no pick-able sub objects, ignoring", entityPtr->GetName());
		return static_cast<EFindRenderToTextureGeometryState>(0);
	}

	int triCount = -1;
	ICharacterInstance* pCharacter = pRenderNode->GetEntityCharacter(0);
	if (pCharacter != nullptr)
	{
		if (pCharacter->GetCharacterType() == 2)
		{
			IAttachmentManager* pAttManager = pCharacter->GetIAttachmentManager();
			if (pAttManager != nullptr)
			{
				const int attCount = pAttManager->GetAttachmentCount();
				for (int i = 0; i < attCount; ++i)
				{
					IAttachment* pAttachment = pAttManager->GetInterfaceByIndex(i);
					if (pAttachment != nullptr)
					{
						IAttachmentObject* pAttObj = pAttachment->GetIAttachmentObject();
						if (pAttObj != nullptr)
						{
							_smart_ptr<IStatObj> pStatObj = pAttObj->GetIStatObj();
							if (pStatObj != nullptr)
							{
								bHasAnyMissing = false;
								if (pStatObj->HasRTTMaterial(pProxyMaterial))
								{
									triCount = pStatObj->GetRenderTrisCount();
								}
								if (triCount > 0)
								{
									rObjectIndex = i | 0x80000000;
									rTriCount = static_cast<unsigned int>(triCount);
									const bool isValid = ValidateTriangleCount(triCount, pStatObj->GetFilename(), triCountWarning, triCountError);
									return static_cast<EFindRenderToTextureGeometryState>(isValid ? 2 : 0);
								}
							}
						}
					}
				}
			}
		}
		else
		{
			IDefaultSkeleton& rDefaultSkeleton = pCharacter->GetIDefaultSkeleton();
			ISkeletonPose* pSkeletonPose = pCharacter->GetISkeletonPose();
			if (pSkeletonPose != nullptr)
			{
				const unsigned int jointCount = rDefaultSkeleton.GetJointCount();
				for (unsigned int i = 0; i < jointCount; ++i)
				{
					_smart_ptr<IStatObj> pStatObj = pSkeletonPose->GetStatObjOnJoint(i);
					if (pStatObj != nullptr)
					{
						bHasAnyMissing = false;
						if (pStatObj->HasRTTMaterial(pProxyMaterial))
						{
							triCount = pStatObj->GetRenderTrisCount();
						}
						if (triCount > 0)
						{
							rObjectIndex = static_cast<int>(i);
							rTriCount = static_cast<unsigned int>(triCount);
							const bool isValid = ValidateTriangleCount(triCount, pStatObj->GetFilename(), triCountWarning, triCountError);
							return static_cast<EFindRenderToTextureGeometryState>(isValid ? 2 : 0);
						}
					}
				}
			}
		}

		if (!bHasAnyMissing)
		{
			CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "FindRenderToTextureGeometry Entity (%s) is a CGA but has no pick-able joints, ignoring", entityPtr->GetName());
			return static_cast<EFindRenderToTextureGeometryState>(0);
		}
		return EFindRenderToTextureGeometryState::Retry;
	}

	const int slotCount = pRenderNode->GetSlotCount();
	for (int slotIndex = 0; slotIndex < slotCount; ++slotIndex)
	{
		_smart_ptr<IStatObj> pStatObj = pRenderNode->GetEntityStatObj(slotIndex, 0, false);
		if (pStatObj == nullptr)
		{
			continue;
		}

		bHasAnyMissing = false;
		if ((pStatObj->GetFlags() & 0x20) == 0)
		{
			if (pStatObj->HasRTTMaterial(pProxyMaterial))
			{
				triCount = pStatObj->GetRenderTrisCount();
			}
			if (triCount > 0)
			{
				rObjectIndex = slotIndex;
				rTriCount = static_cast<unsigned int>(triCount);
				const bool isValid = ValidateTriangleCount(triCount, pStatObj->GetFilename(), triCountWarning, triCountError);
				return static_cast<EFindRenderToTextureGeometryState>(isValid ? 2 : 0);
			}
		}

		const int subObjectCount = pStatObj->GetSubObjectMeshCount();
		for (int subObjIndex = 0; subObjIndex < subObjectCount; ++subObjIndex)
		{
			IStatObj::SSubObject* pSubObj = pStatObj->GetSubObject(subObjIndex);
			if (pSubObj != nullptr && pSubObj->pStatObj != nullptr)
			{
				IStatObj* pSubStatObj = pSubObj->pStatObj;
				if (pSubStatObj->HasRTTMaterial(pProxyMaterial))
				{
					triCount = pSubStatObj->GetRenderTrisCount();
				}
				if (triCount > 0)
				{
					rObjectIndex = slotIndex + ((subObjIndex + 1) << 17);
					rTriCount = static_cast<unsigned int>(triCount);
					const bool isValid = ValidateTriangleCount(triCount, pStatObj->GetFilename(), triCountWarning, triCountError);
					return static_cast<EFindRenderToTextureGeometryState>(isValid ? 2 : 0);
				}
			}
		}
	}

	if (!bHasAnyMissing)
	{
		CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "FindRenderToTextureGeometry Entity (%s) has no pick-able sub objects, ignoring", entityPtr->GetName());
		return static_cast<EFindRenderToTextureGeometryState>(0);
	}
	return EFindRenderToTextureGeometryState::Retry;
}

IRenderMesh* CheckRenderMesh(IEntityPtr entityPtr, int objectIndex, QuatTS_tpl<double>& qtsTransform, cig::bitfield_span& rSubObjHideMask, EFindRenderToTextureGeometryState& findGeomState)
{
	IRenderMesh* pResultMesh = nullptr;
	TComponentPtr<IEntityRenderProxy> pRenderProxy = entityPtr->GetComponent<IEntityRenderProxy>();
	if (!pRenderProxy)
	{
		return nullptr;
	}

	IRenderNode* pRenderNode = pRenderProxy->GetRenderNode();
	if (pRenderNode == nullptr)
	{
		return nullptr;
	}

	_smart_ptr<IStatObj> pEntStatObj = pRenderNode->GetEntityStatObj(0, 0, false);
	if (pEntStatObj != nullptr)
	{
		rSubObjHideMask = pEntStatObj->GetInitialHideMask();
		if (((objectIndex >> 17) & 0x3FFF) == 0)
		{
			if (pEntStatObj->IsUsingUnifiedMeshFormat() && pEntStatObj->IsSubObject())
			{
				pResultMesh = pEntStatObj->GetParentObject()->GetRenderMesh();
			}
			else
			{
				pResultMesh = pEntStatObj->GetRenderMesh();
			}
			qtsTransform = entityPtr->GetSlotWorldTM(objectIndex, false);
		}
		else
		{
			const int slotId = objectIndex & 0x1FFFF;
			_smart_ptr<IStatObj> pSlotStatObj = pRenderNode->GetEntityStatObj(slotId, 0, false);
			if (pSlotStatObj != nullptr)
			{
				const unsigned int subObjIdx = static_cast<unsigned int>((objectIndex >> 17) & 0x3FFF) - 1;
				IStatObj::SSubObject* pSubObject = pEntStatObj->GetSubObject(subObjIdx);
				if (pSubObject != nullptr)
				{
					if (pSubObject->pStatObj != nullptr)
					{
						rSubObjHideMask = pSubObject->pStatObj->GetInitialHideMask();
						IStatObj* pSourceStatObj = pSlotStatObj->IsSubObject() ? pSlotStatObj.get() : pSubObject->pStatObj.get();
						pResultMesh = pSourceStatObj->GetRenderMesh();
						qtsTransform = entityPtr->GetSlotWorldTM(objectIndex, false);
					}
					else
					{
						CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] Stat object %d invalid for %s slot %d", pEntStatObj->GetSubObjectCount(), pEntStatObj->GetFilename(), subObjIdx);
						findGeomState = static_cast<EFindRenderToTextureGeometryState>(0);
					}
				}
				else
				{
					CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] Index %d is out of range for %s, which has %d sub objects", slotId, pEntStatObj->GetFilename(), pEntStatObj->GetSubObjectCount());
					findGeomState = static_cast<EFindRenderToTextureGeometryState>(0);
				}
			}
			else
			{
				CryWarning(VALIDATOR_MODULE_UI, VALIDATOR_ERROR, "[InputFocus] EntityStatObj failed there's no statObj for slotId %d for %s", slotId, pEntStatObj->GetFilename());
				findGeomState = static_cast<EFindRenderToTextureGeometryState>(0);
			}
		}
	}
	else
	{
		ICharacterInstance* pCharacter = pRenderNode->GetEntityCharacter(0);
		if (pCharacter != nullptr)
		{
			if (objectIndex >= 0)
			{
				ISkeletonPose* pSkeletonPose = pCharacter->GetISkeletonPose();
				if (pSkeletonPose != nullptr)
				{
					_smart_ptr<IStatObj> pSkelStatObj = pSkeletonPose->GetStatObjOnJoint(objectIndex);
					if (pSkelStatObj != nullptr)
					{
						rSubObjHideMask = pSkelStatObj->GetInitialHideMask();
						IStatObj* pTargetStatObj = pSkelStatObj->IsUsingUnifiedMeshFormat() ? pSkelStatObj->GetParentObject() : pSkelStatObj.get();
						if (pTargetStatObj == nullptr)
						{
							pTargetStatObj = pSkelStatObj.get();
						}
						pResultMesh = pTargetStatObj->GetRenderMesh();
						if (pResultMesh != nullptr)
						{
							const QuatTS_tpl<double> entWorldTM = entityPtr->GetSlotWorldTM(0, false);
							const QuatT_tpl<float>& jointTM = pSkeletonPose->GetAbsJointByID(objectIndex);
							qtsTransform = entWorldTM * QuatTS_tpl<double>(Quat_tpl<double>(jointTM.q), Vec3_tpl<double>(jointTM.t), 1.0);
						}
					}
				}
			}
			else
			{
				IAttachmentManager* pAttManager = pCharacter->GetIAttachmentManager();
				if (pAttManager != nullptr)
				{
					IAttachment* pAttachment = pAttManager->GetInterfaceByIndex(objectIndex & 0x7FFFFFFF);
					if (pAttachment != nullptr)
					{
						IAttachmentObject* pAttObj = pAttachment->GetIAttachmentObject();
						if (pAttObj != nullptr)
						{
							_smart_ptr<IStatObj> pAttStatObj = pAttObj->GetIStatObj();
							if (pAttStatObj != nullptr)
							{
								rSubObjHideMask = pAttStatObj->GetInitialHideMask();
								IStatObj* pTargetStatObj = pAttStatObj->IsUsingUnifiedMeshFormat() ? pAttStatObj->GetParentObject() : pAttStatObj.get();
								if (pTargetStatObj == nullptr)
								{
									pTargetStatObj = pAttStatObj.get();
								}
								pResultMesh = pTargetStatObj->GetRenderMesh();
								qtsTransform = entityPtr->GetSlotWorldTM(objectIndex, false);
							}
						}
					}
				}
			}
		}
	}

	if (pResultMesh != nullptr && pResultMesh->IsSkinned())
	{
		EDevTeam devTeam = pResultMesh->GetDevTeamID();
		if (devTeam == static_cast<EDevTeam>(0))
		{
			devTeam = EDevTeam::UITech;
		}
		CRY_ASSERT_DATA(entityPtr->GetName(), devTeam, false, "%s RenderMesh used for UI is a skinned object - this is not supported!", "CheckRenderMesh");
		findGeomState = static_cast<EFindRenderToTextureGeometryState>(0);
		return nullptr;
	}

	return pResultMesh;
}

bool IntersectStaticGeometry(IEntityPtr entityPtr, int objectIndex, const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, Vec2_tpl<float>& outUV)
{
	if (!entityPtr)
	{
		return false;
	}

	FUNCTION_PROFILER_TAGGED(gEnv->pSystem, PROFILE_UI, "%s", entityPtr->GetName());

	const Vec3_tpl<double> entPos = entityPtr->GetWorldPos();
	const double boundingRadius = static_cast<double>(entityPtr->GetBoundsRadius(true)) * entityPtr->GetWorldScale();

	const Vec3_tpl<double> segVec = osEnd - osStart;
	Vec3_tpl<double> delta = entPos - osStart;
	const double proj = segVec.Dot(delta);
	if (proj > 0.0)
	{
		const double segLenSq = segVec.GetLengthSquared();
		const double t = proj / segLenSq;
		delta -= segVec * t;
	}

	bool bHit = false;
	if (static_cast<float>(delta.GetLengthSquared()) <= static_cast<float>(boundingRadius * boundingRadius))
	{
		TComponentPtr<IEntityRenderProxy> pProxy = entityPtr->GetComponent<IEntityRenderProxy>();
		if (pProxy)
		{
			IRenderNode* pRenderNode = pProxy->GetRenderNode();
			if (pRenderNode != nullptr)
			{
				AABB_tpl<double> aabb = pRenderNode->GetBBox();
				aabb.min -= osStart;
				aabb.max -= osStart;

				const double segLen = segVec.GetLength();
				const Ray_tpl<double> ray(Vec3_tpl<double>(0.0, 0.0, 0.0), segVec.GetNormalizedSafe());
				Vec3_tpl<double> hitPosLocal;
				if (Intersect::Ray_AABB<double>(ray, aabb, hitPosLocal) && hitPosLocal.GetLength() <= segLen)
				{
					QuatTS_tpl<double> qtsTransform(IDENTITY);
					cig::bitfield_span subObjHideMask;
					EFindRenderToTextureGeometryState geomState = static_cast<EFindRenderToTextureGeometryState>(2);
					IRenderMesh* pRenderMesh = CheckRenderMesh(entityPtr, objectIndex, qtsTransform, subObjHideMask, geomState);
					if (pRenderMesh != nullptr)
					{
						SRayHitInfo hitInfo;
						const QuatTS_tpl<double> invTransform = qtsTransform.GetInverted();
						const Vec3_tpl<double> lsStart = invTransform * osStart;
						const Vec3_tpl<double> lsEnd = invTransform * osEnd;
						hitInfo.inRay.origin = lsStart;
						hitInfo.inRay.direction = lsEnd - lsStart;
						hitInfo.inReferencePoint = lsStart;
						hitInfo.fMaxHitDistance = static_cast<float>((lsEnd - lsStart).GetLength());
						hitInfo.bUseCache = false;
						if (gEnv->p3DEngine->RenderMeshRayIntersection(pRenderMesh, hitInfo, nullptr, &subObjHideMask))
						{
							outResult = qtsTransform * Vec3_tpl<double>(hitInfo.vHitPos);
							outUV = hitInfo.vHitUV;
							bHit = true;
						}
					}
				}
			}
		}
	}

	return bHit;
}
}

CPickableObjectStaticGeometry::CPickableObjectStaticGeometry(const SPickableCreate_StaticGeometry& rCreateParams)
	: CPickableObjectBase3D(rCreateParams.m_solidType, rCreateParams.m_collisionType, false)
	, m_lastIntersectPoint(0.0, 0.0, 0.0)
	, m_interactionDistance(rCreateParams.m_interactionDistance)
	, m_findGeomState(EFindRenderToTextureGeometryState::Retry)
	, m_entityPtr(rCreateParams.m_hostPtr)
	, m_objectIndex(-1)
	, m_debugInfo{ false, Vec2_tpl<float>(0.0f, 0.0f), 0 }
{
	m_is3D = true;
}

void CPickableObjectStaticGeometry::ClearPoint()
{
	m_debugInfo.m_didHit = false;
	for (IPickableObject* pPicked : m_pickedObjects)
	{
		pPicked->ClearPoint();
	}
	m_pickedObjects.clear();
}

bool CPickableObjectStaticGeometry::TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult)
{
	FUNCTION_PROFILER(gEnv->pSystem, PROFILE_UI);
	m_debugInfo.m_didHit = false;

	if (m_findGeomState == EFindRenderToTextureGeometryState::Retry)
	{
		QuatTS_tpl<double> qtsTransform(IDENTITY);
		cig::bitfield_span subObjHideMask;
		unsigned int triCount = 0;
		m_findGeomState = FindRenderToTextureGeometry(m_entityPtr, 16, 64, m_objectIndex, triCount);
		m_debugInfo.m_triCount = triCount;
		IRenderMesh* pRenderMesh = CheckRenderMesh(m_entityPtr, m_objectIndex, qtsTransform, subObjHideMask, m_findGeomState);
		if (pRenderMesh != nullptr && triCount > 50)
		{
			EDevTeam devTeam = pRenderMesh->GetDevTeamID();
			if (devTeam == static_cast<EDevTeam>(0))
			{
				devTeam = EDevTeam::UITech;
			}
			CRY_ASSERT_DATA(m_entityPtr->GetName(), devTeam, triCount <= 50, "%s the part of this Mesh used for rendering UI has too many triangles - this will not be supported in future!", "CPickableObjectStaticGeometry::TraceLine");
		}
	}

	if (m_findGeomState != static_cast<EFindRenderToTextureGeometryState>(2))
	{
		return false;
	}

	IPickableObject::SIntersectsLineResult lineTraceUVs;
	if (!IntersectsLine(osStart, osEnd, outResult, lineTraceUVs))
	{
		for (IPickableObject* pChild : m_childPickable)
		{
			pChild->ClearPoint();
		}
		for (IPickableObject* pPicked : m_pickedObjects)
		{
			pPicked->ClearPoint();
		}
		m_pickedObjects.clear();
		return false;
	}

	m_debugInfo.m_didHit = true;
	m_debugInfo.m_hitPos = lineTraceUVs.m_UV;

	if (TracePointChildren(lineTraceUVs.m_UV, m_pickableScratchStorage, true) || m_collisionType == EPickableCollision::Opaque)
	{
		m_lastIntersectPoint = outResult;
		return true;
	}

	return false;
}

Vec3_tpl<double> CPickableObjectStaticGeometry::GetLastIntersect() const
{
	return m_lastIntersectPoint;
}

Vec3_tpl<double> CPickableObjectStaticGeometry::GetPosition() const
{
	if (m_entityPtr)
	{
		return m_entityPtr->GetWorldPos();
	}
	return Vec3_tpl<double>(0.0, 0.0, 0.0);
}

void CPickableObjectStaticGeometry::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	const char* entityName = m_entityPtr ? m_entityPtr->GetName() : "<null>";
	if (m_debugInfo.m_didHit)
	{
		rResult.m_name.Format("%s Tri=%d UV=(%.3f:%.3f)", entityName, m_debugInfo.m_triCount, m_debugInfo.m_hitPos.x, m_debugInfo.m_hitPos.y);
	}
	else
	{
		rResult.m_name.Format("%s Tri=%d", entityName, m_debugInfo.m_triCount);
	}

	rResult.m_isOver = m_debugInfo.m_didHit;

	if (m_entityPtr)
	{
		IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
		if (m_pParent == pInputFocusManager->GetRootPickableObject())
		{
			const Vec3_tpl<double> entPos = m_entityPtr->GetWorldPos();
			const Vec3_tpl<double> camPos = gEnv->pSystem->GetViewCamera().GetPosition();
			const double dist = (entPos - camPos).GetLength();
			CryStackStringT<char, 512> distanceText;
			distanceText.Format(" dist=(%5.2f)", dist);
			rResult.m_name.append(distanceText);
		}
	}

	rResult.m_type = "Geometry";
	rResult.m_is3D = true;
	rResult.m_hasChildren2D = !m_childPickable.empty();
}

const Color_tpl<float> CPickableObjectStaticGeometry::DebugGUI_GetTextColor(DebugGuiUser::SPickableObject_Info& rResult) const
{
	if (rResult.m_isOver)
	{
		return Color_tpl<float>(1.0f, 1.0f, 1.0f, 1.0f);
	}

	if (m_debugInfo.m_triCount < 1024)
	{
		if (m_debugInfo.m_triCount < 64)
		{
			return Color_tpl<float>(0.50199997f, 0.50199997f, 0.50199997f, 1.0f);
		}
		return Color_tpl<float>(1.0f, 1.0f, 0.0f, 1.0f);
	}

	return Color_tpl<float>(1.0f, 0.0f, 0.0f, 1.0f);
}

void CPickableObjectStaticGeometry::DebugGUI_DisplayBounds(bool display) const
{
	if (!display || !m_entityPtr)
	{
		return;
	}

	IInputFocusManager* pInputFocusManager = gEnv->pCIGUI->GetInputFocusManager();
	if (m_pParent == pInputFocusManager->GetRootPickableObject())
	{
		const QuatTS_tpl<double> entityTransform_ws = m_entityPtr->GetSlotWorldTM(0, false);
		const float radius = static_cast<float>(static_cast<double>(m_entityPtr->GetBoundsRadius(true)) * m_entityPtr->GetWorldScale());

		IRenderAuxGeom* pRenderAuxGeom = gEnv->pRenderer->GetIRenderAuxGeom();
		const SAuxGeomRenderFlags prevRenderFlags = pRenderAuxGeom->GetRenderFlags();
		SAuxGeomRenderFlags renderFlags;
		renderFlags.m_renderFlags = 79691776;
		pRenderAuxGeom->SetRenderFlags(renderFlags);
		const ColorB color(0, 128, 0, 255);
		pRenderAuxGeom->DrawSphere(entityTransform_ws.t, radius, color, false);
		pRenderAuxGeom->SetRenderFlags(prevRenderFlags);
	}
}

bool CPickableObjectStaticGeometry::IsHolographic() const
{
	if (!m_entityPtr)
	{
		return false;
	}
	TComponentPtr<IEntityRenderProxy> pRenderProxy = m_entityPtr->GetComponent<IEntityRenderProxy>();
	if (!pRenderProxy)
	{
		return false;
	}
	return pRenderProxy->IsHolographic();
}

bool CPickableObjectStaticGeometry::IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const
{
	if (!m_entityPtr)
	{
		return false;
	}

	Vec3_tpl<double> osClippedEnd = osEnd;
	if (m_interactionDistance >= 0.0f)
	{
		const Vec3_tpl<double> segVec = osEnd - osStart;
		const double maxDist = std::min(static_cast<double>(m_interactionDistance), segVec.GetLength());
		osClippedEnd = osStart + segVec.GetNormalizedSafe() * maxDist;
	}

	if (m_objectIndex == -1 && gEnv->bEditor)
	{
		int objectIndex = -1;
		unsigned int triCount = 0;
		cig::bitfield_span subObjHideMask;
		QuatTS_tpl<double> qtsTransform(IDENTITY);
		m_findGeomState = FindRenderToTextureGeometry(m_entityPtr, 16, 64, objectIndex, triCount);
		IRenderMesh* pRenderMesh = CheckRenderMesh(m_entityPtr, m_objectIndex, qtsTransform, subObjHideMask, m_findGeomState);
		if (pRenderMesh != nullptr && triCount > 50)
		{
			EDevTeam devTeam = pRenderMesh->GetDevTeamID();
			if (devTeam == static_cast<EDevTeam>(0))
			{
				devTeam = EDevTeam::UITech;
			}
			CRY_ASSERT_DATA(m_entityPtr->GetName(), devTeam, triCount <= 50, "%s the part of this Mesh used for rendering UI has too many triangles - this will not be supported in future!", "CPickableObjectStaticGeometry::IntersectsLine");
		}
		return IntersectStaticGeometry(m_entityPtr, objectIndex, osStart, osClippedEnd, outResult, outLineToPoint.m_UV);
	}

	return IntersectStaticGeometry(m_entityPtr, m_objectIndex, osStart, osClippedEnd, outResult, outLineToPoint.m_UV);
}

bool CPickableObjectStaticGeometry::GetUVToWorld(const Vec2_tpl<float>& uvPos, Vec3_tpl<double>& outWorldPos) const
{
	if (m_findGeomState == static_cast<EFindRenderToTextureGeometryState>(0))
	{
		return false;
	}

	QuatTS_tpl<double> qtsObjectTransform;
	cig::bitfield_span subObjHideMask;
	IRenderMesh* pRenderMesh = nullptr;

	if (m_findGeomState == EFindRenderToTextureGeometryState::Retry)
	{
		unsigned int triCount = 0;
		int objectIndex = -1;
		m_findGeomState = FindRenderToTextureGeometry(m_entityPtr, 16, 64, objectIndex, triCount);
		pRenderMesh = CheckRenderMesh(m_entityPtr, m_objectIndex, qtsObjectTransform, subObjHideMask, m_findGeomState);
		if (pRenderMesh == nullptr)
		{
			return false;
		}
		if (triCount > 50)
		{
			EDevTeam devTeam = pRenderMesh->GetDevTeamID();
			if (devTeam == static_cast<EDevTeam>(0))
			{
				devTeam = EDevTeam::UITech;
			}
			CRY_ASSERT_DATA(m_entityPtr->GetName(), devTeam, triCount <= 50, "%s the part of this Mesh used for rendering UI has too many triangles - this will not be supported in future!", "CPickableObjectStaticGeometry::GetUVToWorld");
		}
	}
	else
	{
		pRenderMesh = CheckRenderMesh(m_entityPtr, m_objectIndex, qtsObjectTransform, subObjHideMask, m_findGeomState);
		if (pRenderMesh == nullptr)
		{
			return false;
		}
	}

	if (m_findGeomState != static_cast<EFindRenderToTextureGeometryState>(2))
	{
		return false;
	}

	SRayHitInfo hitInfo;
	hitInfo.vHitUV = uvPos;
	hitInfo.nHitTriID = -2;

	if (!gEnv->p3DEngine->RenderMeshUVToObjectSpace(pRenderMesh, hitInfo, nullptr, -1, &subObjHideMask))
	{
		return false;
	}

	outWorldPos = qtsObjectTransform * Vec3_tpl<double>(hitInfo.vHitPos);
	return true;
}

void CPickableObjectStaticGeometry::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	std::vector<SNavigableElement> tempElements;
	CPickableObjectBase::GetNavigableElements(tempElements);

	for (const SNavigableElement& element : tempElements)
	{
		Vec3_tpl<double> pos;
		const Vec2_tpl<float> uv(static_cast<float>(element.m_position.x), static_cast<float>(element.m_position.y));
		if (GetUVToWorld(uv, pos))
		{
			rOUT_elements.emplace_back(pos, element.m_node);
		}
	}
}

IEntityPtr CPickableObjectStaticGeometry::GetEntityHost() const
{
	return m_entityPtr;
}

void CPickableObjectStaticGeometry::SetParent(IPickableObject* pParent)
{
	if (m_findGeomState == EFindRenderToTextureGeometryState::Retry)
	{
		unsigned int triCount = 0;
		m_findGeomState = FindRenderToTextureGeometry(m_entityPtr, 16, 64, m_objectIndex, triCount);
	}
	CPickableObjectBase::SetParent(pParent);
}

Vec3_tpl<double> CPickableObjectStaticGeometry::OnTransformObjectPosition(Vec3_tpl<double> objectPosition) const
{
	Vec3_tpl<double> pos;
	const Vec2_tpl<float> uv(static_cast<float>(objectPosition.x), static_cast<float>(objectPosition.y));
	if (GetUVToWorld(uv, pos))
	{
		return pos;
	}
	return Vec3_tpl<double>(0.0, 0.0, 0.0);
}

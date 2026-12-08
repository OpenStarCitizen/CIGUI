#pragma once

#include "PickableObjects/PickableObjectBase.h"

class CPickableObjectRoot : public CPickableObjectBase
{
public:
	enum eGrabMode
	{
		eGM_None = 0,
		eGM_Rotation = 1,
		eGM_Pan = 2,
	};

	CPickableObjectRoot()
		: m_stateAccess("CPickableObjectRoot::m_stateAccess")
		, m_listLock("CPickableObjectRoot::m_listLock")
		, m_grabMode(eGM_None)
		, m_pLeftClickedObject(nullptr)
		, m_pRightClickedObject(nullptr)
		, m_pGrabbedObject(nullptr)
		, m_hasDPadNavigationStarted(false)
		, m_isHolographicPass(false)
	{
	}

	virtual ~CPickableObjectRoot() override = default;

	virtual void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	virtual ECursor GetCursor() const override;
	virtual bool TracePoint(const Vec2_tpl<float>& uvPos) override;
	virtual bool TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult) override;
	virtual EPickableSolid GetInteractionRayType() const override;
	virtual const CCamera& GetViewCamera() const override;
	virtual void DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual void GetNavigableElements(std::vector<SNavigableElement>& rOUT_Elements) const override;
	virtual bool IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;
	virtual bool IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const override;
	virtual void GetLineIntersectionRecursive(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, std::vector<SPickableIntersection>& outPickablesUnderMouse) const override;
	virtual void RemoveNavigable() override;
	virtual Vec3_tpl<double> TransformObjectPosition(Vec3_tpl<double> objectPosition) const override;
	virtual Vec3_tpl<double> TransformObjectPosition3D(Vec3_tpl<double> worldPosition) const override;

	bool HasPickedObjects() const;
	void ClearPickedObject();
	void ClearSelectedPickable(const IPickableObject* pPickable);
	void HandleDPadNavigation(Vec2_tpl<float> direction, Vec2_tpl<float> start);
	bool HasPickable2D() const;
	bool HasPickable3D() const;

protected:
	virtual void AddChild(IPickableObject* pPickable) override;
	virtual void RemoveChild(IPickableObject* pPickable) override;

private:
	bool TraceLineImpl(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, std::vector<IPickableObject*>& rPickableScratchStorage);

	mutable CIGExclusiveAccessCheck m_stateAccess;
	mutable CIGCriticalSection m_listLock;
	std::vector<IPickableObject*> m_pickableScratchStorage;
	std::list<IPickableObject*> m_pickables3D;
	eGrabMode m_grabMode;
	IPickableObject* m_pLeftClickedObject;
	IPickableObject* m_pRightClickedObject;
	IPickableObject* m_pGrabbedObject;
	SNavigableElement m_currentNavRect;
	bool m_hasDPadNavigationStarted;
	bool m_isHolographicPass;
	struct
	{
		Vec2_tpl<float> m_uvPos;
		Vec3_tpl<double> m_worldStart;
		Vec3_tpl<double> m_worldEnd;
	} m_debugInfo;
};

#pragma once

#include "PickableObjects/PickableObjectBase.h"

struct IPickableRenderToTextureOwner;
struct SPickableCreate_RenderToTextureOwner;

class CPickableObjectRenderToTextureOwner : public CPickableObjectBase
{
public:
	explicit CPickableObjectRenderToTextureOwner(const SPickableCreate_RenderToTextureOwner& rParams);
	virtual ~CPickableObjectRenderToTextureOwner() override = default;

	virtual void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	virtual void ClearPoint() override;
	virtual bool TracePoint(const Vec2_tpl<float>& uvPos) override;
	virtual Vec2_tpl<float> GetCursorUVPosition() const override;
	virtual void SetSelectedForRotation(bool bValue) override;
	virtual void SetRotationFocusToPickedChild() override;
	virtual void StartStopRotating(bool bValue) override;
	virtual IPickableObject* GetPickedObjectToRotate() override;
	virtual const CCamera& GetViewCamera() const override;
	virtual void DebugGUI_ForEachChild(bool recursive, const CigFunction<void(const IPickableObject&)>& callback) const override
	{
		for (const IPickableObject* pChild : m_childPickable)
		{
			if (pChild != nullptr)
			{
				callback(*pChild);
				if (recursive)
				{
					pChild->DebugGUI_ForEachChild(true, callback);
				}
			}
		}
	}
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual bool ChildHasBlockable() const override
	{
		for (const IPickableObject* pChild : m_childPickable)
		{
			if (pChild->GetCollisionType() == EPickableCollision::Opaque || (pChild->GetCollisionType() == EPickableCollision::Cutout && pChild->ChildHasBlockable()))
			{
				return true;
			}
		}
		return false;
	}
	virtual bool IntersectsPoint(const Vec2_tpl<float>& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const override;

protected:
	virtual void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	virtual void AddChild(IPickableObject* pPickable) override;
	virtual void RemoveChild(IPickableObject* pPickable) override;
	virtual Vec3_tpl<double> OnTransformObjectPosition(Vec3_tpl<double> objectPosition) const override;

private:
	bool GetGrabPoint(Lineseg_tpl<float> lineSeg, const Vec3_tpl<double>& centerPos, float radius, Vec3_tpl<float>& newGrabPoint);
	bool GrabRotate(const Vec3_tpl<double>& wsStart, const Vec3_tpl<double>& wsEnd, Vec3_tpl<double>& hitPos);

	Vec3_tpl<double> m_cachedGrabPoint;
	Vec3_tpl<double> m_focusPoint;
	Vec2_tpl<float> m_uvPoint;
	std::vector<IPickableObject*> m_pickableScratchStorage;
	IPickableRenderToTextureOwner* m_rRTTOwner;
	IPickableObject* m_cameraRotationAxisObject;
	float m_cameraGrabResponsiveness;
	bool m_canCameraRotate;
	bool m_isGrabbableOutOfBounds;
	bool m_grabCameraIsSelected;
	bool m_grabCameraIsRotating;
	struct
	{
		unsigned int m_hitTick;
	} m_debugInfo;
};

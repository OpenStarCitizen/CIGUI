#pragma once

#include "PickableObjects/PickableObjectBase3D.h"

struct SPickableCreate_StaticGeometry;

class CPickableObjectStaticGeometry : public CPickableObjectBase3D
{
public:
	explicit CPickableObjectStaticGeometry(const SPickableCreate_StaticGeometry& rCreateParams);
	virtual ~CPickableObjectStaticGeometry() override = default;

	virtual void SetParent(IPickableObject* pParent) override;
	virtual void ClearPoint() override;
	virtual bool TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult) override;
	virtual Vec3_tpl<double> GetPosition() const override;
	virtual bool IsHolographic() const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual const Color_tpl<float> DebugGUI_GetTextColor(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual void DebugGUI_DisplayBounds(bool display) const override;
	virtual void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	virtual IEntityPtr GetEntityHost() const override;
	virtual Vec3_tpl<double> GetLastIntersect() const override;
	virtual bool IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const override;
	virtual Vec3_tpl<double> OnTransformObjectPosition(Vec3_tpl<double> objectPosition) const override;

private:
	bool GetUVToWorld(const Vec2_tpl<float>& uvPos, Vec3_tpl<double>& outWorldPos) const;

	Vec3_tpl<double> m_lastIntersectPoint;
	const float m_interactionDistance;
	mutable EFindRenderToTextureGeometryState m_findGeomState;
	IEntityPtr m_entityPtr;
	int m_objectIndex;
	struct
	{
		bool m_didHit;
		Vec2_tpl<float> m_hitPos;
		unsigned int m_triCount;
	} m_debugInfo;
};

#pragma once

#include "PickableObjects/PickableObjectBase3D.h"
#include <CryMath/Cry_Color.h>

struct IPrimitiveRenderNode;
struct IRenderPrimitive;
struct SPickableCreate_RenderPrimitive;

class CPickableObjectRenderPrimitive : public CPickableObjectBase3D
{
public:
	explicit CPickableObjectRenderPrimitive(const SPickableCreate_RenderPrimitive& rCreateParams);
	~CPickableObjectRenderPrimitive() override = default;

	bool TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult) override;
	Vec3d GetPosition() const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	void GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const override;
	bool IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineResult) const override;
	Vec3d OnTransformObjectPosition(Vec3d objectPosition) const override;

	Vec2i GetLastRequestedResolution() const;

private:
	const IRenderPrimitive* m_rPrim;
	const IPrimitiveRenderNode* m_rRenderNode;

	struct
	{
		ColorB m_debugColor;
		uint32 m_hitTick;
		Vec2 m_hitPos;
	} m_debugInfo;
};

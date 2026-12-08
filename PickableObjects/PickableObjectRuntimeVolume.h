#pragma once

#include "PickableObjects/PickableObjectBase3D.h"

struct IHoloProjectorVolumeRenderNode;
struct IPickable_CursorInteractor;
struct SPickableCreate_RuntimeVolume;

class CPickableObjectRuntimeVolume : public CPickableObjectBase3D
{
public:
	explicit CPickableObjectRuntimeVolume(const SPickableCreate_RuntimeVolume& rCreateParams);
	virtual ~CPickableObjectRuntimeVolume() override = default;

	virtual void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	virtual bool TraceLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult) override;
	virtual Vec3_tpl<double> GetPosition() const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	virtual bool IntersectsLine(const Vec3_tpl<double>& osStart, const Vec3_tpl<double>& osEnd, Vec3_tpl<double>& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const override;

private:
	IHoloProjectorVolumeRenderNode* GetRenderNode() const;

	IEntityPtr m_pRenderNodeEntity;
	IPickable_CursorInteractor* m_pCursorInteractor;
	const int m_renderNodeSlot;
	const EHoloVolumeType m_volumeType;
	struct
	{
		unsigned int m_hitTick;
		Vec2_tpl<float> m_hitPos;
	} m_debugInfo;
};

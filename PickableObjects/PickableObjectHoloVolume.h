#pragma once

#include "PickableObjects/PickableObjectBase.h"
#include <CryEntitySystem/IEntity.h>
#include <vector>

struct IHoloProjectorVolumeRenderNode;
struct IPickable_CursorInteractor;
struct SPickableCreate_HoloVolume;

class CPickableObjectHoloVolume : public CPickableObjectBase
{
public:
	explicit CPickableObjectHoloVolume(const SPickableCreate_HoloVolume& rParams);
	~CPickableObjectHoloVolume() override = default;

	void SendCursorEvent(const SPickableCursorEvent& cursorEvent) override;
	bool TraceLine(const Vec3d& osStart, const Vec3d& osEnd, Vec3d& outResult) override;
	Vec3d GetPosition() const override;
	IPickableObject* GetPickedObjectToRotate() override;
	void DebugGUI_ForEachChild(bool is3D, const CigFunction<void(const IPickableObject&)>& cb) const override;
	void DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const override;
	bool ChildHasBlockable() const override;
	bool IntersectsLine(const Vec3d& wsStart, const Vec3d& wsEnd, Vec3d& outResult, IPickableObject::SIntersectsLineResult& outLineToPoint) const override;

protected:
	void AddChild(IPickableObject* pPickable) override;
	void RemoveChild(IPickableObject* pPickable) override;

private:
	IHoloProjectorVolumeRenderNode* GetRenderNode() const;

	IPickable_CursorInteractor* m_pCursorInteractor;
	std::vector<IPickableObject*> m_pPickedObjects;
	const IEntityPtr m_pRenderNodeEntity;
	const int m_renderNodeSlot;
	const EHoloVolumeType m_holoVolumeType;

	struct
	{
		uint32 m_hitTick;
	} m_debugInfo;
};

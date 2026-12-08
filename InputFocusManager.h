#pragma once

#include "InputEventObjects/InputEventObjectRoot.h"
#include <ICIGUI/IInputFocusManager.h>
#include "PickableObjects/PickableObjectRoot.h"
#include <CryAction/IActionMapManager.h>
#include <CryEntitySystem/IEntity.h>
#include <CryInput/IHardwareMouse.h>
#include <CryInput/IInput.h>
#include <CryMath/Cry_Geo.h>
#include <CryThreading/CryAtomics.h>
#include <eastl/set.h>
#include <memory>
#include <vector>

class CInputFocusManager
	: public IInputFocusManager
	, public IHardwareMouseEventListener
	, public IInputEventListener
	, public IActionListener
{
public:
	CInputFocusManager();
	virtual ~CInputFocusManager() override = default;

	virtual void Register() override;
	virtual void Unregister() override;
	virtual void Update() override;
	virtual void SetCursorPickEnabled(bool enable) override;
	virtual void EnableInteraction(bool enable) override;
	virtual void SetInteractionRayLength(float newLen) override;
	virtual void ResetInteractionRayLength() override;
	virtual float GetInteractionRayLength() const override;
	virtual const Vec3_tpl<double> GetLastPicked3DPos(bool bTranslateToCurrentFrame) const override;
	virtual bool HasPickedObjects() const override;
	virtual IPickableObject* GetRootPickableObject() override { return m_pRootPickableObject.get(); }
	virtual IInputEventObject* GetRootInputEventObject() override { return m_pRootInputEventObject.get(); }
	virtual EPickableSolid GetInteractionRayType() const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_RenderToTextureOwner& rParams) const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_MarkerTrackingVolume& rParams) const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_HoloVolume& rParams) const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_VirtualVolume& rParams) const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_RenderPrimitive& rParams) const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_UIElement& rParams) const override;
	virtual IPickableObject* ConstructPickable(const SPickableCreate_StaticGeometry& rParams) const override;
	virtual void DestructPickable(IPickableObject*& pPickable) const override;
	virtual bool HasPicked2D() const override { return m_hasPicked2D; }
	virtual bool HasPicked3D() const override { return m_hasPicked3D; }
	virtual ECursor GetCurrentCursor() const override { return m_selectedCursor; }
	virtual void SetAllowPassiveInteraction(bool allowPassiveInteraction) override;
	virtual void SetCurrentCursor(ECursor cursor) override;
	virtual void HideCursor(bool isHidden) override;
	virtual void ClearSelectedPickable(const IPickableObject* pPickable) override;
	virtual bool GetCursorPickEnabled() const override;
	virtual void SetDpadNavigationEnabled(bool enable, const char* debugName) override;
	virtual bool GetGamepadCursorActive(bool isPlayerChoiceCursorEnabled) const override;
	virtual void DebugGUI_FetchInfo(DebugGuiUser::SInputFocus_Info& rResult) const override;
	virtual int DebugGUI_GetMoveTick() const override;
	virtual Vec2_tpl<float> GetLastCursorPos() const override;
	virtual void GetPickablesAtPoint(const Vec2_tpl<float>& screenPoint, std::vector<SPickableIntersection>& outPickablesUnderMouse) const override;
	virtual bool GetFocusChainEnabled() const override;
	virtual bool GetFocusCursorActive(bool isPlayerChoiceCursorEnabled) const override;
	virtual void SetFocusPosition(Vec2_tpl<float> pos) override;
	virtual Vec2_tpl<float> GetLastFocusPos() const override;
	virtual void AddFocusFilter(IEntityPtr focusedHost) override;
	virtual void RemoveFocusFilter(IEntityPtr focusedHost) override;
	virtual const bool HasAccess(IEntityPtr hostPtr) const override;
	virtual const bool FocusListEmpty() const override;
	virtual void EscapeNavigable(EGameActions::Enum actionId) override;
	virtual void LockAccess() override;
	virtual void UnlockAccess() override;
	virtual DebugGuiUser::SInputFocus_CusorOverride* DebugGUI_GetCursorOverride() override;
	virtual const DebugGuiUser::SInputFocus_FilterListInfo* DebugGUI_GetFilterListInfo() const override;
	virtual void RegisterHeld(IPickableObject* pHeld) override;
	virtual void UnregisterHeld(IPickableObject* pHeld) override;

protected:
	virtual void OnHardwareMouseEvent(int iX, int iY, EHARDWAREMOUSEEVENT eHardwareMouseEvent, int wheelDelta) override;
	virtual bool OnInputEvent(const SInputEvent& inputEvent) override;
	virtual void OnAction(EGameActions::Enum actionId, int activationMode, float value) override;

	bool TraceInteractionRay(const Vec2_tpl<int>& cursorPos);
	void OnMouseMoveEvent(int iX, int iY);

private:
	std::unique_ptr<CInputEventObjectRoot> m_pRootInputEventObject;
	std::unique_ptr<CPickableObjectRoot> m_pRootPickableObject;
	eastl::set<IPickableObject*, cig::less<IPickableObject*>, eastl::allocator> m_heldObjects;
	CIGCriticalSection m_accessLock;
	EInputFocusState m_currentInputFocusState;
	std::vector<IEntityPtr> m_filterList;
	bool m_hasPicked2D;
	bool m_hasPicked3D;
	bool m_cursorHidden;
	bool m_allowPassiveInteraction;
	bool m_cursorHasJumped;
	int m_cursorPickEnabled;
	int m_interactionsDisabledCount;
	int m_hiddenCursorCount;
	int m_currentFrameNumber;
	int m_lastButtonStates;
	int m_buttonStates;
	int m_dPadNavigationDisabledCounter;
	ECursor m_selectedCursor;
	ECursor m_previusCursor;
	float m_maxInteractionRayDistance;
	Vec2_tpl<int> m_cursorPos;
	Vec2_tpl<int> m_focusPos;
	Vec2_tpl<float> m_cachedRelativeCursorScreenPos;
	Vec3_tpl<double> m_cached3DIntersectionRayPos;
	Vec3_tpl<double> m_3DIntersectionRayOrigin;

	struct
	{
		DebugGuiUser::SInputFocus_CusorOverride m_cursorOverride;
		int m_moveTick;
		DebugGuiUser::SInputFocus_FilterListInfo m_filterListInfo;
	} m_debugInfo;
};

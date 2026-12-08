#include "StdAfx.h"
#include "InputFocusManager.h"

#include "CIGUICVars.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <ICIGUI/ICIGUI.h>
#include "PickableObjects/PickableObjectHoloVolume.h"
#include "PickableObjects/PickableObjectMarkerTrackingVolume.h"
#include "PickableObjects/PickableObjectRenderPrimitive.h"
#include "PickableObjects/PickableObjectRenderToTextureOwner.h"
#include "PickableObjects/PickableObjectStaticGeometry.h"
#include "PickableObjects/PickableObjectUIElement.h"
#include "PickableObjects/PickableObjectVirtualVolume.h"
#include <Cry3DEngine/I3DEngine.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryMath/Cry_Camera.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/IConsole.h>
#include <algorithm>
#include <cmath>

CInputFocusManager::CInputFocusManager()
	: m_pRootInputEventObject(std::make_unique<CInputEventObjectRoot>())
	, m_pRootPickableObject(std::make_unique<CPickableObjectRoot>())
	, m_currentInputFocusState(eIFS_Cursor)
	, m_hasPicked2D(false)
	, m_hasPicked3D(false)
	, m_cursorHidden(false)
	, m_allowPassiveInteraction(false)
	, m_cursorHasJumped(false)
	, m_cursorPickEnabled(0)
	, m_interactionsDisabledCount(0)
	, m_hiddenCursorCount(0)
	, m_currentFrameNumber(-1)
	, m_lastButtonStates(0)
	, m_buttonStates(0)
	, m_dPadNavigationDisabledCounter(0)
	, m_selectedCursor(StandardPointer)
	, m_previusCursor(StandardPointer)
	, m_maxInteractionRayDistance(20.0f)
	, m_cursorPos(0, 0)
	, m_focusPos(0, 0)
	, m_cachedRelativeCursorScreenPos(0.0f, 0.0f)
	, m_cached3DIntersectionRayPos(0.0, 0.0, 0.0)
	, m_3DIntersectionRayOrigin(0.0, 0.0, 0.0)
{
	m_debugInfo.m_cursorOverride.m_enabled = false;
	m_debugInfo.m_cursorOverride.m_position = Vec2_tpl<float>(0.5f, 0.5f);
	m_debugInfo.m_moveTick = 0;

	if (gEnv->pHardwareMouse != nullptr)
	{
		gEnv->pHardwareMouse->AddListener(this);
	}
	if (gEnv->pInput != nullptr)
	{
		gEnv->pInput->AddEventListener(this, static_cast<EProfiledSubsystem>(116));
	}
}

void CInputFocusManager::Register()
{
	if (IActionMapManager* pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager())
	{
		pActionMapManager->AddExtraActionListener(this, "CInputFocusManager::Register", static_cast<EProfiledSubsystem>(115), true, -1);
	}
}

void CInputFocusManager::Unregister()
{
	if (IActionMapManager* pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager())
	{
		pActionMapManager->RemoveExtraActionListener(this);
	}
}

void CInputFocusManager::OnAction(EGameActions::Enum actionId, int activationMode, float value)
{
	CryAutoLock<CIGCriticalSection> lock(m_accessLock);

	int dirX = 0;
	int dirY = 0;

	switch (static_cast<int>(actionId))
	{
	case 903:
		dirY = -1;
		break;
	case 904:
		dirY = 1;
		break;
	case 905:
		dirX = -1;
		break;
	case 906:
		dirX = 1;
		break;
	case 908:
		if (m_currentInputFocusState != eIFS_Cursor)
		{
			m_pRootInputEventObject->SendUIAction(actionId, activationMode, value);
			return;
		}
		OnHardwareMouseEvent(m_cursorPos.x, m_cursorPos.y, HARDWAREMOUSEEVENT_MOVE, 0);
		OnHardwareMouseEvent(m_cursorPos.x, m_cursorPos.y, HARDWAREMOUSEEVENT_RBUTTONDOWN, 0);
		OnHardwareMouseEvent(m_cursorPos.x, m_cursorPos.y, HARDWAREMOUSEEVENT_RBUTTONUP, 0);
		return;
	case 909:
		if (m_currentInputFocusState != eIFS_Cursor)
		{
			m_pRootInputEventObject->SendUIAction(actionId, activationMode, value);
			return;
		}
		OnHardwareMouseEvent(m_cursorPos.x, m_cursorPos.y, HARDWAREMOUSEEVENT_MOVE, 0);
		OnHardwareMouseEvent(m_cursorPos.x, m_cursorPos.y, HARDWAREMOUSEEVENT_LBUTTONDOWN, 0);
		OnHardwareMouseEvent(m_cursorPos.x, m_cursorPos.y, HARDWAREMOUSEEVENT_LBUTTONUP, 0);
		return;
	case 927:
	case 928:
		if (m_currentInputFocusState != static_cast<EInputFocusState>(2))
		{
			m_pRootPickableObject->ClearPickedObject();
			m_currentInputFocusState = static_cast<EInputFocusState>(2);
			gEnv->pHardwareMouse->SetSystemCursor(static_cast<ECursor>(124));
			m_pRootInputEventObject->EnableFocusChain(true);
		}
		m_pRootInputEventObject->SendUIAction(actionId, activationMode, value);
		return;
	default:
		m_pRootInputEventObject->SendUIAction(actionId, activationMode, value);
		return;
	}

	if (m_dPadNavigationDisabledCounter > 0)
	{
		m_pRootInputEventObject->SendUIAction(actionId, activationMode, value);
		return;
	}

	if (m_pRootPickableObject != nullptr)
	{
		if (m_currentInputFocusState == eIFS_Cursor)
		{
			m_focusPos = m_cursorPos;
			m_currentInputFocusState = eIFS_DPad;
			gEnv->pHardwareMouse->SetSystemCursor(static_cast<ECursor>(124));
			m_pRootInputEventObject->EnableFocusChain(false);
		}
		else if (m_currentInputFocusState != eIFS_DPad)
		{
			m_currentInputFocusState = eIFS_DPad;
			gEnv->pHardwareMouse->SetSystemCursor(static_cast<ECursor>(124));
			m_pRootInputEventObject->EnableFocusChain(false);
		}

		m_pRootPickableObject->HandleDPadNavigation(
			Vec2_tpl<float>(static_cast<float>(dirX), static_cast<float>(dirY)),
			Vec2_tpl<float>(static_cast<float>(m_focusPos.x), static_cast<float>(m_focusPos.y)));
		m_cursorHasJumped = true;
	}
}

void CInputFocusManager::EscapeNavigable(EGameActions::Enum actionId)
{
	int dirX = 0;
	int dirY = 0;

	switch (static_cast<int>(actionId))
	{
	case 903:
		dirY = -1;
		break;
	case 904:
		dirY = 1;
		break;
	case 905:
		dirX = -1;
		break;
	case 906:
		dirX = 1;
		break;
	default:
		return;
	}

	if (m_pRootPickableObject == nullptr)
	{
		return;
	}

	if (m_currentInputFocusState == eIFS_Cursor)
	{
		m_focusPos = m_cursorPos;
	}

	if (m_currentInputFocusState != eIFS_DPad)
	{
		m_currentInputFocusState = eIFS_DPad;
		gEnv->pHardwareMouse->SetSystemCursor(static_cast<ECursor>(124));
		m_pRootInputEventObject->EnableFocusChain(false);
	}

	m_pRootPickableObject->HandleDPadNavigation(
		Vec2_tpl<float>(static_cast<float>(dirX), static_cast<float>(dirY)),
		Vec2_tpl<float>(static_cast<float>(m_focusPos.x), static_cast<float>(m_focusPos.y)));
	m_cursorHasJumped = true;
}

void CInputFocusManager::AddFocusFilter(IEntityPtr focusedHost)
{
	CRY_ASSERT_MESSAGE(focusedHost, "[InputFocus] %s : Trying to add a null Entity to the FocusFilter", "CInputFocusManager::AddFocusFilter");
	if (focusedHost)
	{
		CRY_ASSERT_MESSAGE(
			std::find(m_filterList.cbegin(), m_filterList.cend(), focusedHost) == m_filterList.end(),
			"[InputFocus] %s : Trying to add Entity %s to filter list but it is already there!",
			"CInputFocusManager::AddFocusFilter",
			focusedHost ? focusedHost->GetName() : "NULL");

		if (std::find(m_filterList.cbegin(), m_filterList.cend(), focusedHost) == m_filterList.cend())
		{
			m_filterList.push_back(focusedHost);
		}

		m_debugInfo.m_filterListInfo.m_filterEntityNames.clear();
		m_debugInfo.m_filterListInfo.m_filterEntityNames.reserve(m_filterList.size());
		for (IEntityPtr pEntity : m_filterList)
		{
			if (pEntity)
			{
				m_debugInfo.m_filterListInfo.m_filterEntityNames.emplace_back(pEntity->GetName());
			}
		}
	}
}

void CInputFocusManager::RemoveFocusFilter(IEntityPtr focusedHost)
{
	CRY_ASSERT_MESSAGE(focusedHost, "[InputFocus] %s : Trying to remove a null Entity from the FocusFilter", "CInputFocusManager::RemoveFocusFilter");
	if (focusedHost)
	{
		CRY_ASSERT_MESSAGE(
			std::find(m_filterList.cbegin(), m_filterList.cend(), focusedHost) != m_filterList.end(),
			"[InputFocus] %s : Trying to remove Entity %s from filter list but it isn't there!",
			"CInputFocusManager::RemoveFocusFilter",
			focusedHost ? focusedHost->GetName() : "NULL");

		const std::vector<IEntityPtr>::iterator it = std::find(m_filterList.begin(), m_filterList.end(), focusedHost);
		if (it != m_filterList.end())
		{
			m_filterList.erase(it);
		}

		m_debugInfo.m_filterListInfo.m_filterEntityNames.clear();
		m_debugInfo.m_filterListInfo.m_filterEntityNames.reserve(m_filterList.size());
		for (IEntityPtr pEntity : m_filterList)
		{
			if (pEntity)
			{
				m_debugInfo.m_filterListInfo.m_filterEntityNames.emplace_back(pEntity->GetName());
			}
		}
	}
}

const bool CInputFocusManager::HasAccess(IEntityPtr hostPtr) const
{
	CRY_ASSERT_MESSAGE(hostPtr, "[InputFocus] %s : Trying to remove check for access for a null Entity", "CInputFocusManager::HasAccess");
	if (!hostPtr)
	{
		return false;
	}
	return std::find(m_filterList.cbegin(), m_filterList.cend(), hostPtr) != m_filterList.cend();
}

const bool CInputFocusManager::FocusListEmpty() const
{
	return m_filterList.empty();
}

void CInputFocusManager::Update()
{
	if (m_currentInputFocusState == eIFS_Cursor && (gEnv->bEditorGameMode || !gEnv->bEditor))
	{
		IHardwareMouse* pHardwareMouse = gEnv->pHardwareMouse;
		if (pHardwareMouse != nullptr && pHardwareMouse->GetCounter() != 0)
		{
			ECursor selectedCursor = m_selectedCursor;
			const IBuildingBlocksCanvasEnvironment* pSystemView = g_pCIGUI->GetSystemViewInstance();
			if (pSystemView != nullptr)
			{
				const IEntityPtr hostPtr = const_cast<IBuildingBlocksCanvasEnvironment*>(pSystemView)->GetHostPtr();
				if (hostPtr && !hostPtr->IsHidden())
				{
					if (IActionMapManager* pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager())
					{
						if (pActionMapManager->IsGamepadCursorEnabled())
						{
							selectedCursor = static_cast<ECursor>(StandardPointer | 0x4);
						}
					}
				}
			}

			const ECursor systemCursor = gEnv->bEditor ? static_cast<ECursor>(selectedCursor + 35416) : selectedCursor;
			gEnv->pHardwareMouse->SetSystemCursor(systemCursor);
		}
	}
}

void CInputFocusManager::SetCursorPickEnabled(bool enable)
{
	constexpr int kUpperLimit = 10;
	if (enable)
	{
		CRY_ASSERT_MESSAGE(m_cursorPickEnabled < kUpperLimit, "[InputFocus] %s : Enable ray interaction count exceeds upper limit of %d", "CInputFocusManager::SetCursorPickEnabled", kUpperLimit);
		if (m_cursorPickEnabled < kUpperLimit)
		{
			++m_cursorPickEnabled;
		}
	}
	else
	{
		CRY_ASSERT_MESSAGE(m_cursorPickEnabled >= 0, "[InputFocus] %s : Enable ray interaction count imbalance, disabled more than enabled", "CInputFocusManager::SetCursorPickEnabled");
		if (m_cursorPickEnabled > 0)
		{
			--m_cursorPickEnabled;
		}
	}
}

void CInputFocusManager::EnableInteraction(bool enable)
{
	constexpr int kUpperLimit = 10;
	if (enable)
	{
		CRY_ASSERT_MESSAGE(m_interactionsDisabledCount >= 0, "[InputFocus] %s : Disabled interaction count imbalance, enabled more than disabled", "CInputFocusManager::EnableInteraction");
		if (m_interactionsDisabledCount > 0)
		{
			--m_interactionsDisabledCount;
		}
	}
	else
	{
		CRY_ASSERT_MESSAGE(m_interactionsDisabledCount < kUpperLimit, "[InputFocus] %s : Disabled interaction count exceeds upper limit of %d", "CInputFocusManager::EnableInteraction", kUpperLimit);
		if (m_interactionsDisabledCount < kUpperLimit)
		{
			++m_interactionsDisabledCount;
		}
	}
}

void CInputFocusManager::SetInteractionRayLength(float newLen)
{
	m_maxInteractionRayDistance = std::min(20.0f, newLen);
}

void CInputFocusManager::ResetInteractionRayLength()
{
	m_maxInteractionRayDistance = 20.0f;
}

float CInputFocusManager::GetInteractionRayLength() const
{
	return m_maxInteractionRayDistance;
}

const Vec3_tpl<double> CInputFocusManager::GetLastPicked3DPos(bool bTranslateToCurrentFrame) const
{
	if (bTranslateToCurrentFrame)
	{
		const Vec3_tpl<double> vrOrigin = gEnv->pGame->GetVRStereoCursor()->pos;
		return m_cached3DIntersectionRayPos + (vrOrigin - m_3DIntersectionRayOrigin);
	}
	return m_cached3DIntersectionRayPos;
}

EPickableSolid CInputFocusManager::GetInteractionRayType() const
{
	if (m_pRootPickableObject != nullptr)
	{
		return m_pRootPickableObject->GetInteractionRayType();
	}
	return static_cast<EPickableSolid>(0);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_StaticGeometry& rParams) const
{
	return new CPickableObjectStaticGeometry(rParams);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_UIElement& rParams) const
{
	return new CPickableObjectUIElement(rParams);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_RenderPrimitive& rParams) const
{
	return new CPickableObjectRenderPrimitive(rParams);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_VirtualVolume& rParams) const
{
	return new CPickableObjectVirtualVolume(rParams);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_HoloVolume& rParams) const
{
	return new CPickableObjectHoloVolume(rParams);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_MarkerTrackingVolume& rParams) const
{
	return new CPickableObjectMarkerTrackingVolume(rParams);
}

IPickableObject* CInputFocusManager::ConstructPickable(const SPickableCreate_RenderToTextureOwner& rParams) const
{
	return new CPickableObjectRenderToTextureOwner(rParams);
}

void CInputFocusManager::DestructPickable(IPickableObject*& pPickable) const
{
	delete pPickable;
	pPickable = nullptr;
}

void CInputFocusManager::SetCurrentCursor(ECursor cursor)
{
	if (!m_cursorHidden)
	{
		m_selectedCursor = cursor;
	}
}

void CInputFocusManager::HideCursor(bool isHidden)
{
	if (gEnv->bClient)
	{
		if (isHidden)
		{
			if (m_selectedCursor != static_cast<ECursor>(StandardPointer | 0x4))
			{
				m_previusCursor = m_selectedCursor;
			}
			if (!m_cursorHidden)
			{
				m_selectedCursor = static_cast<ECursor>(StandardPointer | 0x4);
			}
			++m_hiddenCursorCount;
			m_cursorHidden = isHidden;
		}
		else
		{
			CRY_ASSERT_MESSAGE(m_hiddenCursorCount >= 1, "[InputFocus] %s : Hide Cursor count imbalance, Make sure you hide before Unhide the cursor ", "CInputFocusManager::HideCursor");
			if (!m_cursorHidden)
			{
				m_selectedCursor = m_previusCursor;
			}
			m_cursorHidden = isHidden;
			--m_hiddenCursorCount;
		}
	}
}

void CInputFocusManager::ClearSelectedPickable(const IPickableObject* pPickable)
{
	m_pRootPickableObject->ClearSelectedPickable(pPickable);
}

bool CInputFocusManager::GetCursorPickEnabled() const
{
	return m_cursorPickEnabled != 0;
}

void CInputFocusManager::DebugGUI_FetchInfo(DebugGuiUser::SInputFocus_Info& rResult) const
{
	rResult.m_cursorHidenRefCount = m_hiddenCursorCount;
	rResult.m_cursorPickRefCount = m_cursorPickEnabled;
	rResult.m_interactionsEnabledRefCount = m_interactionsDisabledCount;
	rResult.m_interactionRayLength = m_maxInteractionRayDistance;
	rResult.m_InteractionRayLengthMax = 20.0f;
}

void CInputFocusManager::SetAllowPassiveInteraction(bool allowPassiveInteraction)
{
	m_allowPassiveInteraction = allowPassiveInteraction;
}

void CInputFocusManager::SetDpadNavigationEnabled(bool enable, const char* debugName)
{
	std::vector<CryStringT<char>>& dPadBlockers = m_debugInfo.m_filterListInfo.m_dPadBlockers;
	if (enable)
	{
		const std::vector<CryStringT<char>>::iterator it = std::find_if(
			dPadBlockers.begin(),
			dPadBlockers.end(),
			[debugName](const CryStringT<char>& entry) -> bool
			{
				return entry.compare(debugName) == 0;
			});
		if (it != dPadBlockers.end())
		{
			dPadBlockers.erase(it);
		}
	}
	else
	{
		dPadBlockers.emplace_back(debugName);
	}

	m_dPadNavigationDisabledCounter += enable ? -1 : 1;
	CRY_ASSERT_MESSAGE(m_dPadNavigationDisabledCounter >= 0, "[InputFocus] % s : m_dPadNavigationDisabledCounter is negative - something has gone wrong with the InputFocusManager", "CInputFocusManager::SetDpadNavigationEnabled");
}

int CInputFocusManager::DebugGUI_GetMoveTick() const
{
	return m_debugInfo.m_moveTick;
}

void CInputFocusManager::OnHardwareMouseEvent(int iX, int iY, EHARDWAREMOUSEEVENT eHardwareMouseEvent, int wheelDelta)
{
	CryAutoLock<CIGCriticalSection> lock(m_accessLock);
	CIG_PROFILE_FUNCTION("CInputFocusManager::OnHardwareMouseEvent");

	if (!gEnv->pConsole->GetStatus() && m_interactionsDisabledCount == 0)
	{
		SPickableCursorEvent cursorEvent;
		cursorEvent.m_state = static_cast<SPickableCursorEvent::ECursorState>(4);
		cursorEvent.m_button = static_cast<SPickableCursorEvent::EMouseButton>(3);
		cursorEvent.m_isDoubleClick = false;
		cursorEvent.m_wheelDelta = static_cast<float>(wheelDelta) / 120.0f;

		switch (eHardwareMouseEvent)
		{
		case HARDWAREMOUSEEVENT_MOVE:
			cursorEvent.m_state = SPickableCursorEvent::eCursorMoved;
			OnMouseMoveEvent(iX, iY);
			break;
		case HARDWAREMOUSEEVENT_LBUTTONDOUBLECLICK:
			cursorEvent.m_isDoubleClick = true;
		case HARDWAREMOUSEEVENT_LBUTTONDOWN:
			m_buttonStates |= 1;
			cursorEvent.m_state = SPickableCursorEvent::eCursorPressed;
			cursorEvent.m_button = SPickableCursorEvent::eLeft;
			break;
		case HARDWAREMOUSEEVENT_LBUTTONUP:
			m_buttonStates &= ~1;
			cursorEvent.m_state = SPickableCursorEvent::eCursorReleased;
			cursorEvent.m_button = SPickableCursorEvent::eLeft;
			if (m_currentInputFocusState != eIFS_Cursor)
			{
				OnAction(static_cast<EGameActions::Enum>(907), 2, 1.0f);
				return;
			}
			break;
		case HARDWAREMOUSEEVENT_RBUTTONDOUBLECLICK:
			cursorEvent.m_isDoubleClick = true;
		case HARDWAREMOUSEEVENT_RBUTTONDOWN:
			m_buttonStates |= 2;
			cursorEvent.m_state = SPickableCursorEvent::eCursorPressed;
			cursorEvent.m_button = SPickableCursorEvent::eRight;
			break;
		case HARDWAREMOUSEEVENT_RBUTTONUP:
			m_buttonStates &= ~2;
			cursorEvent.m_state = SPickableCursorEvent::eCursorReleased;
			cursorEvent.m_button = SPickableCursorEvent::eRight;
			if (m_currentInputFocusState != eIFS_Cursor)
			{
				OnAction(static_cast<EGameActions::Enum>(908), 2, 1.0f);
				return;
			}
			break;
		case HARDWAREMOUSEEVENT_MBUTTONDOUBLECLICK:
			cursorEvent.m_isDoubleClick = true;
		case HARDWAREMOUSEEVENT_MBUTTONDOWN:
			m_buttonStates |= 4;
			cursorEvent.m_state = SPickableCursorEvent::eCursorPressed;
			cursorEvent.m_button = SPickableCursorEvent::eMiddle;
			break;
		case HARDWAREMOUSEEVENT_MBUTTONUP:
			m_buttonStates &= ~4;
			cursorEvent.m_state = SPickableCursorEvent::eCursorReleased;
			cursorEvent.m_button = SPickableCursorEvent::eMiddle;
			break;
		case HARDWAREMOUSEEVENT_WHEEL:
			cursorEvent.m_state = SPickableCursorEvent::eWheel;
			break;
		default:
			break;
		}

		if (m_hasPicked2D || m_hasPicked3D || m_allowPassiveInteraction)
		{
			m_pRootPickableObject->SendCursorEvent(cursorEvent);
			if (cursorEvent.m_state != SPickableCursorEvent::eCursorPressed)
			{
				for (IPickableObject* pHeld : m_heldObjects)
				{
					if (pHeld != nullptr && !pHeld->GetHasPickedObjects())
					{
						pHeld->SendCursorEvent(cursorEvent);
					}
				}
			}
		}

		if (cursorEvent.m_state == SPickableCursorEvent::eCursorReleased)
		{
			for (IPickableObject* pHeld : m_heldObjects)
			{
				if (pHeld != nullptr)
				{
					pHeld->ClearCursorDown();
				}
			}
			m_heldObjects.clear();
		}

		if (m_hasPicked2D || m_hasPicked3D)
		{
			const ECursor cursor = m_pRootPickableObject->GetCursor();
			if (!m_cursorHidden)
			{
				m_selectedCursor = cursor;
			}
		}

		IHardwareMouse* pHardwareMouse = gEnv->pHardwareMouse;
		if (pHardwareMouse != nullptr && pHardwareMouse->IsHoverFrictionEnabled())
		{
			Vec3_tpl<float> elementSize(NAN, NAN, NAN);
			bool bHoverStateEnabled = true;
			const bool hasFriction = m_pRootPickableObject->HasHoverFriction(elementSize, bHoverStateEnabled);
			pHardwareMouse->SetHoverFriction(hasFriction, bHoverStateEnabled, elementSize);
		}

		m_lastButtonStates = m_buttonStates;
	}
}

bool CInputFocusManager::OnInputEvent(const SInputEvent& inputEvent)
{
	CryAutoLock<CIGCriticalSection> lock(m_accessLock);
	CIG_PROFILE_FUNCTION("CInputFocusManager::OnInputEvent");

	if (!gEnv->pConsole->GetStatus()
		&& m_interactionsDisabledCount == 0
		&& !(inputEvent.deviceDef == eIDT_Mouse))
	{
		m_pRootInputEventObject->SendInputEvent(inputEvent);
	}

	return false;
}

bool CInputFocusManager::TraceInteractionRay(const Vec2_tpl<int>& cursorPos)
{
	if (!m_pRootPickableObject->HasPickable3D())
	{
		return false;
	}

	if (gEnv->pRenderer->IsStereoEnabled())
	{
		const SStereoCursor* pVRCursor = gEnv->pGame->GetVRStereoCursor();
		const Vec3_tpl<double> rayOrigin = pVRCursor->pos;
		const Vec3_tpl<double> rayEnd = rayOrigin + pVRCursor->dir * static_cast<double>(m_maxInteractionRayDistance);
		m_3DIntersectionRayOrigin = rayOrigin;
		return m_pRootPickableObject->TraceLine(rayOrigin, rayEnd, m_cached3DIntersectionRayPos);
	}

	CCamera cam(*gEnv->p3DEngine->GetRenderingCamera());
	const Vec3_tpl<double> camPos = cam.GetPosition();
	cam.SetPositionNoUpdate(Vec3_tpl<double>(0.0, 0.0, 0.0), gEnv->_real_nMainFrameID);
	cam.UpdateFrustum();

	const float displayHeight = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
	Vec3_tpl<double> vwPos0(0.0, 0.0, 0.0);
	Vec3_tpl<double> vwPos1(0.0, 0.0, 0.0);
	cam.Unproject(Vec3_tpl<float>(static_cast<float>(cursorPos.x), displayHeight, 0.0f), vwPos0);
	cam.Unproject(Vec3_tpl<float>(static_cast<float>(cursorPos.x), displayHeight, 1.0f), vwPos1);

	const Vec3_tpl<double> wsStart = camPos + vwPos0;
	const Vec3_tpl<double> dir = (vwPos1 - vwPos0).GetNormalizedSafe();
	const Vec3_tpl<double> wsEnd = wsStart + dir * static_cast<double>(m_maxInteractionRayDistance);
	m_3DIntersectionRayOrigin = wsStart;
	return m_pRootPickableObject->TraceLine(wsStart, wsEnd, m_cached3DIntersectionRayPos);
}

bool CInputFocusManager::HasPickedObjects() const
{
	return m_pRootPickableObject->HasPickedObjects() || m_hasPicked2D || m_hasPicked3D;
}

bool CInputFocusManager::GetFocusChainEnabled() const
{
	return m_currentInputFocusState != eIFS_Cursor;
}

bool CInputFocusManager::GetFocusCursorActive(bool isPlayerChoiceCursorEnabled) const
{
	IHardwareMouse* pHardwareMouse = gEnv->pHardwareMouse;
	return pHardwareMouse != nullptr
		&& (isPlayerChoiceCursorEnabled || pHardwareMouse->GetCounter() > 0)
		&& m_currentInputFocusState != eIFS_Cursor
		&& g_pCIGUICVars->ui_buildingBlocks.debugPadNavigation != 0;
}

bool CInputFocusManager::GetGamepadCursorActive(bool isPlayerChoiceCursorEnabled) const
{
	if (m_currentInputFocusState != eIFS_Cursor)
	{
		return false;
	}

	IHardwareMouse* pHardwareMouse = gEnv->pHardwareMouse;
	if (pHardwareMouse == nullptr)
	{
		return false;
	}

	if (!isPlayerChoiceCursorEnabled && pHardwareMouse->GetCounter() <= 0)
	{
		return false;
	}

	if (IActionMapManager* pActionMapManager = gEnv->pGame->GetIGameFramework()->GetIActionMapManager())
	{
		return pActionMapManager->IsGamepadCursorEnabled();
	}

	return false;
}

void CInputFocusManager::SetFocusPosition(Vec2_tpl<float> pos)
{
	m_focusPos = Vec2_tpl<int>(static_cast<int>(pos.x), static_cast<int>(pos.y));
}

void CInputFocusManager::LockAccess()
{
	m_accessLock.Lock("void __cdecl CInputFocusManager::LockAccess(void)", true);
}

void CInputFocusManager::UnlockAccess()
{
	m_accessLock.Unlock();
}

void CInputFocusManager::RegisterHeld(IPickableObject* pHeld)
{
	CryAutoLock<CIGCriticalSection> lock(m_accessLock);
	m_heldObjects.insert(pHeld);
}

void CInputFocusManager::UnregisterHeld(IPickableObject* pHeld)
{
	CryAutoLock<CIGCriticalSection> lock(m_accessLock);
	m_heldObjects.erase(pHeld);
}

void CInputFocusManager::OnMouseMoveEvent(int iX, int iY)
{
	if (gEnv->pConsole->GetStatus() || m_interactionsDisabledCount != 0)
	{
		return;
	}

	if (m_cursorPickEnabled == 0)
	{
		iX = gEnv->pRenderer->MT_GetDisplayWidth() / 2;
		iY = gEnv->pRenderer->MT_GetDisplayHeight() / 2;
	}

	if (m_debugInfo.m_cursorOverride.m_enabled)
	{
		iX = static_cast<int>(static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth()) * m_debugInfo.m_cursorOverride.m_position.x);
		iY = static_cast<int>(static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight()) * m_debugInfo.m_cursorOverride.m_position.y);
	}

	if (m_cursorPos.x != iX || m_cursorPos.y != iY)
	{
		if (m_currentInputFocusState != eIFS_Cursor)
		{
			m_pRootPickableObject->ClearPickedObject();
			m_currentInputFocusState = eIFS_Cursor;
			m_pRootInputEventObject->DisableFocus();
			m_pRootInputEventObject->EnableFocusChain(false);
		}
		m_cursorPos = Vec2_tpl<int>(iX, iY);
	}

	m_cachedRelativeCursorScreenPos.x = static_cast<float>(iX) / static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
	m_cachedRelativeCursorScreenPos.y = static_cast<float>(iY) / static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());

	const int frameId = gEnv->pRenderer->GetFrameID(false);
	if (m_currentFrameNumber != frameId)
	{
		CIG_PROFILE_FUNCTION("OnMouseMoveEvent");
		CIG_PROFILE_APPEND_TAG("{%d,%d}", iX, iY);

		++m_debugInfo.m_moveTick;
		m_hasPicked2D = false;
		m_hasPicked3D = false;

		if (m_cursorHasJumped)
		{
			m_cursorPos = Vec2_tpl<int>(iX, iY);
			m_cursorHasJumped = false;
		}

		if (m_cursorPickEnabled != 0)
		{
			if (m_pRootPickableObject->HasPickable2D())
			{
				const float width = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
				const float height = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
				if (width > 0.0f && height > 0.0f)
				{
					const Vec2_tpl<float> uvPos(static_cast<float>(m_cursorPos.x) / width, static_cast<float>(m_cursorPos.y) / height);
					m_hasPicked2D = m_pRootPickableObject->TracePoint(uvPos);
					m_cachedRelativeCursorScreenPos = uvPos;
					if (!m_hasPicked2D || m_debugInfo.m_cursorOverride.m_enabled)
					{
						m_hasPicked3D = TraceInteractionRay(m_cursorPos);
					}
				}
			}
			else if (!m_hasPicked2D || m_debugInfo.m_cursorOverride.m_enabled)
			{
				m_hasPicked3D = TraceInteractionRay(m_cursorPos);
			}
		}

		m_currentFrameNumber = gEnv->pRenderer->GetFrameID(false);
	}

	if (!m_hasPicked2D && !m_hasPicked3D)
	{
		m_pRootPickableObject->ClearPickedObject();
	}
}

Vec2_tpl<float> CInputFocusManager::GetLastCursorPos() const
{
	return m_cachedRelativeCursorScreenPos;
}

Vec2_tpl<float> CInputFocusManager::GetLastFocusPos() const
{
	const float width = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
	const float height = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
	return Vec2_tpl<float>(static_cast<float>(m_focusPos.x) / width, static_cast<float>(m_focusPos.y) / height);
}

DebugGuiUser::SInputFocus_CusorOverride* CInputFocusManager::DebugGUI_GetCursorOverride()
{
	return &m_debugInfo.m_cursorOverride;
}

const DebugGuiUser::SInputFocus_FilterListInfo* CInputFocusManager::DebugGUI_GetFilterListInfo() const
{
	return &m_debugInfo.m_filterListInfo;
}

void CInputFocusManager::GetPickablesAtPoint(const Vec2_tpl<float>& screenPoint, std::vector<SPickableIntersection>& outPickablesUnderMouse) const
{
	if (m_pRootPickableObject == nullptr)
	{
		return;
	}

	const float displayWidth = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth());
	const float displayHeight = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight());
	if (displayWidth > 0.0f && displayHeight > 0.0f)
	{
		const Vec2_tpl<float> uvPos(screenPoint.x / displayWidth, screenPoint.y / displayHeight);
		m_pRootPickableObject->GetPointIntersectionRecursive(uvPos, outPickablesUnderMouse);

		CCamera cam(*gEnv->p3DEngine->GetRenderingCamera());
		const Vec3_tpl<double> camPos = cam.GetPosition();
		cam.SetPositionNoUpdate(Vec3_tpl<double>(0.0, 0.0, 0.0), gEnv->_real_nMainFrameID);
		cam.UpdateFrustum();

		const float unprojY = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight()) - screenPoint.y;
		Vec3_tpl<double> vwPos0(0.0, 0.0, 0.0);
		Vec3_tpl<double> vwPos1(0.0, 0.0, 0.0);
		cam.Unproject(Vec3_tpl<float>(screenPoint.x, unprojY, 0.0f), vwPos0);
		cam.Unproject(Vec3_tpl<float>(screenPoint.x, unprojY, 1.0f), vwPos1);

		const Vec3_tpl<double> wsStart = camPos + vwPos0;
		const Vec3_tpl<double> dir = (vwPos1 - vwPos0).GetNormalizedSafe();
		const Vec3_tpl<double> wsEnd = wsStart + dir * static_cast<double>(m_maxInteractionRayDistance);
		m_pRootPickableObject->GetLineIntersectionRecursive(wsStart, wsEnd, outPickablesUnderMouse);
	}
}

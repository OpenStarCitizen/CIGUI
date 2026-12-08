#include "StdAfx.h"
#include "PickableObjects/PickableObjectBuildingBlocks.h"
#include "BuildingBlocks/BuildingBlocks_CardSceneNode.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_CardManager.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <ICIGUI/ICIGUI.h>
#include <ICIGUI/IEntityComponentUIBindingsConsumer.h>
#include <ICIGUI/IInputFocusManager.h>
#include <CryGame/IGame.h>
#include <CryRenderer/IRenderer.h>
#include <algorithm>
#include <cfloat>

CPickableObjectBuildingBlocksCanvas2D::CPickableObjectBuildingBlocksCanvas2D(IBuildingBlocksCanvasEnvironment* rInstance, CBuildingBlocks_SceneNode* rRootNode, int priority, EPickableCollision collisionType, const char* debugName)
	: m_collisionType(collisionType)
	, m_cursorPos(0.0f, 0.0f)
	, m_focusedCursorPos(CBuildingBlocks_SceneNode::s_kInvalidNodePos)
	, m_cursorOver(false)
	, m_hasFocus(true)
	, m_rInstance(rInstance)
	, m_rRootNode(rRootNode)
	, m_pPickedObject(nullptr)
	, m_requestCursorUpdate(false)
{
	m_debugInfo.m_isOver = false;
	m_debugInfo.m_position = Vec3d(0.0, 0.0, 0.0);
	m_debugInfo.m_name = debugName;
	m_priority = priority;
}

CPickableObjectBuildingBlocksCanvas2D::~CPickableObjectBuildingBlocksCanvas2D()
{
	if (gEnv->pCIGUI != nullptr)
	{
		gEnv->pCIGUI->GetInputFocusManager()->UnregisterPickable(this);
	}
}

ECursor CPickableObjectBuildingBlocksCanvas2D::GetCursor() const
{
	if (std::shared_ptr<SBuildingBlocks_SceneNodeWrapper> pPicked = m_pLastPickedNode.lock())
	{
		return pPicked->m_rValue->GetCursor();
	}
	return CPickableObjectBase::GetCursor();
}

void CPickableObjectBuildingBlocksCanvas2D::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	SendCursorEventImpl(cursorEvent, m_rRootNode);
}

void CPickableObjectBuildingBlocksCanvas2D::ClearPoint()
{
	ClearPointImpl(m_rRootNode);
}

void CPickableObjectBuildingBlocksCanvas2D::ClearCursorDown()
{
	if (std::shared_ptr<SBuildingBlocks_SceneNodeWrapper> pDownNode = m_pLastCursorDownNode.lock())
	{
		CBuildingBlocks_SceneNode* pNode = pDownNode->m_rValue;
		pNode->ClearCursor(gEnv->pGame->GetClientActor());
		if (std::shared_ptr<SBuildingBlocks_SceneNodeWrapper> pDownNodeFocus = m_pLastCursorDownNode.lock())
		{
			pDownNodeFocus->m_rValue->SetFocused(false);
		}
		m_pLastCursorDownNode.reset();
	}
}

bool CPickableObjectBuildingBlocksCanvas2D::IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	Vec2 tracePoint = uvPos;
	const float width = m_rRootNode->GetSize().x;
	const float height = m_rRootNode->GetSize().y;
	const float hostAspect = m_rRootNode->GetEnvironment()->GetHostAspectRatio();
	if (width > 0.0f && height > 0.0f && hostAspect > 0.0f)
	{
		const float scaleX = m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).x / ((width / height) / hostAspect);
		tracePoint.x *= scaleX * width;
		const float scaleY = m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).y;
		tracePoint.y *= height * scaleY;
	}
	IBuildingBlocksContextMenuEnvironment* pContextMenu = m_rInstance->GetContextMenuEnvironment();
	return InterectsCanvasElement(m_rRootNode, tracePoint) || (pContextMenu != nullptr && pContextMenu->IsContextMenuOpen());
}

bool CPickableObjectBuildingBlocksCanvas2D::TracePoint(const Vec2& uvPos)
{
	if (!m_hasFocus)
	{
		m_focusedCursorPos = uvPos;
		return false;
	}
	m_cursorPos = uvPos;
	const float width = m_rRootNode->GetSize().x;
	const float height = m_rRootNode->GetSize().y;
	const float hostAspect = m_rRootNode->GetEnvironment()->GetHostAspectRatio();
	if (width > 0.0f && height > 0.0f && hostAspect > 0.0f)
	{
		const float scaleX = m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).x / ((width / height) / hostAspect);
		m_cursorPos.x *= scaleX * width;
		const float scaleY = m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).y;
		m_cursorPos.y *= height * scaleY;
	}
	m_pLastPickedNode.reset();
	IBuildingBlocksContextMenuEnvironment* pContextMenu = m_rInstance->GetContextMenuEnvironment();
	m_requestCursorUpdate = DoCursorUpdate(true);
	const bool result = m_requestCursorUpdate || (pContextMenu != nullptr && pContextMenu->IsContextMenuOpen());
	m_cursorOver = true;
	if (IEntityComponentUIBindingsConsumer* pConsumer = m_rInstance->GetBindingsConsumer())
	{
		pConsumer->SetCursorOver(m_cursorOver, uvPos.x, uvPos.y);
	}
	return result;
}

bool CPickableObjectBuildingBlocksCanvas2D::GetHasPickedObjects() const
{
	return !m_pLastPickedNode.expired();
}

void CPickableObjectBuildingBlocksCanvas2D::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_name.Format("%d %s Canvas=(%.1f:%.1f)", m_priority, m_debugInfo.m_name.c_str(), m_cursorPos.x, m_cursorPos.y);
	rResult.m_isOver = m_debugInfo.m_isOver;
	rResult.m_type = "Instance";
}

bool CPickableObjectBuildingBlocksCanvas2D::CanInteractWith() const
{
	if (gEnv->pGame == nullptr)
	{
		return true;
	}
	IEntityComponentUIBindingsConsumer* pConsumer = m_rInstance->GetBindingsConsumer();
	if (pConsumer == nullptr)
	{
		return true;
	}
	return pConsumer->IsUserAllowedInteractions(gEnv->pGame->GetClientActor());
}

bool CPickableObjectBuildingBlocksCanvas2D::DoCursorUpdate(bool doUpdate)
{
	return DoCursorUpdateImpl(m_rRootNode, doUpdate);
}

void CPickableObjectBuildingBlocksCanvas2D::SetHasFocus(bool hasFocus)
{
	m_hasFocus = hasFocus;
	if (m_focusedCursorPos.x >= 0.0f && m_focusedCursorPos.y >= 0.0f)
	{
	}
	m_cursorPos = m_focusedCursorPos;
	DoCursorUpdate(true);
	m_focusedCursorPos = CBuildingBlocks_SceneNode::s_kInvalidNodePos;
}

Vec2 CPickableObjectBuildingBlocksCanvas2D::GetCursorPos() const
{
	return m_cursorPos;
}

void CPickableObjectBuildingBlocksCanvas2D::RequestCursorUpdate()
{
	m_requestCursorUpdate = true;
}

void CPickableObjectBuildingBlocksCanvas2D::FlushCursorUpdate()
{
	if (m_requestCursorUpdate)
	{
		DoCursorUpdate(true);
	}
}

void CPickableObjectBuildingBlocksCanvas2D::SendCursorEventImpl(const SPickableCursorEvent& cursorEvent, CBuildingBlocks_SceneNode* rRootNode)
{
	if (!m_hasFocus)
	{
		return;
	}
	const int button = static_cast<int>(cursorEvent.m_button);
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> sceneNodes;
	switch (cursorEvent.m_state)
	{
	case SPickableCursorEvent::eCursorPressed:
	{
		GetNodeList(rRootNode, sceneNodes, 1, true, true);
		for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = sceneNodes.rbegin(); it != sceneNodes.rend(); ++it)
		{
			CBuildingBlocks_SceneNode* pNode = *it;
			if (pNode->GetPickableObject() != nullptr && !pNode->CalculatePointOver(Vec3(m_cursorPos.x, m_cursorPos.y, 0.0f), nullptr))
			{
				continue;
			}
			if (!pNode->ButtonDown(button, Vec3(m_cursorPos.x, m_cursorPos.y, 0.0f), gEnv->pGame->GetClientActor(), cursorEvent.m_isDoubleClick))
			{
				m_pLastCursorDownNode = pNode->GetHandlePtr();
				if (pNode->CanBeHeld())
				{
					gEnv->pCIGUI->GetInputFocusManager()->RegisterHeld(this);
				}
				break;
			}
		}
		break;
	}
	case SPickableCursorEvent::eCursorReleased:
	{
		IBuildingBlocksContextMenuEnvironment* pContextMenu = m_rInstance->GetContextMenuEnvironment();
		const bool contextMenuOpen = (pContextMenu != nullptr && pContextMenu->IsContextMenuOpen());
		m_rRootNode->GetFlaggedNodes(4u, sceneNodes, false, false);
		for (CBuildingBlocks_SceneNode* pNode : sceneNodes)
		{
			pNode->ButtonUp(button, Vec3(m_cursorPos.x, m_cursorPos.y, 0.0f), gEnv->pGame->GetClientActor());
		}
		if (contextMenuOpen && pContextMenu->ShouldClickCloseContextMenu())
		{
			pContextMenu->TerminateContextMenu();
			m_pLastPickedNode.reset();
		}
		break;
	}
	case SPickableCursorEvent::eWheel:
	{
		GetNodeList(rRootNode, sceneNodes, 1, true, true);
		for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = sceneNodes.rbegin(); it != sceneNodes.rend(); ++it)
		{
			CBuildingBlocks_SceneNode* pNode = *it;
			if (!pNode->MouseWheel(cursorEvent.m_wheelDelta, gEnv->pGame->GetClientActor()))
			{
				break;
			}
		}
		break;
	}
	default:
		break;
	}
}

void CPickableObjectBuildingBlocksCanvas2D::ClearPointImpl(CBuildingBlocks_SceneNode* rRootNode)
{
	if (!IsHeld())
	{
		rRootNode->ClearCursor(gEnv->pGame->GetClientActor());
		m_pLastPickedNode.reset();
		m_cursorPos = Vec2(-1.0f, -1.0f);
		m_cursorOver = false;
	}
	if (IEntityComponentUIBindingsConsumer* pConsumer = m_rInstance->GetBindingsConsumer())
	{
		pConsumer->SetCursorOver(m_cursorOver, m_cursorPos.x, m_cursorPos.y);
	}
}

bool CPickableObjectBuildingBlocksCanvas2D::DoCursorUpdateImpl(CBuildingBlocks_SceneNode* rRootNode, bool doUpdate)
{
	if (!CanInteractWith())
	{
		return false;
	}
	bool isOver = false;
	bool doesBlockCursorOver = false;
	const IEntityPtr userPtr = gEnv->pGame->GetClientActor();
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> sceneNodes;
	GetNodeList(rRootNode, sceneNodes, 4, true, true);
	for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = sceneNodes.rbegin(); it != sceneNodes.rend(); ++it)
	{
		CBuildingBlocks_SceneNode* pNode = *it;
		if (doesBlockCursorOver)
		{
			if (doUpdate)
			{
				pNode->SetCursorOver(false, userPtr);
			}
		}
		else
		{
			const bool nodeHit = doUpdate ? pNode->CursorMove(m_cursorPos, false, userPtr) : pNode->CursorPointOver(m_cursorPos);
			if (nodeHit)
			{
				isOver = true;
				doesBlockCursorOver = pNode->DoesBlockCursorOver();
				m_pLastPickedNode = pNode->GetHandlePtr();
			}
		}
	}
	m_requestCursorUpdate = false;
	m_debugInfo.m_isOver = isOver;
	if (m_collisionType == EPickableCollision::Transparent)
	{
		return false;
	}
	if (m_collisionType == EPickableCollision::Opaque)
	{
		return true;
	}
	return isOver;
}

bool CPickableObjectBuildingBlocksCanvas2D::InterectsCanvasElement(CBuildingBlocks_SceneNode* rRootNode, const Vec2& pos) const
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> sceneNodes;
	GetNodeList(rRootNode, sceneNodes, 2, true, true);
	for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = sceneNodes.rbegin(); it != sceneNodes.rend(); ++it)
	{
		if ((*it)->CursorPointOver(pos))
		{
			return true;
		}
	}
	return false;
}

void CPickableObjectBuildingBlocksCanvas2D::GetNodeList(CBuildingBlocks_SceneNode* rRootNode, std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>& rOUT_nodes, int mask, bool activeOnly, bool sortByLayer) const
{
	if (m_rInstance->IsSceneNodeRegistered(rRootNode))
	{
		const char* debugName = m_debugInfo.m_name.c_str();
		rRootNode->ForEachChild(
			[mask, activeOnly, &rOUT_nodes, debugName](CBuildingBlocks_SceneNode* pNode) -> bool
			{
				if (activeOnly && !pNode->GetIsActive())
				{
					return false;
				}
				if (mask == 0 || pNode->HasBoolFlag(static_cast<uint32>(mask)))
				{
					rOUT_nodes.push_back(pNode);
				}
				return true;
			},
			true);
		if (sortByLayer)
		{
			CBuildingBlocks_SceneNode::SortSceneNodesByLayers(rOUT_nodes);
		}
	}
	else
	{
		CRY_ASSERT_MESSAGE(false, "Node is no longer registered");
	}
}

CPickableObjectBuildingBlocksCard::CPickableObjectBuildingBlocksCard(IBuildingBlocksCanvasEnvironment* rInstance, CBuildingBlocks_CardSceneNode* rCardNode, int priority, EPickableCollision collisionType, const char* debugName)
	: CPickableObjectBuildingBlocksCanvas2D(rInstance, rCardNode, priority, collisionType, debugName)
	, m_rCardNode(rCardNode)
{
}

void CPickableObjectBuildingBlocksCard::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	if (!m_hasFocus)
	{
		return;
	}
	if (CBuildingBlocks_SceneNode* pTextureElement = m_rCardNode->GetTextureElement())
	{
		SendCursorEventImpl(cursorEvent, pTextureElement);
	}
	const int button = static_cast<int>(cursorEvent.m_button);
	if (cursorEvent.m_state == SPickableCursorEvent::eCursorPressed)
	{
		if (m_rCardNode->HasBoolFlag(1u))
		{
			m_rCardNode->ButtonDown(button, Vec3(m_cursorPos.x, m_cursorPos.y, 0.0f), gEnv->pGame->GetClientActor(), cursorEvent.m_isDoubleClick);
		}
	}
	else if (cursorEvent.m_state == SPickableCursorEvent::eCursorReleased)
	{
		if (m_rCardNode->HasBoolFlag(4u))
		{
			m_rCardNode->ButtonUp(button, Vec3(m_cursorPos.x, m_cursorPos.y, 0.0f), gEnv->pGame->GetClientActor());
		}
	}
	else if (cursorEvent.m_state == SPickableCursorEvent::eWheel && m_rCardNode->HasBoolFlag(1u))
	{
		m_rCardNode->MouseWheel(cursorEvent.m_wheelDelta, gEnv->pGame->GetClientActor());
	}
}

void CPickableObjectBuildingBlocksCard::ClearPoint()
{
	if (m_rCardNode->HasBoolFlag(1u))
	{
		m_rCardNode->SetCursorOver(false, gEnv->pGame->GetClientActor());
	}
	if (CBuildingBlocks_SceneNode* pTextureElement = m_rCardNode->GetTextureElement())
	{
		ClearPointImpl(pTextureElement);
	}
}

bool CPickableObjectBuildingBlocksCard::IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	if (!m_rCardNode->HasBoolFlag(4u))
	{
		return false;
	}
	bool intersected = false;
	if (IBuildingBlocksCardManager* pCardManager = m_rCardNode->GetEnvironment()->GetCardManager())
	{
		const float defaultAspect = 16.0f / 9.0f;
		const float rawAspect = pCardManager->GetCardAspectRatio(m_rCardNode->GetTextureGroup()) / defaultAspect;
		const float aspectScalar = (rawAspect < FLT_EPSILON) ? defaultAspect : rawAspect;
		const float width = std::min(1920.0f, aspectScalar * 1920.0f);
		const float height = std::min(1080.0f, 1080.0f / aspectScalar);
		const Vec2 tracePoint(uvPos.x * width, uvPos.y * height);
		if (CBuildingBlocks_SceneNode* pTextureElement = m_rCardNode->GetTextureElement())
		{
			intersected = InterectsCanvasElement(pTextureElement, tracePoint);
		}
	}
	if (m_collisionType == EPickableCollision::Opaque)
	{
		return true;
	}
	return intersected;
}

bool CPickableObjectBuildingBlocksCard::TracePoint(const Vec2& uvPos)
{
	if (!m_hasFocus)
	{
		m_focusedCursorPos = uvPos;
		return false;
	}
	if (!m_rCardNode->HasBoolFlag(4u))
	{
		m_pLastPickedNode.reset();
		return false;
	}
	m_pLastPickedNode = m_rCardNode->GetHandlePtr();
	if (!m_rCardNode->HasBoolFlag(1u))
	{
		m_rCardNode->SetCursorOver(true, gEnv->pGame->GetClientActor());
	}
	bool updated = false;
	if (IBuildingBlocksCardManager* pCardManager = m_rCardNode->GetEnvironment()->GetCardManager())
	{
		const float defaultAspect = 16.0f / 9.0f;
		const float rawAspect = pCardManager->GetCardAspectRatio(m_rCardNode->GetTextureGroup()) / defaultAspect;
		const float aspectScalar = (rawAspect < FLT_EPSILON) ? defaultAspect : rawAspect;
		const float width = std::min(1920.0f, aspectScalar * 1920.0f);
		const float height = std::min(1080.0f, 1080.0f / aspectScalar);
		m_cursorPos.x = uvPos.x * width;
		m_cursorPos.y = uvPos.y * height;
		if (CBuildingBlocks_SceneNode* pTextureElement = m_rCardNode->GetTextureElement())
		{
			updated = DoCursorUpdateImpl(pTextureElement, true);
		}
	}
	if (m_collisionType == EPickableCollision::Opaque)
	{
		return true;
	}
	return updated;
}

void CPickableObjectBuildingBlocksCard::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	if (IBuildingBlocksCardManager* pCardManager = m_rCardNode->GetEnvironment()->GetCardManager())
	{
		std::vector<SNavigableElement> tempElements;
		m_rCardNode->GetNavigableElements(tempElements);
		rOUT_elements.reserve(rOUT_elements.size() + tempElements.size() + 1);
		const float defaultAspect = 16.0f / 9.0f;
		const float rawAspect = pCardManager->GetCardAspectRatio(m_rCardNode->GetTextureGroup()) / defaultAspect;
		const float aspectScalar = (rawAspect < FLT_EPSILON) ? defaultAspect : rawAspect;
		const double width = static_cast<double>(std::min(1920.0f, aspectScalar * 1920.0f));
		const double height = static_cast<double>(std::min(1080.0f, 1080.0f / aspectScalar));
		for (const SNavigableElement& element : tempElements)
		{
			Vec3d pos = element.m_position;
			pos.x /= width;
			pos.y /= height;
			rOUT_elements.emplace_back(pos, element.m_node);
		}
		if (m_rCardNode->GetIsNavigable())
		{
			rOUT_elements.emplace_back(m_rCardNode->GetNavigablePosition(), m_rCardNode);
		}
	}
	CPickableObjectBase::GetNavigableElements(rOUT_elements);
}

Vec3d CPickableObjectBuildingBlocksCard::OnTransformObjectPosition(Vec3d objectPosition) const
{
	if (IBuildingBlocksCardManager* pCardManager = m_rCardNode->GetEnvironment()->GetCardManager())
	{
		const float defaultAspect = 16.0f / 9.0f;
		const float rawAspect = pCardManager->GetCardAspectRatio(m_rCardNode->GetTextureGroup()) / defaultAspect;
		const float aspectScalar = (rawAspect < FLT_EPSILON) ? defaultAspect : rawAspect;
		const double width = static_cast<double>(std::min(1920.0f, aspectScalar * 1920.0f));
		const double height = static_cast<double>(std::min(1080.0f, 1080.0f / aspectScalar));
		objectPosition.x /= width;
		objectPosition.y /= height;
	}
	return objectPosition;
}

bool CPickableObjectBuildingBlocksCard::DoCursorUpdate(bool updateNodes)
{
	if (CBuildingBlocks_SceneNode* pTextureElement = m_rCardNode->GetTextureElement())
	{
		return DoCursorUpdateImpl(pTextureElement, updateNodes);
	}
	return false;
}

CPickableObjectBuildingBlocksSceneNode::CPickableObjectBuildingBlocksSceneNode(CBuildingBlocks_SceneNode* rSceneNode)
	: m_rSceneNode(rSceneNode)
	, m_cursorPos(0.0f, 0.0f, 0.0f)
{
}

ECursor CPickableObjectBuildingBlocksSceneNode::GetCursor() const
{
	return m_rSceneNode->GetCursor();
}

void CPickableObjectBuildingBlocksSceneNode::SendCursorEvent(const SPickableCursorEvent& cursorEvent)
{
	if (m_rSceneNode->HasBoolFlag(1u))
	{
		const int button = static_cast<int>(cursorEvent.m_button);
		switch (cursorEvent.m_state)
		{
		case SPickableCursorEvent::eCursorPressed:
			m_rSceneNode->ButtonDown(button, m_cursorPos, gEnv->pGame->GetClientActor(), cursorEvent.m_isDoubleClick);
			break;
		case SPickableCursorEvent::eCursorReleased:
			m_rSceneNode->ButtonUp(button, m_cursorPos, gEnv->pGame->GetClientActor());
			break;
		case SPickableCursorEvent::eWheel:
			m_rSceneNode->MouseWheel(cursorEvent.m_wheelDelta, gEnv->pGame->GetClientActor());
			break;
		default:
			break;
		}
	}
}

void CPickableObjectBuildingBlocksSceneNode::ClearPoint()
{
	if (m_rSceneNode->HasBoolFlag(1u))
	{
		m_rSceneNode->SetCursorOver(false, gEnv->pGame->GetClientActor());
	}
}

bool CPickableObjectBuildingBlocksSceneNode::IntersectsPoint(const Vec2& uvPos, std::vector<IPickableObject*>& outIntersection, IPickableObject::SIntersectsPointResult& outPointToRay) const
{
	return m_rSceneNode->HasBoolFlag(4u);
}

bool CPickableObjectBuildingBlocksSceneNode::TracePoint(const Vec2& uvPos)
{
	if (!m_rSceneNode->HasBoolFlag(4u))
	{
		return false;
	}
	if (!m_rSceneNode->HasBoolFlag(1u))
	{
		m_rSceneNode->SetCursorOver(true, gEnv->pGame->GetClientActor());
	}
	m_cursorPos.x = static_cast<float>(gEnv->pRenderer->MT_GetDisplayWidth()) * uvPos.x;
	m_cursorPos.y = static_cast<float>(gEnv->pRenderer->MT_GetDisplayHeight()) * uvPos.y;
	if (IBuildingBlocksDraggablePolicy* pDraggablePolicy = m_rSceneNode->GetDraggablePolicy())
	{
		pDraggablePolicy->HandleCursorMove(m_cursorPos, gEnv->pGame->GetClientActor());
	}
	return true;
}

void CPickableObjectBuildingBlocksSceneNode::DebugGUI_FetchInfo(DebugGuiUser::SPickableObject_Info& rResult) const
{
	rResult.m_type = "SceneNode";
	rResult.m_name = m_rSceneNode->GetName();
	rResult.m_isOver = m_rSceneNode->HasBoolFlag(1u);
}

bool CPickableObjectBuildingBlocksSceneNode::CanInteractWith() const
{
	if (gEnv->pGame == nullptr)
	{
		return true;
	}
	IEntityComponentUIBindingsConsumer* pConsumer = m_rSceneNode->GetEnvironment()->GetBindingsConsumer();
	if (pConsumer == nullptr)
	{
		return true;
	}
	return pConsumer->IsUserAllowedInteractions(gEnv->pGame->GetClientActor());
}

bool CPickableObjectBuildingBlocksSceneNode::IsHolographic() const
{
	if (IBuildingBlocksRenderToTextureOwner* pRTTOwner = m_rSceneNode->GetPreviewScene()->GetRenderToTextureOwner())
	{
		return pRTTOwner->IsHolographic();
	}
	return false;
}

bool CPickableObjectBuildingBlocksSceneNode::HasHoverFriction(Vec3& rOUT_elementSize, bool& rOUT_bHoverStateEnabled) const
{
	if (!m_rSceneNode->GetIsHoverFrictionEnabled())
	{
		return false;
	}
	rOUT_elementSize = m_rSceneNode->GetHoverFrictionSize();
	rOUT_bHoverStateEnabled = m_rSceneNode->GetIsVirtualCursorHoverStateEnabled();
	return true;
}

void CPickableObjectBuildingBlocksSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	if (m_rSceneNode->HasBoolFlag(2u) && m_rSceneNode->GetIsNavigable())
	{
		rOUT_elements.emplace_back(Vec3(0.5f, 0.5f, 0.5f), m_rSceneNode);
	}
	CPickableObjectBase::GetNavigableElements(rOUT_elements);
}

Vec3d CPickableObjectBuildingBlocksSceneNode::OnTransformObjectPosition(Vec3d objectPosition) const
{
	return Vec3d(0.5, 0.5, 0.5);
}

void CPickableObjectBuildingBlocksCanvas2D::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements) const
{
	std::vector<SNavigableElement> tempElements;
	m_rRootNode->GetNavigableElements(tempElements);
	const float width = m_rRootNode->GetSize().x;
	const float height = m_rRootNode->GetSize().y;
	const float hostAspect = m_rRootNode->GetEnvironment()->GetHostAspectRatio();
	if (width > 0.0f && height > 0.0f && hostAspect > 0.0f)
	{
		const double scaleX = static_cast<double>(m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).x / ((width / height) / hostAspect) * width);
		const double scaleY = static_cast<double>(height * m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).y);
		for (const SNavigableElement& element : tempElements)
		{
			Vec3d pos = element.m_position;
			pos.x /= scaleX;
			pos.y /= scaleY;
			rOUT_elements.emplace_back(pos, element.m_node);
		}
	}
	CPickableObjectBase::GetNavigableElements(rOUT_elements);
}

Vec3d CPickableObjectBuildingBlocksCanvas2D::OnTransformObjectPosition(Vec3d objectPosition) const
{
	const float width = m_rRootNode->GetSize().x;
	const float height = m_rRootNode->GetSize().y;
	const float hostAspect = m_rRootNode->GetEnvironment()->GetHostAspectRatio();
	if (width <= 0.0f)
	{
		const IEntityPtr hostPtr = m_rInstance->GetHostPtr();
		CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s canvas hosted by %s has invalid dimensions:\nwidth = %f, height = %f, aspectRatio = %f", "CPickableObjectBuildingBlocksCanvas2D::OnTransformObjectPosition", hostPtr->GetName(), width, height, hostAspect);
		return Vec3d(0.0, 0.0, 0.0);
	}
	const double scaleX = static_cast<double>(m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).x / ((width / height) / hostAspect) * width);
	const double scaleY = static_cast<double>(height * m_rRootNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(1)).y);
	objectPosition.x /= scaleX;
	objectPosition.y /= scaleY;
	return objectPosition;
}

bool CPickableObjectBuildingBlocksCanvas2D::HasHoverFriction(Vec3& rOUT_elementSize, bool& rOUT_bHoverStateEnabled) const
{
	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> sceneNodes;
	GetNodeList(m_rRootNode, sceneNodes, 1, true, true);
	for (std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>>::reverse_iterator it = sceneNodes.rbegin(); it != sceneNodes.rend(); ++it)
	{
		CBuildingBlocks_SceneNode* pNode = *it;
		if (pNode->GetIsHoverFrictionEnabled())
		{
			if (pNode->GetPickableObject() == nullptr || pNode->CalculatePointOver(Vec3(m_cursorPos.x, m_cursorPos.y, 0.0f), nullptr))
			{
				rOUT_elementSize = pNode->GetHoverFrictionSize();
				rOUT_bHoverStateEnabled = pNode->GetIsVirtualCursorHoverStateEnabled();
				return true;
			}
		}
	}
	if (std::shared_ptr<SBuildingBlocks_SceneNodeWrapper> pLastPicked = m_pLastPickedNode.lock())
	{
		CBuildingBlocks_SceneNode* pNode = pLastPicked->m_rValue;
		if (pNode->GetIsHoverFrictionEnabled())
		{
			if (pNode->CreateTransform().Determinant() >= FLT_EPSILON)
			{
				rOUT_elementSize = pNode->GetHoverFrictionSize();
				rOUT_bHoverStateEnabled = pNode->GetIsVirtualCursorHoverStateEnabled();
				return true;
			}
		}
	}
	return false;
}

bool CPickableObjectBuildingBlocksCanvas2D::IsHeld() const
{
	if (std::shared_ptr<SBuildingBlocks_SceneNodeWrapper> pDownNode = m_pLastCursorDownNode.lock())
	{
		CBuildingBlocks_SceneNode* pNode = pDownNode->m_rValue;
		return pNode->CanBeHeld() && (pNode->GetIsLeftClicked() || pNode->GetIsRightClicked());
	}
	return false;
}

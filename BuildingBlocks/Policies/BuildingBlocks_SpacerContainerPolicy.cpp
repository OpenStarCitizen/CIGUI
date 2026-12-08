#include "StdAfx.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SpacerContainerPolicy.h"

#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/ITimer.h>
#include <algorithm>
#include <cfloat>
#include <cmath>

static const float fixedFrameRate = 1.0f / 60.0f;

CBuildingBlocks_SpacerContainerPolicy::CBuildingBlocks_SpacerContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_LayoutPolicyBase& rWidgetDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rWidgetDef)
	, m_pushSpeed(0.1f)
	, m_spacing(0.0f)
	, m_boundsScale(1.414f)
	, m_recoveryScale(0.9f)
	, m_useSphere(false)
	, m_frameTimeRemainder(0.0f)
	, m_isRecovering(false)
{
}

CBuildingBlocks_SpacerContainerPolicy::CBuildingBlocks_SpacerContainerPolicy(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const SBuildingBlocks_SpacerContainer& rWidgetDef)
	: CBuildingBlocks_LayoutBasePolicy(rSceneNode, rEnvironment, rWidgetDef)
	, m_pushSpeed(rWidgetDef.m_pushSpeed)
	, m_spacing(rWidgetDef.m_spacing)
	, m_boundsScale(rWidgetDef.m_boundsScale)
	, m_recoveryScale(rWidgetDef.m_recoveryScale)
	, m_useSphere(rWidgetDef.m_useSphere)
	, m_frameTimeRemainder(0.0f)
	, m_isRecovering(false)
{
}

bool CBuildingBlocks_SpacerContainerPolicy::PrepareUpdate()
{
	if (m_isRecovering)
	{
		m_rSceneNode.SetDirty(0x400u, false);
		return true;
	}

	for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (pChild->GetLocalIsActive() && pChild->GetLocalAffectsLayout() && pChild->IsDirty(0x19Cu))
		{
			m_rSceneNode.SetDirty(0x400u, false);
			return true;
		}
	}

	return true;
}

void CBuildingBlocks_SpacerContainerPolicy::ProcessLayout(uint8 autoSizeComputePass)
{
	if (autoSizeComputePass != 0)
	{
		return;
	}

	const uint32 frameID = gEnv->nMainFrameID;
	for (CBuildingBlocks_SceneNode* pChild = m_rSceneNode.m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (pChild->GetLocalIsActive() && pChild->GetLocalAffectsLayout())
		{
			const Vec3_tpl<float> size = pChild->CalculateSizeDimensions();
			if (fabsf(size.x) > FLT_EPSILON && fabsf(size.y) > FLT_EPSILON)
			{
				pChild->GetTranslation(ESceneNodeCoordinateSpace::Canvas);
				pChild->GetNamespace();

				std::vector<SLayoutItem>::iterator found = std::find_if(
					m_layoutItems.begin(),
					m_layoutItems.end(),
					[pChild](const SLayoutItem& item)
					{
						return item.m_pNode == pChild;
					});

				if (found == m_layoutItems.end())
				{
					m_layoutItems.emplace_back(Vec3_tpl<float>(ZERO), pChild, frameID);
					pChild->SetLayoutSize(size);
				}
				else
				{
					found->m_frameID = frameID;
				}
			}
		}
	}

	m_layoutItems.erase(
		std::remove_if(
			m_layoutItems.begin(),
			m_layoutItems.end(),
			[frameID](const SLayoutItem& item)
			{
				return item.m_frameID != frameID;
			}),
		m_layoutItems.end());

	m_isRecovering = false;
	if (m_layoutItems.empty())
	{
		return;
	}

	const float frameTime = static_cast<float>(gEnv->pTimer->GetFrameTime().GetSecondsAsDouble());
	const float totalTime = frameTime + m_frameTimeRemainder;
	const int numSteps = std::min(15, static_cast<int>(std::floor(totalTime / fixedFrameRate)));
	m_frameTimeRemainder = fmodf(totalTime, fixedFrameRate);

	if (numSteps > 0)
	{
		for (int step = 0; step < numSteps; ++step)
		{
			for (size_t i = 0; i < m_layoutItems.size(); ++i)
			{
				SLayoutItem& itemA = m_layoutItems[i];
				itemA.m_offset *= (1.0f - m_recoveryScale);

				for (size_t j = i + 1; j < m_layoutItems.size(); ++j)
				{
					SLayoutItem& itemB = m_layoutItems[j];
					if (m_useSphere)
					{
						if (itemA.m_pNode == nullptr)
						{
							cigHandleCodeAssertStaticMessage(
								"m_pNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_SpacerContainerPolicy.cpp:241;");
						}
						const Vec3_tpl<float> sizeA = itemA.m_pNode->GetSize();
						const float radiusA = sizeA.GetLength() * 0.5f * m_boundsScale;

						if (itemB.m_pNode == nullptr)
						{
							cigHandleCodeAssertStaticMessage(
								"m_pNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_SpacerContainerPolicy.cpp:241;");
						}
						const Vec3_tpl<float> sizeB = itemB.m_pNode->GetSize();
						const float radiusB = sizeB.GetLength() * 0.5f * m_boundsScale;

						const float combinedRadius = radiusB + radiusA + m_spacing;
						const Vec3_tpl<float> originB = itemB.CalcOrigin();
						const Vec3_tpl<float> originA = itemA.CalcOrigin();

						Vec3_tpl<float> delta = originA - originB;
						const float distSq = delta.GetLengthSquared();
						if (distSq > FLT_EPSILON)
						{
							delta.x += 0.01f;
						}

						const float dist = sqrt_tpl(distSq);
						if (dist < combinedRadius)
						{
							const Vec3_tpl<float> dir = delta.GetNormalizedSafe();
							const Vec3_tpl<float> push = dir * ((combinedRadius - dist) * 0.5f * m_pushSpeed);
							itemA.m_offset += push;
							itemB.m_offset -= push;
						}
					}
					else
					{
						const AABB_tpl<float> boundsA = itemA.CalcBounds(m_spacing, m_boundsScale);
						const AABB_tpl<float> boundsB = itemB.CalcBounds(m_spacing, m_boundsScale);

						if (boundsA.min.x <= boundsB.max.x
							&& boundsB.min.x <= boundsA.max.x
							&& boundsA.min.y <= boundsB.max.y
							&& boundsB.min.y <= boundsA.max.y)
						{
							const float overlapRight = boundsA.max.x - boundsB.min.x;
							const float overlapLeft = boundsB.max.x - boundsA.min.x;
							const float pushX = (overlapRight > overlapLeft) ? overlapLeft : -overlapRight;

							const float overlapTop = boundsA.max.y - boundsB.min.y;
							const float overlapBottom = boundsB.max.y - boundsA.min.y;
							const float pushY = (overlapTop > overlapBottom) ? overlapBottom : -overlapTop;

							if (fabsf(pushX) < fabsf(pushY))
							{
								const float deltaX = pushX * 0.5f * m_pushSpeed;
								itemA.m_offset.x += deltaX;
								itemB.m_offset.x -= deltaX;
							}
							else
							{
								const float deltaY = pushY * 0.5f * m_pushSpeed;
								itemA.m_offset.y += deltaY;
								itemB.m_offset.y -= deltaY;
							}
						}
					}
				}
			}
		}
	}

	for (const SLayoutItem& item : m_layoutItems)
	{
		m_isRecovering |= (item.m_offset.GetLengthSquared() > 0.001f);
		const Vec3_tpl<float> translation = item.m_pNode->GetTranslation(ESceneNodeCoordinateSpace::Canvas);
		item.m_pNode->SetLayoutPosition(translation + item.m_offset);
		const Vec3_tpl<float> size = item.m_pNode->CalculateSizeDimensions();
		item.m_pNode->SetLayoutSize(size);
	}
}

Vec3_tpl<float> CBuildingBlocks_SpacerContainerPolicy::SLayoutItem::CalcOrigin() const
{
	if (m_pNode == nullptr)
	{
		cigHandleCodeAssertStaticMessage(
			"m_pNode;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/Policies/BuildingBlocks_SpacerContainerPolicy.cpp:215;");
	}

	const Vec3_tpl<float> nodeSize = m_pNode->GetSize();
	const Vec3_tpl<float> nodePivot = m_pNode->GetPivot();
	const Vec3_tpl<float> translation = m_pNode->GetTranslation(ESceneNodeCoordinateSpace::Canvas);

	return Vec3_tpl<float>(
		(0.5f - nodePivot.x) * nodeSize.x + translation.x + m_offset.x,
		(0.5f - nodePivot.y) * nodeSize.y + translation.y + m_offset.y,
		(0.5f - nodePivot.z) * nodeSize.z + translation.z + m_offset.z);
}

AABB_tpl<float> CBuildingBlocks_SpacerContainerPolicy::SLayoutItem::CalcBounds(float spacing, float boundsScale) const
{
	const Vec3_tpl<float> pos = m_pNode->GetTranslation(ESceneNodeCoordinateSpace::Canvas) + m_offset;
	const Vec3_tpl<float> scaledSize = m_pNode->GetSize() * boundsScale;
	const Vec3_tpl<float> pivot = m_pNode->GetPivot();

	const Vec3_tpl<float> origin(
		pos.x - scaledSize.x * pivot.x,
		pos.y - scaledSize.y * pivot.y,
		pos.z - scaledSize.z * pivot.z);

	return AABB_tpl<float>(
		Vec3_tpl<float>(origin.x - spacing, origin.y - spacing, origin.z - spacing),
		Vec3_tpl<float>(
			origin.x + scaledSize.x + spacing,
			origin.y + scaledSize.y + spacing,
			origin.z + scaledSize.z + spacing));
}

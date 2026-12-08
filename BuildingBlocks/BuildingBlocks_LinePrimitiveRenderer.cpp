#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LinePrimitiveRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LineSceneNode.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryRenderer/RenderElements/IRenderPrimitive.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <ICIGUI/RuntimeImageTypes.h>

void CBuildingBlocks_LinePrimitiveRenderer::OnActivate()
{
	if (m_pPrim != nullptr)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_pPrim == nullptr;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_LinePrimitiveRenderer.cpp:104;[BuildingBlocks] : %s Already created primitive",
			"CBuildingBlocks_LinePrimitiveRenderer::OnActivate");
	}

	m_pPrim = new SPrimitiveLine();
	if (m_pPrim != nullptr)
	{
		m_pPrim->m_name = m_rSceneNode->m_rDef->m_name.c_str();
	}

	m_slot = m_rPrimitiveService->AddSlot(
		GetMaterialPath(),
		m_rSceneNode->m_rDef->m_layer,
		GetPreviewScene(),
		m_useUniqueSlot,
		static_cast<RuntimeImageSource::Enum>(0),
		0u,
		m_rSceneNode->DoesSortViaPivot(),
		true);
}

void CBuildingBlocks_LinePrimitiveRenderer::OnDeactivate()
{
	if (m_addedToService && m_pPrim != nullptr)
	{
		m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrim);
		m_addedToService = false;
	}

	m_rPrimitiveService->RemoveSlot(m_slot);

	delete m_pPrim;
	m_pPrim = nullptr;
}

void CBuildingBlocks_LinePrimitiveRenderer::OnUpdate()
{
	if (!IsPrimVisible())
	{
		if (m_addedToService && m_pPrim != nullptr)
		{
			m_rPrimitiveService->RemovePrimitive(m_slot, *m_pPrim);
			m_addedToService = false;
		}
		return;
	}

	const uint64 dirtyFlags = m_rSceneNode->GetDirtyFlags();
	if ((dirtyFlags & 0x195uLL) == 0)
	{
		return;
	}

	if (m_pPrim != nullptr)
	{
		const float pivotX = m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotX);
		const float pivotY = m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotY);
		const float pivotZ = m_rSceneNode->GetField(EBuildingBlocksNumberField::PivotZ);
		const float anchorX = m_rSceneNode->GetField(EBuildingBlocksNumberField::AnchorX);
		const float anchorY = m_rSceneNode->GetField(EBuildingBlocksNumberField::AnchorY);
		const float anchorZ = m_rSceneNode->GetField(EBuildingBlocksNumberField::AnchorZ);
		const float strokeWidth = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth);
		const ColorB strokeColor = m_rSceneNode->GetField(EBuildingBlocksColorField::StrokeColor);

		ColorF colorF = BuildingBlocks_GammaToLinear(strokeColor);
		colorF.a *= GetAlpha();

		if (CBuildingBlocks_SceneNode* const pTargetWidget = m_rLineNode->GetTargetWidget())
		{
			if (pTargetWidget->GetDependencyID() >= m_rLineNode->GetDependencyID())
			{
				pTargetWidget->CalculateTransformTree();
				pTargetWidget->CleanDirty(4uLL);
			}
		}

		const Vec3 size = m_rSceneNode->GetSize();
		const Vec3 anchorOffset(-anchorX * size.x, -anchorY * size.y, -anchorZ * size.z);
		const Vec3 pivotOffset(pivotX * size.x, pivotY * size.y, pivotZ * size.z);
		const Vec3 startLocalPos = (m_rLineNode->GetTargetWidget() != nullptr)
			? Vec3(0.0f, 0.0f, 0.0f)
			: (anchorOffset + pivotOffset);
		const Vec3 endLocalPos = m_rLineNode->GetEndPos();

		const Vec3 scale = m_rSceneNode->GetScale(ESceneNodeCoordinateSpace::World);
		const Quat rotation = m_rSceneNode->GetRotation(ESceneNodeCoordinateSpace::World);
		const Vec3 translation = m_rSceneNode->GetTranslation(ESceneNodeCoordinateSpace::World);
		const Matrix34 nodeMatrix(scale, rotation, translation);
		const Matrix34 sceneMatrix(GetPreviewScene().GetTransform());
		const Matrix34 worldMatrix = sceneMatrix * nodeMatrix;

		const Vec3 startWorldPos = worldMatrix.TransformPoint(startLocalPos);
		const Vec3 endWorldPos = worldMatrix.TransformPoint(endLocalPos);
		const Matrix33 orientationMatrix(worldMatrix);
		if (!orientationMatrix.IsValid())
		{
			cigHandleCodeAssertStaticMessage(
				"m.IsValid();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\Cry_Matrix33.h:182;");
		}

		m_pPrim->SetOrientation(orientationMatrix, startWorldPos, endWorldPos);
		m_pPrim->m_fWidth = strokeWidth;
		m_pPrim->m_vCenter = (startWorldPos + endWorldPos) * 0.5f;
		m_pPrim->m_uColor = colorF.pack_abgr8888();

		OnRefreshUVs();
		if (m_rLineNode->GetTargetWidget() != nullptr && strokeWidth > 0.0f)
		{
			m_pPrim->m_vUvSize.x *= (endWorldPos - startWorldPos).GetLength() / strokeWidth;
		}

		m_pPrim->m_shouldFaceCamera = m_rLineNode->m_rLineDef->m_primitiveFacesCamera;
		m_pPrim->m_shouldBeFixedWidth = m_rLineNode->m_rLineDef->m_primitiveFixedWidth;
	}

	if (!m_addedToService && m_pPrim != nullptr)
	{
		m_rPrimitiveService->AddPrimitive(m_slot, *m_pPrim);
		m_addedToService = true;
	}
}

void CBuildingBlocks_LinePrimitiveRenderer::OnRefreshUVs()
{
	if (m_pPrim != nullptr)
	{
		m_pPrim->m_vUvStart.x = m_rSceneNode->GetField(EBuildingBlocksNumberField::UStart);
		m_pPrim->m_vUvStart.y = m_rSceneNode->GetField(EBuildingBlocksNumberField::VStart);
		m_pPrim->m_vUvSize = m_rLineNode->GetUVSize();
	}
}

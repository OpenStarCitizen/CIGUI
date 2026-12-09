#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_ImageSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_ImageFlashRenderer.h"
#include "BuildingBlocks/BuildingBlocks_ImagePaintRenderer.h"
#include "CIGUI.h"
#include "InputFocusManager.h"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_FlashService.h"
#include <ICIGUI/IInputFocusManager.h>
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <cfloat>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_ImageSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_ImageSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_ImageSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_ImageSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_ImageSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_ImageSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_ImageSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_ImageSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();

		static SRecordCreator<SBuildingBlocks_ColorPicker> colorPickerCreator;
		static SDataCoreFieldDesc colorPickerDefs[] =
		{
			SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("markerNodeDef", offsetof(SBuildingBlocks_ColorPicker, m_markerNodeDef)),
			SDataCoreFieldDesc::Create<DCString>("anchorXVariableURL", offsetof(SBuildingBlocks_ColorPicker, m_anchorXVariableURL)),
			SDataCoreFieldDesc::Create<DCString>("anchorYVariableURL", offsetof(SBuildingBlocks_ColorPicker, m_anchorYVariableURL)),
			SDataCoreFieldDesc::Create<DCString>("outputColorVariableURL", offsetof(SBuildingBlocks_ColorPicker, m_outputColorVariableURL)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_ColorPicker::TypeName(),
			&colorPickerCreator,
			colorPickerDefs,
			4u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_ColorPicker));

		static SRecordCreator<SBuildingBlocks_WidgetImageDef> imageDefCreator;
		static SDataCoreFieldDesc imageDefDefs[] =
		{
			SDataCoreFieldDesc::Create<DCString>("imagePath", offsetof(SBuildingBlocks_WidgetImageDef, m_imagePath)),
			SDataCoreFieldDesc::Create<DataCoreArray<SBuildingBlocks_ColorPicker>>("colorPickers", offsetof(SBuildingBlocks_WidgetImageDef, m_colorPickers)),
			SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("color", offsetof(SBuildingBlocks_WidgetImageDef, m_colorTransform)),
			SDataCoreFieldDesc::Create<DCString>("colorPickerHandleIndexURL", offsetof(SBuildingBlocks_WidgetImageDef, m_colorPickerHandleIndexURL)),
			SDataCoreFieldDesc::Create<EBuildingBlocks_ImageScalingMethod::Enum>("imageScalingMethod", offsetof(SBuildingBlocks_WidgetImageDef, m_imageScalingMethod)),
			SDataCoreFieldDesc::Create<uint32>("colorSearchStepX", offsetof(SBuildingBlocks_WidgetImageDef, m_colorSearchStepX)),
			SDataCoreFieldDesc::Create<uint32>("colorSearchStepY", offsetof(SBuildingBlocks_WidgetImageDef, m_colorSearchStepY)),
			SDataCoreFieldDesc::Create<float>("containPositionX", offsetof(SBuildingBlocks_WidgetImageDef, m_containPositionX)),
			SDataCoreFieldDesc::Create<float>("containPositionY", offsetof(SBuildingBlocks_WidgetImageDef, m_containPositionY)),
			SDataCoreFieldDesc::Create<bool>("flipH", offsetof(SBuildingBlocks_WidgetImageDef, m_flipHorizontal)),
			SDataCoreFieldDesc::Create<bool>("flipV", offsetof(SBuildingBlocks_WidgetImageDef, m_flipVertical)),
			SDataCoreFieldDesc::Create<float>("colorPickerStepSizeX", offsetof(SBuildingBlocks_WidgetImageDef, m_colorPickerStepSizeX)),
			SDataCoreFieldDesc::Create<float>("colorPickerStepSizeY", offsetof(SBuildingBlocks_WidgetImageDef, m_colorPickerStepSizeY)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_WidgetImageDef::TypeName(),
			&imageDefCreator,
			imageDefDefs,
			13u,
			SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
			true,
			sizeof(SBuildingBlocks_WidgetImageDef));
	}
};

static _CBuildingBlocks_ImageSceneNode_AutoRegister s___CBuildingBlocks_ImageSceneNode_AutoRegister;

void SBuildingBlocks_WidgetImageDef::PostLoad()
{
	SBuildingBlocks_WidgetDisplayBaseDef::PostLoad();
	m_validImagePath = BuildingBlocksImageHelper::MakeValidImagePath(m_imagePath.c_str()).c_str();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetImageDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_ImageSceneNode(*this, rEnvironment, rNamespaceURL);
}

void SBuildingBlocks_WidgetImageDef::ClearCloneTarget()
{
	for (SBuildingBlocks_ColorPicker& picker : m_colorPickers)
	{
		picker.m_markerNodeDef = DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>();
	}
}

void SBuildingBlocks_WidgetImageDef::GetClonedTargets(std::vector<const SBuildingBlocks_WidgetBaseDef*>& rTargets) const
{
	SBuildingBlocks_WidgetDisplayBaseDef::GetClonedTargets(rTargets);
	for (const SBuildingBlocks_ColorPicker& picker : m_colorPickers)
	{
		if (picker.m_markerNodeDef)
		{
			rTargets.push_back(picker.m_markerNodeDef.get());
		}
	}
}

void CBuildingBlocks_ImageSceneNode::StaticInitialize()
{
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::ImageFlipHorizontal] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localFlipHorizontal), 0x400000uLL, 0, 0, 0, 0, 0);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::ImageFlipVertical] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localFlipVertical), 0x400000uLL, 0, 0, 0, 0, 0);

	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::ImageScalingBehavior] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localImageScalingMethod), 0x80000uLL, 0, 0, 0, 0, 0);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgContainPositionX] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localContainPositionX), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SvgContainPositionY] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localContainPositionY), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ImageColorPickerStepSizeX] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localColorPickerStepSizeX), 0x80000uLL, 0, 0, 0, 0, 0);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ImageColorPickerStepSizeY] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localColorPickerStepSizeY), 0x80000uLL, 0, 0, 0, 0, 0);

	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ImagePath] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localImagePath), 0x180000uLL, 0, 0, 0, 0, 0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ImageColorPickerOutputColorURL0] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localColorVariableURL0), 0x800000uLL, 0, 0, 0, 0, 0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ImageColorPickerAnchorXURL0] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localAnchorXURL0), 0x1000000uLL, 0, 0, 0, 0, 0);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::ImageColorPickerAnchorYURL0] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localAnchorYURL0), 0x1000000uLL, 0, 0, 0, 0, 0);

	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::FillColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localColor), 0x200000uLL, 0, 0, 0, 0, 0);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::StrokeColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_ImageSceneNode, m_localColor), 0x200000uLL, 0, 0, 0, 0, 0);
}

CBuildingBlocks_ImageSceneNode::CBuildingBlocks_ImageSceneNode(
	const SBuildingBlocks_WidgetImageDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rImageDef(&rDef)
	, m_localColor(BuildingBlocks_GetColorFromDef(rDef.m_colorTransform, rEnvironment))
	, m_localImagePath(rDef.m_imagePath.c_str())
	, m_localContainPositionX(rDef.m_containPositionX)
	, m_localContainPositionY(rDef.m_containPositionY)
	, m_localColorPickerStepSizeX(rDef.m_colorPickerStepSizeX)
	, m_localColorPickerStepSizeY(rDef.m_colorPickerStepSizeY)
	, m_localImageScalingMethod(static_cast<int64>(rDef.m_imageScalingMethod))
	, m_localFlipHorizontal(rDef.m_flipHorizontal)
	, m_localFlipVertical(rDef.m_flipVertical)
	, m_isActivated(false)
{
	if (!rDef.m_colorPickers.empty())
	{
		m_localAnchorXURL0 = rDef.m_colorPickers[0].m_anchorXVariableURL.c_str();
		m_localAnchorYURL0 = rDef.m_colorPickers[0].m_anchorYVariableURL.c_str();
		m_localColorVariableURL0 = rDef.m_colorPickers[0].m_outputColorVariableURL.c_str();
	}
}

bool CBuildingBlocks_ImageSceneNode::CanMultiSelect() const
{
	return m_colorPick.m_handles.size() > 1;
}

bool CBuildingBlocks_ImageSceneNode::GetIsNavigable() const
{
	return !m_rImageDef->m_colorPickers.empty();
}

bool CBuildingBlocks_ImageSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	if (m_rDef->m_interactions.m_blocksNavigation
		|| GetField(EBuildingBlocksBooleanField::Disabled)
		|| !HasBoolFlag(2u))
	{
		return false;
	}

	for (const SColorPick::SHandle& rHandle : m_colorPick.m_handles)
	{
		const CBuildingBlocks_SceneNode* const pNode = rHandle.m_pSceneNode;
		const Matrix34 transform(
			pNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(0)),
			pNode->GetRotation(static_cast<ESceneNodeCoordinateSpace>(0)),
			pNode->GetTranslation(static_cast<ESceneNodeCoordinateSpace>(0)));
		if (transform.Determinant() < FLT_EPSILON)
		{
			return false;
		}
		const Vec3 handlePos = transform.TransformPoint(pNode->GetSize() * 0.5f);
		rOUT_elements.emplace_back(handlePos, this);
	}
	return true;
}

bool CBuildingBlocks_ImageSceneNode::CanBeHeld() const
{
	return m_rDef->m_interactions.m_canInteract && !m_colorPick.m_handles.empty();
}

void CBuildingBlocks_ImageSceneNode::OnSizeChange(const Vec3& rPreviousSize)
{
	SetDirty(0x80000uLL);
}

void CBuildingBlocks_ImageSceneNode::OnPreUpdate()
{
	CBuildingBlocks_SceneNode::OnPreUpdate();

	IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr;
	if (pVariableService == nullptr)
	{
		return;
	}

	if (!m_colorPick.m_handles.empty() && !HasBoolFlag(0x18000000u))
	{
		SColorPick::SHandle& firstHandle = m_colorPick.m_handles[0];
		if (IsDirty(0x800000uLL))
		{
			if (firstHandle.m_colorVariableURL.IsValid())
			{
				pVariableService->RemoveVariableListener(firstHandle.m_colorVariableURL, this, true);
			}
			firstHandle.m_colorVariableURL = Bindings_CreateRelativePathURL(
				m_namespaceURL,
				GetField(EBuildingBlocksStringField::ImageColorPickerOutputColorURL0).c_str());
			if (firstHandle.m_colorVariableURL.IsValid())
			{
				pVariableService->AddVariableListener(firstHandle.m_colorVariableURL, this);
			}
		}

		if (IsDirty(0x1000000uLL))
		{
			if (firstHandle.m_anchorXURL.IsValid())
			{
				pVariableService->RemoveVariableListener(firstHandle.m_anchorXURL, this, true);
			}
			firstHandle.m_anchorXURL = Bindings_CreateRelativePathURL(
				m_namespaceURL,
				GetField(EBuildingBlocksStringField::ImageColorPickerAnchorXURL0).c_str());
			if (firstHandle.m_anchorXURL.IsValid())
			{
				pVariableService->AddVariableListener(firstHandle.m_anchorXURL, this);
			}

			if (firstHandle.m_anchorYURL.IsValid())
			{
				pVariableService->RemoveVariableListener(firstHandle.m_anchorYURL, this, true);
			}
			firstHandle.m_anchorYURL = Bindings_CreateRelativePathURL(
				m_namespaceURL,
				GetField(EBuildingBlocksStringField::ImageColorPickerAnchorYURL0).c_str());
			if (firstHandle.m_anchorYURL.IsValid())
			{
				pVariableService->AddVariableListener(firstHandle.m_anchorYURL, this);
			}
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnCursorMove(const Vec3& rPos, IEntityPtr userPtr)
{
	if (m_buttonDown != 0 && !m_colorPick.m_handles.empty())
	{
		UpdateColor();
	}
}

void CBuildingBlocks_ImageSceneNode::OnButtonDown(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
{
	if (m_colorPick.m_handles.empty())
	{
		return;
	}

	m_colorPick.m_selectedHandleIndex = -1;
	float bestDistSq = FLT_MAX;
	for (size_t i = 0; i < m_colorPick.m_handles.size(); ++i)
	{
		const CBuildingBlocks_SceneNode* const pHandleNode = m_colorPick.m_handles[i].m_pSceneNode;
		const float dx = pHandleNode->GetField(EBuildingBlocksNumberField::AnchorX) - m_normalisedCursorPos.x;
		const float dy = pHandleNode->GetField(EBuildingBlocksNumberField::AnchorY) - m_normalisedCursorPos.y;
		const float distSq = dx * dx + dy * dy;
		if (distSq < bestDistSq)
		{
			bestDistSq = distSq;
			m_colorPick.m_selectedHandleIndex = static_cast<int64>(i);
		}
	}

	if (m_colorPick.m_selectedHandleIndex != -1 && m_colorPick.m_selectedHandleIndexURL.IsValid())
	{
		if (IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService())
		{
			pVarService->RequestModifyVariable(
				m_colorPick.m_selectedHandleIndexURL,
				m_pEnvironment->GetUserPtr(),
				m_colorPick.m_selectedHandleIndex,
				true);
		}
	}

	if (!m_isActivated && m_colorPick.m_selectedHandleIndex != -1)
	{
		SColorPick::SHandle& rHandle = m_colorPick.m_handles[static_cast<size_t>(m_colorPick.m_selectedHandleIndex)];
		Vec2 localCursorPos = m_normalisedCursorPos;
		if (const SBuildingBlocks_ShapeBase* const pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
		{
			pShape->RestrictCursor(localCursorPos, Development_GetAssetName());
		}

		IBindingsVariableService* const pVarService = m_pEnvironment->GetVariableService();
		const ColorB newCol = GetColorUnderCursor(localCursorPos);

		if (!rHandle.m_colorVariableURL.IsValid())
		{
			rHandle.m_pSceneNode->SetField(EBuildingBlocksColorField::FillColor, newCol, static_cast<EFieldModifyReason::Enum>(1));
		}
		else if (pVarService != nullptr)
		{
			const int64 packedColor = static_cast<int64>(
				(static_cast<uint32>(newCol.a) << 24)
				| (static_cast<uint32>(newCol.b) << 16)
				| (static_cast<uint32>(newCol.g) << 8)
				| static_cast<uint32>(newCol.r));
			pVarService->RequestModifyVariable(rHandle.m_colorVariableURL, m_pEnvironment->GetUserPtr(), packedColor, true);
		}

		if (!rHandle.m_anchorXURL.IsValid())
		{
			rHandle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorX, localCursorPos.x, static_cast<EFieldModifyReason::Enum>(1));
		}
		else if (pVarService != nullptr)
		{
			pVarService->RequestModifyVariable(rHandle.m_anchorXURL, m_pEnvironment->GetUserPtr(), localCursorPos.x);
		}

		if (!rHandle.m_anchorYURL.IsValid())
		{
			rHandle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorY, localCursorPos.y, static_cast<EFieldModifyReason::Enum>(1));
		}
		else if (pVarService != nullptr)
		{
			pVarService->RequestModifyVariable(rHandle.m_anchorYURL, m_pEnvironment->GetUserPtr(), localCursorPos.y);
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnButtonUp(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
{
	CBuildingBlocks_SceneNode::OnButtonUp(buttonId, rPos, userPtr);
}

void CBuildingBlocks_ImageSceneNode::OnClearNamespace()
{
	if (m_colorPick.m_handles.empty())
	{
		return;
	}

	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		for (SColorPick::SHandle& handle : m_colorPick.m_handles)
		{
			if (handle.m_colorVariableURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_colorVariableURL, this, true);
				handle.m_colorVariableURL.Reset();
			}
			if (handle.m_anchorXURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorXURL, this, true);
				handle.m_anchorXURL.Reset();
			}
			if (handle.m_anchorYURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorYURL, this, true);
				handle.m_anchorYURL.Reset();
			}
		}
	}

	m_colorPick.m_handles.clear();
}

void CBuildingBlocks_ImageSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	if (m_rImageDef->m_colorPickers.empty() || !m_colorPick.m_handles.empty())
	{
		return;
	}

	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	m_colorPick.m_selectedHandleIndexURL = Bindings_CreateRelativePathURL(
		rNamespaceURL,
		m_rImageDef->m_colorPickerHandleIndexURL.c_str());

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> foundChildren;
	foundChildren.reserve(m_rImageDef->m_colorPickers.size());
	for (const SBuildingBlocks_ColorPicker& picker : m_rImageDef->m_colorPickers)
	{
		foundChildren.push_back(GetChildSceneNodeFromDef(picker.m_markerNodeDef.get()));
	}

	m_colorPick.m_handles.reserve(m_rImageDef->m_colorPickers.size());
	for (size_t i = 0; i < m_rImageDef->m_colorPickers.size(); ++i)
	{
		const SBuildingBlocks_ColorPicker& picker = m_rImageDef->m_colorPickers[i];
		CBuildingBlocks_SceneNode* pNode = foundChildren[i];
		if (pNode == nullptr && picker.m_markerNodeDef)
		{
			pNode = m_pEnvironment->CreateNode(
				picker.m_markerNodeDef.get(),
				this,
				rNamespaceURL,
				true);
		}
		if (pNode != nullptr)
		{
			SColorPick::SHandle handle;
			handle.m_pSceneNode = pNode;
			handle.m_colorVariableURL = Bindings_CreateRelativePathURL(rNamespaceURL, picker.m_outputColorVariableURL.c_str());
			handle.m_anchorXURL = Bindings_CreateRelativePathURL(rNamespaceURL, picker.m_anchorXVariableURL.c_str());
			handle.m_anchorYURL = Bindings_CreateRelativePathURL(rNamespaceURL, picker.m_anchorYVariableURL.c_str());
			m_colorPick.m_handles.push_back(handle);

			if (pVariableService != nullptr)
			{
				const SColorPick::SHandle& added = m_colorPick.m_handles.back();
				if (added.m_anchorXURL.IsValid())
				{
					pVariableService->AddVariableListener(added.m_anchorXURL, this);
				}
				if (added.m_anchorYURL.IsValid())
				{
					pVariableService->AddVariableListener(added.m_anchorYURL, this);
				}
				if (added.m_colorVariableURL.IsValid())
				{
					pVariableService->AddVariableListener(added.m_colorVariableURL, this);
				}
			}
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnSetFocused(bool bFocused)
{
	if (!bFocused)
	{
		return;
	}

	float bestDistSq = FLT_MAX;
	for (size_t i = 0; i < m_colorPick.m_handles.size(); ++i)
	{
		const CBuildingBlocks_SceneNode* const pHandleNode = m_colorPick.m_handles[i].m_pSceneNode;
		const float dx = pHandleNode->GetField(EBuildingBlocksNumberField::AnchorX) - m_normalisedCursorPos.x;
		const float dy = pHandleNode->GetField(EBuildingBlocksNumberField::AnchorY) - m_normalisedCursorPos.y;
		const float distSq = dx * dx + dy * dy;
		if (distSq < bestDistSq)
		{
			m_colorPick.m_selectedHandleIndex = static_cast<int64>(i);
			bestDistSq = distSq;
			g_pCIGUI->GetInputFocusManager()->SetFocusPosition(CalcScreenPosition());
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnKilled()
{
	if (IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService())
	{
		for (const SColorPick::SHandle& handle : m_colorPick.m_handles)
		{
			if (handle.m_colorVariableURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_colorVariableURL, this, true);
			}
			if (handle.m_anchorXURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorXURL, this, true);
			}
			if (handle.m_anchorYURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorYURL, this, true);
			}
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	for (SColorPick::SHandle& handle : m_colorPick.m_handles)
	{
		if (handle.m_pSceneNode == nullptr)
		{
			continue;
		}

		if (rVariable.GetURL() == handle.m_colorVariableURL)
		{
			const int64 packed = rVariable.AsInteger();
			const ColorB newCol(
				static_cast<uint8>(packed & 0xFF),
				static_cast<uint8>((packed >> 8) & 0xFF),
				static_cast<uint8>((packed >> 16) & 0xFF),
				static_cast<uint8>((packed >> 24) & 0xFF));
			handle.m_pSceneNode->SetField(EBuildingBlocksColorField::FillColor, newCol, static_cast<EFieldModifyReason::Enum>(1));

			if (!m_isActivated && HasBoolFlag(0x200000u) && packed > 0 && m_buttonDown == 0)
			{
				const Vec2 testCursor = GetCursorPosFromColor(newCol);
				if (std::abs(testCursor.x) > 0.0f && std::abs(testCursor.y) > 0.0f)
				{
					handle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorX, testCursor.x, static_cast<EFieldModifyReason::Enum>(1));
					handle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorY, testCursor.y, static_cast<EFieldModifyReason::Enum>(1));
				}
			}
		}
		else
		{
			Vec2 anchor(
				handle.m_pSceneNode->GetField(EBuildingBlocksNumberField::AnchorX),
				handle.m_pSceneNode->GetField(EBuildingBlocksNumberField::AnchorY));

			if (rVariable.GetURL() == handle.m_anchorXURL)
			{
				anchor.x = static_cast<float>(rVariable.AsNumber());
			}
			else if (rVariable.GetURL() == handle.m_anchorYURL)
			{
				anchor.y = static_cast<float>(rVariable.AsNumber());
			}

			if (const SBuildingBlocks_ShapeBase* const pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
			{
				pShape->RestrictCursor(anchor, Development_GetAssetName());
			}

			handle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorX, anchor.x, static_cast<EFieldModifyReason::Enum>(1));
			handle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorY, anchor.y, static_cast<EFieldModifyReason::Enum>(1));

			const ColorB newCol = GetColorUnderCursor(anchor);
			if (handle.m_colorVariableURL.IsValid() && pVariableService != nullptr)
			{
				const int64 packedColor = static_cast<int64>(
					(static_cast<uint32>(newCol.a) << 24)
					| (static_cast<uint32>(newCol.b) << 16)
					| (static_cast<uint32>(newCol.g) << 8)
					| static_cast<uint32>(newCol.r));
				pVariableService->RequestModifyVariable(
					handle.m_colorVariableURL,
					m_pEnvironment->GetUserPtr(),
					packedColor,
					true);
			}
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnPreCullChildrenNodes()
{
	OnClearNamespace();
}

void CBuildingBlocks_ImageSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnUncullChildrenNodes();
	OnSetNamespace(m_namespaceURL);
}

void CBuildingBlocks_ImageSceneNode::OnUIAction(EGameActions::Enum actionId, int activationMode, float value)
{
	if (!HasBoolFlag(0x200u))
	{
		return;
	}

	if (actionId == EGameActions::ui_select)
	{
		if (m_isActivated)
		{
			Activate(false);
			m_pEnvironment->IncrementFocus(false);
		}
		else
		{
			Activate(true);
		}
		return;
	}

	if (actionId == EGameActions::ui_back)
	{
		if (m_isActivated)
		{
			Activate(false);
		}
		return;
	}

	if (actionId == EGameActions::ui_left)
	{
		if (m_normalisedCursorPos.x <= 0.0f)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		m_normalisedCursorPos.x = std::max(0.0f, m_normalisedCursorPos.x - GetField(EBuildingBlocksNumberField::ImageColorPickerStepSizeX));
		UpdateColor();
		return;
	}

	if (actionId == EGameActions::ui_right)
	{
		if (m_normalisedCursorPos.x >= 1.0f)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		m_normalisedCursorPos.x = std::min(1.0f, m_normalisedCursorPos.x + GetField(EBuildingBlocksNumberField::ImageColorPickerStepSizeX));
		UpdateColor();
		return;
	}

	if (actionId == EGameActions::ui_up)
	{
		if (m_normalisedCursorPos.y <= 0.0f)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		m_normalisedCursorPos.y = std::max(0.0f, m_normalisedCursorPos.y - GetField(EBuildingBlocksNumberField::ImageColorPickerStepSizeY));
		UpdateColor();
		return;
	}

	if (actionId == EGameActions::ui_down)
	{
		if (m_normalisedCursorPos.y >= 1.0f)
		{
			g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
			return;
		}
		m_normalisedCursorPos.y = std::min(1.0f, m_normalisedCursorPos.y + GetField(EBuildingBlocksNumberField::ImageColorPickerStepSizeY));
		UpdateColor();
	}
}

uint64 CBuildingBlocks_ImageSceneNode::GetInitialNonDirtyFlags() const
{
	return 33048576uLL;
}

uint64 CBuildingBlocks_ImageSceneNode::GetDirtyFlagsWhenActivated() const
{
	return 33030608uLL;
}

IBuildingBlocksRenderer* CBuildingBlocks_ImageSceneNode::CreateFlashRenderer(IBuildingBlocksFlashService& rFlashService)
{
	return new CBuildingBlocks_ImageFlashRenderer(*this, rFlashService);
}

IBuildingBlocksRenderer* CBuildingBlocks_ImageSceneNode::CreatePaintRenderer(IEntityComponentUIPaintRenderNode& rRenderNode)
{
	return new CBuildingBlocks_ImagePaintRenderer(*this, rRenderNode);
}

uint8 CBuildingBlocks_ImageSceneNode::GetSupportedRenderers() const
{
	return 12u;
}

bool CBuildingBlocks_ImageSceneNode::IsWithinShapeBounds(const Vec2& rNormalisedCursorPos) const
{
	if (!m_rImageDef->m_colorPickers.empty())
	{
		return true;
	}
	if (const SBuildingBlocks_ShapeBase* const pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
	{
		return pShape->CursorInBounds(rNormalisedCursorPos, m_rDef->m_name.c_str());
	}
	return true;
}

Vec2 CBuildingBlocks_ImageSceneNode::CalcScreenPosition() const
{
	if (m_colorPick.m_selectedHandleIndex >= 0
		&& static_cast<size_t>(m_colorPick.m_selectedHandleIndex) < m_colorPick.m_handles.size())
	{
		const CBuildingBlocks_SceneNode* const pHandleNode = m_colorPick.m_handles[static_cast<size_t>(m_colorPick.m_selectedHandleIndex)].m_pSceneNode;
		const Matrix34 transform(
			pHandleNode->GetScale(static_cast<ESceneNodeCoordinateSpace>(0)),
			pHandleNode->GetRotation(static_cast<ESceneNodeCoordinateSpace>(0)),
			pHandleNode->GetTranslation(static_cast<ESceneNodeCoordinateSpace>(0)));
		if (transform.Determinant() < FLT_EPSILON)
		{
			return Vec2(0.0f, 0.0f);
		}

		const Vec3 centerPos = transform.TransformPoint(pHandleNode->GetSize() * 0.5f);
		for (const CBuildingBlocks_SceneNode* pNode = this; pNode != nullptr; pNode = pNode->m_parentNode)
		{
			if (pNode->m_pPickableObject != nullptr)
			{
				const Vec3d screenPos = pNode->m_pPickableObject->TransformObjectPosition(Vec3d(centerPos));
				return Vec2(static_cast<float>(screenPos.x), static_cast<float>(screenPos.y));
			}
		}

		if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
		{
			if (const IPickableObject* const pCanvasPickable = pFlashService->GetPickableObject())
			{
				const Vec3d screenPos = const_cast<IPickableObject*>(pCanvasPickable)->TransformObjectPosition(Vec3d(centerPos));
				return Vec2(static_cast<float>(screenPos.x), static_cast<float>(screenPos.y));
			}
		}
	}

	return Vec2(m_cachedTranslation.x, m_cachedTranslation.y);
}

void CBuildingBlocks_ImageSceneNode::Activate(bool activate)
{
	m_isActivated = activate;
	g_pCIGUI->GetInputFocusManager()->SetDpadNavigationEnabled(!activate, m_rDef->m_name.c_str());
	if (m_isActivated)
	{
		OnButtonDown(0, Vec3(ZERO), IEntityPtr());
		if (m_colorPick.m_selectedHandleIndex >= 0
			&& static_cast<size_t>(m_colorPick.m_selectedHandleIndex) < m_colorPick.m_handles.size())
		{
			if (const CBuildingBlocks_SceneNode* const pHandleNode = m_colorPick.m_handles[static_cast<size_t>(m_colorPick.m_selectedHandleIndex)].m_pSceneNode)
			{
				m_normalisedCursorPos.x = pHandleNode->GetField(EBuildingBlocksNumberField::AnchorX);
				m_normalisedCursorPos.y = pHandleNode->GetField(EBuildingBlocksNumberField::AnchorY);
			}
		}
	}
}

void CBuildingBlocks_ImageSceneNode::UpdateColor()
{
	if (m_colorPick.m_selectedHandleIndex < 0
		|| static_cast<size_t>(m_colorPick.m_selectedHandleIndex) >= m_colorPick.m_handles.size())
	{
		return;
	}

	Vec2 localCursorPos = m_normalisedCursorPos;
	if (const SBuildingBlocks_ShapeBase* const pShape = m_rDef->m_interactions.m_boundRestrictionShape.get())
	{
		pShape->RestrictCursor(localCursorPos, Development_GetAssetName());
	}

	SColorPick::SHandle& handle = m_colorPick.m_handles[static_cast<size_t>(m_colorPick.m_selectedHandleIndex)];
	IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr;

	const ColorB newCol = GetColorUnderCursor(localCursorPos);
	if (!handle.m_colorVariableURL.IsValid())
	{
		if (handle.m_pSceneNode != nullptr)
		{
			handle.m_pSceneNode->SetField(EBuildingBlocksColorField::FillColor, newCol, static_cast<EFieldModifyReason::Enum>(1));
		}
	}
	else if (pVariableService != nullptr)
	{
		const int64 packedColor = static_cast<int64>(
			(static_cast<uint32>(newCol.a) << 24)
			| (static_cast<uint32>(newCol.b) << 16)
			| (static_cast<uint32>(newCol.g) << 8)
			| static_cast<uint32>(newCol.r));
		pVariableService->RequestModifyVariable(handle.m_colorVariableURL, m_pEnvironment->GetUserPtr(), packedColor, true);
	}

	if (!handle.m_anchorXURL.IsValid())
	{
		if (handle.m_pSceneNode != nullptr)
		{
			handle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorX, localCursorPos.x, static_cast<EFieldModifyReason::Enum>(1));
		}
	}
	else if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(handle.m_anchorXURL, m_pEnvironment->GetUserPtr(), localCursorPos.x);
	}

	if (!handle.m_anchorYURL.IsValid())
	{
		if (handle.m_pSceneNode != nullptr)
		{
			handle.m_pSceneNode->SetField(EBuildingBlocksNumberField::AnchorY, localCursorPos.y, static_cast<EFieldModifyReason::Enum>(1));
		}
	}
	else if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(handle.m_anchorYURL, m_pEnvironment->GetUserPtr(), localCursorPos.y);
	}
}

ColorB CBuildingBlocks_ImageSceneNode::GetColorUnderCursor(const Vec2& rPos) const
{
	if (m_pRenderer != nullptr && HasBoolFlag(0x20000u))
	{
		Color_tpl<float> floatColor(0.0f, 0.0f, 0.0f, 1.0f);
		bool valid = false;
		if (m_pRenderer->GetType() == CBuildingBlocks_ImageFlashRenderer::GetTypeStatic())
		{
			floatColor = static_cast<const CBuildingBlocks_ImageFlashRenderer*>(m_pRenderer)->GetPixelColour(rPos.x, rPos.y);
			valid = true;
		}
		else if (m_pRenderer->GetType() == CBuildingBlocks_ImagePaintRenderer::GetTypeStatic())
		{
			floatColor = static_cast<const CBuildingBlocks_ImagePaintRenderer*>(m_pRenderer)->GetPixelColour(rPos.x, rPos.y);
			valid = true;
		}

		if (valid)
		{
			return ColorB(
				static_cast<uint8>(floatColor.r * 255.0f),
				static_cast<uint8>(floatColor.g * 255.0f),
				static_cast<uint8>(floatColor.b * 255.0f),
				static_cast<uint8>(floatColor.a * 255.0f));
		}
	}
	return ColorB(0u, 0u, 0u, 255u);
}

Vec2 CBuildingBlocks_ImageSceneNode::GetCursorPosFromColor(const ColorB& rTargetColor) const
{
	if (m_rImageDef->m_colorSearchStepX == 0u || m_rImageDef->m_colorSearchStepY == 0u)
	{
		return Vec2(0.0f, 0.0f);
	}

	const uint32 stepsX = m_rImageDef->m_colorSearchStepX;
	const uint32 stepsY = m_rImageDef->m_colorSearchStepY;
	const float inv255 = 1.0f / 255.0f;

	const float targetR = static_cast<float>(rTargetColor.r) * inv255;
	const float targetG = static_cast<float>(rTargetColor.g) * inv255;
	const float targetB = static_cast<float>(rTargetColor.b) * inv255;
	const float targetX = targetR * 0.412453f + targetG * 0.357580f + targetB * 0.180423f;
	const float targetY = targetR * 0.212671f + targetG * 0.715160f + targetB * 0.072169f;
	const float targetZ = targetR * 0.019334f + targetG * 0.119193f + targetB * 0.950227f;

	Vec2 bestPos(0.0f, 0.0f);
	float bestDistSq = FLT_MAX;

	for (uint32 iy = 0; iy < stepsY; ++iy)
	{
		const float v = static_cast<float>(iy) / static_cast<float>(stepsY);
		for (uint32 ix = 0; ix < stepsX; ++ix)
		{
			const float u = static_cast<float>(ix) / static_cast<float>(stepsX);
			const ColorB sample = GetColorUnderCursor(Vec2(u, v));
			const float sr = static_cast<float>(sample.r) * inv255;
			const float sg = static_cast<float>(sample.g) * inv255;
			const float sb = static_cast<float>(sample.b) * inv255;
			const float sx = sr * 0.412453f + sg * 0.357580f + sb * 0.180423f;
			const float sy = sr * 0.212671f + sg * 0.715160f + sb * 0.072169f;
			const float sz = sr * 0.019334f + sg * 0.119193f + sb * 0.950227f;

			const float dx = sx - targetX;
			const float dy = sy - targetY;
			const float dz = sz - targetZ;
			const float distSq = dx * dx + dy * dy + dz * dz;
			if (distSq < bestDistSq)
			{
				bestDistSq = distSq;
				bestPos.x = u;
				bestPos.y = v;
				if (distSq <= 2.3841858e-7f)
				{
					return bestPos;
				}
			}
		}
	}

	return bestPos;
}

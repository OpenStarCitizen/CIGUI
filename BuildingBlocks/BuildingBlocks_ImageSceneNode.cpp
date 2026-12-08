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

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImageSceneNode.cpp:54;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_ImageSceneNode.cpp:55;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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
	SBuildingBlocks_WidgetDisplayBaseDef::ClearCloneTarget();
	for (SBuildingBlocks_ColorPicker& picker : m_colorPickers)
	{
		if (picker.m_markerNodeDef)
		{
			picker.m_markerNodeDef->ClearCloneTarget();
		}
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
	return false;
}

bool CBuildingBlocks_ImageSceneNode::GetIsNavigable() const
{
	return !m_colorPick.m_handles.empty() && CBuildingBlocks_SceneNode::GetIsNavigable();
}

bool CBuildingBlocks_ImageSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	if (!m_colorPick.m_handles.empty() && !GetField(EBuildingBlocksBooleanField::Disabled))
	{
		const Vec2 screenPos = CalcScreenPosition();
		rOUT_elements.push_back(SNavigableElement(this, screenPos));
		return true;
	}
	return CBuildingBlocks_SceneNode::GetNavigableElements(rOUT_elements);
}

bool CBuildingBlocks_ImageSceneNode::CanBeHeld() const
{
	return !m_colorPick.m_handles.empty();
}

void CBuildingBlocks_ImageSceneNode::OnSizeChange(const Vec3& rPreviousSize)
{
	CBuildingBlocks_SceneNode::OnSizeChange(rPreviousSize);
	SetDirty(0x80000uLL);
}

void CBuildingBlocks_ImageSceneNode::OnPostInitialize()
{
	CBuildingBlocks_SceneNode::OnPostInitialize();

	m_colorPick.m_handles.resize(m_rImageDef->m_colorPickers.size());
	for (size_t i = 0; i < m_rImageDef->m_colorPickers.size(); ++i)
	{
		const SBuildingBlocks_ColorPicker& picker = m_rImageDef->m_colorPickers[i];
		SColorPick::SHandle& handle = m_colorPick.m_handles[i];
		handle.m_pSceneNode = picker.m_markerNodeDef
			? GetChildSceneNodeFromDef(picker.m_markerNodeDef.get())
			: nullptr;
	}

	if (!m_colorPick.m_handles.empty())
	{
		m_colorPick.m_selectedHandleIndex = 0;
	}

	OnSetNamespace(m_namespaceURL);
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
	CBuildingBlocks_SceneNode::OnCursorMove(rPos, userPtr);

	if (m_buttonDown != 0)
	{
		m_normalisedCursorPos.x = clamp_tpl(rPos.x, 0.0f, 1.0f);
		m_normalisedCursorPos.y = clamp_tpl(rPos.y, 0.0f, 1.0f);
		UpdateColor();
	}
}

void CBuildingBlocks_ImageSceneNode::OnButtonDown(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
{
	CBuildingBlocks_SceneNode::OnButtonDown(buttonId, rPos, userPtr);

	if (!m_colorPick.m_handles.empty())
	{
		if (m_colorPick.m_selectedHandleIndex == -1)
		{
			m_colorPick.m_selectedHandleIndex = 0;
		}
		m_normalisedCursorPos.x = clamp_tpl(rPos.x, 0.0f, 1.0f);
		m_normalisedCursorPos.y = clamp_tpl(rPos.y, 0.0f, 1.0f);
		UpdateColor();
	}
}

void CBuildingBlocks_ImageSceneNode::OnButtonUp(int buttonId, const Vec3& rPos, IEntityPtr userPtr)
{
	CBuildingBlocks_SceneNode::OnButtonUp(buttonId, rPos, userPtr);
}

void CBuildingBlocks_ImageSceneNode::OnClearNamespace()
{
	CBuildingBlocks_SceneNode::OnClearNamespace();
	if (IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
	{
		if (m_colorPick.m_selectedHandleIndexURL.IsValid())
		{
			pVariableService->RemoveVariableListener(m_colorPick.m_selectedHandleIndexURL, this, true);
		}
		for (SColorPick::SHandle& handle : m_colorPick.m_handles)
		{
			if (handle.m_anchorXURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorXURL, this, true);
			}
			if (handle.m_anchorYURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorYURL, this, true);
			}
			if (handle.m_colorVariableURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_colorVariableURL, this, true);
			}
			handle.m_anchorXURL.Clear();
			handle.m_anchorYURL.Clear();
			handle.m_colorVariableURL.Clear();
		}
	}
	m_colorPick.m_selectedHandleIndexURL.Clear();
}

void CBuildingBlocks_ImageSceneNode::OnSetNamespace(const CBindingsURL& rNamespaceURL)
{
	CBuildingBlocks_SceneNode::OnSetNamespace(rNamespaceURL);

	if (!m_rImageDef->m_colorPickerHandleIndexURL.empty())
	{
		AddAsListener(m_rImageDef->m_colorPickerHandleIndexURL.c_str(), m_colorPick.m_selectedHandleIndexURL);
	}

	if (IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
	{
		for (size_t i = 0; i < m_colorPick.m_handles.size() && i < m_rImageDef->m_colorPickers.size(); ++i)
		{
			const SBuildingBlocks_ColorPicker& picker = m_rImageDef->m_colorPickers[i];
			SColorPick::SHandle& handle = m_colorPick.m_handles[i];

			const CryStringT<char>& anchorXStr = (i == 0)
				? GetField(EBuildingBlocksStringField::ImageColorPickerAnchorXURL0)
				: CryStringT<char>(picker.m_anchorXVariableURL.c_str());
			const CryStringT<char>& anchorYStr = (i == 0)
				? GetField(EBuildingBlocksStringField::ImageColorPickerAnchorYURL0)
				: CryStringT<char>(picker.m_anchorYVariableURL.c_str());
			const CryStringT<char>& colorStr = (i == 0)
				? GetField(EBuildingBlocksStringField::ImageColorPickerOutputColorURL0)
				: CryStringT<char>(picker.m_outputColorVariableURL.c_str());

			if (!anchorXStr.empty())
			{
				handle.m_anchorXURL = Bindings_CreateRelativePathURL(rNamespaceURL, anchorXStr.c_str());
				if (handle.m_anchorXURL.IsValid())
				{
					pVariableService->AddVariableListener(handle.m_anchorXURL, this);
				}
			}
			if (!anchorYStr.empty())
			{
				handle.m_anchorYURL = Bindings_CreateRelativePathURL(rNamespaceURL, anchorYStr.c_str());
				if (handle.m_anchorYURL.IsValid())
				{
					pVariableService->AddVariableListener(handle.m_anchorYURL, this);
				}
			}
			if (!colorStr.empty())
			{
				handle.m_colorVariableURL = Bindings_CreateRelativePathURL(rNamespaceURL, colorStr.c_str());
				if (handle.m_colorVariableURL.IsValid())
				{
					pVariableService->AddVariableListener(handle.m_colorVariableURL, this);
				}
			}
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnSetFocused(bool bFocused)
{
	CBuildingBlocks_SceneNode::OnSetFocused(bFocused);

	if (!bFocused && m_isActivated)
	{
		Activate(false);
	}
}

void CBuildingBlocks_ImageSceneNode::OnKilled()
{
	CBuildingBlocks_SceneNode::OnKilled();

	if (m_isActivated)
	{
		Activate(false);
	}
}

void CBuildingBlocks_ImageSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	CBuildingBlocks_SceneNode::OnVariableUpdatedImpl(rVariable, rStaticURL);

	if (rStaticURL == m_colorPick.m_selectedHandleIndexURL)
	{
		const int64 index = rVariable.AsInteger();
		if (index >= 0 && static_cast<size_t>(index) < m_colorPick.m_handles.size())
		{
			m_colorPick.m_selectedHandleIndex = index;
		}
		else
		{
			m_colorPick.m_selectedHandleIndex = -1;
		}
	}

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
			handle.m_pSceneNode->UpdateColorField(EBuildingBlocksColorField::FillColor, newCol);
			handle.m_pSceneNode->DebugGUI_ApplyFieldModificationReason(0x177u, 1);

			const Vec2 pos = GetCursorPosFromColor(newCol);
			handle.m_pSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorX, pos.x);
			handle.m_pSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorY, pos.y);
		}
		else if (rVariable.GetURL() == handle.m_anchorXURL)
		{
			const float anchorX = clamp_tpl(rVariable.AsFloat(), 0.0f, 1.0f);
			handle.m_pSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorX, anchorX);
		}
		else if (rVariable.GetURL() == handle.m_anchorYURL)
		{
			const float anchorY = clamp_tpl(rVariable.AsFloat(), 0.0f, 1.0f);
			handle.m_pSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorY, anchorY);
		}
	}
}

void CBuildingBlocks_ImageSceneNode::OnPreCullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnPreCullChildrenNodes();
	if (IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr)
	{
		if (m_colorPick.m_selectedHandleIndexURL.IsValid())
		{
			pVariableService->RemoveVariableListener(m_colorPick.m_selectedHandleIndexURL, this, true);
		}
		for (SColorPick::SHandle& handle : m_colorPick.m_handles)
		{
			if (handle.m_anchorXURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorXURL, this, true);
			}
			if (handle.m_anchorYURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_anchorYURL, this, true);
			}
			if (handle.m_colorVariableURL.IsValid())
			{
				pVariableService->RemoveVariableListener(handle.m_colorVariableURL, this, true);
			}
		}
	}
	m_colorPick.m_selectedHandleIndexURL.Clear();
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
		Activate(!m_isActivated);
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

	if (!m_isActivated)
	{
		g_pCIGUI->GetInputFocusManager()->EscapeNavigable(actionId);
		return;
	}

	const float stepX = (m_localColorPickerStepSizeX > 0.0f) ? m_localColorPickerStepSizeX : 0.01f;
	const float stepY = (m_localColorPickerStepSizeY > 0.0f) ? m_localColorPickerStepSizeY : 0.01f;

	switch (actionId)
	{
	case EGameActions::ui_up:
		m_normalisedCursorPos.y = clamp_tpl(m_normalisedCursorPos.y - stepY, 0.0f, 1.0f);
		UpdateColor();
		break;
	case EGameActions::ui_down:
		m_normalisedCursorPos.y = clamp_tpl(m_normalisedCursorPos.y + stepY, 0.0f, 1.0f);
		UpdateColor();
		break;
	case EGameActions::ui_left:
		m_normalisedCursorPos.x = clamp_tpl(m_normalisedCursorPos.x - stepX, 0.0f, 1.0f);
		UpdateColor();
		break;
	case EGameActions::ui_right:
		m_normalisedCursorPos.x = clamp_tpl(m_normalisedCursorPos.x + stepX, 0.0f, 1.0f);
		UpdateColor();
		break;
	default:
		break;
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
	return rNormalisedCursorPos.x >= 0.0f
		&& rNormalisedCursorPos.x <= 1.0f
		&& rNormalisedCursorPos.y >= 0.0f
		&& rNormalisedCursorPos.y <= 1.0f;
}

Vec2 CBuildingBlocks_ImageSceneNode::CalcScreenPosition() const
{
	const Vec2 size = GetSize();
	const Vec3_tpl<double> objectPosDouble(
		static_cast<double>(size.x * m_normalisedCursorPos.x),
		static_cast<double>(size.y * m_normalisedCursorPos.y),
		0.0);

	const CBuildingBlocks_SceneNode* pNode = this;
	while (pNode != nullptr)
	{
		if (IPickableObject* const pPickable = pNode->GetPickableObject())
		{
			const Vec3_tpl<double> transformed = pPickable->TransformObjectPosition(objectPosDouble);
			return Vec2_tpl<float>(static_cast<float>(transformed.x), static_cast<float>(transformed.y));
		}
		pNode = pNode->m_parentNode;
	}

	if (IBuildingBlocksFlashService* const pFlashService = m_pEnvironment->GetFlashService())
	{
		if (IPickableObject* const pPickable = pFlashService->GetPickableObject())
		{
			const Vec3_tpl<double> transformed = pPickable->TransformObjectPosition(objectPosDouble);
			return Vec2_tpl<float>(static_cast<float>(transformed.x), static_cast<float>(transformed.y));
		}
	}

	return Vec2_tpl<float>(m_cachedTranslation.x, m_cachedTranslation.y);
}

void CBuildingBlocks_ImageSceneNode::Activate(bool activate)
{
	m_isActivated = activate;
	g_pCIGUI->GetInputFocusManager()->SetDpadNavigationEnabled(!activate, GetName());
}

void CBuildingBlocks_ImageSceneNode::UpdateColor()
{
	if (m_colorPick.m_selectedHandleIndex < 0
		|| static_cast<size_t>(m_colorPick.m_selectedHandleIndex) >= m_colorPick.m_handles.size())
	{
		return;
	}

	Vec2 localCursorPos = m_normalisedCursorPos;
	if (const SBuildingBlocks_InteractionBoundRestrictionBaseDef* const pBound = m_rDef->m_interactions.m_boundRestrictionShape.get())
	{
		pBound->ApplyBoundRestriction(localCursorPos, Development_GetAssetName());
	}

	SColorPick::SHandle& handle = m_colorPick.m_handles[static_cast<size_t>(m_colorPick.m_selectedHandleIndex)];
	IBindingsVariableService* const pVariableService = m_pEnvironment ? m_pEnvironment->GetVariableService() : nullptr;

	const Color_tpl<float> floatColor = GetColorUnderCursor(localCursorPos);
	const ColorB newCol(
		static_cast<uint8>(clamp_tpl(floatColor.r * 255.0f, 0.0f, 255.0f)),
		static_cast<uint8>(clamp_tpl(floatColor.g * 255.0f, 0.0f, 255.0f)),
		static_cast<uint8>(clamp_tpl(floatColor.b * 255.0f, 0.0f, 255.0f)),
		static_cast<uint8>(clamp_tpl(floatColor.a * 255.0f, 0.0f, 255.0f)));

	if (!handle.m_colorVariableURL.IsValid())
	{
		if (handle.m_pSceneNode != nullptr)
		{
			handle.m_pSceneNode->UpdateColorField(EBuildingBlocksColorField::FillColor, newCol);
			handle.m_pSceneNode->DebugGUI_ApplyFieldModificationReason(0x177u, 1);
		}
	}
	else if (pVariableService != nullptr)
	{
		const int64 packedColor = static_cast<int64>(
			(static_cast<uint32>(newCol.a) << 24)
			| (static_cast<uint32>(newCol.b) << 16)
			| (static_cast<uint32>(newCol.g) << 8)
			| static_cast<uint32>(newCol.r));
		pVariableService->RequestModifyVariable(handle.m_colorVariableURL, GetEffectiveEnvironment().GetHostPtr(), packedColor, true);
	}

	if (!handle.m_anchorXURL.IsValid())
	{
		if (handle.m_pSceneNode != nullptr)
		{
			handle.m_pSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorX, localCursorPos.x);
		}
	}
	else if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(handle.m_anchorXURL, GetEffectiveEnvironment().GetHostPtr(), localCursorPos.x);
	}

	if (!handle.m_anchorYURL.IsValid())
	{
		if (handle.m_pSceneNode != nullptr)
		{
			handle.m_pSceneNode->UpdateNumberField(EBuildingBlocksNumberField::AnchorY, localCursorPos.y);
		}
	}
	else if (pVariableService != nullptr)
	{
		pVariableService->RequestModifyVariable(handle.m_anchorYURL, GetEffectiveEnvironment().GetHostPtr(), localCursorPos.y);
	}
}

Color_tpl<float> CBuildingBlocks_ImageSceneNode::GetColorUnderCursor(const Vec2& rPos) const
{
	if (m_pRenderer != nullptr)
	{
		if (m_pRenderer->GetType() == CBuildingBlocks_ImageFlashRenderer::GetTypeStatic())
		{
			return static_cast<const CBuildingBlocks_ImageFlashRenderer*>(m_pRenderer)->GetPixelColour(rPos.x, rPos.y);
		}
		if (m_pRenderer->GetType() == CBuildingBlocks_ImagePaintRenderer::GetTypeStatic())
		{
			return static_cast<const CBuildingBlocks_ImagePaintRenderer*>(m_pRenderer)->GetPixelColour(rPos.x, rPos.y);
		}
	}
	return Color_tpl<float>(0.0f, 0.0f, 0.0f, 1.0f);
}

Vec2 CBuildingBlocks_ImageSceneNode::GetCursorPosFromColor(const ColorB& rTargetColor) const
{
	const uint32 stepsX = (m_rImageDef->m_colorSearchStepX > 0u) ? m_rImageDef->m_colorSearchStepX : 1u;
	const uint32 stepsY = (m_rImageDef->m_colorSearchStepY > 0u) ? m_rImageDef->m_colorSearchStepY : 1u;

	const float targetR = static_cast<float>(rTargetColor.r) / 255.0f;
	const float targetG = static_cast<float>(rTargetColor.g) / 255.0f;
	const float targetB = static_cast<float>(rTargetColor.b) / 255.0f;

	Vec2 bestPos(0.0f, 0.0f);
	float bestDistSq = FLT_MAX;

	for (uint32 iy = 0; iy < stepsY; ++iy)
	{
		const float v = static_cast<float>(iy) / static_cast<float>(stepsY);
		for (uint32 ix = 0; ix < stepsX; ++ix)
		{
			const float u = static_cast<float>(ix) / static_cast<float>(stepsX);
			const Color_tpl<float> sample = GetColorUnderCursor(Vec2(u, v));
			const float dr = sample.r - targetR;
			const float dg = sample.g - targetG;
			const float db = sample.b - targetB;
			const float distSq = dr * dr + dg * dg + db * db;
			if (distSq < bestDistSq)
			{
				bestDistSq = distSq;
				bestPos.x = u;
				bestPos.y = v;
			}
		}
	}

	return bestPos;
}

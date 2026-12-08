#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BaseEntitySceneNode.h"

#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/ITintPalette.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <CrySystem/IValidator.h>
#include <cmath>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_BaseEntitySceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_BaseEntitySceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_BaseEntitySceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_BaseEntitySceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_BaseEntitySceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_BaseEntitySceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_BaseEntitySceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_BaseEntitySceneNode::StaticInitialize();
	}
};

static _CBuildingBlocks_BaseEntitySceneNode_AutoRegister s___CBuildingBlocks_BaseEntitySceneNode_AutoRegister;

CBuildingBlocks_BaseEntitySceneNode::CBuildingBlocks_BaseEntitySceneNode(
	const SBuildingBlocks_WidgetBaseEntityDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localContentOrientation(NAN, NAN, NAN)
	, m_glowColor(0xFFFF42FFu)
	, m_tintColor(0xFFFF42FFu)
	, m_silhouetteColor(0xFFFF42FFu)
	, s_kMaxLoadoutElements(4)
{
	if (const SBuildingBlocks_EntityEffectBaseDef* const pTint = rDef.m_effects.m_tint.get())
	{
		m_tintColor = pTint->m_color.HasValue()
			? pTint->m_color.Get().AsSolidColor(rEnvironment)
			: ColorB(0xFF000000u);
		m_tintStrength = pTint->m_amount;
	}
	else
	{
		m_tintColor = ColorB(0xFF000000u);
		m_tintStrength = -1.0f;
	}

	if (const SBuildingBlocks_EntityEffectBaseDef* const pGlow = rDef.m_effects.m_glow.get())
	{
		m_glowColor = pGlow->m_color.HasValue()
			? pGlow->m_color.Get().AsSolidColor(rEnvironment)
			: ColorB(0xFFFFFFFFu);
		m_glowAmount = pGlow->m_amount;
	}
	else
	{
		m_glowColor = ColorB(0xFFFFFFFFu);
		m_glowAmount = 0.0f;
	}

	if (const SBuildingBlocks_EntityEffectSilhouetteDef* const pSilhouette = rDef.m_effects.m_silhouette.get())
	{
		m_silhouetteColor = pSilhouette->m_color.HasValue()
			? pSilhouette->m_color.Get().AsSolidColor(rEnvironment)
			: ColorB(0xFFFFFFFFu);
		m_silhouetteWidth = pSilhouette->m_width;
		m_silhouetteEnabled = pSilhouette->m_enabled;
		m_silhouetteEnableDrawInGeneralPass = pSilhouette->m_enabledInGeneralPass;
	}
	else
	{
		m_silhouetteColor = ColorB(0xFFFFFFFFu);
		m_silhouetteWidth = 0.0f;
		m_silhouetteEnabled = false;
		m_silhouetteEnableDrawInGeneralPass = true;
	}

	if (const SDCTag* const pGeometryTag = rDef.m_geometryTag.GetRootStruct())
	{
		m_localGeometryTag = pGeometryTag->tagName.c_str();
	}

	m_interferenceAmount = rDef.m_effects.m_interferenceAmount;
	m_localDissolveOpacity = rDef.m_effects.m_dissolveOpacity;
	m_localUseCustomPivot = rDef.m_useCustomPivot;
	m_localContentOrientation.x = rDef.m_contentOrientation.x;
	m_localContentOrientation.y = rDef.m_contentOrientation.y;
	m_localContentOrientation.z = rDef.m_contentOrientation.z;
	m_localImageSource = static_cast<int64>(rDef.m_imageSource);

	int loadoutCount = rDef.m_loadoutNames.Count();
	if (loadoutCount > s_kMaxLoadoutElements)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_ERROR,
			"[BuildingBlocks] Number of loadouts %d, exceeded the maximum of %d (extra elements will be ignored)",
			loadoutCount,
			s_kMaxLoadoutElements);
		loadoutCount = s_kMaxLoadoutElements;
	}

	for (int i = 0; i < loadoutCount; ++i)
	{
		m_localLoadoutNames[i] = rDef.m_loadoutNames[i].c_str();
	}

	m_localMaterialPath = rDef.m_materialPath.c_str();
	m_localWear = rDef.m_wear;
	m_localDirt = rDef.m_dirt;
	m_localContentScaleLimitMin = rDef.m_contentScaleLimitMin;
	m_localContentScaleLimitMax = rDef.m_contentScaleLimitMax;

	if (rDef.m_tintPalette.rootRecord.GetRootStruct() != nullptr)
	{
		if (const _smart_ptr<ITintPalette> pPalette = gEnv->p3DEngine->GetTintPaletteManager()->LoadTintPalette(rDef.m_tintPalette))
		{
			m_localTintPalettePath = pPalette->GetPath();
		}
	}

	RequestProcessPreparePhase(2u);
}

uint64 CBuildingBlocks_BaseEntitySceneNode::GetInitialNonDirtyFlags() const
{
	return CBuildingBlocks_SceneNode::GetInitialNonDirtyFlags() | 0x4000000uLL;
}

void CBuildingBlocks_BaseEntitySceneNode::DebugGUI_OnDrawDirtyFlags(IDebugGUI& rDebugGUI) const
{
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Effect Glow", 0x80000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Effect Interference", 0x100000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Effect Silhouette", 0x200000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Effect Tint", 0x400000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Material Path", 0x800000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Loadout", 0x1000000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Geometry Tag", 0x2000000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Refresh", 0x4000000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Tint Palette", 0x8000000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Dissolve Opacity", 0x10000000uLL);
	DebugGUI_DrawDirtyFlag(rDebugGUI, "Image Source", 0x20000000uLL);
}

void CBuildingBlocks_BaseEntitySceneNode::StaticInitialize()
{
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::GlowColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_glowColor), 0uLL, 0x80000uLL, 0u, 0u, 0u, 0u);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::TintColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_tintColor), 0uLL, 0x400000uLL, 0u, 0u, 0u, 0u);
	s_kColorFieldUpdaterSettings[EBuildingBlocksColorField::SilhouetteColor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_silhouetteColor), 0uLL, 0x200000uLL, 0u, 0u, 0u, 0u);

	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityGeometryTag] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localGeometryTag), 0uLL, 0x2000000uLL, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityMaterialPath] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localMaterialPath), 0uLL, 0x800000uLL, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityLoadoutName0] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localLoadoutNames[0]), 0uLL, 0x1000000uLL, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityLoadoutName1] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localLoadoutNames[1]), 0uLL, 0x1000000uLL, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityLoadoutName2] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localLoadoutNames[2]), 0uLL, 0x1000000uLL, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityLoadoutName3] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localLoadoutNames[3]), 0uLL, 0x1000000uLL, 0u, 0u, 0u, 0u);
	s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::EntityTintPalettePath] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localTintPalettePath), 0uLL, 0x8000000uLL, 0u, 0u, 0u, 0u);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GlowAmount] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_glowAmount), 0uLL, 0x80000uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::InterferenceAmount] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_interferenceAmount), 0uLL, 0x100000uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::SilhouetteWidth] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_silhouetteWidth), 0uLL, 0x200000uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::TintStrength] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_tintStrength), 0uLL, 0x400000uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityWear] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localWear), 0uLL, 0x1000000uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityDirt] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localDirt), 0uLL, 0x1000000uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityContentOrientationX] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localContentOrientation.x), 0uLL, 0x10uLL, 0u, 1u, 0u, 0x100u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityContentOrientationY] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localContentOrientation.y), 0uLL, 0x10uLL, 0u, 1u, 0u, 0x100u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityContentOrientationZ] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localContentOrientation.z), 0uLL, 0x10uLL, 0u, 1u, 0u, 0x100u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityContentScaleLimitMin] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localContentScaleLimitMin), 0uLL, 0x10uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::EntityContentScaleLimitMax] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localContentScaleLimitMax), 0uLL, 0x10uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::DissolveOpacity] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localDissolveOpacity), 0uLL, 0x10000000uLL, 0u, 0u, 0u, 0u);

	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::EntityImageSource] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localImageSource), 0uLL, 0x20000000uLL, 0u, 0u, 0u, 0u);

	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableSilhouette] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_silhouetteEnabled), 0uLL, 0x200000uLL, 0u, 0u, 0u, 0u);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::EnableDrawInGeneralPass] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_silhouetteEnableDrawInGeneralPass), 0uLL, 0x200000uLL, 0u, 0u, 0u, 0u);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::CustomPivot] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_BaseEntitySceneNode, m_localUseCustomPivot), 0uLL, 0x10uLL, 0u, 0u, 0u, 0u);
}

uint8 CBuildingBlocks_BaseEntitySceneNode::GetSupportedRenderers() const
{
	return RendererBit(static_cast<EBuildingBlocks_RendererType::Enum>(1));
}

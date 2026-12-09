#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CardSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_CardManager.h"
#include "BuildingBlocks/BuildingBlocks_CardRenderer.h"
#include "BuildingBlocks/BuildingBlocks_FieldUpdater.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "PickableObjects/PickableObjectBuildingBlocks.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Memory/TempAllocator.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Camera.h>
#include <CryRenderer/IRenderToTexture.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksCardManager.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
#include <ICIGUI/IEntityComponentUIPrimitiveRenderNode.h>
#include <cfloat>
#include <cmath>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_CardTextureElementSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CardTextureElementSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_CardTextureElementSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CardTextureElementSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CardTextureElementSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CardTextureElementSceneNode::s_kStringFieldUpdaterSettings[57];

SStaticFieldUpdaterSettings CBuildingBlocks_CardSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_CardSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_CardSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_CardSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_CardSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_CardSceneNode::s_kStringFieldUpdaterSettings[57];

void SBuildingBlocks_CardTextureWidgetDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_CardTextureWidgetDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		0u,
		SBuildingBlocks_WidgetBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_CardTextureWidgetDef));
}

CBuildingBlocks_SceneNode* SBuildingBlocks_CardTextureWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CardTextureElementSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_CardTextureWidgetDef::DebugGUI_GetTypeName() const
{
	return "Element - CardTexture";
}

const char* SBuildingBlocks_CardTextureWidgetDef::GetTypeName() const
{
	return "BuildingBlocks_WidgetCardTexture";
}

const CStringHash SBuildingBlocks_CardTextureWidgetDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const char* SBuildingBlocks_CardTextureWidgetDef::GetInheritsFromName() const
{
	return "BuildingBlocks_WidgetBase";
}

const CStringHash SBuildingBlocks_CardTextureWidgetDef::GetInheritsFromNameHash() const
{
	return SBuildingBlocks_WidgetBaseDef::TypeNameHash();
}

EBuildingBlocks_WidgetType::Enum SBuildingBlocks_CardTextureWidgetDef::GetWidgetType() const
{
	return EBuildingBlocks_WidgetType::eWT_CardTexture;
}

void SBuildingBlocks_CardWidgetDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_CardWidgetDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<SBuildingBlocks_GhostPrimitiveSettingsDef>("ghostPrimitiveSettings", offsetof(SBuildingBlocks_CardWidgetDef, m_ghostPrimitiveSettings)),
		SDataCoreFieldDesc::Create<float>("constantScale", offsetof(SBuildingBlocks_CardWidgetDef, m_constantScale)),
		SDataCoreFieldDesc::Create<int8>("textureGroup", offsetof(SBuildingBlocks_CardWidgetDef, m_textureGroup)),
		SDataCoreFieldDesc::Create<bool>("flipHorizontal", offsetof(SBuildingBlocks_CardWidgetDef, m_flipHorizontal)),
		SDataCoreFieldDesc::Create<bool>("flipVertical", offsetof(SBuildingBlocks_CardWidgetDef, m_flipVertical)),
		SDataCoreFieldDesc::Create<bool>("isFacingCamera", offsetof(SBuildingBlocks_CardWidgetDef, m_isFacingCamera)),
		SDataCoreFieldDesc::Create<bool>("hasPerspective", offsetof(SBuildingBlocks_CardWidgetDef, m_hasPerspective)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		7u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_CardWidgetDef));
}

CBuildingBlocks_SceneNode* SBuildingBlocks_CardWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_CardSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_CardWidgetDef::DebugGUI_GetTypeName() const
{
	return "Element - Card";
}

const char* SBuildingBlocks_CardWidgetDef::GetTypeName() const
{
	return "BuildingBlocks_WidgetCard";
}

const CStringHash SBuildingBlocks_CardWidgetDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

EBuildingBlocks_WidgetType::Enum SBuildingBlocks_CardWidgetDef::GetWidgetType() const
{
	return EBuildingBlocks_WidgetType::eWT_Card;
}

void SBuildingBlocks_CardWidgetDef::Development_DoValidation() const
{
	SBuildingBlocks_WidgetDisplayBaseDef::Development_DoValidation();
	CRY_ASSERT_MESSAGE(m_textureGroup < 11, "[BuildingBlocks] Card [%s] has a texture group set that exceeds the maximum number of allowed texture groups.", m_name.c_str());
}

class _CBuildingBlocks_CardTextureElementSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CardTextureElementSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_CardTextureWidgetDef::Register("BuildingBlocks_WidgetCardTexture", pDC, false);
	}
};

static _CBuildingBlocks_CardTextureElementSceneNode_AutoRegister s___CBuildingBlocks_CardTextureElementSceneNode_AutoRegister;

class _CBuildingBlocks_CardSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CardSceneNode::StaticInitialize();

		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_CardWidgetDef::Register("BuildingBlocks_WidgetCard", pDC, false);
	}
};

static _CBuildingBlocks_CardSceneNode_AutoRegister s___CBuildingBlocks_CardSceneNode_AutoRegister;

CBuildingBlocks_CardTextureElementSceneNode::CBuildingBlocks_CardTextureElementSceneNode(
	const SBuildingBlocks_CardTextureWidgetDef& rCardTextureDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rCardTextureDef, rEnvironment, rNamespaceURL)
	, m_rCardTextureDef(&rCardTextureDef)
{
}

void CBuildingBlocks_CardTextureElementSceneNode::StaticInitialize()
{
	for (size_t i = 0; i < 84; ++i)
	{
		s_kBooleanFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kBooleanFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 27; ++i)
	{
		s_kColorFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kColorFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 66; ++i)
	{
		s_kIntegerFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kIntegerFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 12; ++i)
	{
		s_kLocalizationFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kLocalizationFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 147; ++i)
	{
		s_kNumberFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kNumberFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 57; ++i)
	{
		s_kStringFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kStringFieldUpdaterSettings[i];
	}
}

SBuildingBlocksPreviewSceneID CBuildingBlocks_CardTextureElementSceneNode::GetHostPreviewSceneUID() const
{
	if (m_parentNode != nullptr && m_parentNode->HasBoolFlag(0x20000u))
	{
		if (const CBuildingBlocks_CardRenderer* const pCardRenderer = m_parentNode->QueryRenderer<CBuildingBlocks_CardRenderer>())
		{
			return SBuildingBlocksPreviewSceneID(SBuildingBlocks_PreviewSceneCardDef::GetInstance(), pCardRenderer->GetRTTOwner());
		}
	}

	CRY_ASSERT_MESSAGE(false, "[BuildingBlocks] %s : invalid renderer for for widget '%s'", "CBuildingBlocks_CardTextureElementSceneNode::GetHostPreviewSceneUID", m_rDef->m_name.c_str());

	return SBuildingBlocksPreviewSceneID(SBuildingBlocks_PreviewSceneCardDef::GetInstance(), nullptr);
}

void CBuildingBlocks_CardSceneNode::StaticInitialize()
{
	for (size_t i = 0; i < 84; ++i)
	{
		s_kBooleanFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kBooleanFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 27; ++i)
	{
		s_kColorFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kColorFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 66; ++i)
	{
		s_kIntegerFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kIntegerFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 12; ++i)
	{
		s_kLocalizationFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kLocalizationFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 147; ++i)
	{
		s_kNumberFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kNumberFieldUpdaterSettings[i];
	}
	for (size_t i = 0; i < 57; ++i)
	{
		s_kStringFieldUpdaterSettings[i] = CBuildingBlocks_SceneNode::s_kStringFieldUpdaterSettings[i];
	}

	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::FlipHorizontal] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localFlipHorizontal), 0u, 0x100uLL, 0u, 0u, 0u, 0u);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::FlipVertical] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localFlipVertical), 0u, 0x100uLL, 0u, 0u, 0u, 0u);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::IsFacingCamera] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localIsFacingCamera), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
	s_kBooleanFieldUpdaterSettings[EBuildingBlocksBooleanField::HasPerspective] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localHasPerspective), 0u, 0x80uLL, 0u, 0u, 0u, 0u);

	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::TextureGroup] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localTextureGroup), 0u, 0x800uLL, 0u, 0u, 0u, 0u);
	s_kIntegerFieldUpdaterSettings[EBuildingBlocksIntegerField::GhostPrimCount] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localGhostPrimCount), 0u, 0x80uLL, 0u, 0u, 0u, 0u);

	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::ConstantScale] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localConstantScale), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GhostPrimAlphaFactor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localGhostPrimAlphaFactor), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GhostPrimAlphaClamp] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localGhostPrimAlphaClamp), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GhostPrimScaleFactor] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localGhostPrimScaleFactor), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
	s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::GhostPrimRearOffset] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_CardSceneNode, m_localGhostPrimRearOffset), 0u, 0x80uLL, 0u, 0u, 0u, 0u);
}

CBuildingBlocks_CardSceneNode::CBuildingBlocks_CardSceneNode(
	const SBuildingBlocks_CardWidgetDef& rCardDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rCardDef, rEnvironment, rNamespaceURL)
	, m_localConstantScale(rCardDef.m_constantScale)
	, m_localGhostPrimAlphaFactor(rCardDef.m_ghostPrimitiveSettings.m_alphaFactor)
	, m_localGhostPrimAlphaClamp(rCardDef.m_ghostPrimitiveSettings.m_alphaClamp)
	, m_localGhostPrimScaleFactor(rCardDef.m_ghostPrimitiveSettings.m_scaleFactor)
	, m_localTextureGroup(rCardDef.m_textureGroup >= 10 ? 10 : rCardDef.m_textureGroup)
	, m_localGhostPrimCount(rCardDef.m_ghostPrimitiveSettings.m_count)
	, m_localGhostPrimRearOffset(rCardDef.m_ghostPrimitiveSettings.m_rearOffset)
	, m_localFlipHorizontal(rCardDef.m_flipHorizontal)
	, m_localFlipVertical(rCardDef.m_flipVertical)
	, m_localIsFacingCamera(rCardDef.m_isFacingCamera)
	, m_localHasPerspective(rCardDef.m_hasPerspective)
	, m_rCardDef(&rCardDef)
	, m_uvCenter(ZERO)
	, m_pTextureElement(nullptr)
	, m_RTTOID(-1)
	, m_currentTextureGroup(0u)
	, m_pxPerMeter(1.0f)
	, m_useRTTCamera(false)
{
	IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService();
	if (m_rDef->m_previewSceneFlattened.get() != nullptr
		|| pPrimitiveService == nullptr
		|| pPrimitiveService->GetFlattenBehavior() != EBuildingBlocksFlattenBehavior::FlattenAs2D)
	{
		m_pTextureElementDef = std::make_unique<SBuildingBlocks_CardTextureWidgetDef>();
		m_pTextureElementDef->ResetToDefault();
		m_pTextureElementDef->m_name = "__cardtextureelement__";
		m_pTextureElementDef->m_index = 3;
		m_pTextureElementDef->m_affectsLayout = false;
		m_pTextureElementDef->m_inheritsScale = false;
		m_pTextureElementDef->m_inheritsRotation = false;
		m_pTextureElementDef->m_inheritsTranslation = false;
		m_pTextureElementDef->m_inheritsAlpha = false;
		m_pTextureElementDef->m_inheritsOverflow = false;
		m_pTextureElementDef->m_radialTransformChild.m_inheritRotation = false;
		m_pTextureElementDef->m_radialTransformChild.m_inheritShapeWarp = false;
		m_pTextureElementDef->m_radialTransformChild.m_maintainGapLength = false;
	}

	m_currentTextureGroup = static_cast<uint8>(GetField(EBuildingBlocksIntegerField::TextureGroup));
	if (g_pCIGUICVars->ui_buildingBlocks.enableHelpers != 0)
	{
		RequestProcessPreparePhase(2u);
	}
}

CBuildingBlocks_CardSceneNode::~CBuildingBlocks_CardSceneNode()
{
	if (IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment())
	{
		if (IBuildingBlocksCardManager* const pCardMgr = pEnv->GetCardManager())
		{
			pCardMgr->UnregisterCard(*this);
		}
	}
	m_pTextureElement = nullptr;
}

uint8 CBuildingBlocks_CardSceneNode::GetSupportedRenderers() const
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return 1u;
			}
		}
	}
	return 16u;
}

IPickableObject* CBuildingBlocks_CardSceneNode::CreatePickable()
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return nullptr;
			}
		}
	}

	if (!m_rDef->m_interactions.m_canInteract)
	{
		return nullptr;
	}

	CryStackStringT<char, 512> debugName(m_rDef->m_name.c_str());
	debugName += " (Card)";
	const EPickableCollision collisionType = m_rDef->m_interactions.m_blocksCursor
		? EPickableCollision::Opaque
		: EPickableCollision::Transparent;
	return new CPickableObjectBuildingBlocksCard(m_pEnvironment, this, 0, collisionType, debugName.c_str());
}

bool CBuildingBlocks_CardSceneNode::OnShouldBeCulled() const
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return false;
			}
		}
	}

	return m_currentTextureGroup != static_cast<uint8>(GetField(EBuildingBlocksIntegerField::TextureGroup));
}

void CBuildingBlocks_CardSceneNode::OnRevived()
{
	if (g_pCIGUICVars->ui_buildingBlocks.enableHelpers != 0)
	{
		RequestProcessPreparePhase(2u);
	}
	m_currentTextureGroup = static_cast<uint8>(GetField(EBuildingBlocksIntegerField::TextureGroup));
	UpdateSizeBehavior();
}

void CBuildingBlocks_CardSceneNode::UpdateSizeBehavior()
{
	if (m_pTextureElement == nullptr)
	{
		return;
	}

	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
	const Vec2_tpl<float> texSize = GetTextureSize(false);

	if (m_pTextureElement != nullptr)
	{
		const bool suspendAutosize =
			(GetWidthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto
			|| GetHeightBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto);
		if (suspendAutosize)
		{
			if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pUpdater =
				GetFieldUpdater(EBuildingBlocksBooleanField::AffectsAutosize, false))
			{
				pUpdater->m_isPostUpdateSuspended = true;
				pUpdater->UpdateValue(false);
			}
		}

		if (GetWidthBehaviorAsEnum() != EBuildingBlocks_SizeBehavior::Auto)
		{
			GetFieldUpdater(EBuildingBlocksNumberField::SizeX, true);
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::SizeX, texSize.x);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeX),
				static_cast<EFieldModifyReason::Enum>(1));
		}

		if (GetHeightBehaviorAsEnum() != EBuildingBlocks_SizeBehavior::Auto)
		{
			GetFieldUpdater(EBuildingBlocksNumberField::SizeX, true);
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::SizeY, texSize.y);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeY),
				static_cast<EFieldModifyReason::Enum>(1));
		}

		if (GetWidthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto
			|| GetHeightBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto)
		{
			if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pUpdater =
				GetFieldUpdater(EBuildingBlocksBooleanField::AffectsAutosize, false))
			{
				pUpdater->UpdateValue(true);
				pUpdater->m_isPostUpdateSuspended = false;
			}
		}
	}

	const int64 texWidthBehavior = (widthBehavior == EBuildingBlocks_SizeBehavior::Auto) ? 5 : 0;
	m_pTextureElement->UpdateIntegerField(EBuildingBlocksIntegerField::WidthBehavior, texWidthBehavior);
	m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::WidthBehavior),
		static_cast<EFieldModifyReason::Enum>(1));

	const int64 texHeightBehavior = (heightBehavior == EBuildingBlocks_SizeBehavior::Auto) ? 5 : 0;
	m_pTextureElement->UpdateIntegerField(EBuildingBlocksIntegerField::HeightBehavior, texHeightBehavior);
	m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
		BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::HeightBehavior),
		static_cast<EFieldModifyReason::Enum>(1));
}

Vec3 CBuildingBlocks_CardSceneNode::CalculateAutosizeDimensions()
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return CBuildingBlocks_SceneNode::CalculateAutosizeDimensions();
			}
		}
	}

	Vec3 result(0.0f, 0.0f, 0.0f);
	if (m_pTextureElement != nullptr)
	{
		const Vec2_tpl<float> texSize = GetTextureSize(false);
		if (m_pTextureElement != nullptr)
		{
			if (GetWidthBehaviorAsEnum() != EBuildingBlocks_SizeBehavior::Auto)
			{
				CBuildingBlocksNumberFieldUpdater* const pUpdater = GetFieldUpdater(EBuildingBlocksNumberField::SizeX, true);
				pUpdater->m_isPostUpdateSuspended = true;
				m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::SizeX, texSize.x);
				m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
					BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeX),
					static_cast<EFieldModifyReason::Enum>(1));
				pUpdater->m_isPostUpdateSuspended = false;
			}
			if (GetHeightBehaviorAsEnum() != EBuildingBlocks_SizeBehavior::Auto)
			{
				CBuildingBlocksNumberFieldUpdater* const pUpdater = GetFieldUpdater(EBuildingBlocksNumberField::SizeX, true);
				pUpdater->m_isPostUpdateSuspended = true;
				m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::SizeY, texSize.y);
				m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
					BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeY),
					static_cast<EFieldModifyReason::Enum>(1));
				pUpdater->m_isPostUpdateSuspended = false;
			}
		}

		const Vec3 textureElementSize = m_pTextureElement->CalculateSizeDimensions();
		const float pxPerMeter = (m_pxPerMeter > FLT_EPSILON) ? m_pxPerMeter : 1.0f;
		const float invPx = 1.0f / pxPerMeter;
		const float scaledW = textureElementSize.x * invPx;
		const float scaledH = textureElementSize.y * invPx;

		result.x = (GetWidthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto) ? scaledW : 0.0f;
		result.y = (GetHeightBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto) ? scaledH : 0.0f;

		m_pTextureElement->m_calculatedSize = textureElementSize;
		m_pTextureElement->SetBoolFlag(eSizePrecalculated, true);
	}

	return result;
}

void CBuildingBlocks_CardSceneNode::OnCallFunction(uint8 functionID)
{
	if (functionID == 16u)
	{
		if (IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment())
		{
			if (IBuildingBlocksCardManager* const pCardMgr = pEnv->GetCardManager())
			{
				pCardMgr->RegisterForTextureGroupChange(*this);
			}
		}
		return;
	}

	CBuildingBlocks_SceneNode::OnCallFunction(functionID);
}

void CBuildingBlocks_CardSceneNode::OnSizeChange(const Vec3& rPreviousSize)
{
	(void)rPreviousSize;

	if (m_pTextureElement != nullptr && !m_pTextureElement->HasBoolFlag(eSizePrecalculated))
	{
		const float widthPx = roundf((m_calculatedSize.x - m_postTransformSizeOffset.x) * m_pxPerMeter);
		const float heightPx = roundf((m_calculatedSize.y - m_postTransformSizeOffset.y) * m_pxPerMeter);

		if (m_pTextureElement != nullptr)
		{
			if (GetWidthBehaviorAsEnum() != EBuildingBlocks_SizeBehavior::Auto)
			{
				CBuildingBlocksNumberFieldUpdater* const pUpdater = GetFieldUpdater(EBuildingBlocksNumberField::SizeX, true);
				pUpdater->m_isPostUpdateSuspended = true;
				m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::SizeX, widthPx);
				m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
					BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeX),
					static_cast<EFieldModifyReason::Enum>(1));
				pUpdater->m_isPostUpdateSuspended = false;
			}
			if (GetHeightBehaviorAsEnum() != EBuildingBlocks_SizeBehavior::Auto)
			{
				CBuildingBlocksNumberFieldUpdater* const pUpdater = GetFieldUpdater(EBuildingBlocksNumberField::SizeX, true);
				pUpdater->m_isPostUpdateSuspended = true;
				m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::SizeY, heightPx);
				m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
					BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::SizeY),
					static_cast<EFieldModifyReason::Enum>(1));
				pUpdater->m_isPostUpdateSuspended = false;
			}
		}
	}
}

void CBuildingBlocks_CardSceneNode::OnRendererActivated()
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return;
			}
		}
	}

	IBuildingBlocksCardManager* const pCardMgr = m_pEnvironment->GetCardManager();
	if (pCardMgr == nullptr)
	{
		const IEntityPtr pHost = m_pEnvironment->GetHostPtr();
		const char* const pHostName = pHost ? pHost->GetName() : "";
		CRY_ASSERT_DATA(
			Development_GetAssetName(),
			EDevTeam::UITech,
			false,
			"[BuildingBlocks] Card manager not found. Check that entity '%s' is set up with primitive, render to texture, and flash service components.",
			pHostName);
		return;
	}

	if (CBuildingBlocks_CardRenderer* const pCardRenderer = QueryRenderer<CBuildingBlocks_CardRenderer>())
	{
		if (IRenderToTextureObject* const pRTTO = pCardMgr->RegisterCard(*this))
		{
			m_RTTOID = pRTTO->GetId();
			pCardRenderer->GetRTTOwner()->m_pRTTObject = pRTTO;
			pCardRenderer->OnNodeRegistered();
		}
	}
	else
	{
		m_RTTOID = -1;
	}
}

void CBuildingBlocks_CardSceneNode::OnRendererDeactivated()
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return;
			}
		}
	}

	if (IBuildingBlocksCardManager* const pCardMgr = m_pEnvironment->GetCardManager())
	{
		pCardMgr->UnregisterCard(*this);
	}

	if (CBuildingBlocks_CardRenderer* const pCardRenderer = QueryRenderer<CBuildingBlocks_CardRenderer>())
	{
		pCardRenderer->OnNodeUnregistered();
	}
}

void CBuildingBlocks_CardSceneNode::OnPreDelete()
{
	if (IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment())
	{
		if (IBuildingBlocksCardManager* const pCardMgr = pEnv->GetCardManager())
		{
			pCardMgr->UnregisterCard(*this);
		}
	}

	m_pTextureElement = nullptr;
	CBuildingBlocks_SceneNode::OnPreDelete();
}

void CBuildingBlocks_CardSceneNode::OnPreCullChildrenNodes()
{
	m_pTextureElement = nullptr;
	CBuildingBlocks_SceneNode::OnPreCullChildrenNodes();
}

void CBuildingBlocks_CardSceneNode::OnUncullChildrenNodes()
{
	CBuildingBlocks_SceneNode::OnUncullChildrenNodes();
	OnPostInitialize();
}

IBuildingBlocksRenderer* CBuildingBlocks_CardSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService)
{
	return new CBuildingBlocks_CardRenderer(*this, rService);
}

void CBuildingBlocks_CardSceneNode::OnPostInitialize()
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return;
			}
		}
	}

	if (m_childNode == nullptr)
	{
		return;
	}

	std::vector<CBuildingBlocks_SceneNode*, TempAllocator<CBuildingBlocks_SceneNode*>> defChildNodes;
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		bool bPush = false;
		const int rendererType = static_cast<int>(pChild->GetRendererType());
		if (rendererType == 2 || rendererType == 3 || pChild->m_rDef->GetWidgetType() == EBuildingBlocks_WidgetType::eWT_Canvas)
		{
			bPush = true;
		}
		else if (rendererType == 0)
		{
			pChild->ForEachChild(
				[&bPush](CBuildingBlocks_SceneNode* pDescendant) -> bool
				{
					if (bPush)
					{
						return false;
					}
					const int descRendererType = static_cast<int>(pDescendant->GetRendererType());
					if (descRendererType == 2 || descRendererType == 3 || pDescendant->m_rDef->GetWidgetType() == EBuildingBlocks_WidgetType::eWT_Canvas)
					{
						bPush = true;
						return false;
					}
					return true;
				},
				true);
		}

		if (bPush)
		{
			defChildNodes.push_back(pChild);
		}
	}

	m_pTextureElement = static_cast<CBuildingBlocks_CardTextureElementSceneNode*>(
		m_pEnvironment->CreateNode(
			*m_pTextureElementDef,
			this,
			m_namespaceURL,
			IBuildingBlocksCanvasEnvironment::EDeferredInstantationFeatures::Enabled));
	if (m_pTextureElement != nullptr)
	{
		for (CBuildingBlocks_SceneNode* const pDefChild : defChildNodes)
		{
			pDefChild->SetParent(m_pTextureElement);
		}

		if (GetTargetPreviewSceneDef()->UsesMeters())
		{
			IBuildingBlocksCanvasEnvironment* const pEnv = m_pProxyEnvironment != nullptr ? m_pProxyEnvironment : m_pEnvironment;
			if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = pEnv->GetPrimitiveService())
			{
				const float stageRadius = pPrimitiveService->GetCardStageRadius();
				m_pxPerMeter = (stageRadius < FLT_EPSILON) ? 1.0f : (1918.0f / stageRadius);
			}
		}

		UpdateSizeBehavior();
	}
}

void CBuildingBlocks_CardSceneNode::OnPostUpdate()
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				return;
			}
		}
	}

	if (IsDirty(0x80000uLL))
	{
		CRY_ASSERT_MESSAGE(
			GetField(EBuildingBlocksIntegerField::TextureGroup) < 11,
			"[BuildingBlocks] %s : Attempted to set an out of bounds texture group on node: %s.",
			"CBuildingBlocks_CardSceneNode::OnPostUpdate",
			m_rDef->m_name.c_str());

		const int64 rawGroup = GetField(EBuildingBlocksIntegerField::TextureGroup);
		const int64 clampedGroup = (rawGroup >= 0) ? (rawGroup < 10 ? rawGroup : 10) : 0;
		UpdateIntegerField(EBuildingBlocksIntegerField::TextureGroup, clampedGroup);
		DebugGUI_ApplyFieldModificationReason(
			BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksIntegerField::TextureGroup),
			static_cast<EFieldModifyReason::Enum>(1));

		if (HasBoolFlag(ePerformedInitialUpdate))
		{
			CRY_ASSERT_MESSAGE(
				HasBoolFlag(eAllowCulling),
				"[BuildingBlocks] %s : Card node [%s] must allow culling in order to change texture groups at runtime.",
				"CBuildingBlocks_CardSceneNode::OnPostUpdate",
				m_rDef->m_name.c_str());
			CRY_ASSERT_MESSAGE(
				g_pCIGUICVars->ui_buildingBlocks.cullingFlags != 0,
				"[BuildingBlocks] %s : Culling must be enabled in order to change texture groups at runtime.",
				"CBuildingBlocks_CardSceneNode::OnPostUpdate");

			if (IBuildingBlocksCardManager* const pCardMgr = m_pEnvironment->GetCardManager())
			{
				if (m_currentTextureGroup != static_cast<uint8>(GetField(EBuildingBlocksIntegerField::TextureGroup)))
				{
					pCardMgr->RegisterForTextureGroupChange(*this);
				}
			}
		}
		else
		{
			m_currentTextureGroup = static_cast<uint8>(GetField(EBuildingBlocksIntegerField::TextureGroup));
		}
	}

	if (IsDirty(0x200uLL) && HasBoolFlag(eCalculatedIsActive))
	{
		RequestProcessPreparePhase(0x80u);
	}
}

int CBuildingBlocks_CardSceneNode::GetRTTOID() const
{
	if (m_rDef->m_previewSceneFlattened.get() == nullptr)
	{
		if (const IEntityComponentUIPrimitiveRenderNode* const pPrimitiveService = m_pEnvironment->GetPrimitiveService())
		{
			if (pPrimitiveService->GetFlattenBehavior() == EBuildingBlocksFlattenBehavior::FlattenAs2D)
			{
				if (m_parentNode != nullptr)
				{
					return m_parentNode->GetRTTOID();
				}
				return m_pEnvironment->GetDefaultRTTOID();
			}
		}
	}

	return m_RTTOID;
}

uint64 CBuildingBlocks_CardSceneNode::GetInitialNonDirtyFlags() const
{
	return 542720uLL;
}

uint32 CBuildingBlocks_CardSceneNode::GetPrimSlot() const
{
	if (const CBuildingBlocks_CardRenderer* const pCardRenderer = QueryRenderer<CBuildingBlocks_CardRenderer>())
	{
		return pCardRenderer->GetSlot();
	}

	CRY_ASSERT_MESSAGE(
		false,
		"[BuildingBlocks] %s : Primitive slot does not exist because the renderer is deactivated. Node: %s",
		"CBuildingBlocks_CardSceneNode::GetPrimSlot",
		m_rDef->m_name.c_str());
	return 0u;
}

int8 CBuildingBlocks_CardSceneNode::GetTextureGroup() const
{
	return static_cast<int8>(m_currentTextureGroup);
}

Vec2_tpl<float> CBuildingBlocks_CardSceneNode::GetTextureSize(bool currentSize) const
{
	if (currentSize)
	{
		const float width = roundf((m_calculatedSize.x - m_postTransformSizeOffset.x) * m_pxPerMeter);
		const float height = roundf((m_calculatedSize.y - m_postTransformSizeOffset.y) * m_pxPerMeter);
		return Vec2_tpl<float>(width, height);
	}

	Vec4_tpl<float> constraints;
	GetSizeConstraints(constraints);
	const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
	const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
	float w = GetField(EBuildingBlocksNumberField::SizeX);
	float h = GetField(EBuildingBlocksNumberField::SizeY);

	if (widthBehavior == EBuildingBlocks_SizeBehavior::Auto)
	{
		w = 1.0f;
	}
	else
	{
		bool hasValidParent = true;
		if (widthBehavior == EBuildingBlocks_SizeBehavior::PercentOfParent)
		{
			if (m_parentNode != nullptr)
			{
				w *= m_parentNode->GetContentSize().x;
			}
			else
			{
				hasValidParent = false;
			}
		}
		if (static_cast<uint32>(widthBehavior) > 1u && hasValidParent)
		{
			w = std::max(constraints.x, w);
			w = std::min(constraints.z, w);
		}
		else if (widthBehavior == EBuildingBlocks_SizeBehavior::PercentOfParent && hasValidParent)
		{
			w = std::max(constraints.x, w);
			w = std::min(constraints.z, w);
		}
		w = std::max(0.0f, w);
	}

	if (heightBehavior == EBuildingBlocks_SizeBehavior::Auto)
	{
		h = 1.0f;
	}
	else
	{
		bool hasValidParent = true;
		if (heightBehavior == EBuildingBlocks_SizeBehavior::PercentOfParent)
		{
			if (m_parentNode != nullptr)
			{
				h *= m_parentNode->GetContentSize().y;
			}
			else
			{
				hasValidParent = false;
			}
		}
		if ((static_cast<uint32>(heightBehavior) > 1u || heightBehavior == EBuildingBlocks_SizeBehavior::PercentOfParent) && hasValidParent)
		{
			h = std::max(constraints.y, h);
			h = std::min(constraints.w, h);
		}
		h = std::max(0.0f, h);
	}

	return Vec2_tpl<float>(roundf(w * m_pxPerMeter), roundf(h * m_pxPerMeter));
}

float CBuildingBlocks_CardSceneNode::GetContentScalar() const
{
	if (m_localConstantScale > 0.0f)
	{
		return m_localConstantScale;
	}
	return 1.0f;
}

void CBuildingBlocks_CardSceneNode::UpdateTextureElement(
	const Vec2_tpl<float>& pos,
	const Vec2_tpl<float>& uvStart,
	const Vec2_tpl<float>& uvSize,
	const Vec2_tpl<float>& scalars)
{
	if (m_pTextureElement != nullptr)
	{
		const float widthPx = roundf((m_calculatedSize.x - m_postTransformSizeOffset.x) * m_pxPerMeter);
		const float heightPx = roundf((m_calculatedSize.y - m_postTransformSizeOffset.y) * m_pxPerMeter);
		const float contentScalar = GetContentScalar();

		const EBuildingBlocks_SizeBehavior::Enum widthBehavior = GetWidthBehaviorAsEnum();
		const EBuildingBlocks_SizeBehavior::Enum heightBehavior = GetHeightBehaviorAsEnum();
		if (widthBehavior == EBuildingBlocks_SizeBehavior::Auto || heightBehavior == EBuildingBlocks_SizeBehavior::Auto)
		{
			if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pUpdater =
				GetFieldUpdater(EBuildingBlocksBooleanField::AffectsAutosize, false))
			{
				pUpdater->m_isPostUpdateSuspended = true;
				pUpdater->UpdateValue(false);
			}
		}

		m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::PosX, pos.x);
		m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
			BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::PosX),
			static_cast<EFieldModifyReason::Enum>(1));
		m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::PosY, pos.y);
		m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
			BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::PosY),
			static_cast<EFieldModifyReason::Enum>(1));

		if (widthPx < heightPx)
		{
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::ScaleX, contentScalar * scalars.y);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleX),
				static_cast<EFieldModifyReason::Enum>(1));
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::ScaleY, contentScalar * scalars.x);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleY),
				static_cast<EFieldModifyReason::Enum>(1));
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::OrientationZ, -90.0f);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::OrientationZ),
				static_cast<EFieldModifyReason::Enum>(1));
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::PivotX, 1.0f);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::PivotX),
				static_cast<EFieldModifyReason::Enum>(1));
		}
		else
		{
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::ScaleX, contentScalar * scalars.x);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleX),
				static_cast<EFieldModifyReason::Enum>(1));
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::ScaleY, contentScalar * scalars.y);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::ScaleY),
				static_cast<EFieldModifyReason::Enum>(1));
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::OrientationZ, 0.0f);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::OrientationZ),
				static_cast<EFieldModifyReason::Enum>(1));
			m_pTextureElement->UpdateNumberField(EBuildingBlocksNumberField::PivotX, 0.0f);
			m_pTextureElement->DebugGUI_ApplyFieldModificationReason(
				BuildingBlocks_GetSequentialFieldFromType(EBuildingBlocksNumberField::PivotX),
				static_cast<EFieldModifyReason::Enum>(1));
		}

		if (GetWidthBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto
			|| GetHeightBehaviorAsEnum() == EBuildingBlocks_SizeBehavior::Auto)
		{
			if (CBuildingBlocksUninterpolatedFieldValueUpdater<bool>* const pUpdater =
				GetFieldUpdater(EBuildingBlocksBooleanField::AffectsAutosize, false))
			{
				pUpdater->UpdateValue(true);
				pUpdater->m_isPostUpdateSuspended = false;
			}
		}
	}

	if (CBuildingBlocks_CardRenderer* const pCardRenderer = QueryRenderer<CBuildingBlocks_CardRenderer>())
	{
		m_uvCenter.x = uvStart.x + (uvSize.x * 0.5f);
		m_uvCenter.y = uvStart.y + (uvSize.y * 0.5f);
		m_uvCenter.z = 0.0f;
	}
}

bool CBuildingBlocks_CardSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	if (!HasBoolFlag(eCalculatedIsActive))
	{
		return false;
	}

	bool foundAny = false;
	std::vector<SNavigableElement> tempElements;
	for (CBuildingBlocks_SceneNode* pChild = m_childNode; pChild != nullptr; pChild = pChild->m_siblingNode)
	{
		if (pChild->GetPickableObject() == nullptr)
		{
			foundAny |= pChild->GetNavigableElements(tempElements);
		}
	}

	rOUT_elements.reserve(rOUT_elements.size() + tempElements.size());
	IBuildingBlocksCardManager* const pCardMgr = m_pEnvironment->GetCardManager();
	if (pCardMgr == nullptr)
	{
		return foundAny;
	}

	pCardMgr->GetRTTAspect(static_cast<uint8>(m_currentTextureGroup));
	for (const SNavigableElement& elem : tempElements)
	{
		rOUT_elements.push_back(elem);
	}

	return foundAny;
}

Vec3 CBuildingBlocks_CardSceneNode::GetNavigablePosition() const
{
	return m_uvCenter;
}

Vec2 CBuildingBlocks_CardSceneNode::CalcScreenPosition() const
{
	if (m_pPickableObject != nullptr)
	{
		if (const IPickableObject* const pParent = m_pPickableObject->GetParent())
		{
			const Vec3_tpl<double> transformed = pParent->TransformObjectPosition(
				Vec3_tpl<double>(
					static_cast<double>(m_uvCenter.x),
					static_cast<double>(m_uvCenter.y),
					static_cast<double>(m_uvCenter.z)));
			return Vec2(static_cast<float>(transformed.x), static_cast<float>(transformed.y));
		}
	}
	return Vec2(0.0f, 0.0f);
}

#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_CardSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_CardManager.h"
#include "BuildingBlocks/BuildingBlocks_CardRenderer.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"
#include "PickableObjects/PickableObjectBuildingBlocks.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryMath/Cry_Camera.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksCardManager.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksPreviewSceneService.h>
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
	if (m_textureGroup >= 11)
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"m_textureGroup < 11;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:106;[BuildingBlocks] Card [%s] has a texture group set that exceeds the maximum number of allowed texture groups.",
			m_name.c_str());
	}
}

class _CBuildingBlocks_CardTextureElementSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_CardTextureElementSceneNode::StaticInitialize();

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:64;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:64;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:113;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:113;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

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

	cigHandleCodeAssertDynamicMessageImpl(
		"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:76;[BuildingBlocks] %s : invalid renderer for for widget '%s'",
		"CBuildingBlocks_CardTextureElementSceneNode::GetHostPreviewSceneUID",
		m_rDef->m_name.c_str());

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
	, m_localTextureGroup(rCardDef.m_textureGroup)
	, m_localGhostPrimCount(rCardDef.m_ghostPrimitiveSettings.m_count)
	, m_localGhostPrimRearOffset(rCardDef.m_ghostPrimitiveSettings.m_rearOffset)
	, m_localFlipHorizontal(rCardDef.m_flipHorizontal)
	, m_localFlipVertical(rCardDef.m_flipVertical)
	, m_localIsFacingCamera(rCardDef.m_isFacingCamera)
	, m_localHasPerspective(rCardDef.m_hasPerspective)
	, m_rCardDef(&rCardDef)
	, m_useRTTCamera(false)
{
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
	if (GetField(EBuildingBlocksBooleanField::FlattenAs2D) && GetFlattenedPreviewScene() == nullptr)
	{
		return 1u;
	}
	return 16u;
}

IPickableObject* CBuildingBlocks_CardSceneNode::CreatePickable()
{
	if (GetRequiresPickable())
	{
		CryStackStringT<char, 512> debugName(m_rDef->m_name.c_str());
		debugName += " (Card)";
		const EPickableCollision collisionType = m_rDef->m_interactions.m_blocksCursor
			? EPickableCollision::Opaque
			: EPickableCollision::Cutout;
		return new CPickableObjectBuildingBlocksCard(GetEffectiveEnvironment(), this, 0, collisionType, debugName.c_str());
	}
	return nullptr;
}

bool CBuildingBlocks_CardSceneNode::OnShouldBeCulled() const
{
	if (!CBuildingBlocks_SceneNode::OnShouldBeCulled())
	{
		return false;
	}
	return true;
}

void CBuildingBlocks_CardSceneNode::OnRevived()
{
	CBuildingBlocks_SceneNode::OnRevived();
	OnPostInitialize();
}

void CBuildingBlocks_CardSceneNode::UpdateSizeBehavior()
{
	CBuildingBlocks_SceneNode::UpdateSizeBehavior();
}

Vec3 CBuildingBlocks_CardSceneNode::CalculateAutosizeDimensions()
{
	const Vec3 baseSize = CBuildingBlocks_SceneNode::CalculateAutosizeDimensions();
	if (m_pTextureElement == nullptr)
	{
		return baseSize;
	}

	const Vec2_tpl<float> texSize = GetTextureSize(false);
	const float scalar = GetContentScalar();
	return Vec3(texSize.x * scalar, texSize.y * scalar, baseSize.z);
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
	CBuildingBlocks_SceneNode::OnSizeChange(rPreviousSize);

	if (IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment())
	{
		if (IBuildingBlocksCardManager* const pCardMgr = pEnv->GetCardManager())
		{
			pCardMgr->MarkForRepacking(m_currentTextureGroup);
		}
	}
}

void CBuildingBlocks_CardSceneNode::OnRendererActivated()
{
	CBuildingBlocks_SceneNode::OnRendererActivated();

	IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment();
	IBuildingBlocksCardManager* const pCardMgr = (pEnv != nullptr) ? pEnv->GetCardManager() : nullptr;
	if (pCardMgr == nullptr)
	{
		const IEntityPtr pHost = (pEnv != nullptr) ? pEnv->GetHostPtr() : IEntityPtr();
		const char* const pHostName = pHost ? pHost->GetName() : "";
		cigHandleDataAssertDynamicMessageImpl(
			Development_GetAssetName(),
			EDevTeam::UITech,
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:384;[BuildingBlocks] Card manager not found. Check that entity '%s' is set up with primitive, render to texture, and flash service components.",
			pHostName);
		return;
	}

	if (m_pRenderer == nullptr || m_pRenderer->GetType() != CBuildingBlocks_CardRenderer::GetTypeStatic())
	{
		return;
	}

	CBuildingBlocks_CardRenderer* const pCardRenderer = static_cast<CBuildingBlocks_CardRenderer*>(m_pRenderer);
	pCardRenderer->OnNodeRegistered();
	pCardMgr->RegisterCard(*this);
}

void CBuildingBlocks_CardSceneNode::OnRendererDeactivated()
{
	if (IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment())
	{
		if (IBuildingBlocksCardManager* const pCardMgr = pEnv->GetCardManager())
		{
			pCardMgr->UnregisterCard(*this);
		}
	}

	if (m_pRenderer != nullptr && m_pRenderer->GetType() == CBuildingBlocks_CardRenderer::GetTypeStatic())
	{
		CBuildingBlocks_CardRenderer* const pCardRenderer = static_cast<CBuildingBlocks_CardRenderer*>(m_pRenderer);
		pCardRenderer->OnNodeUnregistered();
	}

	CBuildingBlocks_SceneNode::OnRendererDeactivated();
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
	CBuildingBlocks_SceneNode::OnPostInitialize();

	if (m_pTextureElementDef == nullptr)
	{
		m_pTextureElementDef = std::make_unique<SBuildingBlocks_CardTextureWidgetDef>();
		m_pTextureElementDef->m_name = "__cardtextureelement__";
		m_pTextureElementDef->m_position.x = 0.0f;
		m_pTextureElementDef->m_position.y = 0.0f;
		m_pTextureElementDef->m_size.x = 1.0f;
		m_pTextureElementDef->m_size.y = 1.0f;
	}

	if (m_pTextureElement == nullptr)
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment();
		if (pEnv != nullptr)
		{
			CBuildingBlocks_CardTextureElementSceneNode* const pElement =
				new CBuildingBlocks_CardTextureElementSceneNode(*m_pTextureElementDef, *pEnv, m_namespaceURL);
			if (pElement != nullptr)
			{
				AddChild(pElement);
				m_pTextureElement = pElement;
			}
		}
	}
}

void CBuildingBlocks_CardSceneNode::OnPostUpdate()
{
	CBuildingBlocks_SceneNode::OnPostUpdate();

	if (m_pTextureElement == nullptr || m_pRenderer == nullptr || m_pRenderer->GetType() != CBuildingBlocks_CardRenderer::GetTypeStatic())
	{
		return;
	}

	if (m_localConstantScale > 0.0f && gEnv != nullptr && gEnv->pSystem != nullptr)
	{
		const CCamera& rViewCam = gEnv->pSystem->GetViewCamera();
		const Vec3 worldPos = GetWorldTransform().t;
		const float distance = worldPos.GetDistance(rViewCam.GetPosition());
		const float newPxPerMeter = distance * m_localConstantScale;
		if (std::fabsf(newPxPerMeter - m_pxPerMeter) > 1.0f)
		{
			m_pxPerMeter = newPxPerMeter;
			if (IBuildingBlocksCanvasEnvironment* const pEnv = GetEffectiveEnvironment())
			{
				if (IBuildingBlocksCardManager* const pCardMgr = pEnv->GetCardManager())
				{
					pCardMgr->MarkForRepacking(m_currentTextureGroup);
				}
			}
		}
	}
}

int CBuildingBlocks_CardSceneNode::GetRTTOID() const
{
	return m_RTTOID;
}

uint64 CBuildingBlocks_CardSceneNode::GetInitialNonDirtyFlags() const
{
	return 542720uLL;
}

uint32 CBuildingBlocks_CardSceneNode::GetPrimSlot() const
{
	if (m_pRenderer == nullptr || m_pRenderer->GetType() != CBuildingBlocks_CardRenderer::GetTypeStatic())
	{
		cigHandleCodeAssertDynamicMessageImpl(
			"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_CardSceneNode.cpp:555;[BuildingBlocks] %s : Primitive slot does not exist because the renderer is deactivated. Node: %s",
			"CBuildingBlocks_CardSceneNode::GetPrimSlot",
			m_rDef->m_name.c_str());
		return 0u;
	}

	const CBuildingBlocks_CardRenderer* const pCardRenderer = static_cast<const CBuildingBlocks_CardRenderer*>(m_pRenderer);
	return pCardRenderer->GetSlot();
}

int8 CBuildingBlocks_CardSceneNode::GetTextureGroup() const
{
	return m_localTextureGroup;
}

Vec2_tpl<float> CBuildingBlocks_CardSceneNode::GetTextureSize(bool currentSize) const
{
	const Vec3 nodeSize = currentSize ? GetSize() : m_calculatedSize;
	float width = nodeSize.x;
	float height = nodeSize.y;

	if (m_pTextureElement != nullptr)
	{
		const Vec2_tpl<float> elemSize = m_pTextureElement->GetSize2D();
		if (elemSize.x > 0.0f && elemSize.y > 0.0f)
		{
			width = elemSize.x;
			height = elemSize.y;
		}
	}

	const float scalar = GetContentScalar();
	return Vec2_tpl<float>(width * scalar, height * scalar);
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
	const Vec2_tpl<float>& uvSize)
{
	if (m_pTextureElement == nullptr)
	{
		return;
	}

	m_uvCenter = uvStart + (uvSize * 0.5f);
	m_pTextureElement->SetPosition2D(pos);
	m_pTextureElement->SetSize2D(uvSize);
}

bool CBuildingBlocks_CardSceneNode::GetNavigableElements(std::vector<SNavigableElement>& rOUT_elements)
{
	return CBuildingBlocks_SceneNode::GetNavigableElements(rOUT_elements);
}

Vec3 CBuildingBlocks_CardSceneNode::GetNavigablePosition() const
{
	return GetWorldTransform().t;
}

Vec2 CBuildingBlocks_CardSceneNode::CalcScreenPosition() const
{
	if (gEnv == nullptr || gEnv->pRenderer == nullptr)
	{
		return Vec2(0.0f, 0.0f);
	}

	const Vec3 worldPos = GetWorldTransform().t;
	Vec3 projectedPos(0.0f, 0.0f, 0.0f);
	gEnv->pRenderer->ProjectToScreen(worldPos.x, worldPos.y, worldPos.z, &projectedPos.x, &projectedPos.y, &projectedPos.z);
	return Vec2(projectedPos.x * 0.01f, projectedPos.y * 0.01f);
}

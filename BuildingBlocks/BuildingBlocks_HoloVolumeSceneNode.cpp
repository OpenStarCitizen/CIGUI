#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_HoloVolumeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_HoloVolumeRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_HoloVolumeSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_HoloVolumeSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_HoloVolumeSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_HoloVolumeSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_HoloVolumeSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_HoloVolumeSceneNode::s_kStringFieldUpdaterSettings[57];

void SBuildingBlocks_HoloVolumeWidgetDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_HoloVolumeWidgetDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<SBuildingBlocks_PreviewSceneHoloVolumeDef>("previewScene", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_previewScene)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("pickableTag", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_refPickableTag)),
		SDataCoreFieldDesc::Create<IRenderToTextureObject::ERenderType>("renderType", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_renderType)),
		SDataCoreFieldDesc::Create<EHolographicVolumeType::Enum>("volumeType", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_volumeType)),
		SDataCoreFieldDesc::Create<float>("objectFadeDist", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_objectFadeDist)),
		SDataCoreFieldDesc::Create<float>("coordinateSpace", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_coordinateSpace)),
		SDataCoreFieldDesc::Create<bool>("enableSSDO", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_enableSSDO)),
		SDataCoreFieldDesc::Create<bool>("enableSubsurfaceScattering", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_enableSubsurfaceScattering)),
		SDataCoreFieldDesc::Create<bool>("enableTAA", offsetof(SBuildingBlocks_HoloVolumeWidgetDef, m_enableTAA)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		9u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_HoloVolumeWidgetDef));
}

class _CBuildingBlocks_HoloVolumeSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_HoloVolumeSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LocalCoordinateSpace] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_HoloVolumeSceneNode, m_localCoordinateSpace), 4u, 0x200uLL, 0u, 0u, 0u, 0u);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_HoloVolumeWidgetDef::Register("BuildingBlocks_WidgetHoloVolume", pDC, false);
	}
};

static _CBuildingBlocks_HoloVolumeSceneNode_AutoRegister s___CBuildingBlocks_HoloVolumeSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_HoloVolumeWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	CBuildingBlocks_HoloVolumeSceneNode* const pNode = new CBuildingBlocks_HoloVolumeSceneNode(*this, rEnvironment, rNamespaceURL);
	if (pNode != nullptr)
	{
		if (const SDCTag* const pTag = m_refPickableTag.GetRootStruct())
		{
			pNode->m_pickableTag = pTag->m_tag;
		}
		pNode->RequestProcessPreparePhase(2u);
	}
	return pNode;
}

const char* SBuildingBlocks_HoloVolumeWidgetDef::DebugGUI_GetTypeName() const
{
	return "Element - HoloVolume";
}

const char* SBuildingBlocks_HoloVolumeWidgetDef::GetTypeName() const
{
	return "BuildingBlocks_WidgetHoloVolume";
}

const CStringHash SBuildingBlocks_HoloVolumeWidgetDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

IBuildingBlocksRenderer* CBuildingBlocks_HoloVolumeSceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService)
{
	return new CBuildingBlocks_HoloVolumeRenderer(*this, rEntityService);
}

SBuildingBlocksPreviewSceneID CBuildingBlocks_HoloVolumeSceneNode::GetHostPreviewSceneUID() const
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_HoloVolumeRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_HoloVolumeRenderer* const pHoloVolumeRenderer =
			static_cast<const CBuildingBlocks_HoloVolumeRenderer*>(m_pRenderer))
		{
			return SBuildingBlocksPreviewSceneID(&m_rHoloVolumeDef->m_previewScene, pHoloVolumeRenderer->GetRTTOwner());
		}
	}

	cigHandleCodeAssertDynamicMessageImpl(
		"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_HoloVolumeSceneNode.cpp:87;[BuildingBlocks] %s : invalid renderer for for widget '%s'",
		"CBuildingBlocks_HoloVolumeSceneNode::GetHostPreviewSceneUID",
		m_rDef->m_name.c_str());

	return SBuildingBlocksPreviewSceneID(SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance(), nullptr);
}

void CBuildingBlocks_HoloVolumeSceneNode::OnRevived()
{
	if (const SDCTag* const pTag = m_rHoloVolumeDef->m_refPickableTag.GetRootStruct())
	{
		m_pickableTag = pTag->m_tag;
	}
	RequestProcessPreparePhase(2u);
}

const IBuildingBlocks_PreviewSceneBaseDef& CBuildingBlocks_HoloVolumeSceneNode::GetHostPreviewSceneDef() const
{
	return m_rHoloVolumeDef->m_previewScene;
}

AABB_tpl<float> CBuildingBlocks_HoloVolumeSceneNode::GetVolumeLocalBounds() const
{
	const EHolographicVolumeType::Enum volumeType = m_rHoloVolumeDef->m_volumeType;
	if (volumeType == static_cast<EHolographicVolumeType::Enum>(0))
	{
		const Vec3 halfSize = m_calculatedSize * 0.5f;
		const float maxHalf = std::max({ halfSize.x, halfSize.y, halfSize.z });
		return AABB_tpl<float>(Vec3(-maxHalf, -maxHalf, -maxHalf), Vec3(maxHalf, maxHalf, maxHalf));
	}

	if (volumeType == EHolographicVolumeType::Cube)
	{
		const Vec3 halfSize = m_calculatedSize * 0.5f;
		return AABB_tpl<float>(-halfSize, halfSize);
	}

	return AABB_tpl<float>(Vec3(-1.0f, -1.0f, -1.0f), Vec3(1.0f, 1.0f, 1.0f));
}

bool CBuildingBlocks_HoloVolumeSceneNode::ShouldPerformInteractions() const
{
	return HasBoolFlag(4u);
}

void CBuildingBlocks_HoloVolumeSceneNode::OnCursorEnter()
{
	OnCursorMove(Vec3(ZERO), IEntityPtr());
}

void CBuildingBlocks_HoloVolumeSceneNode::OnCursorLeave()
{
	OnCursorClear();
}

void CBuildingBlocks_HoloVolumeSceneNode::OnCursorDown(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr, bool doubleClick)
{
	if (doubleClick)
	{
		OnDoubleClick(buttonId, Vec3(cursorPos.x, cursorPos.y, 0.0f), userPtr);
	}
	else
	{
		OnButtonDown(buttonId, Vec3(cursorPos.x, cursorPos.y, 0.0f), userPtr);
	}
}

void CBuildingBlocks_HoloVolumeSceneNode::OnCursorUp(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr)
{
	OnButtonUp(buttonId, Vec3(cursorPos.x, cursorPos.y, 0.0f), userPtr);
}

void CBuildingBlocks_HoloVolumeSceneNode::OnCursorWheel(float wheelDelta, IEntityPtr userPtr)
{
	OnMouseWheel(wheelDelta, userPtr);
}

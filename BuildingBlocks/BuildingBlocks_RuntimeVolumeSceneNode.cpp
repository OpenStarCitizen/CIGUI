#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_RuntimeVolumeSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_RuntimeVolumeRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <algorithm>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeVolumeSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeVolumeSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeVolumeSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeVolumeSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeVolumeSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_RuntimeVolumeSceneNode::s_kStringFieldUpdaterSettings[57];

class _CBuildingBlocks_RuntimeVolumeSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_RuntimeVolumeSceneNode::StaticInitialize();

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
		static SRecordCreator<SBuildingBlocks_RuntimeVolumeWidgetDef> creator;
		static SDataCoreFieldDesc defs[] =
		{
			SDataCoreFieldDesc::Create<RuntimeImageSource::Enum>("imageSource", offsetof(SBuildingBlocks_RuntimeVolumeWidgetDef, m_imageSource)),
			SDataCoreFieldDesc::Create<EHolographicVolumeType::Enum>("volumeType", offsetof(SBuildingBlocks_RuntimeVolumeWidgetDef, m_volumeType)),
			SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("pickableTag", offsetof(SBuildingBlocks_RuntimeVolumeWidgetDef, m_refPickableTag)),
			SDataCoreFieldDesc::Create<float>("objectFadeDist", offsetof(SBuildingBlocks_RuntimeVolumeWidgetDef, m_objectFadeDist)),
			SDataCoreFieldDesc()
		};
		pDC->RegisterStruct(
			SBuildingBlocks_RuntimeVolumeWidgetDef::TypeName(),
			&creator,
			defs,
			4u,
			"BuildingBlocks_DisplayWidget",
			false,
			sizeof(SBuildingBlocks_RuntimeVolumeWidgetDef));
	}
};

static _CBuildingBlocks_RuntimeVolumeSceneNode_AutoRegister s___CBuildingBlocks_RuntimeVolumeSceneNode_AutoRegister;

CBuildingBlocks_SceneNode* SBuildingBlocks_RuntimeVolumeWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_RuntimeVolumeSceneNode(*this, rEnvironment, rNamespaceURL);
}

void CBuildingBlocks_RuntimeVolumeSceneNode::StaticInitialize()
{
	s_kIntegerFieldUpdaterSettings[35] =
		SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_RuntimeVolumeSceneNode, m_localSource), 0x80000uLL, 0u, 0u, 0u, 0u, 0u);
}

CBuildingBlocks_RuntimeVolumeSceneNode::CBuildingBlocks_RuntimeVolumeSceneNode(
	const SBuildingBlocks_RuntimeVolumeWidgetDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rRuntimeVolumeDef(&rDef)
	, m_localSource(static_cast<int64>(rDef.m_imageSource))
{
	if (const SDCTag* const pTag = rDef.m_refPickableTag.GetRootStruct())
	{
		m_pickableTag = pTag->m_tag;
	}
	RequestProcessPreparePhase(2u);
}

IBuildingBlocksRenderer* CBuildingBlocks_RuntimeVolumeSceneNode::CreateEntityRenderer(IEntityComponentUIEntityService& rEntityService)
{
	return new CBuildingBlocks_RuntimeVolumeRenderer(*this, rEntityService);
}

void CBuildingBlocks_RuntimeVolumeSceneNode::OnRevived()
{
	if (const SDCTag* const pTag = m_rRuntimeVolumeDef->m_refPickableTag.GetRootStruct())
	{
		m_pickableTag = pTag->m_tag;
	}
	RequestProcessPreparePhase(2u);
}

bool CBuildingBlocks_RuntimeVolumeSceneNode::ShouldPerformInteractions() const
{
	return HasBoolFlag(4u);
}

void CBuildingBlocks_RuntimeVolumeSceneNode::OnCursorEnter()
{
	OnCursorMove(Vec3(ZERO), IEntityPtr());
}

void CBuildingBlocks_RuntimeVolumeSceneNode::OnCursorLeave()
{
	OnCursorClear();
}

void CBuildingBlocks_RuntimeVolumeSceneNode::OnCursorDown(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr, bool doubleClick)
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

void CBuildingBlocks_RuntimeVolumeSceneNode::OnCursorUp(int buttonId, Vec2_tpl<float> cursorPos, IEntityPtr userPtr)
{
	OnButtonUp(buttonId, Vec3(cursorPos.x, cursorPos.y, 0.0f), userPtr);
}

void CBuildingBlocks_RuntimeVolumeSceneNode::OnCursorWheel(float wheelDelta, IEntityPtr userPtr)
{
	OnMouseWheel(wheelDelta, userPtr);
}

AABB_tpl<float> CBuildingBlocks_RuntimeVolumeSceneNode::GetVolumeLocalBounds() const
{
	const EHolographicVolumeType::Enum volumeType = m_rRuntimeVolumeDef->m_volumeType;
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

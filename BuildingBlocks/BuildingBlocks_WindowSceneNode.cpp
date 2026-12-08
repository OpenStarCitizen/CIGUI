#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_WindowSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_WindowRenderer.h"
#include <CryCore/Assert/CigAssert.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_WindowSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_WindowSceneNode::s_kColorFieldUpdaterSettings[27];
SStaticFieldUpdaterSettings CBuildingBlocks_WindowSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_WindowSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_WindowSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_WindowSceneNode::s_kStringFieldUpdaterSettings[57];

void SBuildingBlocks_WindowCameraDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WindowCameraDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<float>("fov", offsetof(SBuildingBlocks_WindowCameraDef, m_fov)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		1u,
		nullptr,
		bDoPostLoad,
		sizeof(SBuildingBlocks_WindowCameraDef));
}

const char* SBuildingBlocks_WindowCameraDef::GetTypeName() const
{
	return "BuildingBlocks_WindowCamera";
}

const CStringHash SBuildingBlocks_WindowCameraDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

void SBuildingBlocks_WindowWidgetDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WindowWidgetDef> creator;
	static SDataCoreFieldDesc defs[] =
	{
		SDataCoreFieldDesc::Create<SBuildingBlocks_PreviewSceneRttWindowDef>("previewScene", offsetof(SBuildingBlocks_WindowWidgetDef, m_previewScene)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SDCTag>>("pickableTag", offsetof(SBuildingBlocks_WindowWidgetDef, m_refPickableTag)),
		SDataCoreFieldDesc::Create<SBuildingBlocks_WindowCameraDef>("camera", offsetof(SBuildingBlocks_WindowWidgetDef, m_camera)),
		SDataCoreFieldDesc::Create<IRenderToTextureObject::ERenderType>("renderType", offsetof(SBuildingBlocks_WindowWidgetDef, m_renderType)),
		SDataCoreFieldDesc::Create<float>("fadeTime", offsetof(SBuildingBlocks_WindowWidgetDef, m_fadeTime)),
		SDataCoreFieldDesc::Create<float>("loadDelay", offsetof(SBuildingBlocks_WindowWidgetDef, m_loadDelay)),
		SDataCoreFieldDesc::Create<float>("coordinateSpace", offsetof(SBuildingBlocks_WindowWidgetDef, m_coordinateSpace)),
		SDataCoreFieldDesc::Create<bool>("isStatic", offsetof(SBuildingBlocks_WindowWidgetDef, m_isStatic)),
		SDataCoreFieldDesc::Create<DataCoreRecordRef<SGrabCameraControlParams>>("grabCameraControlParams", offsetof(SBuildingBlocks_WindowWidgetDef, m_grabCameraControlParams)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		9u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_WindowWidgetDef));
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WindowWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	CBuildingBlocks_WindowSceneNode* const pNode = new CBuildingBlocks_WindowSceneNode(*this, rEnvironment, rNamespaceURL);
	if (pNode != nullptr)
	{
		if (const SDCTag* const pTag = m_refPickableTag.GetRootStruct())
		{
			pNode->m_pickableTag = pTag->m_tag;
		}
		pNode->m_processPrepareFlags |= 2u;
		pNode->EnableUpdatePhase(ESceneNodeProcessPhaseId::Prepare);
	}
	return pNode;
}

const char* SBuildingBlocks_WindowWidgetDef::DebugGUI_GetTypeName() const
{
	return "Element - Window";
}

const char* SBuildingBlocks_WindowWidgetDef::GetTypeName() const
{
	return "BuildingBlocks_WidgetWindow";
}

const CStringHash SBuildingBlocks_WindowWidgetDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

class _CBuildingBlocks_WindowSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_WindowSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::WindowCameraFOV] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_WindowSceneNode, m_localCameraFOV), 0u, 0x80000uLL, 0u, 0u, 0u, 0u);
		CBuildingBlocks_WindowSceneNode::s_kNumberFieldUpdaterSettings[EBuildingBlocksNumberField::LocalCoordinateSpace] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_WindowSceneNode, m_localCoordinateSpace), 4u, 0x200uLL, 0u, 0u, 0u, 0u);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_WindowSceneNode.cpp:54;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_WindowSceneNode.cpp:54;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		SBuildingBlocks_WindowWidgetDef::Register("BuildingBlocks_WidgetWindow", pDC, false);
		SBuildingBlocks_WindowCameraDef::Register("BuildingBlocks_WindowCamera", pDC, false);
	}
};

static _CBuildingBlocks_WindowSceneNode_AutoRegister s___CBuildingBlocks_WindowSceneNode_AutoRegister;

IBuildingBlocksRenderer* CBuildingBlocks_WindowSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService)
{
	return new CBuildingBlocks_WindowRenderer(*this, rService);
}

const IBuildingBlocks_PreviewSceneBaseDef& CBuildingBlocks_WindowSceneNode::GetHostPreviewSceneDef() const
{
	return m_rWindowDef->m_previewScene;
}

SBuildingBlocksPreviewSceneID CBuildingBlocks_WindowSceneNode::GetHostPreviewSceneUID() const
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_WindowRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_WindowRenderer* const pWindowRenderer = static_cast<const CBuildingBlocks_WindowRenderer*>(m_pRenderer))
		{
			return SBuildingBlocksPreviewSceneID(&m_rWindowDef->m_previewScene, pWindowRenderer->GetRTTOwner());
		}
	}

	cigHandleCodeAssertDynamicMessageImpl(
		"false;C:\\workspace\\CryEngine\\Code\\CryEngine\\CIGUI\\BuildingBlocks/BuildingBlocks_WindowSceneNode.cpp:106;[BuildingBlocks] %s : invalid renderer for for widget '%s'",
		"CBuildingBlocks_WindowSceneNode::GetHostPreviewSceneUID",
		m_rDef->m_name.c_str());

	return SBuildingBlocksPreviewSceneID(SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance(), nullptr);
}

int CBuildingBlocks_WindowSceneNode::GetRTTOID() const
{
	if (m_pRenderer != nullptr
		&& HasBoolFlag(0x20000u)
		&& m_pRenderer->GetType() == CBuildingBlocks_WindowRenderer::GetTypeStatic())
	{
		if (const CBuildingBlocks_WindowRenderer* const pWindowRenderer = static_cast<const CBuildingBlocks_WindowRenderer*>(m_pRenderer))
		{
			CBuildingBlocks_WindowRendererRTTOwner* const pRTTOwner = pWindowRenderer->GetRTTOwner();
			if (pRTTOwner == nullptr)
			{
				return -1;
			}

			int rttId = pRTTOwner->m_rttID;
			if (rttId == -1 && pRTTOwner->m_pRTTObject != nullptr)
			{
				if (pRTTOwner->m_pCachedFlashPlayerWrapper != nullptr)
				{
					pRTTOwner->m_pRTTObject->MT_SetFlashPlayer(pRTTOwner->m_pCachedFlashPlayerWrapper, 0, true, false);
				}
				rttId = pRTTOwner->m_pRTTObject->MT_GetID();
				pRTTOwner->m_rttID = rttId;
			}
			return rttId;
		}
	}

	return m_pEnvironment->GetDefaultRTTOID();
}

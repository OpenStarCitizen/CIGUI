#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LightRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LightSceneNode.h"
#include "CIGUI.h"
#include <Cry3DEngine/I3DEngine.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/IShader.h>
#include <CryThreading/CryThread.h>
#include <cstring>

const Quat_tpl<double> CBuildingBlocks_LightRenderer::s_kDefaultOrientation =
	Quat_tpl<double>::CreateRotationXYZ(Ang3_tpl<double>(0.0, 0.0, g_PI * 0.5));

CBuildingBlocks_LightRenderer::CBuildingBlocks_LightRenderer(
	CBuildingBlocks_LightSceneNode& rSceneNode,
	IEntityComponentUIEntityService& rEntityService)
	: CBuildingBlocks_BaseRenderer(rSceneNode)
	, m_rSceneNode(&rSceneNode)
	, m_rEntityService(&rEntityService)
	, m_pLight(nullptr)
	, m_parentTransform(IDENTITY)
	, m_updateRequested(0)
	, m_addedToRtt(false)
{
}

CBuildingBlocks_LightRenderer::~CBuildingBlocks_LightRenderer()
{
	if (m_pLight != nullptr)
	{
		OnDeactivate();
	}

	if (!m_lightImageFilename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_lightImageFilename.c_str(), this);
	}
}

void CBuildingBlocks_LightRenderer::OnActivate()
{
	const float radius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightRadius);
	const float intensity = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightIntensity);
	const float frustumAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightFrustumAngle);
	const float bulbRadius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightBulbRadius);
	const ColorB colorB = m_rSceneNode->GetField(EBuildingBlocksColorField::LightColor);

	m_pPreviewScene->GetRenderToTextureOwner();
	IZone* pZone = gEnv->pZoneSystem->GetUniverseRootZone();
	if (m_pPreviewScene->IsAttachedToParent())
	{
		const IEntityPtr pHost = m_rEntityService->GetHost();
		if (pHost)
		{
			pZone = pHost->GetZone();
			m_parentTransform = pHost->GetWorldTM();
		}
	}

	ILightRenderNode::SCreateParams params(AsyncSpawnDespawnState::CreateInstanceState(false));
	params.sName.Format("BuildingBlocks Light (%s)", m_rSceneNode->GetName());
	params.nRenderFlags = 0x100u;
	params.nFlags = 0x120040uLL;
	params.nZoneID = pZone->GetZoneID();
	params.matrix_zs = Matrix34_tpl<double>(m_parentTransform);
	params.fRadius = radius;
	params.fColor.r = (static_cast<float>(colorB.r) / 255.0f) * intensity;
	params.fColor.g = (static_cast<float>(colorB.g) / 255.0f) * intensity;
	params.fColor.b = (static_cast<float>(colorB.b) / 255.0f) * intensity;
	params.fColor.a = (static_cast<float>(colorB.a) / 255.0f) * intensity;
	params.fLightFrustumAngle = frustumAngle;
	params.fBulbRadius = bulbRadius;
	params.fMaxShadowCastDist = radius * 10.0f;
	params.nLightImportance = static_cast<uint8>(m_rSceneNode->m_rLightDef->m_light.m_importance);
	params.vFadeAABB = AABB(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
	if (m_rSceneNode->m_rLightDef->m_light.m_shadowCast)
	{
		params.nFlags |= 0x20uLL;
	}

	m_pLight = static_cast<ILightRenderNode*>(gEnv->p3DEngine->CreateRenderNode(eERType_Light, &params));
	if (m_pLight != nullptr && !m_lightImageFilename.empty())
	{
		m_pLight->UpdateFlags(m_pLight->GetFlags() | 0x2000uLL);
	}

	UpdateActive();
	UpdateLightParams();
	UpdateTransform();
	UpdateImagePath();
	if (m_pPreviewScene->IsAttachedToParent())
	{
		m_rEntityService->AddListener(this);
	}
}

void CBuildingBlocks_LightRenderer::OnDeactivate()
{
	CBuildingBlocks_BaseRenderer::OnDeactivate();

	if (m_rEntityService != nullptr)
	{
		m_rEntityService->RemoveListener(this);
	}

	if (m_pLight != nullptr)
	{
		if (m_addedToRtt && m_rEntityService != nullptr)
		{
			m_rEntityService->RemoveRenderLayerNodeFromRuntimeImages(m_pLight, 0);
		}
		else if (gEnv != nullptr && gEnv->p3DEngine != nullptr)
		{
			gEnv->p3DEngine->UnRegisterEntityAsJob(m_pLight);
		}

		if (gEnv != nullptr && gEnv->p3DEngine != nullptr)
		{
			gEnv->p3DEngine->DeleteRenderNode(m_pLight);
		}

		m_pLight = nullptr;
		m_addedToRtt = false;
	}
}

void CBuildingBlocks_LightRenderer::PrepareUpdate()
{
	UpdateTexturePtr();
}

void CBuildingBlocks_LightRenderer::Update()
{
	CBuildingBlocks_BaseRenderer::Update();

	if (m_pLight == nullptr)
	{
		return;
	}

	if (m_rSceneNode->IsDirty(5uLL))
	{
		UpdateActive();
	}

	if (m_rSceneNode->IsDirty(4uLL))
	{
		UpdateTransform();
	}

	if (m_rSceneNode->IsDirty(0x100000uLL))
	{
		UpdateImagePath();
	}

	if (m_rSceneNode->IsDirty(0x600000uLL) || m_updateRequested != 0)
	{
		UpdateLightParams();
	}

	m_updateRequested = 0;
}

void CBuildingBlocks_LightRenderer::RenderDebugHelpers(const SRenderDebugContext& rContext) const
{
	if (!m_rSceneNode->ShouldRenderDebug() || m_pLight == nullptr)
	{
		return;
	}

	if (IRenderAuxGeom* const pAuxGeom = gEnv->pRenderer ? gEnv->pRenderer->GetIRenderAuxGeom() : nullptr)
	{
		const Vec3 worldPos(m_parentTransform.t);
		const float radius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightRadius);
		const ColorB color = m_rSceneNode->GetField(EBuildingBlocksColorField::LightColor);
		pAuxGeom->DrawSphere(worldPos, radius, color, false);
	}
}

void CBuildingBlocks_LightRenderer::OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_imageTexturePtr = texturePtr;
	m_updateRequested |= 1u;
	if (m_rSceneNode != nullptr)
	{
		m_rSceneNode->RequestProcessPreparePhase(2u);
	}
}

void CBuildingBlocks_LightRenderer::OnXForm(const QuatTS_tpl<double>& rZoneTM)
{
	m_parentTransform = rZoneTM;
	UpdateTransform();
}

void CBuildingBlocks_LightRenderer::UpdateTexturePtr()
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	if (m_pLight != nullptr && m_imageTexturePtr != nullptr)
	{
		CDLight& rLight = m_pLight->GetLightProperties();
		rLight.m_pLightImage = m_imageTexturePtr.get();
		m_pLight->SetLightProperties(rLight);
	}
}

void CBuildingBlocks_LightRenderer::UpdateActive()
{
	if (m_pLight != nullptr)
	{
		m_pLight->SetRndFlags(ERF_HIDDEN, !ShouldRedraw());
	}
}

void CBuildingBlocks_LightRenderer::UpdateTransform()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	const Vec3 localTranslation = m_rSceneNode->GetTranslation(eST_World);
	const Quat localRotation = m_rSceneNode->GetRotation(eST_World);
	const Vec3 calculatedScale = GetCalculatedScale();

	const Quat_tpl<double> combinedRotation = Quat_tpl<double>(localRotation) * s_kDefaultOrientation;
	const QuatTS_tpl<double> localTransform(
		combinedRotation,
		Vec3_tpl<double>(localTranslation) * static_cast<double>(calculatedScale.x),
		1.0);
	const QuatTS_tpl<double> finalTransform = m_parentTransform * localTransform;

	Matrix34_tpl<double> worldMatrix(finalTransform);
	m_pLight->SetMatrix(Matrix34(worldMatrix));
}

void CBuildingBlocks_LightRenderer::UpdateImagePath()
{
	if (!m_lightImageFilename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_lightImageFilename.c_str(), this);
		m_lightImageFilename.clear();
	}

	const CryStackStringT<char, 512> imagePath = BuildingBlocksImageHelper::MakeValidImagePath(
		m_rSceneNode->GetField(EBuildingBlocksStringField::LightImagePath).c_str());

	const CryStringT<char> prefix("img://");
	if (imagePath.length() >= prefix.length() && std::strncmp(imagePath.c_str(), prefix.c_str(), prefix.length()) == 0)
	{
		m_lightImageFilename = imagePath.c_str() + prefix.length();
		g_pCIGUI->GetAssetManager()->AddTextureEntry(m_lightImageFilename.c_str(), this);
	}
}

void CBuildingBlocks_LightRenderer::UpdateLightParams()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	CDLight& rLight = m_pLight->GetLightProperties();
	const ColorB colorB = m_rSceneNode->GetField(EBuildingBlocksColorField::LightColor);
	const float intensity = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightIntensity);
	const ColorF linearColor = BuildingBlocks_GammaToLinear(colorB);

	rLight.SetLightColor(linearColor * intensity);
	rLight.m_fRadius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightRadius);
	rLight.m_fAttenuationBulbSize = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightBulbRadius);
	rLight.m_fLightFrustumAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightFrustumAngle);
	if (m_imageTexturePtr != nullptr)
	{
		rLight.m_pLightImage = m_imageTexturePtr.get();
	}
	m_pLight->SetLightProperties(rLight);
}

Vec3 CBuildingBlocks_LightRenderer::GetCalculatedScale() const
{
	return m_rSceneNode->GetScale(eST_World);
}

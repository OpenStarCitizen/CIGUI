#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_LightRenderer.h"

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "BuildingBlocks/BuildingBlocks_Helpers.h"
#include "BuildingBlocks/BuildingBlocks_LightSceneNode.h"
#include "CIGUI.h"
#include "CIGUICVars.h"
#include <Cry3DEngine/I3DEngine.h>
#include <Cry3DEngine/ILightRenderNode.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryEntitySystem/IEntity.h>
#include <CryRenderer/IRenderAuxGeom.h>
#include <CryRenderer/IRenderer.h>
#include <CryRenderer/IShader.h>
#include <CryThreading/CryThread.h>
#include <CryZoneSystem/IZoneSystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>
#include <cmath>
#include <limits>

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
	if (!m_lightImageFilename.empty())
	{
		g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_lightImageFilename.c_str(), this);
	}

	if (m_pPreviewScene->IsAttachedToParent())
	{
		m_rEntityService->RemoveListener(this);
	}

	if (m_pLight != nullptr)
	{
		if (m_addedToRtt)
		{
			if (IBuildingBlocksRenderToTextureOwner* const pRTTOwner = m_pPreviewScene->GetRenderToTextureOwner())
			{
				pRTTOwner->RemoveRenderNode(*m_pLight, true);
			}
			m_addedToRtt = false;
		}

		gEnv->pZoneSystem->ToggleAsyncSpawnDespawnState(RENDERNODE, &m_pLight->m_asyncSpawnDespawnState, true, false);
		gEnv->p3DEngine->DeleteLightSource(m_pLight);
		m_pLight = nullptr;
	}

	m_pPreviewScene = nullptr;
}

void CBuildingBlocks_LightRenderer::PrepareUpdate()
{
	if (g_pCIGUICVars->ui_buildingBlocks.enableHelpers != 0)
	{
		RenderDebugHelpers();
	}

	if (m_updateRequested != 0)
	{
		UpdateTexturePtr();
		m_updateRequested = 0;
	}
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

void CBuildingBlocks_LightRenderer::RenderDebugHelpers() const
{
	IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->m_pProxyEnvironment != nullptr
		? m_rSceneNode->m_pProxyEnvironment
		: m_rSceneNode->m_pEnvironment;
	const IEntityPtr pHost = pEnv->GetHostPtr();

	if (!DebugGUI_ShouldDebugDrawEntity(pHost) || !m_pPreviewScene->IsAttachedToParent())
	{
		return;
	}

	if ((m_rSceneNode->m_boolFlags & CBuildingBlocks_SceneNode::eCalculatedIsActive) == 0 || !m_rSceneNode->ShouldRenderDebug())
	{
		return;
	}

	const Matrix34 localMat(m_rSceneNode->m_cachedScale, m_rSceneNode->m_cachedRotation, m_rSceneNode->m_cachedTranslation);
	const QuatTS_tpl<double> localTransform(localMat);
	const QuatTS_tpl<double> zoneTransform = m_parentTransform * localTransform;

	const ColorB colorParam = m_rSceneNode->GetField(EBuildingBlocksColorField::LightColor);
	const float calculatedScale = GetCalculatedScale();

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 0x10) != 0)
	{
		IRenderAuxGeom* const pAuxGeom = gEnv->pRenderer->GetIRenderAuxGeom();
		const Vec3 direction = Matrix33_tpl<float>(zoneTransform.q).GetColumn1();
		pAuxGeom->DrawDirection(zoneTransform.t, direction, colorParam, static_cast<float>(zoneTransform.s), true, -1);
	}

	const int enableHelpers = g_pCIGUICVars->ui_buildingBlocks.enableHelpers;
	if ((enableHelpers & 2) != 0)
	{
		const float axisScale = static_cast<float>(0.5 * zoneTransform.s);
		if ((enableHelpers & 0x10) == 0)
		{
			const Vec3_tpl<double> yDir = zoneTransform.q * Vec3Constants<double>::fVec3_OneY;
			gEnv->pRenderer->GetIRenderAuxGeom()->DrawDirection(
				zoneTransform.t,
				Vec3_tpl<float>(static_cast<float>(yDir.x), static_cast<float>(yDir.y), static_cast<float>(yDir.z)),
				ColorB(0u, 128u, 0u, 255u),
				axisScale,
				true,
				-1);
		}

		const Vec3_tpl<double> xDir = zoneTransform.q * Vec3Constants<double>::fVec3_OneX;
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawDirection(
			zoneTransform.t,
			Vec3_tpl<float>(static_cast<float>(xDir.x), static_cast<float>(xDir.y), static_cast<float>(xDir.z)),
			ColorB(255u, 0u, 0u, 255u),
			axisScale,
			true,
			-1);

		const Vec3_tpl<double> zDir = zoneTransform.q * Vec3Constants<double>::fVec3_OneZ;
		gEnv->pRenderer->GetIRenderAuxGeom()->DrawDirection(
			zoneTransform.t,
			Vec3_tpl<float>(static_cast<float>(zDir.x), static_cast<float>(zDir.y), static_cast<float>(zDir.z)),
			ColorB(0u, 0u, 255u, 255u),
			axisScale,
			true,
			-1);
	}

	IRenderAuxGeom* const pAuxGeom = gEnv->pRenderer->GetIRenderAuxGeom();
	const SAuxGeomRenderFlags prevRenderFlags = pAuxGeom->GetRenderFlags();
	const SAuxGeomRenderFlags renderFlags(0x4000000u);
	pAuxGeom->SetRenderFlags(renderFlags);

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 0x20) != 0)
	{
		const float radius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightRadius);
		pAuxGeom->DrawSphere(zoneTransform.t, radius * calculatedScale, ColorB(49u, 205u, 49u, 255u), false, -1);
	}

	if ((g_pCIGUICVars->ui_buildingBlocks.enableHelpers & 0x40) != 0)
	{
		const float bulbRadius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightBulbRadius);
		pAuxGeom->DrawSphere(zoneTransform.t, bulbRadius * calculatedScale, colorParam, false, -1);
	}

	pAuxGeom->SetRenderFlags(prevRenderFlags);
}

void CBuildingBlocks_LightRenderer::OnLoadedTexture(const _smart_ptr<ITexture>& texturePtr)
{
	CryAutoLock<CIGCriticalSection> lock(m_lock);
	m_imageTexturePtr = texturePtr;
	m_updateRequested = 1u;
}

void CBuildingBlocks_LightRenderer::OnXForm(const QuatTS_tpl<double>& rZoneTM)
{
	m_parentTransform = rZoneTM;
	UpdateTransform();
	UpdateLightParams();
}

void CBuildingBlocks_LightRenderer::UpdateTexturePtr()
{
	if (m_pLight != nullptr)
	{
		CryAutoLock<CIGCriticalSection> lock(m_lock);
		const uint64 currentFlags = m_pLight->GetFlags();
		const uint64 nextFlags = (m_imageTexturePtr != nullptr)
			? ((currentFlags & ~0x20C0uLL) | 0x80uLL)
			: ((currentFlags & ~0x20C0uLL) | 0x40uLL);
		const float frustumAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightFrustumAngle);
		m_pLight->UpdateLightImage(m_imageTexturePtr);
		m_pLight->UpdateFlags(nextFlags);
		m_pLight->UpdateLightFrustumAngle(frustumAngle);
	}
}

void CBuildingBlocks_LightRenderer::UpdateActive()
{
	if (m_pLight != nullptr)
	{
		const bool isActive = (m_rSceneNode->m_boolFlags & CBuildingBlocks_SceneNode::eCalculatedIsActive) != 0;
		if (m_addedToRtt != isActive)
		{
			if (IBuildingBlocksRenderToTextureOwner* const pRTTOwner = m_pPreviewScene->GetRenderToTextureOwner())
			{
				if (isActive)
				{
					pRTTOwner->AddRenderNode(*m_pLight, _smart_ptr<IMaterial>(nullptr), true);
				}
				else
				{
					pRTTOwner->RemoveRenderNode(*m_pLight, true);
				}
			}
			else
			{
				m_pLight->Hide(!isActive);
			}
			m_addedToRtt = isActive;
		}
	}
}

void CBuildingBlocks_LightRenderer::UpdateTransform()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	const Vec3& rScale = m_rSceneNode->m_cachedScale;
	if (rScale.GetLengthSquared() <= std::numeric_limits<float>::epsilon())
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] %s : Called on zero scale object '%s'",
			"CBuildingBlocks_LightRenderer::UpdateTransform",
			m_rSceneNode->m_rDef->m_name.c_str());
		return;
	}

	const Matrix34 localMat(rScale, m_rSceneNode->m_cachedRotation, m_rSceneNode->m_cachedTranslation);
	QuatTS_tpl<double> localTransform(localMat);
	localTransform.q = localTransform.q * s_kDefaultOrientation;

	QuatTS_tpl<double> finalTransform(IDENTITY);
	if (m_pPreviewScene->IsAttachedToParent())
	{
		finalTransform = m_parentTransform * localTransform;
	}
	else
	{
		finalTransform = m_pPreviewScene->GetSceneTransform() * localTransform;
	}

	Matrix34_tpl<double> transform;
	if (m_pPreviewScene->GetRenderToTextureOwner() == nullptr || m_rSceneNode->m_rLightDef->m_light.m_useLegacyRotations)
	{
		transform = Matrix34_tpl<double>(Matrix33_tpl<double>(finalTransform.q), finalTransform.t);
	}
	else
	{
		const Matrix33_tpl<double> rttRot =
			UILightUtil::s_kToRTT * Matrix33_tpl<double>(finalTransform.q) * UILightUtil::s_kToRTTAndMirror;
		transform = Matrix34_tpl<double>(rttRot, finalTransform.t);
	}

	m_pLight->SetMatrix(transform, ZoneSystem::ZONE_SPACE);
}

void CBuildingBlocks_LightRenderer::UpdateImagePath()
{
	const CryStringT<char> newImageFilename = m_rSceneNode->GetField(EBuildingBlocksStringField::LightImagePath);
	if (m_lightImageFilename != newImageFilename)
	{
		if (!m_lightImageFilename.empty())
		{
			g_pCIGUI->GetAssetManager()->RemoveTextureEntry(m_lightImageFilename.c_str(), this);
		}
		m_lightImageFilename = newImageFilename;
		if (m_lightImageFilename.empty())
		{
			m_imageTexturePtr.reset();
			UpdateTexturePtr();
		}
		else
		{
			g_pCIGUI->GetAssetManager()->AddTextureEntry(m_lightImageFilename.c_str(), this);
		}
	}
	else
	{
		UpdateTexturePtr();
	}
}

void CBuildingBlocks_LightRenderer::UpdateLightParams()
{
	if (m_pLight == nullptr)
	{
		return;
	}

	const ColorB color = m_rSceneNode->GetField(EBuildingBlocksColorField::LightColor);
	const float frustumAngle = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightFrustumAngle);
	const float radius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightRadius);
	const float bulbRadius = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightBulbRadius);
	const float intensity = m_rSceneNode->GetField(EBuildingBlocksNumberField::LightIntensity);
	const float calculatedScale = GetCalculatedScale();

	m_pLight->UpdateMaxShadowCastDist(calculatedScale * radius * 100.0f);
	m_pLight->UpdateRadius(calculatedScale * radius);
	m_pLight->UpdateBulbRadius(bulbRadius);
	m_pLight->UpdateLightFrustumAngle(frustumAngle);

	const float intensityScale = intensity * static_cast<float>(std::pow(static_cast<double>(calculatedScale), 2.0));
	const ColorF lightColor(
		(static_cast<float>(color.r) / 255.0f) * intensityScale,
		(static_cast<float>(color.g) / 255.0f) * intensityScale,
		(static_cast<float>(color.b) / 255.0f) * intensityScale,
		(static_cast<float>(color.a) / 255.0f) * intensityScale);
	m_pLight->UpdateColor(lightColor, false);
}

float CBuildingBlocks_LightRenderer::GetCalculatedScale() const
{
	float scale = 1.0f;
	if (m_pPreviewScene->IsAttachedToParent())
	{
		IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->m_pProxyEnvironment != nullptr
			? m_rSceneNode->m_pProxyEnvironment
			: m_rSceneNode->m_pEnvironment;
		const IEntityPtr hostPtr = pEnv->GetHostPtr();
		if (hostPtr)
		{
			scale = static_cast<float>(hostPtr->GetScale());
		}
	}

	const float cachedScaleLen = m_rSceneNode->m_cachedScale.GetLength();
	const float calculatedSizeLen = m_rSceneNode->m_calculatedSize.GetLength();
	const QuatTS_tpl<double> sceneTransform = m_pPreviewScene->GetSceneTransform();
	return static_cast<float>(static_cast<double>(calculatedSizeLen * scale * cachedScaleLen) * sceneTransform.s);
}

#include "StdAfx.h"
#include "Defs/BuildingBlocksPreviewScene_def.inl"

#include "CIGUI.h"
#include "InputFocusManager.h"
#include <CryCore/smartptr.h>
#include <CryMath/Cry_Quat.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>

struct IMaterial;
struct IPickableObject;

struct SBuildingBlocks_PreviewScene : public IBuildingBlocksPreviewScene
{
	SBuildingBlocks_PreviewScene(
		unsigned int id,
		ERenderLayer renderLayer,
		IBuildingBlocksPreviewScene::EAttachType attachType,
		IBuildingBlocksPreviewScene::ERootEffect rootEffect,
		IBuildingBlocksRenderToTextureOwner* pRttOwner,
		bool usesMeters)
		: m_id(id)
		, m_renderLayer(renderLayer)
		, m_rootEffect(rootEffect)
		, m_attachType(attachType)
		, m_usesMeters(usesMeters)
		, m_pRttOwner(pRttOwner)
		, m_pPickableObject(nullptr)
		, m_materialPtr(nullptr)
		, m_sceneTransform(QuatTS_tpl<double>(IDENTITY))
	{
		if (m_pRttOwner != nullptr)
		{
			m_pPickableObject = m_pRttOwner->QueryOrCreatePickableObject();
		}
		else
		{
			m_pPickableObject = g_pCIGUI->GetInputFocusManager().GetRootPickableObject();
		}
	}

	virtual ~SBuildingBlocks_PreviewScene() override = default;

	virtual void SetSceneTransform(QuatTS_tpl<double> transform) override
	{
		m_sceneTransform = transform;
	}

	virtual unsigned int GetSlotId() const override
	{
		return m_id;
	}

	virtual IBuildingBlocksRenderToTextureOwner* GetRenderToTextureOwner() const override
	{
		return m_pRttOwner;
	}

	virtual IPickableObject* GetPickableObject() const override
	{
		return m_pPickableObject;
	}

	virtual QuatTS_tpl<double> GetSceneTransform() const override
	{
		return m_sceneTransform;
	}

	virtual IBuildingBlocksPreviewScene::ERootEffect GetRootEffectType() const override
	{
		return m_rootEffect;
	}

	virtual ERenderLayer GetRenderLayer() const override
	{
		return m_renderLayer;
	}

	virtual bool IsAttachedToParent() const override
	{
		return m_attachType == IBuildingBlocksPreviewScene::EAttachType::Parent;
	}

	virtual bool IsRenderToTexture() const override
	{
		return m_pRttOwner != nullptr;
	}

	virtual bool UsesMeters() const override
	{
		return m_usesMeters;
	}

	const unsigned int m_id;
	const ERenderLayer m_renderLayer;
	const IBuildingBlocksPreviewScene::ERootEffect m_rootEffect;
	const IBuildingBlocksPreviewScene::EAttachType m_attachType;
	const bool m_usesMeters;
	IBuildingBlocksRenderToTextureOwner* const m_pRttOwner;
	IPickableObject* m_pPickableObject;
	_smart_ptr<IMaterial> m_materialPtr;
	QuatTS_tpl<double> m_sceneTransform;
};

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneWorldRootDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		IBuildingBlocksPreviewScene::EAttachType::Parent,
		IBuildingBlocksPreviewScene::ERootEffect::Scale,
		pRttOwner,
		UsesMeters());
}

const IBuildingBlocks_PreviewSceneBaseDef* SBuildingBlocks_PreviewSceneWorldRootDef::GetInstance()
{
	static SBuildingBlocks_PreviewSceneWorldRootDef kInstance;
	return &kInstance;
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneWorldOriginDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		static_cast<IBuildingBlocksPreviewScene::EAttachType>(0),
		IBuildingBlocksPreviewScene::ERootEffect::Scale,
		nullptr,
		true);
}

const IBuildingBlocks_PreviewSceneBaseDef* SBuildingBlocks_PreviewSceneWorldOriginDef::GetInstance()
{
	static SBuildingBlocks_PreviewSceneWorldOriginDef kInstance;
	return &kInstance;
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneEntitySpaceDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		IBuildingBlocksPreviewScene::EAttachType::Parent,
		IBuildingBlocksPreviewScene::ERootEffect::AbsoluteNoScalable,
		pRttOwner,
		false);
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		IBuildingBlocksPreviewScene::EAttachType::Parent,
		IBuildingBlocksPreviewScene::ERootEffect::Absolute,
		pRttOwner,
		m_cardsUseStageRadius);
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		static_cast<IBuildingBlocksPreviewScene::EAttachType>(0),
		IBuildingBlocksPreviewScene::ERootEffect::AbsoluteNoScalable,
		pRttOwner,
		false);
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneCardDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		static_cast<IBuildingBlocksPreviewScene::EAttachType>(0),
		IBuildingBlocksPreviewScene::ERootEffect::Scale,
		pRttOwner,
		true);
}

const SBuildingBlocks_PreviewSceneCardDef* SBuildingBlocks_PreviewSceneCardDef::GetInstance()
{
	static SBuildingBlocks_PreviewSceneCardDef kInstance;
	return &kInstance;
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneRttWindowDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		static_cast<IBuildingBlocksPreviewScene::EAttachType>(0),
		IBuildingBlocksPreviewScene::ERootEffect::Scale,
		pRttOwner,
		false);
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneHoloVolumeDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		static_cast<IBuildingBlocksPreviewScene::EAttachType>(0),
		IBuildingBlocksPreviewScene::ERootEffect::Scale,
		pRttOwner,
		false);
}

IBuildingBlocksPreviewScene* SBuildingBlocks_PreviewSceneEnhancedRealityRootRenderToTextureOwnerDef::CreatePreviewScene(
	unsigned int id,
	IBuildingBlocksRenderToTextureOwner* pRttOwner) const
{
	return new SBuildingBlocks_PreviewScene(
		id,
		m_renderLayer,
		static_cast<IBuildingBlocksPreviewScene::EAttachType>(0),
		IBuildingBlocksPreviewScene::ERootEffect::Scale,
		pRttOwner,
		m_cardsUseStageRadius);
}

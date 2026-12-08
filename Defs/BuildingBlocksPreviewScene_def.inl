#pragma once

#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryMath/Cry_Geo.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>

struct IBuildingBlocksRenderToTextureOwner;

struct SBuildingBlocks_PreviewSceneBaseDef : public IDataCoreStructure, public IBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneBaseDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewScreenBase";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewScreenBase").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return nullptr;
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return CStringHash();
	}

	virtual void PostLoad() override {}

	virtual ERootRenderToTextureOwnerID GetRootRenderToTextureOwnerID() const override
	{
		return static_cast<ERootRenderToTextureOwnerID>(0);
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override
	{
		return nullptr;
	}

	virtual bool UsesMeters() const override
	{
		return true;
	}

	ERenderLayer m_renderLayer = static_cast<ERenderLayer>(0);
};

struct SBuildingBlocks_PreviewSceneWorldRootDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneWorldRootDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewScreenWorldRoot";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewScreenWorldRoot").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	virtual bool UsesMeters() const override
	{
		return m_cardsUseStageRadius;
	}

	static const IBuildingBlocks_PreviewSceneBaseDef* GetInstance();

	bool m_cardsUseStageRadius = true;
};

struct SBuildingBlocks_PreviewSceneWorldOriginDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneWorldOriginDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewScreenWorldOrigin";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewScreenWorldOrigin").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	static const IBuildingBlocks_PreviewSceneBaseDef* GetInstance();
};

struct SBuildingBlocks_PreviewSceneEntitySpaceDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneEntitySpaceDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneEntityRoot";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneEntityRoot").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	virtual bool UsesMeters() const override
	{
		return false;
	}
};

struct SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef : public SBuildingBlocks_PreviewSceneWorldRootDef
{
	virtual ~SBuildingBlocks_PreviewSceneAugmentedRealityRootRenderToTextureOwnerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneAugmentedRealityRtt";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneAugmentedRealityRtt").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneWorldRootDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneWorldRootDef::TypeNameHash();
	}

	virtual ERootRenderToTextureOwnerID GetRootRenderToTextureOwnerID() const override
	{
		return eRootRTTOID_AugmentedReality;
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;
};

struct SBuildingBlocks_PreviewSceneEnhancedRealityRootRenderToTextureOwnerDef : public SBuildingBlocks_PreviewSceneWorldRootDef
{
	virtual ~SBuildingBlocks_PreviewSceneEnhancedRealityRootRenderToTextureOwnerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneEnhancedRealityRtt";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneEnhancedRealityRtt").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneWorldRootDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneWorldRootDef::TypeNameHash();
	}

	virtual ERootRenderToTextureOwnerID GetRootRenderToTextureOwnerID() const override
	{
		return eRootRTTOID_UI;
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;
};

struct SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneEntityComponentRootRenderToTextureOwnerDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneRttRoot";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneRttRoot").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual ERootRenderToTextureOwnerID GetRootRenderToTextureOwnerID() const override
	{
		return eRootRTTOID_EntityComponent;
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	virtual bool UsesMeters() const override
	{
		return false;
	}

	float m_entityScale = 1.0f;
	SRad3Def m_entityOrientation;
};

struct SBuildingBlocks_PreviewSceneRttWindowDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneRttWindowDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneRttWindow";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneRttWindow").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	virtual bool UsesMeters() const override
	{
		return false;
	}
};

struct SBuildingBlocks_PreviewSceneCardDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneCardDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneCard";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneCard").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual ERootRenderToTextureOwnerID GetRootRenderToTextureOwnerID() const override
	{
		return eRootRTTOID_EntityComponent;
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	static const SBuildingBlocks_PreviewSceneCardDef* GetInstance();

	float m_paintScale = 1.0f;
};

struct SBuildingBlocks_PreviewSceneHoloVolumeDef : public SBuildingBlocks_PreviewSceneBaseDef
{
	virtual ~SBuildingBlocks_PreviewSceneHoloVolumeDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_PreviewSceneHoloVolume";
	}

	static const CStringHash TypeNameHash()
	{
		static uint32 hashId = 0;
		if (hashId == 0)
		{
			hashId = CStringHash("BuildingBlocks_PreviewSceneHoloVolume").GetHash();
		}
		return CStringHash(hashId);
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_PreviewSceneBaseDef::TypeNameHash();
	}

	virtual IBuildingBlocksPreviewScene* CreatePreviewScene(unsigned int id, IBuildingBlocksRenderToTextureOwner* pRttOwner) const override;

	virtual bool UsesMeters() const override
	{
		return false;
	}
};

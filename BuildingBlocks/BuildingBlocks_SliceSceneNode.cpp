#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_SliceSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_SlicePrimitiveRenderer.h"
#include "PickableObjects/PickableObjectBuildingBlocks.h"
#include <CryCore/Assert/CigAssert.h>
#include <CryCore/Crc32.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cfloat>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_SliceSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_SliceSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_SliceSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_SliceSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_SliceSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_SliceSceneNode::s_kColorFieldUpdaterSettings[27];

class CRawSlicer : public CSlicerBase
{
public:
	CRawSlicer(const SBuildingBlocks_RawSlicerDef& rDef, CBuildingBlocks_SceneNode& rSceneNode)
		: m_rDef(&rDef)
		, m_rSceneNode(&rSceneNode)
	{
	}

	bool GetSlicerQuad(Vec2& rStart, Vec2& rSize) const override
	{
		rStart = m_rDef->m_start.m_value;
		rSize = m_rDef->m_size.m_value;
		return true;
	}

	Vec3 GetCalculatedSize() const override
	{
		return m_rSceneNode->GetSize();
	}

private:
	const SBuildingBlocks_RawSlicerDef* m_rDef;
	CBuildingBlocks_SceneNode* m_rSceneNode;
};

class CTargetSlicer : public CSlicerBase
{
public:
	CTargetSlicer(const SBuildingBlocks_TargetSlicerDef& rDef, CBuildingBlocks_SceneNode& rSceneNode)
		: m_rDef(&rDef)
		, m_rSceneNode(&rSceneNode)
		, m_pTargetNode(nullptr)
	{
	}

	ECanvasCoordinateMethod GetCoordinateMethod() const override
	{
		return m_rDef->m_coordinateMethod;
	}

	size_t GetDependencyCount() const override
	{
		return m_pTargetNode != nullptr ? 1 : 0;
	}

	CBuildingBlocks_SceneNode* GetDependency(size_t index) override
	{
		return index == 0 ? m_pTargetNode : nullptr;
	}

	bool GetSlicerQuad(Vec2& rStart, Vec2& rSize) const override
	{
		if (m_pTargetNode == nullptr || !m_pTargetNode->CheckBoolFlag(CBuildingBlocks_SceneNode::eCalculatedIsActive))
		{
			return false;
		}
		const Vec3 targetPos = m_pTargetNode->GetCalculatedPosition();
		const Vec3 targetSize = m_pTargetNode->GetSize();
		rStart = Vec2(targetPos.x, targetPos.y);
		rSize = Vec2(targetSize.x, targetSize.y);
		return true;
	}

	void OnPrepareUpdate() override
	{
		const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_rDef->m_target.GetPtr();
		if (pTargetDef != nullptr && m_pTargetNode == nullptr)
		{
			m_pTargetNode = m_rSceneNode->GetTargetNodeFromDef(pTargetDef);
			if (m_pTargetNode == nullptr)
			{
				CryWarning(
					VALIDATOR_MODULE_UI,
					VALIDATOR_ERROR,
					"[BuildingBlocks] SliceSceneNode : Target for '%s' not found",
					m_rSceneNode->m_rDef->m_name.c_str());
				return;
			}
		}

		if (m_pTargetNode != nullptr)
		{
			const uint64 targetDirty = m_pTargetNode->GetDirtyFlags() & 0x1F;
			if (targetDirty != 0)
			{
				m_rSceneNode->SetDirty(targetDirty, false);
			}
		}
	}

	Vec3 GetCalculatedSize() const override
	{
		Vec3 result = m_rSceneNode->GetSize();
		if (m_pTargetNode == nullptr)
		{
			return result;
		}

		ECanvasCoordinateMethod coordMethod = m_rDef->m_coordinateMethod;
		if (coordMethod == eCCM_UseRaw)
		{
			return result;
		}

		const Vec3 targetSize = m_pTargetNode->GetSize();
		if (targetSize.x <= FLT_EPSILON || targetSize.y <= FLT_EPSILON)
		{
			return result;
		}

		const float aspect = targetSize.y / targetSize.x;
		if (coordMethod == eCCM_Auto)
		{
			coordMethod = (aspect < 1.0f) ? eCCM_AspectOverridesHeight : eCCM_AspectOverridesWidth;
		}

		if (coordMethod == eCCM_AspectOverridesWidth)
		{
			result.x = result.y / aspect;
		}
		else if (coordMethod == eCCM_AspectOverridesHeight)
		{
			result.y = result.x * aspect;
		}
		return result;
	}

private:
	const SBuildingBlocks_TargetSlicerDef* m_rDef;
	CBuildingBlocks_SceneNode* m_rSceneNode;
	CBuildingBlocks_SceneNode* m_pTargetNode;
};

const CStringHash SBuildingBlocks_SlicerBaseDef::TypeNameHash()
{
	static uint32 hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash(TypeName());
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

const CStringHash SBuildingBlocks_RawSlicerDef::TypeNameHash()
{
	static uint32 hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash(TypeName());
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

void SBuildingBlocks_RawSlicerDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_RawSlicerDef> creator;
	static SDataCoreFieldDesc defs[3] =
	{
		SDataCoreFieldDesc::Create<SVec2Def>("start", offsetof(SBuildingBlocks_RawSlicerDef, m_start)),
		SDataCoreFieldDesc::Create<SVec2Def>("size", offsetof(SBuildingBlocks_RawSlicerDef, m_size)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		2u,
		SBuildingBlocks_SlicerBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_RawSlicerDef));
}

const char* SBuildingBlocks_RawSlicerDef::GetTypeName() const
{
	return TypeName();
}

const char* SBuildingBlocks_RawSlicerDef::GetInheritsFromName() const
{
	return SBuildingBlocks_SlicerBaseDef::TypeName();
}

const CStringHash SBuildingBlocks_RawSlicerDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const CStringHash SBuildingBlocks_RawSlicerDef::GetInheritsFromNameHash() const
{
	return SBuildingBlocks_SlicerBaseDef::TypeNameHash();
}

CSlicerBase* SBuildingBlocks_RawSlicerDef::CreateSlicer(CBuildingBlocks_SliceSceneNode& rSceneNode) const
{
	return new CRawSlicer(*this, rSceneNode);
}

const CStringHash SBuildingBlocks_TargetSlicerDef::TypeNameHash()
{
	static uint32 hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash(TypeName());
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

void SBuildingBlocks_TargetSlicerDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_TargetSlicerDef> creator;
	static SDataCoreFieldDesc defs[3] =
	{
		SDataCoreFieldDesc::Create<DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef>>("target", offsetof(SBuildingBlocks_TargetSlicerDef, m_target)),
		SDataCoreFieldDesc::Create<ECanvasCoordinateMethod>("coordinateMethod", offsetof(SBuildingBlocks_TargetSlicerDef, m_coordinateMethod)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		2u,
		SBuildingBlocks_SlicerBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_TargetSlicerDef));
}

const char* SBuildingBlocks_TargetSlicerDef::GetTypeName() const
{
	return TypeName();
}

const char* SBuildingBlocks_TargetSlicerDef::GetInheritsFromName() const
{
	return SBuildingBlocks_SlicerBaseDef::TypeName();
}

const CStringHash SBuildingBlocks_TargetSlicerDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

const CStringHash SBuildingBlocks_TargetSlicerDef::GetInheritsFromNameHash() const
{
	return SBuildingBlocks_SlicerBaseDef::TypeNameHash();
}

CSlicerBase* SBuildingBlocks_TargetSlicerDef::CreateSlicer(CBuildingBlocks_SliceSceneNode& rSceneNode) const
{
	const SBuildingBlocks_WidgetBaseDef* const pSelfDef = rSceneNode.m_rDef;
	const SBuildingBlocks_WidgetBaseDef* const pTargetDef = m_target.GetPtr();
	if (pTargetDef == pSelfDef)
	{
		CryWarning(
			VALIDATOR_MODULE_UI,
			VALIDATOR_WARNING,
			"[BuildingBlocks] Slice '%s' is targeting itself",
			pSelfDef->m_name.c_str());
		return nullptr;
	}

	if (pTargetDef != nullptr)
	{
		const int rendererType = static_cast<int>(pTargetDef->m_rendererType);
		if (rendererType != 2 && rendererType != 5)
		{
			CryWarning(
				VALIDATOR_MODULE_UI,
				VALIDATOR_WARNING,
				"[BuildingBlocks] Slice '%s' is targeting a non-Flash renderer",
				pSelfDef->m_name.c_str());
			return nullptr;
		}
	}

	return new CTargetSlicer(*this, rSceneNode);
}

const CStringHash SBuildingBlocks_SliceWidgetDef::TypeNameHash()
{
	static uint32 hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash(TypeName());
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

void SBuildingBlocks_SliceWidgetDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_SliceWidgetDef> creator;
	static SDataCoreFieldDesc defs[8] =
	{
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_SlicerBaseDef>>("slicer", offsetof(SBuildingBlocks_SliceWidgetDef, m_slicer)),
		SDataCoreFieldDesc::Create<DCString>("materialName", offsetof(SBuildingBlocks_SliceWidgetDef, m_materialName)),
		SDataCoreFieldDesc::Create<float>("constantScale", offsetof(SBuildingBlocks_SliceWidgetDef, m_constantScale)),
		SDataCoreFieldDesc::Create<bool>("flipHorizontal", offsetof(SBuildingBlocks_SliceWidgetDef, m_flipHorizontal)),
		SDataCoreFieldDesc::Create<bool>("flipVertical", offsetof(SBuildingBlocks_SliceWidgetDef, m_flipVertical)),
		SDataCoreFieldDesc::Create<bool>("isFacingCamera", offsetof(SBuildingBlocks_SliceWidgetDef, m_isFacingCamera)),
		SDataCoreFieldDesc::Create<bool>("hasPerspective", offsetof(SBuildingBlocks_SliceWidgetDef, m_hasPerspective)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		7u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_SliceWidgetDef));
}

const char* SBuildingBlocks_SliceWidgetDef::GetTypeName() const
{
	return TypeName();
}

const CStringHash SBuildingBlocks_SliceWidgetDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_SliceWidgetDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_SliceSceneNode(*this, rEnvironment, rNamespaceURL);
}

const char* SBuildingBlocks_SliceWidgetDef::DebugGUI_GetTypeName() const
{
	return "Element - Slice";
}

class _CBuildingBlocks_SliceSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_SliceSceneNode::s_kBooleanFieldUpdaterSettings[static_cast<EBuildingBlocksBooleanField::Enum>(55)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_SliceSceneNode, m_localFlipHorizontal), 0, 4, 0, 0, 0, 0);
		CBuildingBlocks_SliceSceneNode::s_kBooleanFieldUpdaterSettings[static_cast<EBuildingBlocksBooleanField::Enum>(56)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_SliceSceneNode, m_localFlipVertical), 0, 4, 0, 0, 0, 0);
		CBuildingBlocks_SliceSceneNode::s_kBooleanFieldUpdaterSettings[static_cast<EBuildingBlocksBooleanField::Enum>(58)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_SliceSceneNode, m_localIsFacingCamera), 0x80000, 0, 0, 0, 0, 0);
		CBuildingBlocks_SliceSceneNode::s_kBooleanFieldUpdaterSettings[static_cast<EBuildingBlocksBooleanField::Enum>(57)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_SliceSceneNode, m_localHasPerspective), 0x80000, 0, 0, 0, 0, 0);
		CBuildingBlocks_SliceSceneNode::s_kNumberFieldUpdaterSettings[static_cast<EBuildingBlocksNumberField::Enum>(100)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_SliceSceneNode, m_localConstantScale), 0x80000, 0, 0, 0, 0, 0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		static SRecordCreator<SBuildingBlocks_SlicerBaseDef> slicerBaseCreator;
		static SDataCoreFieldDesc slicerBaseDefs[1] = { SDataCoreFieldDesc() };
		pSystem->GetIDataCore()->RegisterStruct(
			SBuildingBlocks_SlicerBaseDef::TypeName(),
			&slicerBaseCreator,
			slicerBaseDefs,
			0u,
			nullptr,
			false,
			sizeof(SBuildingBlocks_SlicerBaseDef));

		SBuildingBlocks_RawSlicerDef::Register(SBuildingBlocks_RawSlicerDef::TypeName(), pSystem->GetIDataCore(), false);
		SBuildingBlocks_TargetSlicerDef::Register(SBuildingBlocks_TargetSlicerDef::TypeName(), pSystem->GetIDataCore(), false);
		SBuildingBlocks_SliceWidgetDef::Register(SBuildingBlocks_SliceWidgetDef::TypeName(), pSystem->GetIDataCore(), false);
	}
};

static _CBuildingBlocks_SliceSceneNode_AutoRegister s___CBuildingBlocks_SliceSceneNode_AutoRegister;

CBuildingBlocks_SliceSceneNode::CBuildingBlocks_SliceSceneNode(
	const SBuildingBlocks_SliceWidgetDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_rSliceDef(&rDef)
	, m_pSlicer(nullptr)
	, m_localConstantScale(rDef.m_constantScale)
	, m_localFlipHorizontal(rDef.m_flipHorizontal)
	, m_localFlipVertical(rDef.m_flipVertical)
	, m_localIsFacingCamera(rDef.m_isFacingCamera)
	, m_localHasPerspective(rDef.m_hasPerspective)
{
	if (const SBuildingBlocks_SlicerBaseDef* const pSlicerDef = rDef.m_slicer.GetPtr())
	{
		m_pSlicer = pSlicerDef->CreateSlicer(*this);
	}
	ApplyCoordinateMethodSizing();
}

CBuildingBlocks_SliceSceneNode::~CBuildingBlocks_SliceSceneNode()
{
	delete m_pSlicer;
	m_pSlicer = nullptr;
}

void CBuildingBlocks_SliceSceneNode::ApplyCoordinateMethodSizing()
{
	if (m_pSlicer != nullptr)
	{
		ECanvasCoordinateMethod coordMethod = m_pSlicer->GetCoordinateMethod();
		if (coordMethod == eCCM_Auto)
		{
			coordMethod = (m_pEnvironment->GetHostAspectRatio() > 1.0f)
				? eCCM_AspectOverridesHeight
				: eCCM_AspectOverridesWidth;
		}

		if (coordMethod == eCCM_AspectOverridesWidth)
		{
			SetField(EBuildingBlocksIntegerField::WidthBehavior, 5, static_cast<EFieldModifyReason::Enum>(1));
		}
		else if (coordMethod == eCCM_AspectOverridesHeight)
		{
			SetField(EBuildingBlocksIntegerField::HeightBehavior, 5, static_cast<EFieldModifyReason::Enum>(1));
		}
	}

	m_processPrepareFlags |= 1u;
	if ((m_updatePhaseEnabledFlags & 1) == 0)
	{
		m_updatePhaseEnabledFlags |= 1u;
		m_pEnvironment->RegisterForProcess(EBuildingBlocksProcessPhase::Prepare, this);
	}
}

size_t CBuildingBlocks_SliceSceneNode::GetDependencyCount() const
{
	return m_pSlicer != nullptr ? m_pSlicer->GetDependencyCount() : 0;
}

CBuildingBlocks_SceneNode* CBuildingBlocks_SliceSceneNode::GetDependency(size_t index)
{
	return m_pSlicer != nullptr ? m_pSlicer->GetDependency(index) : nullptr;
}

void CBuildingBlocks_SliceSceneNode::OnPrepareUpdatePreStyle()
{
	if (m_pSlicer != nullptr)
	{
		m_pSlicer->OnPrepareUpdate();
	}
}

IBuildingBlocksRenderer* CBuildingBlocks_SliceSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService)
{
	return new CBuildingBlocks_SlicePrimitiveRenderer(*this, rService);
}

Vec3 CBuildingBlocks_SliceSceneNode::GetInitialAutosizeCalculation()
{
	if (m_pSlicer != nullptr)
	{
		return m_pSlicer->GetCalculatedSize();
	}
	return m_calculatedSize;
}

IPickableObject* CBuildingBlocks_SliceSceneNode::CreatePickable()
{
	if (!m_rDef->m_interactions.m_canInteract)
	{
		return nullptr;
	}

	CBuildingBlocks_SceneNode* pRootNode = m_parentNode;
	if (pRootNode == nullptr)
	{
		return nullptr;
	}

	while (pRootNode->m_parentNode != nullptr)
	{
		pRootNode = pRootNode->m_parentNode;
	}

	CryStackStringT<char, 512> debugName(m_rDef->m_name.c_str());
	debugName += " (Slice)";
	return new CPickableObjectBuildingBlocksCanvas2D(m_pEnvironment, pRootNode, 0, EPickableCollision::Cutout, debugName.c_str());
}

uint64 CBuildingBlocks_SliceSceneNode::GetDirtyFlagsWhenActivated() const
{
	return 524752ull;
}

uint8 CBuildingBlocks_SliceSceneNode::GetSupportedRenderers() const
{
	return RendererBit(EBuildingBlocks_RendererType::Primitive);
}

void CBuildingBlocks_SliceSceneNode::OnRevived()
{
	ApplyCoordinateMethodSizing();
}

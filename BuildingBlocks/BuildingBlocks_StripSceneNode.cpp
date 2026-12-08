#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_StripSceneNode.h"

#include "BuildingBlocks/BuildingBlocks_StripPrimitiveRenderer.h"
#include <Bindings/IBindingsVariable.h>
#include <Bindings/IBindingsVariableService.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <cstddef>

SStaticFieldUpdaterSettings CBuildingBlocks_StripSceneNode::s_kBooleanFieldUpdaterSettings[84];
SStaticFieldUpdaterSettings CBuildingBlocks_StripSceneNode::s_kIntegerFieldUpdaterSettings[66];
SStaticFieldUpdaterSettings CBuildingBlocks_StripSceneNode::s_kNumberFieldUpdaterSettings[147];
SStaticFieldUpdaterSettings CBuildingBlocks_StripSceneNode::s_kStringFieldUpdaterSettings[57];
SStaticFieldUpdaterSettings CBuildingBlocks_StripSceneNode::s_kLocalizationFieldUpdaterSettings[12];
SStaticFieldUpdaterSettings CBuildingBlocks_StripSceneNode::s_kColorFieldUpdaterSettings[27];

const CStringHash SBuildingBlocks_WidgetStripDef::TypeNameHash()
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

void SBuildingBlocks_WidgetStripDef::Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad)
{
	static SRecordCreator<SBuildingBlocks_WidgetStripDef> creator;
	static SDataCoreFieldDesc defs[13] =
	{
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("StartColor", offsetof(SBuildingBlocks_WidgetStripDef, m_uStartColor)),
		SDataCoreFieldDesc::Create<DataCoreOptional<SBuildingBlocks_ColorBaseDef>>("EndColor", offsetof(SBuildingBlocks_WidgetStripDef, m_uEndColor)),
		SDataCoreFieldDesc::Create<DCString>("materialPath", offsetof(SBuildingBlocks_WidgetStripDef, m_materialPath)),
		SDataCoreFieldDesc::Create<DCString>("segmentArrayVariable", offsetof(SBuildingBlocks_WidgetStripDef, m_segmentArrayVariable)),
		SDataCoreFieldDesc::Create<DCString>("zoneTransformVariable", offsetof(SBuildingBlocks_WidgetStripDef, m_zoneTransformVariable)),
		SDataCoreFieldDesc::Create<DCString>("offsetStartIndexVariable", offsetof(SBuildingBlocks_WidgetStripDef, m_offsetStartIndexVariable)),
		SDataCoreFieldDesc::Create<DCString>("offsetEndIndexVariable", offsetof(SBuildingBlocks_WidgetStripDef, m_offsetEndIndexVariable)),
		SDataCoreFieldDesc::Create<DCString>("customEndQuatVariable", offsetof(SBuildingBlocks_WidgetStripDef, m_customEndQuatVariable)),
		SDataCoreFieldDesc::Create<DCString>("quatMemberName", offsetof(SBuildingBlocks_WidgetStripDef, m_quatMemberName)),
		SDataCoreFieldDesc::Create<DCString>("fadeMultiplierMemberName", offsetof(SBuildingBlocks_WidgetStripDef, m_fadeMultiplierMemberName)),
		SDataCoreFieldDesc::Create<float>("minimumSectionGap", offsetof(SBuildingBlocks_WidgetStripDef, m_fMinimumSectionGap)),
		SDataCoreFieldDesc::Create<float>("stripWidth", offsetof(SBuildingBlocks_WidgetStripDef, m_stripWidth)),
		SDataCoreFieldDesc()
	};
	pDC->RegisterStruct(
		typeName,
		&creator,
		defs,
		12u,
		SBuildingBlocks_WidgetDisplayBaseDef::TypeName(),
		bDoPostLoad,
		sizeof(SBuildingBlocks_WidgetStripDef));
}

const char* SBuildingBlocks_WidgetStripDef::GetTypeName() const
{
	return TypeName();
}

const CStringHash SBuildingBlocks_WidgetStripDef::GetTypeNameHash() const
{
	return TypeNameHash();
}

CBuildingBlocks_SceneNode* SBuildingBlocks_WidgetStripDef::CreateSceneNode(
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL) const
{
	return new CBuildingBlocks_StripSceneNode(*this, rEnvironment, rNamespaceURL);
}

IBuildingBlocksRenderer* SBuildingBlocks_WidgetStripDef::CreatePrimitiveRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IEntityComponentUIPrimitiveRenderNode& rService) const
{
	return new CBuildingBlocks_StripPrimitiveRenderer(static_cast<CBuildingBlocks_StripSceneNode&>(rSceneNode), rService);
}

const char* SBuildingBlocks_WidgetStripDef::DebugGUI_GetTypeName() const
{
	return "Element - Strip";
}

const char* SBuildingBlocks_WidgetStripDef::Development_GetURLDescriptor(size_t index) const
{
	static constexpr size_t kUrlMembersOffsets[6] =
	{
		offsetof(SBuildingBlocks_WidgetStripDef, m_segmentArrayVariable),
		offsetof(SBuildingBlocks_WidgetStripDef, m_zoneTransformVariable),
		offsetof(SBuildingBlocks_WidgetStripDef, m_offsetStartIndexVariable),
		offsetof(SBuildingBlocks_WidgetStripDef, m_offsetEndIndexVariable),
		offsetof(SBuildingBlocks_WidgetStripDef, m_customEndQuatVariable),
		offsetof(SBuildingBlocks_WidgetStripDef, m_quatMemberName)
	};
	if (index >= 6)
	{
		return nullptr;
	}
	const char* const pBase = reinterpret_cast<const char*>(this);
	return reinterpret_cast<const DCString*>(pBase + kUrlMembersOffsets[index])->c_str();
}

class _CBuildingBlocks_StripSceneNode_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		CBuildingBlocks_StripSceneNode::s_kStringFieldUpdaterSettings[EBuildingBlocksStringField::StripMaterialPath] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_StripSceneNode, m_localMaterialPath), 0x80000, 0, 0, 0, 0, 0);
		CBuildingBlocks_StripSceneNode::s_kNumberFieldUpdaterSettings[static_cast<EBuildingBlocksNumberField::Enum>(131)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_StripSceneNode, m_localStripWidth), 0x800000, 0, 0, 0, 0, 0);
		CBuildingBlocks_StripSceneNode::s_kColorFieldUpdaterSettings[static_cast<EBuildingBlocksColorField::Enum>(14)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_StripSceneNode, m_localStartColor), 0x100000, 0, 0, 0, 0, 0);
		CBuildingBlocks_StripSceneNode::s_kColorFieldUpdaterSettings[static_cast<EBuildingBlocksColorField::Enum>(15)] =
			SStaticFieldUpdaterSettings(offsetof(CBuildingBlocks_StripSceneNode, m_localEndColor), 0x200000, 0, 0, 0, 0, 0);

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage(
				"IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:"
				"974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (pSystem == nullptr || pSystem->GetIDataCore() == nullptr)
		{
			cigHandleCodeAssertStaticMessage(
				"GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975"
				";Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct "
				"in appropriate module");
		}

		SBuildingBlocks_WidgetStripDef::Register(SBuildingBlocks_WidgetStripDef::TypeName(), pSystem->GetIDataCore(), false);
	}
};

static _CBuildingBlocks_StripSceneNode_AutoRegister s___CBuildingBlocks_StripSceneNode_AutoRegister;

CBuildingBlocks_StripSceneNode::CBuildingBlocks_StripSceneNode(
	const SBuildingBlocks_WidgetStripDef& rDef,
	IBuildingBlocksCanvasEnvironment& rEnvironment,
	const CBindingsURL& rNamespaceURL)
	: CBuildingBlocks_SceneNode(rDef, rEnvironment, rNamespaceURL)
	, m_localStartColor(0xFFFF42FFu)
	, m_localEndColor(0xFFFF42FFu)
	, m_localMinimumSectionGap(rDef.m_fMinimumSectionGap)
	, m_localStripWidth(rDef.m_stripWidth)
	, m_rStripWidgetDef(&rDef)
	, m_pSegmentArray(nullptr)
	, m_zoneTransform(IDENTITY)
	, m_customEndPosition(IDENTITY)
	, m_offsetStartIndex(-1)
	, m_offsetEndIndex(-1)
{
	SetField(EBuildingBlocksStringField::StripMaterialPath, CryStringT<char>(rDef.m_materialPath.c_str()), static_cast<EFieldModifyReason::Enum>(1));

	const SBuildingBlocks_ColorBaseDef* const pStartColorDef = rDef.m_uStartColor.GetPtr();
	m_localStartColor = pStartColorDef != nullptr
		? pStartColorDef->AsSolidColor(rEnvironment, 0)
		: ColorB(0xFFFFFFFFu);

	const SBuildingBlocks_ColorBaseDef* const pEndColorDef = rDef.m_uEndColor.GetPtr();
	m_localEndColor = pEndColorDef != nullptr
		? pEndColorDef->AsSolidColor(rEnvironment, 0)
		: ColorB(0xFFFFFFFFu);
}

void CBuildingBlocks_StripSceneNode::OnPostInitialize()
{
	if (m_rStripWidgetDef->m_quatMemberName.empty())
	{
		return;
	}

	IBindingsVariableService* const pVariableService = m_pEnvironment->GetVariableService();
	AddAsListener(CryStringT<char>(m_rStripWidgetDef->m_segmentArrayVariable.c_str()), m_segmentArrayVariableURL, pVariableService);
	AddAsListener(CryStringT<char>(m_rStripWidgetDef->m_zoneTransformVariable.c_str()), m_zoneTransformVariableURL, pVariableService);
	AddAsListener(CryStringT<char>(m_rStripWidgetDef->m_offsetStartIndexVariable.c_str()), m_offsetStartIndexURL, pVariableService);
	AddAsListener(CryStringT<char>(m_rStripWidgetDef->m_offsetEndIndexVariable.c_str()), m_offsetEndIndexURL, pVariableService);
	AddAsListener(CryStringT<char>(m_rStripWidgetDef->m_customEndQuatVariable.c_str()), m_customEndPositionURL, pVariableService);
}

void CBuildingBlocks_StripSceneNode::OnRevived()
{
	SetField(EBuildingBlocksStringField::StripMaterialPath, CryStringT<char>(m_rStripWidgetDef->m_materialPath.c_str()), static_cast<EFieldModifyReason::Enum>(1));
}

void CBuildingBlocks_StripSceneNode::OnVariableUpdatedImpl(const IBindingsVariable& rVariable, const CBindingsURL& rStaticURL)
{
	const uint32 variableId = rStaticURL.m_variableID;
	if (variableId == m_segmentArrayVariableURL.m_variableID)
	{
		m_pSegmentArray = rVariable.IsDefined() ? &rVariable : nullptr;
		SetDirty(0x400000ull, false);
		return;
	}

	if (variableId == m_zoneTransformVariableURL.m_variableID)
	{
		m_zoneTransform.SetIdentity();
		if (const QuatT_tpl<double>* const pTransform = static_cast<const QuatT_tpl<double>*>(rVariable.AsUser()))
		{
			m_zoneTransform = *pTransform;
		}
		SetDirty(0x400000ull, false);
		return;
	}

	if (variableId == m_offsetStartIndexURL.m_variableID)
	{
		m_offsetStartIndex = rVariable.AsInteger();
		SetDirty(0x400000ull, false);
		return;
	}

	if (variableId == m_offsetEndIndexURL.m_variableID)
	{
		m_offsetEndIndex = rVariable.AsInteger();
		SetDirty(0x400000ull, false);
		return;
	}

	if (variableId == m_customEndPositionURL.m_variableID)
	{
		m_customEndPosition.SetIdentity();
		if (const QuatT_tpl<double>* const pTransform = static_cast<const QuatT_tpl<double>*>(rVariable.AsUser()))
		{
			m_customEndPosition = *pTransform;
		}
		SetDirty(0x400000ull, false);
	}
}

uint64 CBuildingBlocks_StripSceneNode::GetInitialNonDirtyFlags() const
{
	return 4212736ull;
}

uint64 CBuildingBlocks_StripSceneNode::GetDirtyFlagsWhenActivated() const
{
	return 16384464ull;
}

IBuildingBlocksRenderer* CBuildingBlocks_StripSceneNode::CreatePrimitiveRenderer(IEntityComponentUIPrimitiveRenderNode& rService)
{
	return m_rStripWidgetDef->CreatePrimitiveRenderer(*this, rService);
}

uint8 CBuildingBlocks_StripSceneNode::GetSupportedRenderers() const
{
	return RendererBit(EBuildingBlocks_RendererType::Primitive);
}

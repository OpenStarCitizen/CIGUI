#include "StdAfx.h"
#include "EntityComponentUIPaintRenderNode.h"

#include "BuildingBlocks/BuildingBlocks_SceneOrderingProfile.h"
#include "CIGUICVars.h"
#include "Interfaces/IPaintRenderObject.h"
#include "PickableObjects/PickableObjectBase.h"
#include "PaintCommands.h"
#include "PaintManager.h"
#include "PaintRenderNode.h"
#include "PaintRenderObjects.h"
#include "RenderToTextureLinks.h"
#include <Cry3DEngine/I3DEngine.h>
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Profiling/CigProfile.h>
#include <CryDevTools/IDevelopmentTools.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CryEntitySystem/IZoneSystem.h>
#include <CryGame/IGame.h>
#include <CryGame/IGameFramework.h>
#include <CryGame/ISolarSystem.h>
#include <CryRenderer/IRenderer.h>
#include <CrySystem/ISystem.h>
#include <ICIGUI/IBuildingBlocksPreviewScene.h>
#include <ICIGUI/IBuildingBlocksRenderToTextureOwner.h>
#include <ICIGUI/IDebugGUI_Paint.h>
#include <string>

CIGInplaceTrie<EComponentTypeIndex>::SEntry SUIPaintRenderNodeEntityComponentParams::GetComponentIdFromRecord() const
{
	return gEnv->pEntityComponentSystem->GetComponentId("EntityComponentUIPaintRenderNode");
}

const char* SUIPaintRenderNodeEntityComponentParams::GetTypeName() const
{
	return "UIPaintRenderNodeEntityComponentParams";
}

const char* SUIPaintRenderNodeEntityComponentParams::GetInheritsFromName() const
{
	return SDataCoreComponentParams::GetTypeName();
}

const CStringHash SUIPaintRenderNodeEntityComponentParams::GetTypeNameHash() const
{
	static unsigned int hashId = 0;
	if (hashId == 0)
	{
		const CStringHash tempHash("UIPaintRenderNodeEntityComponentParams");
		hashId = tempHash.m_hash;
	}
	CStringHash result;
	result.m_hash = hashId;
	result.m_str = nullptr;
	result.m_strLen = 0;
	return result;
}

const CStringHash SUIPaintRenderNodeEntityComponentParams::GetInheritsFromNameHash() const
{
	return SDataCoreComponentParams::GetTypeNameHash();
}

struct EntityComponentUIPaintRenderNodeAutoRegComponent : public SAutoRegisterDataCoreComponent
{
	virtual void RegisterParams() override
	{
		CRY_ASSERT_MESSAGE(IDataCoreStructureAutoRegister::IsRegistering(), "Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		CRY_ASSERT_MESSAGE(GetISystem() && GetISystem()->GetIDataCore(), "Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		IDataCore* pDC = GetISystem()->GetIDataCore();
		DC_REGISTER_STRUCT("UIPaintRenderNodeEntityComponentParams", SUIPaintRenderNodeEntityComponentParams);
	}

	virtual void RegisterComponent() override
	{
		static SComponentCreator<CEntityComponentUIPaintRenderNode> _creator("EntityComponentUIPaintRenderNode", 2);
		IComponent::RegisterComponentFactory(&_creator);
	}

	virtual void RegisterFlownode() override {}
};

static EntityComponentUIPaintRenderNodeAutoRegComponent g__EntityComponentUIPaintRenderNodeAutoRegComponent;

CEntityComponentUIPaintRenderNode::CEntityComponentUIPaintRenderNode()
	: m_lock("m_lock")
	, m_idCount(0)
	, m_minimumBounds(AABB_tpl<float>::RESET)
	, m_updateEnabled(false)
	, m_updateBoundsRequest(false)
	, m_isHolographic(false)
	, m_debugGUIUpdated(false)
{
}

void CEntityComponentUIPaintRenderNode::Initialize()
{
	m_pSceneOrderingProfile = std::make_unique<CBuildingBlocks_SceneOrderingProfile>();
}

void CEntityComponentUIPaintRenderNode::RegisterWithExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IPaintMonitor* pPaintMonitor = static_cast<DebugGuiUser::IPaintMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_Paint));
		if (pPaintMonitor != nullptr)
		{
			pPaintMonitor->AddComponent(GetComponentPtr());
		}
	}
}

void CEntityComponentUIPaintRenderNode::UnregisterFromExternalSystems()
{
	if (gEnv->pDevTools != nullptr)
	{
		DebugGuiUser::IPaintMonitor* pPaintMonitor = static_cast<DebugGuiUser::IPaintMonitor*>(gEnv->pDevTools->GetDebugGuiUser(CIGUI_Paint));
		if (pPaintMonitor != nullptr)
		{
			pPaintMonitor->RemoveComponent(GetComponentPtr());
		}
	}

	m_commandBuffer.Clear();
	for (size_t i = 0; i < m_objects.size(); ++i)
	{
		if (m_objects[i].second != nullptr)
		{
			const unsigned int hashId = m_objects[i].second->GetHashID();
			RemovePaintObject(hashId, std::move(m_objects[i].second));
			RemoveRenderNode(hashId);
		}
	}
	m_objects.clear();
	m_slots.clear();
}

void CEntityComponentUIPaintRenderNode::ProcessEvent(SEntityEvent& evt)
{
	if (const IEntity* pEntity = GetEntity())
	{
		switch (evt.event)
		{
		case ENTITY_EVENT_XFORM:
		{
			for (std::pair<const CStringHash, SSlot>& slotPair : m_slots)
			{
				slotPair.second.OnEventXForm(pEntity);
			}
			break;
		}
		case ENTITY_EVENT_LINK:
		case ENTITY_EVENT_DELINK:
		{
			const IEntityLink* pLink = reinterpret_cast<const IEntityLink*>(evt.nParam[0]);
			if (pLink != nullptr && pLink->entityPtr && pLink->name.compare(0, 7, "forward") != 0)
			{
				m_forwardProxyPtr = (evt.event == ENTITY_EVENT_LINK) ? pLink->entityPtr : IEntityPtr();
			}
			break;
		}
		case ENTITY_EVENT_HIDE:
		case ENTITY_EVENT_UNHIDE:
		{
			for (std::pair<const CStringHash, SSlot>& slotPair : m_slots)
			{
				if (CPaintRenderNode* pRenderNode = slotPair.second.m_pRenderNode)
				{
					unsigned int flags = pRenderNode->m_dwRndFlags;
					if (evt.event == ENTITY_EVENT_HIDE)
					{
						flags |= ERF_HIDDEN;
					}
					else
					{
						flags &= ~ERF_HIDDEN;
					}
					pRenderNode->IRenderNode::SetRndFlags(flags);
				}
			}
			break;
		}
		case ENTITY_EVENT_MOVE_TO_ZONE:
		{
			for (std::pair<const CStringHash, SSlot>& slotPair : m_slots)
			{
				slotPair.second.OnEventMoveToZone(pEntity);
			}
			break;
		}
		default:
			break;
		}
	}
}

void CEntityComponentUIPaintRenderNode::SetOnPropertyChangedCallbacks(const CigFunction<void(const char*, CigFunction<void(const STreeNodeDataUpdateEvent&)>)>& fnSetOnPropertyChangedCallback)
{
	SetOnPropertyChangedCallback("", fnSetOnPropertyChangedCallback, functor(*this, &CEntityComponentUIPaintRenderNode::OnPropertiesChanged));
}

void CEntityComponentUIPaintRenderNode::CreateFillObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams)
{
	std::unique_ptr<SPaintFillRenderObject> upPaint = std::make_unique<SPaintFillRenderObject>();
	CryStackStringT<char, 512> objectName(rParams.m_objectName);
	if (rParams.m_isUnique)
	{
		++m_idCount;
		objectName.append(std::to_string(m_idCount).c_str());
	}
	const CryStackStringT<char, 512> materialFile((CryStringT<char>(objectName.c_str()) + "_Mat_Fill").c_str());
	const SSlugTextureData* pTextureData = CPaintManager::ref().GetOrCreateTextureData(CryStringT<char>(materialFile.c_str()));
	SetupPaintObject(
		rHandle,
		std::move(upPaint),
		objectName.c_str(),
		materialFile.c_str(),
		pTextureData,
		rParams.m_rSceneOrderKey,
		rParams.m_sortValue,
		const_cast<IBuildingBlocksPreviewScene*>(rParams.m_rScene),
		rParams.m_sortViaPivot,
		false,
		rParams.m_subSorting,
		rParams.m_groupId,
		0);
}

void CEntityComponentUIPaintRenderNode::CreateLineObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams)
{
	std::unique_ptr<SPaintStrokeRenderObject> upPaint = std::make_unique<SPaintStrokeRenderObject>();
	CryStackStringT<char, 512> objectName(rParams.m_objectName);
	if (rParams.m_isUnique)
	{
		++m_idCount;
		objectName.append(std::to_string(m_idCount).c_str());
	}
	const CryStackStringT<char, 512> materialFile((CryStringT<char>(objectName.c_str()) + "_Mat_Line").c_str());
	const SSlugTextureData* pTextureData = CPaintManager::ref().GetOrCreateTextureData(CryStringT<char>(materialFile.c_str()));
	SetupPaintObject(
		rHandle,
		std::move(upPaint),
		objectName.c_str(),
		materialFile.c_str(),
		pTextureData,
		rParams.m_rSceneOrderKey,
		rParams.m_sortValue,
		const_cast<IBuildingBlocksPreviewScene*>(rParams.m_rScene),
		rParams.m_sortViaPivot,
		false,
		rParams.m_subSorting,
		rParams.m_groupId,
		1u);
}

void CEntityComponentUIPaintRenderNode::CreateTextObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* fontFile)
{
	std::unique_ptr<SPaintTextRenderObject> upPaint = std::make_unique<SPaintTextRenderObject>();
	const bool loaded = upPaint->LoadPaintFontFile(CryStringT<char>(fontFile));
	CRY_ASSERT_MESSAGE(loaded, "Unable to load paint font file from location: %s", fontFile);
	const SSlugTextureData* pTextureData = CPaintManager::ref().GetOrCreateTextureDataFromFile(CryStringT<char>(fontFile));
	SetupPaintObject(
		rHandle,
		std::move(upPaint),
		rParams.m_objectName,
		fontFile,
		pTextureData,
		rParams.m_rSceneOrderKey,
		rParams.m_sortValue,
		const_cast<IBuildingBlocksPreviewScene*>(rParams.m_rScene),
		rParams.m_sortViaPivot,
		rParams.m_isUnique,
		rParams.m_subSorting,
		rParams.m_groupId,
		0);
}

void CEntityComponentUIPaintRenderNode::CreateImageObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* fileName)
{
	std::unique_ptr<SPaintImageRenderObject> upPaint = std::make_unique<SPaintImageRenderObject>();
	const SSlugTextureData* pTextureData = CPaintManager::ref().GetOrCreateTextureData(CryStringT<char>(fileName));
	upPaint->SetFilename(CryStringT<char>(fileName));
	SetupPaintObject(
		rHandle,
		std::move(upPaint),
		rParams.m_objectName,
		fileName,
		pTextureData,
		rParams.m_rSceneOrderKey,
		rParams.m_sortValue,
		const_cast<IBuildingBlocksPreviewScene*>(rParams.m_rScene),
		rParams.m_sortViaPivot,
		rParams.m_isUnique,
		rParams.m_subSorting,
		rParams.m_groupId,
		8u);
}

void CEntityComponentUIPaintRenderNode::CreateMovieObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* fileName)
{
	std::unique_ptr<SPaintMovieRenderObject> upPaint = std::make_unique<SPaintMovieRenderObject>();
	const SSlugTextureData* pTextureData = CPaintManager::ref().GetOrCreateTextureData(CryStringT<char>(fileName));
	upPaint->SetFilename(CryStringT<char>(fileName));
	SetupPaintObject(
		rHandle,
		std::move(upPaint),
		rParams.m_objectName,
		fileName,
		pTextureData,
		rParams.m_rSceneOrderKey,
		rParams.m_sortValue,
		const_cast<IBuildingBlocksPreviewScene*>(rParams.m_rScene),
		rParams.m_sortViaPivot,
		rParams.m_isUnique,
		rParams.m_subSorting,
		rParams.m_groupId,
		8u);
}

void CEntityComponentUIPaintRenderNode::CreateSVGObject(TPaintObjectHandle& rHandle, const SPaintObjectCreationParams& rParams, const char* svgFile)
{
	CryStackStringT<char, 512> paintFile(svgFile);
	if (paintFile.find(".svg") != CryStackStringT<char, 512>::npos)
	{
		paintFile.replace(".svg", ".slug");
	}
	else if (paintFile.find(".slug") == CryStackStringT<char, 512>::npos)
	{
		paintFile.append("slug");
	}

	std::unique_ptr<SPaintSVGRenderObject> upPaint = std::make_unique<SPaintSVGRenderObject>();
	const bool loaded = upPaint->LoadPaintAlbumFile(CryStringT<char>(paintFile.c_str()));
	CRY_ASSERT_MESSAGE(loaded, "Unable to load paint svg file from location: %s", paintFile.c_str());

	uint8 materialType = upPaint->HasStrokes() ? 1 : 0;
	if (upPaint->HasEvenOddRule())
	{
		materialType |= 2;
	}
	if (upPaint->HasGradients())
	{
		materialType |= 4;
	}

	const SSlugTextureData* pTextureData = CPaintManager::ref().GetOrCreateTextureDataFromFile(CryStringT<char>(paintFile.c_str()));
	SetupPaintObject(
		rHandle,
		std::move(upPaint),
		rParams.m_objectName,
		svgFile,
		pTextureData,
		rParams.m_rSceneOrderKey,
		rParams.m_sortValue,
		const_cast<IBuildingBlocksPreviewScene*>(rParams.m_rScene),
		rParams.m_sortViaPivot,
		rParams.m_isUnique,
		rParams.m_subSorting,
		rParams.m_groupId,
		materialType);
}

void CEntityComponentUIPaintRenderNode::DestroyObject(TPaintObjectHandle& rHandle)
{
	if (!IsHandleValid(rHandle))
	{
		return;
	}

	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	const size_t idx = rHandle.id[0];
	const unsigned int hashId = m_objects[idx].second->GetHashID();
	RemovePaintObject(hashId, std::move(m_objects[idx].second));
	RemoveRenderNode(hashId);
	rHandle.id[0] = static_cast<uint16>(-1);
}

void CEntityComponentUIPaintRenderNode::DestroyAllObjects()
{
	m_commandBuffer.Clear();
	for (size_t i = 0; i < m_objects.size(); ++i)
	{
		if (m_objects[i].second != nullptr)
		{
			const unsigned int hashId = m_objects[i].second->GetHashID();
			RemovePaintObject(hashId, std::move(m_objects[i].second));
			RemoveRenderNode(hashId);
		}
	}
	m_objects.clear();
}

IBuildingBlocks_SceneOrderingProfile* CEntityComponentUIPaintRenderNode::GetSceneOrderingProfile() const
{
	return m_pSceneOrderingProfile.get();
}

bool CEntityComponentUIPaintRenderNode::IsHandleValid(const TPaintObjectHandle& rHandle) const
{
	return rHandle.value != 0
		&& rHandle.id[0] < m_objects.size()
		&& m_objects[rHandle.id[0]].second != nullptr
		&& m_objects[rHandle.id[0]].first == rHandle.id[1];
}

bool CEntityComponentUIPaintRenderNode::ShouldOverrideFlash() const
{
	const SUIPaintRenderNodeEntityComponentParams* pParams = static_cast<const SUIPaintRenderNodeEntityComponentParams*>(GetDataCoreParams());
	return pParams->m_flashOverride || g_pCIGUICVars->ui_paint.overrideFlash != 0;
}

const SBuildingBlocks_PreviewSceneBaseDef* CEntityComponentUIPaintRenderNode::GetDefaultPreviewScene() const
{
	const SUIPaintRenderNodeEntityComponentParams* pParams = static_cast<const SUIPaintRenderNodeEntityComponentParams*>(GetDataCoreParams());
	return pParams->m_defaultPreviewScene.GetPtr();
}

void CEntityComponentUIPaintRenderNode::AddPaintCommand(const TPaintObjectHandle& rHandle, const IBuildingBlocks_PaintCommand& rCommand)
{
	if (IsHandleValid(rHandle))
	{
		m_commandBuffer.Write<unsigned int>(rHandle.value);
		const_cast<IBuildingBlocks_PaintCommand&>(rCommand).WriteToBuffer(m_commandBuffer);
	}
}

void CEntityComponentUIPaintRenderNode::AddPaintCommand(const TPaintObjectHandle& rHandle, const std::vector<IBuildingBlocks_PaintCommand*, TempAllocator<IBuildingBlocks_PaintCommand*>>& rCommandList)
{
	if (IsHandleValid(rHandle))
	{
		for (IBuildingBlocks_PaintCommand* pCommand : rCommandList)
		{
			m_commandBuffer.Write<unsigned int>(rHandle.value);
			pCommand->WriteToBuffer(m_commandBuffer);
		}
	}
}

void CEntityComponentUIPaintRenderNode::FlushPaintCommands()
{
	const size_t bufferSize = m_commandBuffer.Size();
	if (!m_objects.empty() && bufferSize != 0)
	{
		unsigned int currentHandleValue = 0;
		IPaintRenderObject* pCurrentPaint = nullptr;
		m_commandBuffer.ResetReadPos();
		while (m_commandBuffer.GetReadPos() < bufferSize)
		{
			const unsigned int handleValue = m_commandBuffer.Read<unsigned int>();
			if (handleValue != currentHandleValue)
			{
				currentHandleValue = handleValue;
				TPaintObjectHandle handle;
				handle.value = handleValue;
				if (IsHandleValid(handle))
				{
					pCurrentPaint = m_objects[handle.id[0]].second.get();
				}
				else
				{
					pCurrentPaint = nullptr;
				}
			}

			const EBuildingBlocks_PaintDrawCommands::Enum cmd = m_commandBuffer.Read<EBuildingBlocks_PaintDrawCommands::Enum>();
			if (pCurrentPaint != nullptr)
			{
				RunCommand(cmd, pCurrentPaint);
			}
			else
			{
				switch (cmd)
				{
				case EBuildingBlocks_PaintDrawCommands::SetTransform:
					m_commandBuffer.Skip(sizeof(SBuildingBlocks_PaintSetTransformCommand));
					break;
				case EBuildingBlocks_PaintDrawCommands::SetAlpha:
				case EBuildingBlocks_PaintDrawCommands::SetVisible:
				case EBuildingBlocks_PaintDrawCommands::SetTextMaxLength:
				case EBuildingBlocks_PaintDrawCommands::SetTextFontSize:
				case EBuildingBlocks_PaintDrawCommands::SetTextColor:
				case EBuildingBlocks_PaintDrawCommands::SetTextTracking:
				case EBuildingBlocks_PaintDrawCommands::SetTextKerning:
				case EBuildingBlocks_PaintDrawCommands::SetTextMultiline:
				case EBuildingBlocks_PaintDrawCommands::CalculateTextDimensions:
				case EBuildingBlocks_PaintDrawCommands::SetImageColor:
				case EBuildingBlocks_PaintDrawCommands::SetImagePositionOffset:
				case EBuildingBlocks_PaintDrawCommands::FlipImage:
				case EBuildingBlocks_PaintDrawCommands::SetMovieHandle:
				case EBuildingBlocks_PaintDrawCommands::SetSVGPictureIndex:
				case EBuildingBlocks_PaintDrawCommands::SVGColorOverride:
				case EBuildingBlocks_PaintDrawCommands::LineTo:
				case EBuildingBlocks_PaintDrawCommands::SetFillColor:
				case EBuildingBlocks_PaintDrawCommands::SetStrokeExtent:
					m_commandBuffer.Skip(0x10u);
					break;
				case EBuildingBlocks_PaintDrawCommands::UpdateRenderInfo:
				case EBuildingBlocks_PaintDrawCommands::SetLineStyle:
					m_commandBuffer.Skip(0x40u);
					break;
				case EBuildingBlocks_PaintDrawCommands::ResetTextLayoutData:
				case EBuildingBlocks_PaintDrawCommands::BeginDraw:
					break;
				case EBuildingBlocks_PaintDrawCommands::UpdateTextContent:
				{
					const size_t dataSize = m_commandBuffer.Read<size_t>();
					m_commandBuffer.Skip(dataSize);
					break;
				}
				case EBuildingBlocks_PaintDrawCommands::SetTextLeading:
				case EBuildingBlocks_PaintDrawCommands::SetTextFormat:
				case EBuildingBlocks_PaintDrawCommands::SetMovieSize:
				case EBuildingBlocks_PaintDrawCommands::SetSVGMirrorTransform:
				case EBuildingBlocks_PaintDrawCommands::SetSVGViewScaleVector:
				case EBuildingBlocks_PaintDrawCommands::MoveTo:
				case EBuildingBlocks_PaintDrawCommands::CurveTo:
				case EBuildingBlocks_PaintDrawCommands::ReverseShapeSegment:
					m_commandBuffer.Skip(0x18u);
					break;
				case EBuildingBlocks_PaintDrawCommands::ApplyTextAutoFontSize:
				case EBuildingBlocks_PaintDrawCommands::SetFillLineGradient:
				case EBuildingBlocks_PaintDrawCommands::SetFillCircleGradient:
					m_commandBuffer.Skip(0x20u);
					break;
				case EBuildingBlocks_PaintDrawCommands::SquishTextToParent:
					m_commandBuffer.Skip(0x28u);
					break;
				case EBuildingBlocks_PaintDrawCommands::CalculateTextOffset:
				case EBuildingBlocks_PaintDrawCommands::SetImageSize:
					m_commandBuffer.Skip(0x30u);
					break;
				case EBuildingBlocks_PaintDrawCommands::EndDraw:
					m_commandBuffer.Skip(0x38u);
					break;
				default:
					CryFatalError("[BuildingBlocks] Invalid Paint command in buffer");
					break;
				}
			}
		}
	}
	m_commandBuffer.Reset(m_commandBuffer.Capacity());
}

void CEntityComponentUIPaintRenderNode::RunCommand(const EBuildingBlocks_PaintDrawCommands::Enum& cmd, IPaintRenderObject* pPaint)
{
	switch (cmd)
	{
	case EBuildingBlocks_PaintDrawCommands::SetTransform:
	{
		SBuildingBlocks_PaintSetTransformCommand cmdTransform = m_commandBuffer.Read<SBuildingBlocks_PaintSetTransformCommand>();
		cmdTransform.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetAlpha:
	{
		SBuildingBlocks_PaintSetAlphaCommand cmdAlpha = m_commandBuffer.Read<SBuildingBlocks_PaintSetAlphaCommand>();
		cmdAlpha.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetVisible:
	{
		SBuildingBlocks_PaintSetVisibleCommand cmdVisible = m_commandBuffer.Read<SBuildingBlocks_PaintSetVisibleCommand>();
		cmdVisible.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::UpdateRenderInfo:
	{
		SBuildingBlocks_PaintUpdateRenderInfoCommand cmdUpdateRenderInfo = m_commandBuffer.Read<SBuildingBlocks_PaintUpdateRenderInfoCommand>();
		cmdUpdateRenderInfo.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::ResetTextLayoutData:
	{
		SBuildingBlocks_PaintResetLayoutDataCommand cmdResetLayoutData;
		cmdResetLayoutData.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::UpdateTextContent:
	{
		const CryStringT<wchar_t> text(m_commandBuffer.ReadBuffer<wchar_t>());
		SBuildingBlocks_PaintUpdateTextCommand cmdUpdateText(text);
		cmdUpdateText.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextMaxLength:
	{
		SBuildingBlocks_PaintSetTextMaxStringLengthCommand cmdTextLength = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextMaxStringLengthCommand>();
		cmdTextLength.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextFontSize:
	{
		SBuildingBlocks_PaintSetTextFontSizeCommand cmdFontSize = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextFontSizeCommand>();
		cmdFontSize.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextColor:
	{
		SBuildingBlocks_PaintSetTextColorCommand cmdTextColor = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextColorCommand>();
		cmdTextColor.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextLeading:
	{
		SBuildingBlocks_PaintSetTextLeadingCommand cmdTextLeading = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextLeadingCommand>();
		cmdTextLeading.Execute(static_cast<SPaintTextRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextTracking:
	{
		SBuildingBlocks_PaintSetTextTrackingCommand cmdTextTracking = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextTrackingCommand>();
		cmdTextTracking.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextKerning:
	{
		SBuildingBlocks_PaintSetTextKerningCommand cmdTextKerning = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextKerningCommand>();
		cmdTextKerning.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextFormat:
	{
		SBuildingBlocks_PaintSetTextFormatCommand cmdTextFormat = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextFormatCommand>();
		cmdTextFormat.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetTextMultiline:
	{
		SBuildingBlocks_PaintSetTextMultilineCommand cmdTextMultiline = m_commandBuffer.Read<SBuildingBlocks_PaintSetTextMultilineCommand>();
		cmdTextMultiline.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetupTextPlaceholders:
	{
		const unsigned int placeholderBase = m_commandBuffer.Read<unsigned int>();
		const size_t sizeCount = m_commandBuffer.Read<size_t>();
		std::vector<Vec2_tpl<float>, TempAllocator<Vec2_tpl<float>>> sizes;
		sizes.reserve(sizeCount);
		for (size_t i = 0; i < sizeCount; ++i)
		{
			sizes.push_back(m_commandBuffer.Read<Vec2_tpl<float>>());
		}
		SBuildingBlocks_PaintSetupTextPlaceholdersCommand cmdPlaceholders(placeholderBase, sizes);
		cmdPlaceholders.Execute(static_cast<SPaintTextRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::ApplyTextAutoFontSize:
	{
		SBuildingBlocks_PaintApplyTextAutoFontSizeCommand cmdAutoFontSize = m_commandBuffer.Read<SBuildingBlocks_PaintApplyTextAutoFontSizeCommand>();
		cmdAutoFontSize.Execute(static_cast<SPaintTextRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::ApplyTextFormatDirectives:
	{
		const size_t directiveCount = m_commandBuffer.Read<size_t>();
		std::vector<SPaintTextFormatDirective, TempAllocator<SPaintTextFormatDirective>> formatDirectives;
		formatDirectives.reserve(directiveCount);
		for (size_t i = 0; i < directiveCount; ++i)
		{
			const unsigned int sectionStart = m_commandBuffer.Read<unsigned int>();
			const unsigned int sectionEnd = m_commandBuffer.Read<unsigned int>();
			const CryStringT<wchar_t> openTag(m_commandBuffer.ReadBuffer<wchar_t>());
			formatDirectives.emplace_back(openTag, sectionStart, sectionEnd);
		}
		SBuildingBlocks_PaintApplyTextFormatDirectivesCommand cmdFormatDirectives(formatDirectives);
		cmdFormatDirectives.Execute(static_cast<SPaintTextRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SquishTextToParent:
	{
		SBuildingBlocks_PaintSquishTextToParentCommand cmdSquish = m_commandBuffer.Read<SBuildingBlocks_PaintSquishTextToParentCommand>();
		cmdSquish.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::CalculateTextDimensions:
	{
		SBuildingBlocks_PaintCalculateTextDimensionsCommand cmdTextDimensions = m_commandBuffer.Read<SBuildingBlocks_PaintCalculateTextDimensionsCommand>();
		cmdTextDimensions.Execute(static_cast<SPaintTextRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::CalculateTextOffset:
	{
		SBuildingBlocks_PaintCalculateTextOffsetCommand cmdTextOffset = m_commandBuffer.Read<SBuildingBlocks_PaintCalculateTextOffsetCommand>();
		cmdTextOffset.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetImageColor:
	{
		SBuildingBlocks_PaintSetImageColorCommand cmdImageColor = m_commandBuffer.Read<SBuildingBlocks_PaintSetImageColorCommand>();
		cmdImageColor.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetImageSize:
	{
		SBuildingBlocks_PaintSetImageSizeCommand cmdImageSize = m_commandBuffer.Read<SBuildingBlocks_PaintSetImageSizeCommand>();
		cmdImageSize.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetImagePositionOffset:
	{
		SBuildingBlocks_PaintSetImagePositionOffsetCommand cmdImagePositionOffset = m_commandBuffer.Read<SBuildingBlocks_PaintSetImagePositionOffsetCommand>();
		cmdImagePositionOffset.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::FlipImage:
	{
		SBuildingBlocks_PaintFlipImageCommand cmdFlipImage = m_commandBuffer.Read<SBuildingBlocks_PaintFlipImageCommand>();
		cmdFlipImage.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetMovieSize:
	{
		SBuildingBlocks_PaintSetMovieSizeCommand cmdMovieSize = m_commandBuffer.Read<SBuildingBlocks_PaintSetMovieSizeCommand>();
		cmdMovieSize.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetMovieHandle:
	{
		SBuildingBlocks_PaintSetMovieVideoHandleCommand cmdMovieHandle = m_commandBuffer.Read<SBuildingBlocks_PaintSetMovieVideoHandleCommand>();
		cmdMovieHandle.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetSVGPictureIndex:
	{
		SBuildingBlocks_PaintSetSVGPictureIndexCommand cmdPictureIndex = m_commandBuffer.Read<SBuildingBlocks_PaintSetSVGPictureIndexCommand>();
		cmdPictureIndex.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SVGColorOverride:
	{
		SBuildingBlocks_PaintSVGColorOverrideCommand cmdSVGColor = m_commandBuffer.Read<SBuildingBlocks_PaintSVGColorOverrideCommand>();
		cmdSVGColor.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetSVGMirrorTransform:
	{
		SBuildingBlocks_PaintSetSVGMirrorTransformCommand cmdMirror = m_commandBuffer.Read<SBuildingBlocks_PaintSetSVGMirrorTransformCommand>();
		cmdMirror.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetSVGViewScaleVector:
	{
		SBuildingBlocks_PaintSetSVGViewScaleVectorCommand cmdViewScale = m_commandBuffer.Read<SBuildingBlocks_PaintSetSVGViewScaleVectorCommand>();
		cmdViewScale.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::BeginDraw:
	{
		SBuildingBlocks_PaintBeginDrawCommand cmdBeginDraw;
		cmdBeginDraw.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::MoveTo:
	{
		SBuildingBlocks_PaintMoveToCommand cmdMoveTo = m_commandBuffer.Read<SBuildingBlocks_PaintMoveToCommand>();
		cmdMoveTo.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::LineTo:
	{
		SBuildingBlocks_PaintLineToCommand cmdLineTo = m_commandBuffer.Read<SBuildingBlocks_PaintLineToCommand>();
		cmdLineTo.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::CurveTo:
	{
		SBuildingBlocks_PaintCurveToCommand cmdCurveTo = m_commandBuffer.Read<SBuildingBlocks_PaintCurveToCommand>();
		cmdCurveTo.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::EndDraw:
	{
		SBuildingBlocks_PaintEndDrawCommand cmdEndDraw = m_commandBuffer.Read<SBuildingBlocks_PaintEndDrawCommand>();
		cmdEndDraw.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::ReverseShapeSegment:
	{
		SBuildingBlocks_PaintReverseShapeSegmentCommand cmdReverseSegment = m_commandBuffer.Read<SBuildingBlocks_PaintReverseShapeSegmentCommand>();
		cmdReverseSegment.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetFillColor:
	{
		SBuildingBlocks_PaintSetFillColorCommand cmdFillColor = m_commandBuffer.Read<SBuildingBlocks_PaintSetFillColorCommand>();
		cmdFillColor.Execute(static_cast<SPaintFillRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetFillLineGradient:
	{
		SBuildingBlocks_PaintSetFillLineGradientCommand cmdLineGradient = m_commandBuffer.Read<SBuildingBlocks_PaintSetFillLineGradientCommand>();
		cmdLineGradient.Execute(static_cast<SPaintFillRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetFillCircleGradient:
	{
		SBuildingBlocks_PaintSetFillCircleGradientCommand cmdCircleGradient = m_commandBuffer.Read<SBuildingBlocks_PaintSetFillCircleGradientCommand>();
		cmdCircleGradient.Execute(static_cast<SPaintFillRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetLineStyle:
	{
		SBuildingBlocks_PaintSetLineStyleCommand cmdLineStyle = m_commandBuffer.Read<SBuildingBlocks_PaintSetLineStyleCommand>();
		cmdLineStyle.Execute(static_cast<SPaintStrokeRenderObject*>(pPaint));
		return;
	}
	case EBuildingBlocks_PaintDrawCommands::SetStrokeExtent:
	{
		SBuildingBlocks_PaintSetStrokeExtentCommand cmdStrokeExtent = m_commandBuffer.Read<SBuildingBlocks_PaintSetStrokeExtentCommand>();
		cmdStrokeExtent.Execute(static_cast<SPaintBaseRenderObject*>(pPaint));
		return;
	}
	default:
		CryFatalError("[BuildingBlocks] Invalid Paint command in buffer for %s", pPaint->GetName().c_str());
		return;
	}
}

void CEntityComponentUIPaintRenderNode::ClearPaintCommands()
{
	m_commandBuffer.Reset(m_commandBuffer.Capacity());
}

const char* CEntityComponentUIPaintRenderNode::GetPaintFilename(const TPaintObjectHandle& rHandle) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	if (IsHandleValid(rHandle))
	{
		return m_objects[rHandle.id[0]].second->GetFilename().c_str();
	}
	return "";
}

const Vec2_tpl<float> CEntityComponentUIPaintRenderNode::GetPaintTextDimensions(const TPaintObjectHandle& rHandle, float maxSpan) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	if (IsHandleValid(rHandle))
	{
		const IPaintRenderObject* pObj = m_objects[rHandle.id[0]].second.get();
		if (pObj->IsType(EBuildingBlocks_PaintObjectType::TEXT))
		{
			return static_cast<const SPaintTextRenderObject*>(pObj)->CalculateTextDimensions(maxSpan);
		}
	}
	return Vec2_tpl<float>(0.0f, 0.0f);
}

const int CEntityComponentUIPaintRenderNode::GetPaintTextMaxStringLength(const TPaintObjectHandle& rHandle) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	if (IsHandleValid(rHandle))
	{
		const IPaintRenderObject* pObj = m_objects[rHandle.id[0]].second.get();
		if (pObj->IsType(EBuildingBlocks_PaintObjectType::TEXT))
		{
			return static_cast<const SPaintTextRenderObject*>(pObj)->GetMaxStringLength();
		}
	}
	return 0;
}

void CEntityComponentUIPaintRenderNode::GetPaintTextPlaceholderInfo(const TPaintObjectHandle& rHandle, unsigned int tagIndex, unsigned int placeholderIndex, Vec2_tpl<float>& rOut_placeholderPos, Vec2_tpl<float>& rOut_placeholderSize) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	if (IsHandleValid(rHandle))
	{
		const IPaintRenderObject* pObj = m_objects[rHandle.id[0]].second.get();
		if (pObj->IsType(EBuildingBlocks_PaintObjectType::TEXT))
		{
			static_cast<const SPaintTextRenderObject*>(pObj)->GetPlaceholderInfo(tagIndex, placeholderIndex, rOut_placeholderPos, rOut_placeholderSize);
		}
	}
}

const size_t CEntityComponentUIPaintRenderNode::GetPaintSVGPictureCount(const TPaintObjectHandle& rHandle) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	if (IsHandleValid(rHandle))
	{
		const IPaintRenderObject* pObj = m_objects[rHandle.id[0]].second.get();
		if (pObj->IsType(EBuildingBlocks_PaintObjectType::SVG))
		{
			return static_cast<const SPaintSVGRenderObject*>(pObj)->GetPictureIndexCount();
		}
	}
	return 0;
}

const Vec4_tpl<float> CEntityComponentUIPaintRenderNode::GetPaintSVGViewBox(const TPaintObjectHandle& rHandle, int pictureIndex) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	if (IsHandleValid(rHandle))
	{
		const IPaintRenderObject* pObj = m_objects[rHandle.id[0]].second.get();
		if (pObj->IsType(EBuildingBlocks_PaintObjectType::SVG))
		{
			return static_cast<const SPaintSVGRenderObject*>(pObj)->GetViewBox(pictureIndex);
		}
	}
	return Vec4_tpl<float>(0.0f, 0.0f, 0.0f, 0.0f);
}

void CEntityComponentUIPaintRenderNode::DebugGUI_ResetComponentUpdateFlag()
{
	m_debugGUIUpdated = false;
}

bool CEntityComponentUIPaintRenderNode::DebugGUI_ComponentHasUpdated() const
{
	return m_debugGUIUpdated;
}

unsigned int CEntityComponentUIPaintRenderNode::AddRenderNode(
	const char* materialName,
	const SBuildingBlocks_SceneOrderingProfileKey& rSceneOrderKey,
	const IBuildingBlocksPreviewScene& rPreviewScene,
	bool sortViaPivot,
	bool isUnique,
	unsigned int groupId,
	uint8 materialType)
{
	const uint8 renderLayer = static_cast<uint8>(rPreviewScene.GetRenderLayer());
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");

	CryStackStringT<char, 512> tmpName;
	if (isUnique)
	{
		++m_idCount;
		tmpName.Format("%s_%u_%u_%u_%u_%u_%u (%u)", materialName, materialType, rSceneOrderKey.m_layer, renderLayer, sortViaPivot, rPreviewScene.GetSlotId(), groupId, m_idCount);
	}
	else
	{
		tmpName.Format("%s_%u_%u_%u_%u_%u_%u", materialName, materialType, rSceneOrderKey.m_layer, renderLayer, sortViaPivot, rPreviewScene.GetSlotId(), groupId);
	}

	const CStringHash stringHash(tmpName.c_str());
	std::unordered_map<CStringHash, SSlot>::iterator it = m_slots.find(stringHash);
	if (it == m_slots.end())
	{
		m_slots.emplace(
			stringHash,
			SSlot(
				rPreviewScene.GetRenderToTextureOwner(),
				rPreviewScene.GetPickableObject(),
				renderLayer,
				sortViaPivot,
				&rSceneOrderKey,
				this));
		m_debugGUIUpdated = true;
	}
	else
	{
		++it->second.m_refCount;
	}

	return stringHash.m_hash;
}

void CEntityComponentUIPaintRenderNode::RemoveRenderNode(unsigned int nodeId)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot>::iterator it = m_slots.find(CStringHash::FromHash(nodeId));
	if (it != m_slots.end() && it->second.m_refCount-- == 1)
	{
		SAFE_DELETE(it->second.m_pPickableObject);
		it->second.DeleteNode();
		m_slots.erase(it);
	}

	if (m_slots.empty())
	{
		m_idCount = 0;
		m_objects.clear();
		m_commandBuffer.Clear();
	}
}

void CEntityComponentUIPaintRenderNode::AddPaintObject(
	TPaintObjectHandle& rHandle,
	unsigned int nodeId,
	std::unique_ptr<IPaintRenderObject> upPaint,
	const SSlugTextureData* pTextureData,
	float sortValue,
	uint8 materialType)
{
	const IEntity* pEntity = GetEntity();
	if (pEntity == nullptr)
	{
		return;
	}

	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot>::iterator slotIt = m_slots.find(CStringHash::FromHash(nodeId));
	if (slotIt == m_slots.end())
	{
		return;
	}

	SSlot& slot = slotIt->second;
	const float effectiveSortValue = (slot.m_pRTTOwner == nullptr) ? 0.0f : sortValue;
	upPaint->SetSortValue(effectiveSortValue);
	slot.CreateNode(
		materialType,
		pTextureData,
		0.1f,
		effectiveSortValue,
		0.0f,
		2.0f,
		m_isHolographic,
		pEntity->GetZone(),
		pEntity->GetWorldTM(),
		pEntity->IsHidden());

	if (slot.m_pRenderNode != nullptr)
	{
		if (const IEntity* pHostEnt = GetEntity())
		{
			slot.OnEventMoveToZone(pHostEnt);
			slot.OnEventXForm(pHostEnt);
		}

		slot.m_pRenderNode->AddPaintObject(upPaint.get());
		m_updateBoundsRequest = true;
		if (!m_updateEnabled)
		{
			IComponent::EnableComponentUpdate(EComponentUpdate_0);
			m_updateEnabled = true;
		}

		std::vector<std::pair<uint16, std::unique_ptr<IPaintRenderObject>>>::iterator freeIt = m_objects.begin();
		for (; freeIt != m_objects.end(); ++freeIt)
		{
			if (freeIt->second == nullptr)
			{
				break;
			}
		}

		if (freeIt == m_objects.end())
		{
			rHandle.id[0] = static_cast<uint16>(m_objects.size());
			++rHandle.id[1];
			m_objects.emplace_back(rHandle.id[1], std::move(upPaint));
		}
		else
		{
			rHandle.id[0] = static_cast<uint16>(freeIt - m_objects.begin());
			do
			{
				++rHandle.id[1];
			}
			while (rHandle.id[1] <= freeIt->first);
			freeIt->first = rHandle.id[1];
			freeIt->second = std::move(upPaint);
		}
	}
}

void CEntityComponentUIPaintRenderNode::RemovePaintObject(unsigned int nodeId, std::unique_ptr<IPaintRenderObject> upPaint)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	std::unordered_map<CStringHash, SSlot>::iterator slotIt = m_slots.find(CStringHash::FromHash(nodeId));
	if (slotIt == m_slots.end())
	{
		return;
	}

	SSlot& slot = slotIt->second;
	CPaintRenderNode* pRenderNode = slot.m_pRenderNode;
	if (pRenderNode != nullptr)
	{
		pRenderNode->RemovePaintObject(upPaint.get());
		m_updateBoundsRequest = true;
		if (pRenderNode->GetObjectCount() == 0)
		{
			CPaintManager::ref().ReleaseSlugFile(upPaint->GetFilename());
			CPaintManager::ref().ReleaseTextureData(upPaint->GetFilename());
			if (slot.m_pPickableObject == nullptr || !slot.m_pPickableObject->HasChildren())
			{
				m_debugGUIUpdated = true;
				slot.DeleteNode();
				bool anyActive = false;
				for (const std::pair<const CStringHash, SSlot>& pair : m_slots)
				{
					if (pair.second.m_pRenderNode != nullptr)
					{
						anyActive = true;
						break;
					}
				}
				if (!anyActive)
				{
					IComponent::DisableComponentUpdate(EComponentUpdate_0);
					m_updateEnabled = false;
				}
			}
		}
	}
}

void CEntityComponentUIPaintRenderNode::AddPickable(unsigned int nodeId, IPickableObject& rPickable)
{
	CRY_ASSERT_MESSAGE(false, "The method or operation is not implemented.");
}

void CEntityComponentUIPaintRenderNode::RemovePickable(unsigned int nodeId, IPickableObject& rPickable)
{
	CRY_ASSERT_MESSAGE(false, "The method or operation is not implemented.");
}

IPaintRenderNode* CEntityComponentUIPaintRenderNode::GetRenderNode(unsigned int nodeId) const
{
	CIGRWLock::AutoRLock lock(m_lock, __FUNCTION__, "m_lock");
	CPaintRenderNode* pRenderNode = nullptr;
	std::unordered_map<CStringHash, SSlot>::const_iterator it = m_slots.find(CStringHash::FromHash(nodeId));
	if (it != m_slots.end())
	{
		pRenderNode = it->second.m_pRenderNode;
	}
	return pRenderNode;
}

void CEntityComponentUIPaintRenderNode::ForEachNode(const CigFunction<void(const SBuildingBlocks_SceneOrderingProfileKey&, const CCamera&, const QuatTS_tpl<double>&, IPaintRenderNode*, IBuildingBlocksRenderToTextureOwner*)>& cb) const
{
	for (const std::pair<const CStringHash, SSlot>& slotPair : m_slots)
	{
		const SSlot& slot = slotPair.second;
		const QuatTS_tpl<double> worldTM = slot.GetWorldTransform();
		const CCamera* pCamera = (slot.m_pRTTOwner != nullptr && slot.m_pRTTOwner->GetRenderCamera() != nullptr)
			? slot.m_pRTTOwner->GetRenderCamera()
			: &gEnv->pSystem->GetViewCamera();
		cb(*slot.m_sceneOrderKey, *pCamera, worldTM, slot.m_pRenderNode, slot.m_pRTTOwner);
	}
}

void CEntityComponentUIPaintRenderNode::Update(const SEntityUpdateContext&)
{
	CIGRWLock::AutoWLock lock(m_lock, __FUNCTION__, "m_lock");
	FlushPaintCommands();

	for (std::pair<const CStringHash, SSlot>& slotPair : m_slots)
	{
		SSlot& slot = slotPair.second;
		if (slot.m_pRenderNode == nullptr)
		{
			continue;
		}

		if (const IEntity* pForwardProxy = m_forwardProxyPtr.GetEntity())
		{
			const QuatTS_tpl<double> proxyZoneTM = pForwardProxy->GetZoneTransform();
			slot.m_pRenderNode->m_pForwardOrientation = std::make_unique<QuatTS_tpl<float>>(
				Quat_tpl<float>(proxyZoneTM.q),
				Vec3_tpl<float>(0.0f, 0.0f, 0.0f),
				static_cast<float>(proxyZoneTM.s));
		}
		else
		{
			slot.m_pRenderNode->m_pForwardOrientation.reset();
		}

		if (const IEntity* pEntity = GetEntity())
		{
			if (slot.m_pRTTOwner == nullptr || slot.m_pRTTOwner->InheritHostTransform())
			{
				const ZoneID entityZoneId = gEnv->pZoneSystem->GetZoneID(pEntity->GetZoneHandle());
				if (gEnv->pZoneSystem->GetZoneID(slot.m_pRenderNode->m_zHandle) != entityZoneId)
				{
					const IZone* pNodeZone = gEnv->pZoneSystem->GetZone(slot.m_pRenderNode->m_zHandle);
					const IZone* pEntityZone = gEnv->pZoneSystem->GetZone(pEntity->GetZoneHandle());
					CRY_ASSERT_MESSAGE(
						false,
						"Zone mismatch with host with %s@%s and %s%s . Correcting",
						slotPair.first.c_str() != nullptr ? slotPair.first.c_str() : "",
						pNodeZone != nullptr ? pNodeZone->GetName() : "<unknown>",
						pEntity->GetName(),
						pEntityZone != nullptr ? pEntityZone->GetName() : "<Unknown>");
					if (const IEntity* pHostEnt = GetEntity())
					{
						slot.OnEventMoveToZone(pHostEnt);
					}
				}
			}
		}

		const CCamera* pCamera = (slot.m_pRTTOwner != nullptr && slot.m_pRTTOwner->GetRenderCamera() != nullptr)
			? slot.m_pRTTOwner->GetRenderCamera()
			: &gEnv->pSystem->GetViewCamera();
		const QuatTS_tpl<double> worldTransform = slot.GetWorldTransform();
		if (slot.m_pRenderNode->UpdateBounds(pCamera, &worldTransform) || m_updateBoundsRequest)
		{
			if (slot.m_pRTTOwner == nullptr)
			{
				if (IEntity* pEntity = GetEntity())
				{
					pEntity->UpdateComponentBounds(this, nullptr, true);
				}
			}
			m_updateBoundsRequest = false;
		}
	}
}

void CEntityComponentUIPaintRenderNode::SetupPaintObject(
	TPaintObjectHandle& rHandle,
	std::unique_ptr<IPaintRenderObject> upPaint,
	const char* objectName,
	const char* fileName,
	const SSlugTextureData* pTextureData,
	const SBuildingBlocks_SceneOrderingProfileKey* rSceneOrderKey,
	float sortValue,
	IBuildingBlocksPreviewScene* rScene,
	bool sortViaPivot,
	bool isUnique,
	EBuildingBlocks_PaintObjectSubordering::Enum subSorting,
	unsigned int groupId,
	uint8 materialType)
{
	upPaint->SetName(CryStringT<char>(objectName));
	upPaint->SetHashID(AddRenderNode(fileName, *rSceneOrderKey, *rScene, sortViaPivot, isUnique, groupId, 0));
	const unsigned int nodeId = upPaint->GetHashID();
	const float adjustedSortValue = sortValue - static_cast<float>(subSorting) * 0.2f;
	AddPaintObject(rHandle, nodeId, std::move(upPaint), pTextureData, adjustedSortValue, materialType);
}

void CEntityComponentUIPaintRenderNode::SSlot::CreateNode(
	uint8 materialType,
	const SSlugTextureData* pTextureData,
	float minimumSize,
	float sortDistance,
	float fixedScaleMin,
	float fixedScaleMax,
	bool isHolographic,
	IZone* pZone,
	const Matrix34_tpl<double>& rMatrix,
	bool isHidden)
{
	if (m_pRenderNode != nullptr)
	{
		m_pRenderNode->SetSortDistance(sortDistance);
		return;
	}

	bool useHolographic = isHolographic;
	if (!useHolographic && m_pRTTOwner != nullptr)
	{
		useHolographic = m_pRTTOwner->IsHolographic();
	}

	const AABB_tpl<float> minimumBounds(
		Vec3_tpl<float>(-minimumSize, -minimumSize, -minimumSize),
		Vec3_tpl<float>(minimumSize, minimumSize, minimumSize));

	ZoneID zoneId;
	if (m_pRTTOwner == nullptr)
	{
		zoneId = pZone->GetZoneID();
	}
	else
	{
		const IEntityPtr solarSystemPtr = gEnv->pGame->GetIGameFramework()->GetISolarSystem()->GetSolarSystemEntity(m_pHostComponent->m_pEntityPtr);
		zoneId = solarSystemPtr.GetEntity()->GetZone()->GetZoneID();
	}

	m_pRenderNode = new CPaintRenderNode(nullptr, minimumBounds, minimumSize, zoneId, m_renderLayer);
	if (m_pRenderNode != nullptr)
	{
		const _smart_ptr<IMaterial> pMaterial = CPaintManager::ref().GetMaterial(materialType);
		m_pRenderNode->IRenderNode::SetRndFlags(ERF_HIDDEN, m_pRTTOwner != nullptr);
		m_pRenderNode->IRenderNode::SetRndFlags(ERF_HOLOGRAPHIC, useHolographic);
		m_pRenderNode->IRenderNode::SetRndFlags(ERF_HIDDEN, isHidden);
		m_pRenderNode->SetMaterial(pMaterial);
		m_pRenderNode->m_pTextureData = pTextureData;
		m_pRenderNode->SetSortDistance(sortDistance);
		m_pRenderNode->SetSortViaPivot(m_sortViaPivot);
		m_pRenderNode->SetFixedScaleLimits(fixedScaleMin, fixedScaleMax);

		const Matrix34_tpl<double> entityMatrix = (m_pRTTOwner != nullptr) ? Matrix34_tpl<double>(IDENTITY) : rMatrix;
		gEnv->p3DEngine->RegisterEntity(m_pRenderNode, entityMatrix, minimumBounds);

		if (m_pRTTOwner != nullptr)
		{
			m_pRenderNode->m_isDepthTested = false;
			m_pRTTOwner->AddRenderNode(m_pRenderNode, _smart_ptr<IMaterial>(), false);
		}
	}
}

void CEntityComponentUIPaintRenderNode::SSlot::DeleteNode()
{
	if (m_pRenderNode != nullptr)
	{
		if (m_pRTTOwner != nullptr)
		{
			m_pRTTOwner->RemoveRenderNode(m_pRenderNode, false);
		}
		if (!m_pRenderNode->m_asyncSpawnDespawnState.IsInAsyncSpawnOrDespawn())
		{
			gEnv->pZoneSystem->ToggleAsyncSpawnDespawnState(RENDERNODE, m_pRenderNode->m_asyncSpawnDespawnState, true, false);
		}
		IRenderNode::DeallocateWeakPtr(m_pRenderNode);
		if (m_pRenderNode->m_pRTTLinks)
		{
			m_pRenderNode->m_pRTTLinks->UnregisterRTTsFromExternalSystems(m_pRenderNode);
		}
		gEnv->p3DEngine->UnRegisterEntity(m_pRenderNode);
		SAFE_DELETE(m_pPickableObject);
		SAFE_DELETE(m_pRenderNode);
	}
}

void CEntityComponentUIPaintRenderNode::SSlot::OnEventXForm(const IEntity* rHostEnt)
{
	if (m_pRenderNode != nullptr)
	{
		if (m_pRTTOwner == nullptr || m_pRTTOwner->InheritHostTransform())
		{
			QuatTS_tpl<double> zoneTM = rHostEnt->GetZoneTransform();
			if (m_pRenderNode->m_offset.x != 0.0f || m_pRenderNode->m_offset.y != 0.0f || m_pRenderNode->m_offset.z != 0.0f)
			{
				zoneTM.t += (zoneTM.q * Vec3_tpl<double>(m_pRenderNode->m_offset)) * zoneTM.s;
			}
			gEnv->pZoneSystem->UpdateTransform(m_pRenderNode->m_zHandle, zoneTM, ZoneSystem::ZONE_SPACE);
		}
	}
}

void CEntityComponentUIPaintRenderNode::SSlot::OnEventMoveToZone(const IEntity* rHostEnt)
{
	if (m_pRenderNode != nullptr)
	{
		if (m_pRTTOwner == nullptr || m_pRTTOwner->InheritHostTransform())
		{
			gEnv->pZoneSystem->MoveToZone(m_pRenderNode->m_zHandle, rHostEnt->GetZone(), nullptr);
		}
	}
}

QuatTS_tpl<double> CEntityComponentUIPaintRenderNode::SSlot::GetWorldTransform() const
{
	if (m_pRenderNode != nullptr)
	{
		QuatTS_tpl<double> worldTM;
		gEnv->pZoneSystem->GetTransform(worldTM, m_pRenderNode->m_zHandle, ZoneSystem::WORLD_SPACE);
		return worldTM;
	}
	return QuatTS_tpl<double>(IDENTITY);
}

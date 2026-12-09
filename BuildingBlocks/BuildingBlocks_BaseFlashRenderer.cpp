#include "StdAfx.h"
#include "BuildingBlocks/BuildingBlocks_BaseFlashRenderer.h"

#include "BuildingBlocks/BuildingBlocks_DrawCommands.h"
#include "BuildingBlocks/Policies/BuildingBlocks_OverflowPolicy.h"
#include "BuildingBlocks/BuildingBlocks_SceneNode.h"
#include "BuildingBlocks/Policies/BuildingBlocks_SVGFillPolicy.h"
#include "CIGUICVars.h"
#include "Defs/BuildingBlocksWidgets_def.inl"
#include <CryCore/Allocators/TempAllocator.h>
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/DataCoreString.h>
#include <CryEntitySystem/IEntity.h>
#include <CryMath/Cry_Color.h>
#include <CryMath/Cry_Math.h>
#include <CryMath/Cry_Matrix33.h>
#include <CryMath/Cry_Matrix34.h>
#include <CryString/CryFixedString.h>
#include <CrySystem/IDebugGUI.h>
#include <CrySystem/IFlashPlayer.h>
#include <ICIGUI/IBuildingBlocksCanvasEnvironment.h>
#include <ICIGUI/IBuildingBlocksFlashService.h>
#include <algorithm>
#include <array>
#include <cstring>
#include <vector>

namespace
{
	bool WidgetAllowedByCVarFilter(const CryStackStringT<char, 512>& widgetFilter, const DCString& name)
	{
		CryStackStringT<char, 512> widgetName(name.c_str());
		for (size_t i = 0; i < widgetName.length(); ++i)
		{
			const unsigned char ch = static_cast<unsigned char>(widgetName[i]);
			if (ch >= 'A' && ch <= 'Z')
			{
				widgetName[i] = static_cast<char>(ch + ('a' - 'A'));
			}
		}
		return strstr(widgetName.c_str(), widgetFilter.c_str()) != nullptr;
	}
}

CBuildingBlocks_BaseFlashRenderer::CBuildingBlocks_BaseFlashRenderer(
	CBuildingBlocks_SceneNode& rSceneNode,
	IBuildingBlocksFlashService& rFlashService)
	: CBuildingBlocks_Base2DRenderer(rSceneNode)
	, m_rFlashService(&rFlashService)
	, m_objectOrderKey(0xFFu, -1)
	, m_subObjectOrderKey(0xFFu, -1)
{
	if ((m_rSceneNode->GetSupportedRenderers() & 0xCu) != 0)
	{
		const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
		const bool hasOverflowClip = pOverflowPolicy != nullptr
			&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;
		if (m_rSceneNode->m_rDef->GetWidgetType() == eWT_Canvas || hasOverflowClip)
		{
			m_pSceneOrderingProfile = std::make_unique<CBuildingBlocks_SceneOrderingProfile>();
		}
	}
}

CBuildingBlocks_BaseFlashRenderer::~CBuildingBlocks_BaseFlashRenderer()
{
	CRY_ASSERT_MESSAGE(m_flashObject == nullptr && m_subRootObject == nullptr, "[BuildingBlocks] %s : Deactivate not called before being destroyed", "CBuildingBlocks_BaseFlashRenderer::~CBuildingBlocks_BaseFlashRenderer");

	CRY_ASSERT_MESSAGE(!m_objectOrderKey.IsValid() && !m_subObjectOrderKey.IsValid(), "[BuildingBlocks] %s : Unregister not called before being destroyed", "CBuildingBlocks_BaseFlashRenderer::~CBuildingBlocks_BaseFlashRenderer");
}

void CBuildingBlocks_BaseFlashRenderer::Register()
{
	const uint8 layer = m_rSceneNode->m_rDef->m_layer;
	CBuildingBlocks_SceneNode* const pParentNode = m_rSceneNode->m_parentNode;

	if (pParentNode != nullptr)
	{
		if (IBuildingBlocks_SceneOrderingProfile* const pParentProfile = pParentNode->GetSceneOrderingProfile(true))
		{
			m_objectOrderKey = pParentProfile->InsertObject(layer);
			if ((m_rSceneNode->GetSupportedRenderers() & 0xCu) != 0)
			{
				const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
				const bool hasOverflowClip = pOverflowPolicy != nullptr
					&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;
				if (m_rSceneNode->m_rDef->GetWidgetType() == eWT_Canvas || hasOverflowClip)
				{
					m_subObjectOrderKey = pParentProfile->InsertObject(layer);
				}
			}
			return;
		}
	}

	if (IBuildingBlocks_SceneOrderingProfile* const pServiceProfile = m_rFlashService->GetSceneOrderingProfile())
	{
		m_objectOrderKey = pServiceProfile->InsertObject(layer);
		if (m_rSceneNode->HasSubObjectOrdering())
		{
			m_subObjectOrderKey = pServiceProfile->InsertObject(layer);
		}
	}
}

void CBuildingBlocks_BaseFlashRenderer::Unregister()
{
	IBuildingBlocks_SceneOrderingProfile* pProfile = nullptr;
	if (m_rSceneNode->m_parentNode != nullptr)
	{
		pProfile = m_rSceneNode->m_parentNode->GetSceneOrderingProfile(true);
	}
	if (pProfile == nullptr)
	{
		pProfile = m_rFlashService->GetSceneOrderingProfile();
	}

	if (pProfile != nullptr)
	{
		pProfile->RemoveObject(m_objectOrderKey);
		pProfile->RemoveObject(m_subObjectOrderKey);
	}

	m_objectOrderKey = SBuildingBlocks_SceneOrderingProfileKey(0xFFu, -1);
	m_subObjectOrderKey = SBuildingBlocks_SceneOrderingProfileKey(0xFFu, -1);
}

void CBuildingBlocks_BaseFlashRenderer::OnActivate()
{
	IFlashPlayer* const pFlashPlayer = m_rFlashService->GetFlashPlayer();
	std::shared_ptr<IFlashVariableObject> pObject = pFlashPlayer->CreateObject(GetFlashClassName(), nullptr, 0u);
	if (pObject == nullptr)
	{
		return;
	}

	PopulateFlashObject(*pObject);

	SFlashVarValue parentRootObj;
	for (CBuildingBlocks_SceneNode* pParent = m_rSceneNode->m_parentNode; pParent != nullptr; pParent = pParent->m_parentNode)
	{
		if ((pParent->GetSupportedRenderers() & 0xCu) != 0)
		{
			const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = pParent->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
			const bool hasOverflowClip = pOverflowPolicy != nullptr
				&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;
			if (pParent->m_rDef->GetWidgetType() == eWT_Canvas || hasOverflowClip)
			{
				if (pParent->m_pRenderer != nullptr && !pParent->HasBoolFlag(CBuildingBlocks_SceneNode::eRendererActivated))
				{
					pParent->m_boolFlags &= ~0x8000u;
					pParent->SetCulled(false);
				}

				if (pParent->m_pRenderer != nullptr
					&& pParent->HasBoolFlag(CBuildingBlocks_SceneNode::eRendererActivated)
					&& pParent->m_pRenderer->GetType() == GetTypeStatic())
				{
					CBuildingBlocks_BaseFlashRenderer* const pParentFlashRenderer = static_cast<CBuildingBlocks_BaseFlashRenderer*>(pParent->m_pRenderer);
					if (pParentFlashRenderer->m_subRootObject != nullptr)
					{
						parentRootObj = pParentFlashRenderer->m_subRootObject->ToVarValue();
						break;
					}
				}
			}
		}
	}

	CRY_ASSERT_MESSAGE(m_objectOrderKey.IsValid(), "[BuildingBlocks] %s : Invalid object order key for '%s'", "CBuildingBlocks_BaseFlashRenderer::OnActivate", m_rSceneNode->m_rDef->m_name.c_str());

	SFlashVarValue result;
	const int rttOid = m_rSceneNode->GetRTTOID();
	m_rFlashService->CreateObject(pObject, rttOid, parentRootObj, m_objectOrderKey, result);

	if ((m_rSceneNode->GetSupportedRenderers() & 0xCu) != 0)
	{
		const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
		const bool hasOverflowClip = pOverflowPolicy != nullptr
			&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;
		if (m_rSceneNode->m_rDef->GetWidgetType() == eWT_Canvas || hasOverflowClip)
		{
			CRY_ASSERT_MESSAGE(m_subObjectOrderKey.IsValid(), "[BuildingBlocks] %s : Invalid sub-object order key for '%s'", "CBuildingBlocks_BaseFlashRenderer::OnActivate", m_rSceneNode->m_rDef->m_name.c_str());

			SFlashVarValue subRootResult;
			m_rFlashService->CreateSubObject(parentRootObj, rttOid, m_subObjectOrderKey, subRootResult);
			if (subRootResult.GetType() == SFlashVarValue::eObject)
			{
				m_subRootObject = subRootResult.GetObject();
			}
		}
	}

	if (result.GetType() == SFlashVarValue::eObject)
	{
		m_flashObject = result.GetObject();
		if (m_flashObject != nullptr)
		{
			const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
			if (pOverflowPolicy != nullptr
				&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u)
			{
				IFlashVariableObject* pClipMask = nullptr;
				SFlashVarValue depthResult(0);
				m_flashObject->Invoke("getNextHighestDepth", nullptr, 0u, &depthResult);

				int depth = 0;
				switch (depthResult.GetType())
				{
				case SFlashVarValue::eInt:
				case SFlashVarValue::eUInt:
					depth = depthResult.GetInt();
					break;
				case SFlashVarValue::eDouble:
					depth = static_cast<int>(depthResult.GetDouble());
					break;
				case SFlashVarValue::eFloat:
					depth = static_cast<int>(depthResult.GetFloat());
					break;
				default:
					depth = 0;
					break;
				}

				if (m_flashObject->CreateEmptyMovieClip(&pClipMask, "clipMask", depth))
				{
					m_clipMask.reset(pClipMask);
					UpdateMaskState();
				}
			}

			if (const SBuildingBlocks_ShapeBase* const pBoundRestrictionShape = m_rSceneNode->m_rDef->m_interactions.m_boundRestrictionShape.get())
			{
				if (pBoundRestrictionShape->m_showBoundsDebug)
				{
					SFlashVarValue debugResult;
					const std::array<SFlashVarValue, 2> args = {
						SFlashVarValue("DebugDrawObject"),
						SFlashVarValue(1)
					};
					if (m_flashObject->Invoke("createEmptyMovieClip", args.data(), 2u, &debugResult))
					{
						m_pDebugDrawObject = debugResult.GetObject();
					}
				}
			}

			OnSetFlashObject(m_flashObject.get());
		}
	}
}

void CBuildingBlocks_BaseFlashRenderer::OnDeactivate()
{
	if (m_flashObject != nullptr)
	{
		m_rFlashService->DestroyObject(m_flashObject, m_rSceneNode->GetRTTOID());
		m_flashObject.reset();
	}

	if (m_subRootObject != nullptr)
	{
		m_rFlashService->DestroyObject(m_subRootObject, m_rSceneNode->GetRTTOID());
		m_subRootObject.reset();
	}
}

void CBuildingBlocks_BaseFlashRenderer::DebugGUI_OnDraw(IDebugGUI& rDebugGUI)
{
	rDebugGUI.Text("Object Ordering    : %d %d", m_objectOrderKey.m_layer, m_objectOrderKey.m_depth);
	rDebugGUI.Text("SubObject Ordering : %d %d", m_subObjectOrderKey.m_layer, m_subObjectOrderKey.m_depth);

	const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
	const bool isClipped = pOverflowPolicy != nullptr
		&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u;

	const ColorF textColor = isClipped
		? ColorF(1.0f, 1.0f, 1.0f, 1.0f)
		: ColorF(0.502f, 0.502f, 0.502f, 1.0f);
	rDebugGUI.TextColored(textColor, "%c : Clipped", isClipped ? '1' : '0');
}

void CBuildingBlocks_BaseFlashRenderer::Update()
{
	if (m_rSceneNode->IsDirty(0x100uLL))
	{
		m_baseDrawCommands.ClearDrawCommands();
		BuildBaseDrawCommands();
		m_rSceneNode->SetDirty(0x40uLL);
	}

	if (m_rSceneNode->IsDirty(0x80uLL))
	{
		m_drawCommands.ClearDrawCommands();
		OnBuildDrawCommands();
		m_rSceneNode->SetDirty(0x40uLL);
	}

	if (m_rSceneNode->IsDirty(0x40uLL))
	{
		Draw();
		m_rSceneNode->SetDirty(0x20uLL);
	}

	if (m_rSceneNode->IsDirty(0x10uLL) && m_flashObject != nullptr)
	{
		SFlashDisplayInfo displayInfo;
		displayInfo.SetX(m_rSceneNode->m_cachedTranslation.x);
		displayInfo.SetY(m_rSceneNode->m_cachedTranslation.y);
		displayInfo.SetXScale(m_rSceneNode->m_cachedScale.x * 100.0f);
		displayInfo.SetYScale(m_rSceneNode->m_cachedScale.y * 100.0f);
		displayInfo.SetZScale(100.0f);
		displayInfo.SetAlpha(m_rSceneNode->GetAlpha() * 100.0f);
		displayInfo.SetVisible(m_rSceneNode->IsVisible());

		if ((m_rSceneNode->m_boolFlags & 0x400000u) == 0)
		{
			const Matrix33_tpl<float> displayMat(m_rSceneNode->m_cachedRotation);
			m_flashObject->SetDisplayMatrix(displayMat);
		}
		else
		{
			const Ang3_tpl<float> angles(m_rSceneNode->m_cachedRotation);
			displayInfo.SetRotation(RAD2DEG(angles.z));
			m_flashObject->SetWorldScreenPosition(Vec2_tpl<float>(
				m_rSceneNode->m_cachedTranslation.x,
				m_rSceneNode->m_cachedTranslation.y));
		}

		m_flashObject->SetDisplayInfo(displayInfo);
	}

	if (m_rSceneNode->IsDirty(0x20uLL) && m_flashObject != nullptr)
	{
		AddDebugHelpers(*m_flashObject);
	}
}

IBuildingBlocks_SceneOrderingProfile* CBuildingBlocks_BaseFlashRenderer::GetSceneOrderingProfile()
{
	return m_pSceneOrderingProfile.get();
}

void CBuildingBlocks_BaseFlashRenderer::Draw()
{
	if (m_flashObject == nullptr)
	{
		return;
	}

	m_flashObject->Clear();
	m_baseDrawCommands.Execute(*m_flashObject);
	DrawShape(*m_flashObject);

	const CBuildingBlocks_BorderPolicy* const pBorderPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_BorderPolicy>();
	const SBuildingBlocks_CalculatedBorderData& rBorder = pBorderPolicy != nullptr
		? pBorderPolicy->GetCalculatedBorderData()
		: SBuildingBlocks_CalculatedBorderData::Zero;

	if (m_baseDrawCommands.m_keepBatched)
	{
		if (m_fillMask == nullptr || m_rSceneNode->IsDirty(0x10uLL))
		{
			IFlashVariableObject* pFillMask = nullptr;
			SFlashVarValue depthResult(0);
			m_flashObject->Invoke("getNextHighestDepth", nullptr, 0u, &depthResult);

			int depth = 0;
			switch (depthResult.GetType())
			{
			case SFlashVarValue::eInt:
			case SFlashVarValue::eUInt:
				depth = depthResult.GetInt();
				break;
			case SFlashVarValue::eDouble:
				depth = static_cast<int>(depthResult.GetDouble());
				break;
			case SFlashVarValue::eFloat:
				depth = static_cast<int>(depthResult.GetFloat());
				break;
			default:
				depth = 0;
				break;
			}

			if (m_flashObject->CreateEmptyMovieClip(&pFillMask, "fillMask", depth))
			{
				m_fillMask.reset(pFillMask);
			}
		}

		if (m_fillMask != nullptr)
		{
			std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> innerFillCommands;
			innerFillCommands.push_back(new SDrawCommand_BeginFill());
			BuildOuterBorderPath(innerFillCommands, rBorder);
			innerFillCommands.push_back(new SDrawCommand_EndFill());

			m_fillMask->SetVisible(true);
			const SFlashVarValue maskVar = m_fillMask->ToVarValue();
			m_flashObject->Invoke("setMask", &maskVar, 1u, nullptr);
			m_fillMask->Clear();

			for (IDrawCommand* const pCmd : innerFillCommands)
			{
				pCmd->Execute(*m_fillMask);
			}
		}
	}

	const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
	if (pOverflowPolicy != nullptr
		&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u
		&& m_clipMask != nullptr)
	{
		std::vector<IDrawCommand*, TempAllocator<IDrawCommand*>> innerClipCommands;
		m_clipMask->Clear();
		innerClipCommands.push_back(new SDrawCommand_BeginFill());
		BuildInnerBorderPath(innerClipCommands, rBorder);
		innerClipCommands.push_back(new SDrawCommand_EndFill());

		for (IDrawCommand* const pCmd : innerClipCommands)
		{
			pCmd->Execute(*m_clipMask);
		}
	}
}

void CBuildingBlocks_BaseFlashRenderer::UpdateMaskState()
{
	if (m_subRootObject == nullptr || m_clipMask == nullptr)
	{
		return;
	}

	const CBuildingBlocks_OverflowPolicy* const pOverflowPolicy = m_rSceneNode->QueryPolicy<CBuildingBlocks_OverflowPolicy>();
	if (pOverflowPolicy != nullptr
		&& (static_cast<uint32>(pOverflowPolicy->GetOverflowBehavior()) - 2u) <= 1u)
	{
		m_clipMask->SetVisible(true);
		const SFlashVarValue maskVar = m_clipMask->ToVarValue();
		m_subRootObject->Invoke("setMask", &maskVar, 1u, nullptr);
	}
	else
	{
		const SFlashVarValue nullVar = SFlashVarValue::CreateNull();
		m_subRootObject->Invoke("setMask", &nullVar, 1u, nullptr);
		m_clipMask->SetVisible(false);
	}
}

void CBuildingBlocks_BaseFlashRenderer::DrawShape(IFlashVariableObject& rVarObject)
{
	if (m_rSceneNode->QueryPolicy<CBuildingBlocks_SvgFillPolicy>() == nullptr)
	{
		m_drawCommands.Execute(rVarObject);
		return;
	}

	if (!m_rSceneNode->GetField(EBuildingBlocksBooleanField::RenderShape))
	{
		return;
	}

	const float strokeExtent = m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeExtent);
	if (strokeExtent >= 0.0f && strokeExtent <= 1.0f)
	{
		m_drawCommands.ExecuteEach(rVarObject, Vec2_tpl<float>(0.0f, 0.0f), strokeExtent);
	}
	else
	{
		m_drawCommands.Execute(rVarObject);
	}
}

void CBuildingBlocks_BaseFlashRenderer::PopulateFlashObject(IFlashVariableObject& rParams)
{
	const Vec3 size = m_rSceneNode->GetSize();
	rParams.SetMember("name", SFlashVarValue(m_rSceneNode->m_rDef->m_name.c_str()));
	rParams.SetMember("layer", SFlashVarValue(static_cast<int>(m_rSceneNode->m_rDef->m_layer)));
	rParams.SetMember("alpha", SFlashVarValue(m_rSceneNode->GetAlpha() * 100.0f));
	rParams.SetMember("width", SFlashVarValue(size.x));
	rParams.SetMember("height", SFlashVarValue(size.y));
}

float CBuildingBlocks_BaseFlashRenderer::GetStrokeAlignmentOffset() const
{
	const int alignment = static_cast<int>(m_rSceneNode->GetStrokeAlignmentAsEnum());
	if (alignment == 1)
	{
		return -m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth) * 0.5f;
	}
	if (alignment == 2)
	{
		return m_rSceneNode->GetField(EBuildingBlocksNumberField::StrokeWidth) * 0.5f;
	}
	return 0.0f;
}

const char* CBuildingBlocks_BaseFlashRenderer::GetFlashClassName() const
{
	return "bhvr.widgets.BuildingBlocks.DisplayWidget";
}

void CBuildingBlocks_BaseFlashRenderer::AddDebugHelpers(IFlashVariableObject& rVarObject)
{
	const IBuildingBlocksCanvasEnvironment* const pEnv = m_rSceneNode->GetProxyEnvironment();
	if (pEnv == nullptr || !DebugGUI_ShouldDebugDrawEntity(pEnv->GetHostPtr()))
	{
		return;
	}

	const float helperLineWidth = g_pCIGUICVars->ui_buildingBlocks.helperLineWidth;
	if (helperLineWidth <= FLT_EPSILON)
	{
		return;
	}

	bool childAllowed = false;
	const char* const widgetFilterCVar = g_pCIGUICVars->ui_buildingBlocks.widgetFilter;
	if (widgetFilterCVar != nullptr && *widgetFilterCVar != '\0')
	{
		CryStackStringT<char, 512> widgetFilter(widgetFilterCVar);
		widgetFilter.MakeLower();

		if (!WidgetAllowedByCVarFilter(widgetFilter, m_rSceneNode->m_rDef->m_name))
		{
			for (const CBuildingBlocks_SceneNode* pChild = m_rSceneNode->m_childNode;
				!childAllowed && pChild != nullptr;
				pChild = pChild->m_siblingNode)
			{
				childAllowed = WidgetAllowedByCVarFilter(widgetFilter, pChild->m_rDef->m_name);
			}
			if (!childAllowed)
			{
				return;
			}
		}
	}

	const int enableHelpers = g_pCIGUICVars->ui_buildingBlocks.enableHelpers;
	if ((enableHelpers & 1) != 0)
	{
		const Vec3 size = m_rSceneNode->GetSize();
		rVarObject.SetLineStyle(
			helperLineWidth,
			0xFFED82EDu,
			false,
			IFlashVariableObject::ELineScaling::None,
			IFlashVariableObject::ELineJoins::Round,
			IFlashVariableObject::ELineCap::Round,
			3.0f);
		rVarObject.MoveTo(0.0f, 0.0f);
		rVarObject.LineTo(size.x, 0.0f);
		rVarObject.LineTo(size.x, size.y);
		rVarObject.LineTo(0.0f, size.y);
		rVarObject.LineTo(0.0f, 0.0f);
	}

	if (childAllowed)
	{
		return;
	}

	const float helperSize = g_pCIGUICVars->ui_buildingBlocks.helperSize;
	if (helperSize <= FLT_EPSILON)
	{
		return;
	}

	if ((enableHelpers & 2) != 0)
	{
		const Vec3 pivot = m_rSceneNode->GetPivot();
		const Vec3 size = m_rSceneNode->GetSize();
		const float px = size.x * pivot.x;
		const float py = size.y * pivot.y;
		rVarObject.SetLineStyle(
			helperLineWidth,
			0xFFFFFF00u,
			false,
			IFlashVariableObject::ELineScaling::None,
			IFlashVariableObject::ELineJoins::Round,
			IFlashVariableObject::ELineCap::Round,
			3.0f);
		rVarObject.MoveTo(px - helperSize, py);
		rVarObject.LineTo(px + helperSize, py);
		rVarObject.MoveTo(px, py - helperSize);
		rVarObject.LineTo(px, py + helperSize);
	}

	if ((enableHelpers & 4) != 0 && m_rSceneNode->m_parentNode != nullptr)
	{
		const CBuildingBlocks_SceneNode* const pParent = m_rSceneNode->m_parentNode;
		const Matrix34 selfMat(
			m_rSceneNode->m_cachedScale,
			m_rSceneNode->m_cachedRotation,
			m_rSceneNode->m_cachedTranslation);
		const Matrix34 parentMat(
			pParent->m_cachedScale,
			pParent->m_cachedRotation,
			pParent->m_cachedTranslation);
		if (selfMat.Determinant() < FLT_EPSILON)
		{
			return;
		}

		const Matrix34 mat = selfMat.GetInverted() * parentMat;
		const Vec3 parentSize = pParent->GetSize();
		const Vec3 anchor = m_rSceneNode->GetAnchor();
		const Vec3 anchorPx(
			parentSize.x * anchor.x,
			parentSize.y * anchor.y,
			parentSize.z * anchor.z);

		const Vec3 anchorPt = mat * anchorPx;
		const Vec3 anchorTopPt = mat * Vec3(anchorPx.x, 0.0f, anchorPx.z);
		const Vec3 anchorLeftPt = mat * Vec3(0.0f, anchorPx.y, anchorPx.z);

		Vec3 dirTop = anchorTopPt - anchorPt;
		if (dirTop.GetLengthSquared2D() > FLT_EPSILON)
		{
			dirTop.Normalize();
		}
		else
		{
			dirTop = Vec3(1.0f, 0.0f, 0.0f);
		}

		Vec3 dirLeft = anchorLeftPt - anchorPt;
		if (dirLeft.GetLengthSquared2D() > FLT_EPSILON)
		{
			dirLeft.Normalize();
		}
		else
		{
			dirLeft = Vec3(0.0f, 1.0f, 0.0f);
		}

		const Matrix34 rotMat = Matrix34::CreateRotationZ(gf_PI * 0.25f);
		const Vec3 arm1 = rotMat * (dirTop * helperSize);
		const Vec3 arm2 = rotMat * (dirLeft * helperSize);

		rVarObject.SetLineStyle(
			helperLineWidth,
			0xFF00FFFFu,
			false,
			IFlashVariableObject::ELineScaling::None,
			IFlashVariableObject::ELineJoins::Round,
			IFlashVariableObject::ELineCap::Round,
			3.0f);
		rVarObject.MoveTo(anchorPt.x - arm1.x, anchorPt.y - arm1.y);
		rVarObject.LineTo(anchorPt.x + arm1.x, anchorPt.y + arm1.y);
		rVarObject.MoveTo(anchorPt.x - arm2.x, anchorPt.y - arm2.y);
		rVarObject.LineTo(anchorPt.x + arm2.x, anchorPt.y + arm2.y);

		rVarObject.SetLineStyle(
			helperLineWidth,
			0xFFFF0000u,
			false,
			IFlashVariableObject::ELineScaling::None,
			IFlashVariableObject::ELineJoins::Round,
			IFlashVariableObject::ELineCap::Round,
			3.0f);
		rVarObject.MoveTo(anchorTopPt.x, anchorTopPt.y);
		rVarObject.LineTo(anchorPt.x, anchorPt.y);

		rVarObject.SetLineStyle(
			helperLineWidth,
			0xFF008000u,
			false,
			IFlashVariableObject::ELineScaling::None,
			IFlashVariableObject::ELineJoins::Round,
			IFlashVariableObject::ELineCap::Round,
			3.0f);
		rVarObject.MoveTo(anchorLeftPt.x, anchorLeftPt.y);
		rVarObject.LineTo(anchorPt.x, anchorPt.y);
	}

	if (m_pDebugDrawObject != nullptr)
	{
		if (const SBuildingBlocks_ShapeBase* const pBoundRestrictionShape = m_rSceneNode->m_rDef->m_interactions.m_boundRestrictionShape.get())
		{
			if (pBoundRestrictionShape->m_showBoundsDebug)
			{
				m_pDebugDrawObject->SetLineStyle(
					helperLineWidth,
					0xFF00FFFFu,
					false,
					IFlashVariableObject::ELineScaling::None,
					IFlashVariableObject::ELineJoins::Round,
					IFlashVariableObject::ELineCap::Round,
					3.0f);
				if (m_viewBoxScaler.m00 <= 0.0f || m_viewBoxScaler.m11 <= 0.0f)
				{
					return;
				}
				const Vec3 size = m_rSceneNode->GetSize();
				pBoundRestrictionShape->Draw(*m_pDebugDrawObject, size);
			}
		}
	}

	OnAddDebugHelpers(rVarObject);
}

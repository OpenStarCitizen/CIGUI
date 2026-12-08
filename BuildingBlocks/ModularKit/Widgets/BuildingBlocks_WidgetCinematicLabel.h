#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "Defs/BuildingBlocksWidgets_edef.inl"
#include <CryCore/CryString.h>
#include <CryCore/StringHash.h>
#include <CryDataCore/IDataCore.h>
#include <CryLocalization/ILocalizationManager.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;

struct SBuildingBlocks_WidgetCinematicLabelDef : public SBuildingBlocks_WidgetCanvasDef
{
	CLocIdentifier m_titleText;
	CLocIdentifier m_bodyText;
	float m_constantScale = 0.0f;
	float m_connectingLineLength = 0.0f;
	bool m_faceCamera = false;
	bool m_hasBacking = false;
	bool m_isShowing = false;
	int m_animationStage = 0;
	EBuildingBlocks_ColorStyle::Enum m_bodyBackgroundColorStyle = EBuildingBlocks_ColorStyle::Base;
	EBuildingBlocks_ColorStyle::Enum m_bodyTextColorStyle = EBuildingBlocks_ColorStyle::Base;
	EBuildingBlocks_ColorStyle::Enum m_titleBackgroundColorStyle = EBuildingBlocks_ColorStyle::Base;
	EBuildingBlocks_ColorStyle::Enum m_titleTextColorStyle = EBuildingBlocks_ColorStyle::Base;

	virtual ~SBuildingBlocks_WidgetCinematicLabelDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_WidgetCinematicLabel";
	}

	static const CStringHash TypeNameHash()
	{
		static unsigned int hashId = 0;
		if (hashId == 0)
		{
			const CStringHash tempHash(CryStringT<char>(TypeName()));
			hashId = tempHash.m_hash;
		}
		CStringHash result;
		result.m_hash = hashId;
		result.m_str = nullptr;
		result.m_strLen = 0;
		return result;
	}

	virtual const char* GetTypeName() const override
	{
		return TypeName();
	}

	virtual const char* GetInheritsFromName() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeName();
	}

	virtual const CStringHash GetTypeNameHash() const override
	{
		return TypeNameHash();
	}

	virtual const CStringHash GetInheritsFromNameHash() const override
	{
		return SBuildingBlocks_WidgetCanvasDef::TypeNameHash();
	}

	virtual CBuildingBlocks_SceneNode* CreateSceneNode(
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL) const override;

	virtual const char* DebugGUI_GetTypeName() const override
	{
		return "Widget - Cinematic Label";
	}

	static void Register(const char* typeName, IDataCore* pDC, bool bDoPostLoad);
};

class CBuildingBlocks_CinematicLabelWidgetSceneNode : public CBuildingBlocks_CanvasSceneNode
{
public:
	CBuildingBlocks_CinematicLabelWidgetSceneNode(
		const SBuildingBlocks_WidgetCinematicLabelDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_CinematicLabelWidgetSceneNode() override = default;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	const SBuildingBlocks_WidgetCinematicLabelDef* m_rComponentDef;
};

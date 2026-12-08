#pragma once

#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "Defs/BuildingBlocksWidgetCanvas_def.inl"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include <Bindings/BindingsURL.h>
#include <CryCore/DataCore/DataCoreString.h>
#include <CryCore/DataCore/DataCoreStructPtr.h>
#include <CryCore/Math/Cry_Geo.h>
#include <CryCore/StringHash.h>
#include <CryEntitySystem/IEntity.h>

class CBindingsURL;
class CBuildingBlocks_SceneNode;
struct IBuildingBlocksCanvasEnvironment;
struct IBuildingBlocksScrollBarListener;
struct SBuildingBlocks_WidgetBaseDef;

struct SBuildingBlocks_ComponentScrollBarDef : public SBuildingBlocks_WidgetCanvasDef
{
	EBuildingBlocks_AxisDirection::Enum m_direction = EBuildingBlocks_AxisDirection::Horizontal;
	DataCoreStructPtr<SBuildingBlocks_WidgetBaseDef> m_target;
	DCString m_scrollPositionURL;

	virtual ~SBuildingBlocks_ComponentScrollBarDef() override = default;

	static const char* TypeName()
	{
		return "BuildingBlocks_ComponentScrollBar";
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
		return "Component - Scroll Button";
	}
};

class CBuildingBlocks_ScrollBarComponentSceneNode
	: public CBuildingBlocks_CanvasSceneNode
	, public IBuildingBlocksScrollBarComponent
{
public:
	CBuildingBlocks_ScrollBarComponentSceneNode(
		const SBuildingBlocks_ComponentScrollBarDef& rDef,
		IBuildingBlocksCanvasEnvironment& rEnvironment,
		const CBindingsURL& rNamespaceURL);
	virtual ~CBuildingBlocks_ScrollBarComponentSceneNode() override = default;

	virtual void PostCreateBindingsOperations() override;
	virtual void OnPreDelete() override;
	virtual void OnSizeChange(const Vec3_tpl<float>& originalSize) override;
	virtual void OnPostInitialize() override;
	virtual void OnPrepareUpdatePreStyle() override;
	virtual void OnCursorMove(const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnButtonDown(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnDoubleClick(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnButtonUp(int buttonId, const Vec3_tpl<float>& cursorPos, IEntityPtr userPtr) override;
	virtual void OnMouseWheel(float scrollVal, IEntityPtr userPtr) override;
	virtual void OnRevived() override;
	virtual void OnPreCullChildrenNodes() override;
	virtual void OnUncullChildrenNodes() override;

	virtual void RegisterScrollBarListener(IBuildingBlocksScrollBarListener* pListener) override;
	virtual void UnregisterScrollBarListener(IBuildingBlocksScrollBarListener* pListener) override;
	virtual void UpdateWindowSize(float ratio) override;
	virtual void UpdateWindowPosition(float ratio) override;
	virtual void NotifyScrollChange(IEntityPtr userPtr, float newRatio) override;

protected:
	virtual void OnInitializeIntrinsicInputs() override;

private:
	void SetupNodes();
	void SendScrollPosition(IEntityPtr userPtr);
	float GetNormalizedPos() const;

	const SBuildingBlocks_ComponentScrollBarDef* m_rComponentDef;
	IBuildingBlocksScrollBarListener* m_pScrollBarListener;
	CBuildingBlocks_SceneNode* m_pMouseAreaProxy;
	CBuildingBlocks_SceneNode* m_pHandleNode;
	CBindingsURL m_scrollPositionURL;
	float m_handleOffset;
	float m_windowSize;
	float m_windowPos;
	bool m_performedRegistration;
	bool m_recalculateHandle;
};

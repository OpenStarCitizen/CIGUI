#pragma once

#include <CryCore/BaseTypes.h>
#include <CryCore/Memory/TempAllocator.h>
#include <array>
#include <memory>
#include <set>
#include <vector>

class CBuildingBlocks_CardSceneNode;
struct IBuildingBlocksFlashService;
struct IEntityComponentUIPrimitiveRenderNode;
struct IEntityComponentUIRenderToTexture;
struct IRenderToTextureObject;

struct IBuildingBlocksCardManager
{
	virtual ~IBuildingBlocksCardManager() = default;
	virtual float GetRTTAspect(uint8 textureGroup) const = 0;
	virtual IRenderToTextureObject* RegisterCard(CBuildingBlocks_CardSceneNode& rNode) = 0;
	virtual void UnregisterCard(CBuildingBlocks_CardSceneNode& rNode) = 0;
	virtual void RegisterForTextureGroupChange(CBuildingBlocks_CardSceneNode& rNode) = 0;
	virtual void ClearAllTextureGroups() = 0;
	virtual void MarkForRepacking(uint8 textureGroup) = 0;
	virtual void RepackCards() = 0;
	virtual void PerformTextureGroupChanges() = 0;
};

class CBuildingBlocks_CardManager : public IBuildingBlocksCardManager
{
public:
	static constexpr size_t s_kMaxTextureGroups = 11u;

	struct SBuildingBlocks_TextureGroup
	{
		struct SRectItem
		{
			CBuildingBlocks_CardSceneNode* m_pNode = nullptr;
			float m_width = 0.0f;
			float m_height = 0.0f;
			float m_y = 0.0f;
			float m_scalar = 1.0f;
			uint8 m_widthCols = 0;
			uint16 m_startCol = 0;
		};

		explicit SBuildingBlocks_TextureGroup(uint8 textureGroup)
			: m_textureGroup(textureGroup)
		{
		}

		static void PushColMaxes(
			std::vector<float, TempAllocator<float>>& container,
			size_t start,
			size_t count,
			float value);

		void Repack();
		void RequestRTTO(
			IEntityComponentUIRenderToTexture& rRTTService,
			IBuildingBlocksFlashService& rFlashService);

		const uint8 m_textureGroup = 0;
		std::set<CBuildingBlocks_CardSceneNode*> m_nodes;
		IRenderToTextureObject* m_pRTTObject = nullptr;
		bool m_repackCards = false;
	};

	CBuildingBlocks_CardManager(
		IEntityComponentUIPrimitiveRenderNode* rPrimitiveService,
		IEntityComponentUIRenderToTexture* rRTTService,
		IBuildingBlocksFlashService* rFlashService);
	virtual ~CBuildingBlocks_CardManager() override;

	virtual float GetRTTAspect(uint8 textureGroup) const override;
	virtual IRenderToTextureObject* RegisterCard(CBuildingBlocks_CardSceneNode& rNode) override;
	virtual void UnregisterCard(CBuildingBlocks_CardSceneNode& rNode) override;
	virtual void RegisterForTextureGroupChange(CBuildingBlocks_CardSceneNode& rNode) override;
	virtual void ClearAllTextureGroups() override;
	virtual void MarkForRepacking(uint8 textureGroup) override;
	virtual void RepackCards() override;
	virtual void PerformTextureGroupChanges() override;

private:
	std::array<std::unique_ptr<SBuildingBlocks_TextureGroup>, 11> m_textureGroups;
	std::set<CBuildingBlocks_CardSceneNode*> m_textureGroupChangedNodes;
	IEntityComponentUIPrimitiveRenderNode* m_rPimitiveService = nullptr;
	IEntityComponentUIRenderToTexture* m_rRTTService = nullptr;
	IBuildingBlocksFlashService* m_rFlashService = nullptr;
	bool m_requiresRepack = false;
};

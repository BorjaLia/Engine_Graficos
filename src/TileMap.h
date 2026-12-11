#pragma once

#include "Entity2D.h"
#include "Texture.h"
#include "Tile.h"

#include <unordered_map>

namespace tinyxml2
{
	class XMLElement;
}

namespace engine
{
	class TileDefinition;

	class ENGINE_API TileMap : public Entity2D
	{
	public:

		TileMap();
		~TileMap();

		Tile* GetTile(unsigned int id);
		Tile* GetTile(unsigned int layer, unsigned int row, unsigned int col);

		void SetDimensions(math::Vector2 size, unsigned int layers = 1);
		void SetTileDimensions(math::Vector2 size);

		math::Vector2 GetDimensions() const { return tileMapSize; }
		math::Vector2 GetTileDimensions() const { return tileSize; }

		unsigned int AddLayer();
		unsigned int GetLayerCount() const { return static_cast<unsigned int>(tileMapGrid.size()); }

		void SetTexture(Texture& texture);

		void SetPosition(math::Vector3 position) override;
		void SetScale(math::Vector3 scale) override;
		void SetTint(utils::Color tint) override;

		void Initialize() override;
		void Start() override;
		void Update() override;
		void Draw() override;

		bool ImportTileMap(const std::string& filePath);

		bool IsCompoundCollider() const override { return true; }
		void CheckSubCollisions(Entity2D* other) override;

	private:

		Tile* CreateTile(unsigned int id);
		std::vector<unsigned int> ParseCsvLayer(tinyxml2::XMLElement* layerNode);
		void BuildLayer(std::vector<unsigned int>& gids, int rows, int cols,
			std::unordered_map<unsigned int, TileDefinition>& definitions);

		void UpdateTilesLayout();
		void ClearTiles();

		std::vector<std::vector<std::vector<Tile*>>> tileMapGrid;

		math::Vector2 tileSize;
		math::Vector2 tileMapSize;

		Texture* textureAtlas;

		unsigned int nextTileId;
		bool isInitialized;
		bool isStarted;
	};
}

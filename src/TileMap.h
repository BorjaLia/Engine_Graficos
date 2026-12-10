#pragma once
#include "Entity2D.h"
#include "Texture.h"
#include "Tile.h"

namespace engine
{
	class ENGINE_API TileMap : public Entity2D
	{
	public:

		TileMap();
		~TileMap();

		Tile* GetTile(unsigned int id);

		void SetDimensions(math::Vector2 size);
		void SetTileDimensions(math::Vector2 size);

		void Initialize() override;
		void Start() override;
		void Update() override;
		void Draw() override;

		//bool importTileMap(std::string filePath, Renderer& rkRenderer);
		virtual void OnCollision(Entity2D* other);

	private:

		void InitializeTiles();
		void StartTiles();
		void UpdateTiles();
		void DrawTiles();

		std::vector<Tile> tiles;
		std::vector<std::vector<Tile*>> tileMapGrid;
		
		math::Vector2 tileSize;
		math::Vector2 tileMapSize;

		Texture* textureAtlas;

		float convertedPosX;
		float convertedPosY;
	};
}
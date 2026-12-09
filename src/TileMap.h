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

		void Initialize() override;

		const Tile& tile(unsigned int uiId);
		void setTile(const Tile& rkTile);
		void setMapTileId(int layer, unsigned int uiCol, unsigned int uiRow, unsigned int uiId);

		void setDimensions(float width, float heigth);
		void setTileDimensions(float tileWidth, float tileHeigth);

		void setTexture(Texture& rkTexture);

		void Draw() override;

		//bool importTileMap(std::string filePath, Renderer& rkRenderer);
		void checkCollision(Entity2D& object);

	private:
		std::vector<Tile> tiles;
		std::vector<Tile**> _tileMapGrid;

		unsigned int _width;
		unsigned int _height;

		float _tileWidth;
		float _tileHeight;

		Texture* _texture;

		float _imageWidth;
		float _imageHeight;

		float convertedPosX;
		float convertedPosY;

		std::string _imagePath;
	};
}
#include "TileMap.h"
#include "CollisionManager.h"
#include <cmath>
#include <iostream>
//#include "tinyxml2.h"

engine::TileMap::TileMap()
	: tileSize(1.0f, 1.0f),
	tileMapSize(0.0f, 0.0f),
	textureAtlas(nullptr),
	nextTileId(0),
	isInitialized(false),
	isStarted(false)
{
	SetCollisionType(CollisionType::None);
	SetTag("TileMap");
}

engine::TileMap::~TileMap()
{
	ClearTiles();
}

void engine::TileMap::Initialize()
{
	isInitialized = true;

	//int currentId = 0;

	//for (int i = 0; i < tileMapSize.y; i++)
	//{
	//	std::vector<engine::Tile*> tiles;

	//	for (int j = 0; j < tileMapSize.x; j++)
	//	{
	//		Tile* tile = new Tile();

	//		tile->SetId(currentId++);

	//		tile->SetPosition(math::Vector2(tileSize.x * j, tileSize.x * i));
	//		tile->SetScale(tileSize);
	//		tile->SetBounds(tile->GetScale() * 2.0f);

	//		tiles.push_back(tile);
	//	}

	//	tileMapGrid.push_back(tiles);
	//}

	InitializeTiles();
	engine::Entity2D::Initialize();
}

void engine::TileMap::Start()
{
	isStarted = true;
	StartTiles();
	engine::Entity2D::Start();
}

void engine::TileMap::Update()
{
	UpdateTiles();
	engine::Entity2D::Update();
}

engine::Tile* engine::TileMap::GetTile(unsigned int id)
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile && tile->GetId() == id) return tile;
			}
		}
	}

	return nullptr;
}

engine::Tile* engine::TileMap::GetTile(unsigned int layer, unsigned int row, unsigned int col)
{
	if (layer >= tileMapGrid.size()) return nullptr;
	if (row >= tileMapGrid[layer].size()) return nullptr;
	if (col >= tileMapGrid[layer][row].size()) return nullptr;

	return tileMapGrid[layer][row][col];
}

unsigned int engine::TileMap::AddLayer()
{
	int cols = static_cast<int>(tileMapSize.x);
	int rows = static_cast<int>(tileMapSize.y);

	std::vector<std::vector<Tile*>> layerGrid;

	if (rows > 0 && cols > 0)
	{
		layerGrid.reserve(rows);

		for (int row = 0; row < rows; row++)
		{
			std::vector<Tile*> rowTiles;
			rowTiles.reserve(cols);

			for (int col = 0; col < cols; col++)
			{
				Tile* tile = new Tile();
				tile->SetId(nextTileId++);
				tile->SetTint(this->tint);

				if (textureAtlas) tile->SetTexture(*textureAtlas);

				if (isInitialized) tile->Initialize();

				if (isStarted) tile->Start();

				rowTiles.push_back(tile);
			}

			layerGrid.push_back(std::move(rowTiles));
		}
	}

	tileMapGrid.push_back(std::move(layerGrid));
	UpdateTilesLayout();

	return static_cast<unsigned int>(tileMapGrid.size() - 1);
}

void engine::TileMap::SetDimensions(math::Vector2 size, unsigned int layers)
{
	ClearTiles();

	this->tileMapSize = size;

	int cols = static_cast<int>(size.x);
	int rows = static_cast<int>(size.y);

	if (rows > 0 && cols > 0)
	{
		for (unsigned int l = 0; l < layers; l++)
		{
			std::vector<std::vector<Tile*>> layerGrid;
			layerGrid.reserve(rows);

			for (int row = 0; row < rows; row++)
			{
				std::vector<Tile*> rowTiles;
				rowTiles.reserve(cols);

				for (int col = 0; col < cols; col++)
				{
					Tile* tile = new Tile();
					tile->SetId(nextTileId++);
					tile->SetTint(this->tint);

					if (textureAtlas) tile->SetTexture(*textureAtlas);

					if (isInitialized) tile->Initialize();

					if (isStarted) tile->Start();

					rowTiles.push_back(tile);
				}

				layerGrid.push_back(std::move(rowTiles));
			}

			tileMapGrid.push_back(std::move(layerGrid));
		}
	}
	UpdateTilesLayout();
}

void engine::TileMap::SetTileDimensions(math::Vector2 size)
{
	tileSize = size;
	UpdateTilesLayout();
}

void engine::TileMap::SetTexture(Texture& texture)
{
	textureAtlas = &texture;

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile)
				{
					tile->SetTexture(texture);
				}
			}
		}
	}
}

void engine::TileMap::SetPosition(math::Vector3 position)
{
	Entity2D::SetPosition(position);
	UpdateTilesLayout();
}

void engine::TileMap::SetScale(math::Vector3 scale)
{
	Entity2D::SetScale(scale);
	UpdateTilesLayout();
}

void engine::TileMap::SetTint(utils::Color tint)
{
	Entity2D::SetTint(tint);

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile) tile->SetTint(this->tint);

			}
		}
	}
}

void engine::TileMap::Draw()
{
	DrawTiles();
}

void engine::TileMap::InitializeTiles()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				if (tileMapGrid[layer][i][j]) tileMapGrid[layer][i][j]->Initialize();
			}
		}
	}
}

void engine::TileMap::StartTiles()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				if (tileMapGrid[layer][i][j]) tileMapGrid[layer][i][j]->Start();
			}
		}
	}
}

void engine::TileMap::UpdateTiles()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				if (tileMapGrid[layer][i][j]) tileMapGrid[layer][i][j]->Update();
			}
		}
	}
}

void engine::TileMap::DrawTiles()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				if (tileMapGrid[layer][i][j]) tileMapGrid[layer][i][j]->Draw();
			}
		}
	}
}

void engine::TileMap::UpdateTilesLayout()
{
	math::Vector2 effectiveTileSize(std::abs(tileSize.x * scale.x), std::abs(tileSize.y * scale.y));

	float mapCols = tileMapSize.x > 0.0f ? tileMapSize.x : 0.0f;
	float mapRows = tileMapSize.y > 0.0f ? tileMapSize.y : 0.0f;

	float mapWidth = mapCols * effectiveTileSize.x;
	float mapHeight = mapRows * effectiveTileSize.y;

	SetBounds(Bounds(math::Vector3(mapWidth, mapHeight, 1.0f)));

	if (mapCols <= 0.0f || mapRows <= 0.0f) return;

	float startX = position.x - (mapWidth * 0.5f) + (effectiveTileSize.x * 0.5f);
	float startY = position.y + (mapHeight * 0.5f) - (effectiveTileSize.y * 0.5f);

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (!tile) continue;

				tile->SetPosition(math::Vector3(
					startX + j * effectiveTileSize.x,
					startY - i * effectiveTileSize.y,
					position.z));
				tile->SetScale(math::Vector3(effectiveTileSize.x, effectiveTileSize.y, 1.0f));
				tile->SetBounds(Bounds(math::Vector3(effectiveTileSize.x, effectiveTileSize.y, 1.0f)));

				if (textureAtlas)
				{
					tile->SetTexture(*textureAtlas);
				}
			}
		}
	}
}

void engine::TileMap::ClearTiles()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				delete tileMapGrid[layer][i][j];
			}
		}
	}

	tileMapGrid.clear();
	nextTileId = 0;
}


//bool TileMap::importTileMap(std::string filePath, Renderer& rkRenderer) {
//	tinyxml2::XMLDocument doc; //guarda el documento
//	tinyxml2::XMLError errorHandler; //guarda el resultado de las funciones
//
//	errorHandler = doc.LoadFile(filePath.c_str()); //carga el archivo XML
//	if (errorHandler == tinyxml2::XML_ERROR_FILE_NOT_FOUND || errorHandler == tinyxml2::XML_ERROR_FILE_COULD_NOT_BE_OPENED) return false;
//
//	// Loading Map element and save Map width, heigth in tiles and width, heigth of Tiles in pixels
//	tinyxml2::XMLElement* mapNode = doc.FirstChildElement("map");
//	if (mapNode == nullptr)
//		return false;
//	SetDimensions(mapNode->FloatAttribute("width"), mapNode->FloatAttribute("height"));				// Get width and heigth for
//	SetTileDimensions(mapNode->FloatAttribute("tilewidth"), mapNode->FloatAttribute("tileheight")); // the map and the tiles
//
//	// Loading Tilset element
//	tinyxml2::XMLElement* pTileset = mapNode->FirstChildElement("tileset");
//	if (pTileset == NULL)
//		return false;
//
//	int tileCount = pTileset->IntAttribute("tilecount"); // Number of Tiles in the Tileset
//	int columns = pTileset->IntAttribute("columns");  // Columns of Tiles in the Tileset
//	int rows = tileCount / columns;
//
//	_imagePath = "Assets/";																//
//	_imagePath += pTileset->FirstChildElement("image")->Attribute("source");			// Loading Textures
//	setTexture(rkRenderer.loadTexture(_imagePath.c_str(), D3DCOLOR_XRGB(255, 255, 255))); //
//
//	// Save the Tiles in the TileMap
//	_imageWidth = pTileset->FirstChildElement("image")->IntAttribute("width");
//	_imageHeight = pTileset->FirstChildElement("image")->IntAttribute("height");
//	float tileX = 0.0f, tileY = 0.0f;
//	int _id = 1;
//	for (int i = 0; i < rows; i++) {
//		for (int j = 0; j < columns; j++) {
//			Tile newTile;
//
//			newTile.setId(_id);
//			newTile.setTexture(_texture);
//			newTile.setScale(_tileWidth, _tileHeight);
//
//			newTile.setTextureCoordinates(tileX / _imageWidth, tileY / _imageHeight,
//				(tileX + _tileWidth) / _imageWidth, tileY / _imageHeight,
//				tileX / _imageWidth, (tileY + _tileHeight) / _imageHeight,
//				(tileX + _tileWidth) / _imageWidth, (tileY + _tileHeight) / _imageHeight);
//
//			tileX += _tileWidth;
//			setTile(newTile);
//			_id++;
//		}
//		tileX = 0;
//		tileY += _tileHeight;
//	}
//
//	tinyxml2::XMLElement* pTile = pTileset->FirstChildElement("tile");
//
//	while (pTile) {
//		unsigned int id = pTile->IntAttribute("id");
//		tinyxml2::XMLElement* pProperty = pTile->FirstChildElement("properties")->FirstChildElement("property");
//		std::string propertyName = pProperty->Attribute("value");
//		if (propertyName == "false")
//			tiles[id].walkability(false);
//		else
//			tiles[id].walkability(true);
//
//		pTile = pTile->NextSiblingElement("tile");
//	}
//
//	// Loading Layer element
//	tinyxml2::XMLElement* pLayer = mapNode->FirstChildElement("layer");
//	if (pLayer == NULL)
//		return false;
//
//	int layerCount = 0;
//	while (pLayer) {
//		// Loading Data element
//		tinyxml2::XMLElement* pData = pLayer->FirstChildElement("data");
//		if (pData == NULL)
//			return false;
//
//		if (layerCount > 0) {
//			Tile** tileMap;
//			tileMap = new Tile * [_height];
//			for (int i = 0; i < _height; i++) {
//				tileMap[i] = new Tile[_width];
//			}
//			_tileMapGrid.push_back(tileMap);
//		}
//
//		while (pData) {
//			std::vector<int> tileGids;
//			for (tinyxml2::XMLElement* pTile = pData->FirstChildElement("tile");
//				pTile != NULL;
//				pTile = pTile->NextSiblingElement("tile"))
//			{
//				unsigned int gid = std::atoi(pTile->Attribute("gid")); // tile's id is saved
//				tileGids.push_back(gid);
//			}
//
//			int gid = 0;
//			for (int y = 0; y < _height; y++) {
//				for (int x = 0; x < _width; x++) {
//					if (tileGids[gid] != 0)
//						SetMapTileId(layerCount, y, x, tileGids[gid]);
//					gid++;
//				}
//			}
//
//			pData = pData->NextSiblingElement("data");
//		}
//		layerCount++;
//		pLayer = pLayer->NextSiblingElement("layer");
//	}
//
//	return true;
//}

void engine::TileMap::CheckSubCollisions(Entity2D* other)
{
	if (!other || other->GetCollisionType() == CollisionType::None || tileMapGrid.empty()) return;

	int cols = static_cast<int>(tileMapSize.x);
	int rows = static_cast<int>(tileMapSize.y);

	math::Vector2 effectiveTileSize(std::abs(tileSize.x * scale.x), std::abs(tileSize.y * scale.y));

	if (cols <= 0 || rows <= 0 || effectiveTileSize.x <= 0.0f || effectiveTileSize.y <= 0.0f) return;

	float mapWidth = cols * effectiveTileSize.x;
	float mapHeight = rows * effectiveTileSize.y;
	float mapLeft = position.x - (mapWidth * 0.5f);
	float mapTop = position.y + (mapHeight * 0.5f);

	math::Vector3 otherPos = other->GetPosition();
	Bounds otherBounds = other->GetBounds();

	float otherMinX = otherPos.x + otherBounds.min.x;
	float otherMaxX = otherPos.x + otherBounds.max.x;
	float otherMinY = otherPos.y + otherBounds.min.y;
	float otherMaxY = otherPos.y + otherBounds.max.y;

	int leftCol = static_cast<int>(std::floor((otherMinX - mapLeft) / effectiveTileSize.x)) - 1;
	int rightCol = static_cast<int>(std::floor((otherMaxX - mapLeft) / effectiveTileSize.x)) + 1;
	int topRow = static_cast<int>(std::floor((mapTop - otherMaxY) / effectiveTileSize.y)) - 1;
	int bottomRow = static_cast<int>(std::floor((mapTop - otherMinY) / effectiveTileSize.y)) + 1;

	if (rightCol < 0 || leftCol >= cols || bottomRow < 0 || topRow >= rows) return;

	if (leftCol < 0) leftCol = 0;
	if (rightCol >= cols) rightCol = cols - 1;
	if (topRow < 0) topRow = 0;
	if (bottomRow >= rows) bottomRow = rows - 1;

	for (size_t layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int row = topRow; row <= bottomRow; row++)
		{
			if (row >= static_cast<int>(tileMapGrid[layer].size())) continue;

			for (int col = leftCol; col <= rightCol; col++)
			{
				if (col >= static_cast<int>(tileMapGrid[layer][row].size())) continue;

				Tile* tile = tileMapGrid[layer][row][col];

				if (!tile || tile->GetCollisionType() == CollisionType::None) continue;

				math::Vector3 tilePos = tile->GetPosition();
				Bounds tileBounds = tile->GetBounds();

				bool overlapsX = (tilePos.x + tileBounds.max.x >= otherMinX) && (tilePos.x + tileBounds.min.x <= otherMaxX);
				bool overlapsY = (tilePos.y + tileBounds.max.y >= otherMinY) && (tilePos.y + tileBounds.min.y <= otherMaxY);

				if (overlapsX && overlapsY)
				{
					CollisionManager::Get()->DispatchCollision(*tile, *other);
				}
			}
		}
	}
}
#include "TileMap.h"
#include <iostream>
//#include "tinyxml2.h"

engine::TileMap::TileMap()
{

}

engine::TileMap::~TileMap()
{

}

void engine::TileMap::Initialize()
{
	InitializeTiles();
	engine::Entity2D::Initialize();
}

void engine::TileMap::Start()
{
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
	for (int i = 0; i < tiles.size(); i++)
	{
		if (id == tiles[i].GetId())
		{
			return &tiles[i];
		}
	}

	return nullptr;
}

void engine::TileMap::SetDimensions(math::Vector2 size)
{
	this->tileMapSize = size;

	int currentId = 0;

	for (int i = 0; i < size.y; i++)
	{
		std::vector<engine::Tile*> tiles;

		for (int j = 0; j < size.x; j++)
		{
			Tile* tile = new Tile();

			tile->SetId(currentId++);

			tile->SetPosition(math::Vector2(i,j));
			tile->SetScale(tileSize);
			tile->SetBounds(tile->GetScale() * 2.0f);

			tiles.push_back(tile);
		}

		tileMapGrid.push_back(tiles);
	}
}

void engine::TileMap::SetTileDimensions(math::Vector2 size)
{
	tileSize = size;
}

void engine::TileMap::Draw()
{
	//renderer.setCurrentTexture(_texture);


	DrawTiles();

	//float mapWidth = -(tileMapSize.x * tileSize.x) / 2;
	//float mapHeight = (tileMapSize.y * tileSize.y) / 2;

	//for (int i = 0; i < tileMapGrid.size(); i++)
	//{
	//	for (int y = 0; y < tileMapSize.y; y++)
	//	{
	//		for (int x = 0; x < tileMapSize.y; x++)
	//		{
	//			if (tileMapGrid[i][y][x].GetId() != NULL)
	//			{
	//				tileMapGrid[i][y][x].SetPosition(math::Vector3(mapWidth + (tileSize.x * x), mapHeight - (tileSize.y * y), 0));
	//				tileMapGrid[i][y][x].Draw();
	//			}
	//		}
	//	}
	//}

}

void engine::TileMap::InitializeTiles()
{
	for (int i = 0; i < tileMapGrid.size(); i++)
	{
		for (int j = 0; j < tileMapGrid[i].size(); j++)
		{
			tileMapGrid[i][j]->Initialize();
		}
	}
}

void engine::TileMap::StartTiles()
{
	for (int i = 0; i < tileMapGrid.size(); i++)
	{
		for (int j = 0; j < tileMapGrid[i].size(); j++)
		{
			tileMapGrid[i][j]->Start();
		}
	}
}

void engine::TileMap::UpdateTiles()
{
	for (int i = 0; i < tileMapGrid.size(); i++)
	{
		for (int j = 0; j < tileMapGrid[i].size(); j++)
		{
			tileMapGrid[i][j]->Update();
		}
	}
}

void engine::TileMap::DrawTiles()
{
	for (int i = 0; i < tileMapGrid.size(); i++)
	{
		for (int j = 0; j < tileMapGrid[i].size(); j++)
		{
			tileMapGrid[i][j]->Draw();
		}
	}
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

void engine::TileMap::OnCollision(Entity2D* other)
{
	convertedPosX = other->GetPosition().x + (tileMapSize.x / 2) * tileSize.x;
	convertedPosY = other->GetPosition().y - (tileMapSize.y / 2) * tileSize.y;

	int left_tile = convertedPosX / tileSize.x;
	int right_tile = (convertedPosX + other->GetScale().x) / tileSize.x;

	int top_tile = (convertedPosY / tileSize.y) /** -1*/;
	int bottom_tile = ((convertedPosY - other->GetScale().y) / tileSize.y) /** -1*/;

	if (left_tile < 0)
		left_tile = 0;

	if (right_tile >= tileMapSize.x)
		right_tile = tileMapSize.x - 1;

	if (top_tile < 0)
		top_tile = 0;

	if (bottom_tile >= tileMapSize.y)
		bottom_tile = tileMapSize.y - 1;

	for (int i = left_tile; i <= right_tile; i++)
	{

		for (int j = top_tile; j <= bottom_tile; j++)
		{

			for (int k = 0; k < tileMapGrid.size(); k++)
			{
				//cout << "caminable " << "[" << k << "]" << "[" << j << "]" << "[" << i << "] : "<< _tileMapGrid[k][j][i].isWalkable() << endl; // true == 1  ; false == 0
				//cout << true << endl;
				if (!tileMapGrid[k][j][i].HasCollision())
				{

					std::cout << tileMapGrid[k][j][i].GetId() << " Has collided!" << std::endl;

					//if (_tileMapGrid[k][j][i].checkCollision(object) == CollisionHorizontalRight ||
					//	_tileMapGrid[k][j][i].checkCollision(object) == CollisionHorizontalLeft)
					//	object.returnToPreviusPosH();

					//if (_tileMapGrid[k][j][i].checkCollision(object) == CollisionVerticalUp)
					//	object.returnToPreviusPos(object.posX(), object.previusPosY() + 0.2);

					//else if (_tileMapGrid[k][j][i].checkCollision(object) == CollisionVerticalDown)
					//	object.returnToPreviusPos(object.posX(), object.previusPosY() - 0.2);
				}
			}
		}
	}
}
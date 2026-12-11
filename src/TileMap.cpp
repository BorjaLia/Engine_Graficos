#include "TileMap.h"

#include "CollisionManager.h"
#include "File.h"
#include "TileDefinition.h"
#include "tinyxml2/tinyxml2.h"

#include <cmath>
#include <filesystem>
#include <iostream>
#include <sstream>

engine::TileMap::TileMap()
{
	tileSize = math::Vector2(1.0f, 1.0f);
	tileMapSize = math::Vector2(0.0f, 0.0f);
	textureAtlas = nullptr;
	nextTileId = 0;
	isInitialized = false;
	isStarted = false;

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

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile != nullptr) tile->Initialize();
			}
		}
	}

	Entity2D::Initialize();
}

void engine::TileMap::Start()
{
	isStarted = true;

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile != nullptr) tile->Start();
			}
		}
	}

	Entity2D::Start();
}

void engine::TileMap::Update()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile != nullptr) tile->Update();
			}
		}
	}

	Entity2D::Update();
}

void engine::TileMap::Draw()
{
	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile != nullptr) tile->Draw();
			}
		}
	}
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
				if (tile != nullptr && tile->GetId() == id) return tile;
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

engine::Tile* engine::TileMap::CreateTile(unsigned int id)
{
	Tile* tile = new Tile();
	tile->SetId(id);
	tile->SetTint(this->tint);

	if (textureAtlas != nullptr) tile->SetTexture(*textureAtlas);
	if (isInitialized) tile->Initialize();
	if (isStarted) tile->Start();

	return tile;
}

unsigned int engine::TileMap::AddLayer()
{
	int cols = static_cast<int>(tileMapSize.x);
	int rows = static_cast<int>(tileMapSize.y);

	std::vector<std::vector<Tile*>> layerGrid;

	for (int row = 0; row < rows; row++)
	{
		std::vector<Tile*> rowTiles;

		for (int col = 0; col < cols; col++)
		{
			rowTiles.push_back(CreateTile(nextTileId++));
		}

		layerGrid.push_back(rowTiles);
	}

	tileMapGrid.push_back(layerGrid);
	UpdateTilesLayout();

	return static_cast<unsigned int>(tileMapGrid.size() - 1);
}

void engine::TileMap::SetDimensions(math::Vector2 size, unsigned int layers)
{
	ClearTiles();
	this->tileMapSize = size;

	if (size.x > 0.0f && size.y > 0.0f)
	{
		for (unsigned int l = 0; l < layers; l++)
		{
			AddLayer();
		}
	}
	else
	{
		UpdateTilesLayout();
	}
}

void engine::TileMap::SetTileDimensions(math::Vector2 size)
{
	this->tileSize = size;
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
				if (tile != nullptr) tile->SetTexture(texture);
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
				if (tile != nullptr) tile->SetTint(this->tint);
			}
		}
	}
}

void engine::TileMap::UpdateTilesLayout()
{
	math::Vector2 effectiveTileSize(std::abs(tileSize.x * scale.x), std::abs(tileSize.y * scale.y));

	float cols = tileMapSize.x > 0.0f ? tileMapSize.x : 0.0f;
	float rows = tileMapSize.y > 0.0f ? tileMapSize.y : 0.0f;

	float mapWidth = cols * effectiveTileSize.x;
	float mapHeight = rows * effectiveTileSize.y;

	SetBounds(Bounds(math::Vector3(mapWidth, mapHeight, 1.0f)));

	if (cols <= 0.0f || rows <= 0.0f) return;

	float startX = position.x - (mapWidth * 0.5f) + (effectiveTileSize.x * 0.5f);
	float startY = position.y + (mapHeight * 0.5f) - (effectiveTileSize.y * 0.5f);
	math::Vector3 tileDimensions(effectiveTileSize.x, effectiveTileSize.y, 1.0f);

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int i = 0; i < tileMapGrid[layer].size(); i++)
		{
			for (int j = 0; j < tileMapGrid[layer][i].size(); j++)
			{
				Tile* tile = tileMapGrid[layer][i][j];
				if (tile == nullptr) continue;

				tile->SetPosition(math::Vector3(
					startX + j * effectiveTileSize.x,
					startY - i * effectiveTileSize.y,
					static_cast<float>(layer) * 0.1f));
				tile->SetScale(tileDimensions);
				tile->SetBounds(Bounds(tileDimensions));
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

std::vector<unsigned int> engine::TileMap::ParseCsvLayer(tinyxml2::XMLElement* layerNode)
{
	std::vector<unsigned int> gids;

	tinyxml2::XMLElement* dataNode = layerNode->FirstChildElement("data");
	if (dataNode == nullptr || dataNode->GetText() == nullptr) return gids;

	std::stringstream ss(dataNode->GetText());
	std::string token;

	while (std::getline(ss, token, ','))
	{
		std::stringstream tokenStream(token);
		unsigned int gid = 0;
		if (tokenStream >> gid)
		{
			gids.push_back(gid);
		}
	}

	return gids;
}

void engine::TileMap::BuildLayer(std::vector<unsigned int>& gids, int rows, int cols,
	std::unordered_map<unsigned int, TileDefinition>& definitions)
{
	std::vector<std::vector<Tile*>> layerGrid;

	int index = 0;
	for (int row = 0; row < rows; row++)
	{
		std::vector<Tile*> rowTiles;

		for (int col = 0; col < cols; col++)
		{
			unsigned int gid = (index < gids.size()) ? gids[index++] : 0;

			if (gid == 0 || definitions.find(gid) == definitions.end() || definitions[gid].texture == nullptr)
			{
				rowTiles.push_back(nullptr);
				continue;
			}

			TileDefinition& def = definitions[gid];

			Tile* tile = CreateTile(gid);
			tile->SetTexture(*def.texture);
			tile->SetTextureCoordinates(def.uvCoords[0], def.uvCoords[1], def.uvCoords[2], def.uvCoords[3]);
			tile->SetCollisionType(def.collisionType);
			tile->SetTag(def.tag);

			rowTiles.push_back(tile);
		}

		layerGrid.push_back(rowTiles);
	}

	tileMapGrid.push_back(layerGrid);
}

bool engine::TileMap::ImportTileMap(const std::string& filePath)
{
	std::string mapPath = File::GetAbsolutePath(filePath);
	std::string mapDir = std::filesystem::path(mapPath).parent_path().string();

	tinyxml2::XMLDocument doc;
	if (doc.LoadFile(mapPath.c_str()) != tinyxml2::XML_SUCCESS)
	{
		std::cout << "Failed to load TMX file: " << mapPath << std::endl;
		return false;
	}

	tinyxml2::XMLElement* mapNode = doc.FirstChildElement("map");
	if (mapNode == nullptr) return false;

	int cols = mapNode->IntAttribute("width", 0);
	int rows = mapNode->IntAttribute("height", 0);
	if (cols <= 0 || rows <= 0) return false;

	std::unordered_map<unsigned int, TileDefinition> definitions;

	tinyxml2::XMLElement* tilesetNode = mapNode->FirstChildElement("tileset");
	while (tilesetNode != nullptr)
	{
		unsigned int firstGid = tilesetNode->UnsignedAttribute("firstgid", 1);
		const char* source = tilesetNode->Attribute("source");

		bool loaded = false;
		if (source != nullptr)
		{
			std::string tsxPath = (std::filesystem::path(mapDir) / source).lexically_normal().string();
			loaded = TileDefinition::LoadTileset(tsxPath, firstGid, definitions);
		}
		else
		{
			loaded = TileDefinition::ParseTileset(tilesetNode, firstGid, mapDir, definitions);
		}

		if (!loaded) return false;

		tilesetNode = tilesetNode->NextSiblingElement("tileset");
	}

	ClearTiles();
	textureAtlas = nullptr;
	tileMapSize = math::Vector2(static_cast<float>(cols), static_cast<float>(rows));

	tinyxml2::XMLElement* layerNode = mapNode->FirstChildElement("layer");
	while (layerNode != nullptr)
	{
		if (layerNode->IntAttribute("visible", 1) != 0)
		{
			std::vector<unsigned int> gids = ParseCsvLayer(layerNode);
			if (!gids.empty())
			{
				BuildLayer(gids, rows, cols, definitions);
			}
		}

		layerNode = layerNode->NextSiblingElement("layer");
	}

	UpdateTilesLayout();
	return true;
}

void engine::TileMap::CheckSubCollisions(Entity2D* other)
{
	if (other == nullptr || other->GetCollisionType() == CollisionType::None || tileMapGrid.empty()) return;

	int cols = static_cast<int>(tileMapSize.x);
	int rows = static_cast<int>(tileMapSize.y);
	math::Vector2 effectiveTileSize(std::abs(tileSize.x * scale.x), std::abs(tileSize.y * scale.y));

	if (cols <= 0 || rows <= 0 || effectiveTileSize.x <= 0.0f || effectiveTileSize.y <= 0.0f) return;

	float mapLeft = position.x - (cols * effectiveTileSize.x * 0.5f);
	float mapTop = position.y + (rows * effectiveTileSize.y * 0.5f);

	math::Vector3 otherPos = other->GetPosition();
	Bounds otherBounds = other->GetBounds();

	float otherMinX = otherPos.x + otherBounds.min.x;
	float otherMaxX = otherPos.x + otherBounds.max.x;
	float otherMinY = otherPos.y + otherBounds.min.y;
	float otherMaxY = otherPos.y + otherBounds.max.y;

	int leftCol = static_cast<int>(std::floor((otherMinX - mapLeft) / effectiveTileSize.x));
	int rightCol = static_cast<int>(std::floor((otherMaxX - mapLeft) / effectiveTileSize.x));
	int topRow = static_cast<int>(std::floor((mapTop - otherMaxY) / effectiveTileSize.y));
	int bottomRow = static_cast<int>(std::floor((mapTop - otherMinY) / effectiveTileSize.y));

	if (rightCol < 0 || leftCol >= cols || bottomRow < 0 || topRow >= rows) return;

	if (leftCol < 0) leftCol = 0;
	if (rightCol >= cols) rightCol = cols - 1;
	if (topRow < 0) topRow = 0;
	if (bottomRow >= rows) bottomRow = rows - 1;

	for (int layer = 0; layer < tileMapGrid.size(); layer++)
	{
		for (int row = topRow; row <= bottomRow; row++)
		{
			for (int col = leftCol; col <= rightCol; col++)
			{
				Tile* tile = tileMapGrid[layer][row][col];
				if (tile == nullptr || !tile->HasCollision()) continue;

				if (CollisionManager::Get()->IsCollidingEntity(*tile, *other))
				{
					CollisionManager::Get()->DispatchCollision(*tile, *other);
				}
			}
		}
	}
}

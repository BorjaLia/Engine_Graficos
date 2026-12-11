#include "TileDefinition.h"

#include "ResourceManager.h"
#include "tinyxml2/tinyxml2.h"

#include <filesystem>
#include <iostream>

engine::TileDefinition::TileDefinition()
{
	texture = nullptr;
	uvCoords[0] = math::UVCoords(0.0f, 0.0f);
	uvCoords[1] = math::UVCoords(0.0f, 1.0f);
	uvCoords[2] = math::UVCoords(1.0f, 1.0f);
	uvCoords[3] = math::UVCoords(1.0f, 0.0f);
	collisionType = CollisionType::None;
	tag = "Tile";
}

engine::TileDefinition::~TileDefinition()
{
}

void engine::TileDefinition::LoadProperties(tinyxml2::XMLElement* tileNode)
{
	tinyxml2::XMLElement* propsNode = tileNode->FirstChildElement("properties");
	if (propsNode == nullptr) return;

	tinyxml2::XMLElement* prop = propsNode->FirstChildElement("property");
	while (prop != nullptr)
	{
		const char* nameAttr = prop->Attribute("name");
		const char* valueAttr = prop->Attribute("value");

		if (nameAttr != nullptr && valueAttr != nullptr)
		{
			std::string name = nameAttr;
			std::string value = valueAttr;

			if (name == "collisionType")
			{
				if (value == "Solid") collisionType = CollisionType::Solid;
				else if (value == "Trigger") collisionType = CollisionType::Trigger;
				else collisionType = CollisionType::None;
			}
			else if (name == "collision")
			{
				if (prop->BoolAttribute("value")) collisionType = CollisionType::Solid;
				else collisionType = CollisionType::None;
			}
			else if (name == "tag")
			{
				tag = value;
			}
		}

		prop = prop->NextSiblingElement("property");
	}
}

bool engine::TileDefinition::LoadTileset(const std::string& tsxPath, unsigned int firstGid,
	std::unordered_map<unsigned int, TileDefinition>& definitions)
{
	tinyxml2::XMLDocument doc;
	if (doc.LoadFile(tsxPath.c_str()) != tinyxml2::XML_SUCCESS)
	{
		std::cout << "Failed to load TSX file: " << tsxPath << std::endl;
		return false;
	}

	tinyxml2::XMLElement* tilesetNode = doc.FirstChildElement("tileset");
	if (tilesetNode == nullptr) return false;

	std::string baseDir = std::filesystem::path(tsxPath).parent_path().string();

	return ParseTileset(tilesetNode, firstGid, baseDir, definitions);
}

bool engine::TileDefinition::ParseTileset(tinyxml2::XMLElement* tilesetNode, unsigned int firstGid,
	const std::string& baseDir, std::unordered_map<unsigned int, TileDefinition>& definitions)
{
	tinyxml2::XMLElement* imageNode = tilesetNode->FirstChildElement("image");
	if (imageNode == nullptr || imageNode->Attribute("source") == nullptr) return false;

	std::string imagePath = (std::filesystem::path(baseDir) / imageNode->Attribute("source")).lexically_normal().string();
	Texture& tex = ResourceManager::Get()->GetTexture(imagePath);

	int tileWidth = tilesetNode->IntAttribute("tilewidth", 0);
	int tileHeight = tilesetNode->IntAttribute("tileheight", 0);
	int columns = tilesetNode->IntAttribute("columns", 0);
	int tileCount = tilesetNode->IntAttribute("tilecount", 0);

	int imgWidth = imageNode->IntAttribute("width", static_cast<int>(tex.GetSize().x));
	int imgHeight = imageNode->IntAttribute("height", static_cast<int>(tex.GetSize().y));

	if (tileWidth <= 0 || tileHeight <= 0 || imgWidth <= 0 || imgHeight <= 0) return false;

	if (columns <= 0) columns = imgWidth / tileWidth;
	if (columns <= 0) return false;

	if (tileCount <= 0) tileCount = (imgHeight / tileHeight) * columns;

	for (int i = 0; i < tileCount; i++)
	{
		TileDefinition def;
		def.texture = &tex;
		CalculateUVs(i, columns, tileWidth, tileHeight, imgWidth, imgHeight, def.uvCoords);

		definitions[firstGid + i] = def;
	}

	tinyxml2::XMLElement* tileNode = tilesetNode->FirstChildElement("tile");
	while (tileNode != nullptr)
	{
		unsigned int gid = firstGid + tileNode->UnsignedAttribute("id");

		if (definitions.find(gid) != definitions.end())
		{
			definitions[gid].LoadProperties(tileNode);
		}

		tileNode = tileNode->NextSiblingElement("tile");
	}

	return true;
}

void engine::TileDefinition::CalculateUVs(int tileIndex, int columns, int tileWidth, int tileHeight,
	int imgWidth, int imgHeight, math::UVCoords outUVs[4])
{
	int col = tileIndex % columns;
	int row = tileIndex / columns;

	math::Vector2 texMin = { 0.0f, 0.0f };
	math::Vector2 texMax = { static_cast<float>(imgWidth), static_cast<float>(imgHeight) };
	math::Vector2 uvMin = { 0.0f, 1.0f };
	math::Vector2 uvMax = { 1.0f, 0.0f };

	math::Vector2 tilePos = { static_cast<float>(col * tileWidth), static_cast<float>(row * tileHeight) };
	math::Vector2 tileEnd = { tilePos.x + static_cast<float>(tileWidth), tilePos.y + static_cast<float>(tileHeight) };

	math::Vector2 topLeft = math::Vector2::Remap(tilePos, texMin, texMax, uvMin, uvMax);
	math::Vector2 bottomRight = math::Vector2::Remap(tileEnd, texMin, texMax, uvMin, uvMax);

	outUVs[0] = math::UVCoords(topLeft.x, bottomRight.y);
	outUVs[1] = math::UVCoords(topLeft.x, topLeft.y);
	outUVs[2] = math::UVCoords(bottomRight.x, topLeft.y);
	outUVs[3] = math::UVCoords(bottomRight.x, bottomRight.y);
}

#pragma once

#include "Entity2D.h"
#include "Texture.h"
#include "UVCoords.h"

#include <string>
#include <unordered_map>

namespace tinyxml2
{
	class XMLElement;
}

namespace engine
{
	class TileDefinition
	{
	public:

		TileDefinition();
		~TileDefinition();

		Texture* texture = nullptr;
		math::UVCoords uvCoords[4];
		CollisionType collisionType = CollisionType::None;
		std::string tag = "Tile";

		void LoadProperties(tinyxml2::XMLElement* tileNode);

		static bool LoadTileset(const std::string& tsxPath, unsigned int firstGid,
			std::unordered_map<unsigned int, TileDefinition>& definitions);

		static bool ParseTileset(tinyxml2::XMLElement* tilesetNode, unsigned int firstGid,
			const std::string& baseDir, std::unordered_map<unsigned int, TileDefinition>& definitions);

	private:

		static void CalculateUVs(int tileIndex, int columns, int tileWidth, int tileHeight,
			int imgWidth, int imgHeight, math::UVCoords outUVs[4]);
	};
}

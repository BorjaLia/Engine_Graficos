#include "GameplayScene.h"

#include "ResourceManager.h"

#include "Player.h"
#include "Tank.h"
#include "Enemy.h"

#include "Triangle.h"
#include "Square.h"

#include "RegularPolygon.h"
#include "Polygon.h"

#include "TileMap.h"

void GameplayScene::Setup()
{

	{
		engine::TileMap* tilemap = CreateEntity<engine::TileMap>();

		tilemap->SetPosition(math::Vector3(0.0f, 0.0f, 0.0f));
		tilemap->SetScale(math::Vector3(1.0f, 1.0f, 1.0f));
		tilemap->SetTileDimensions(math::Vector2(6.0f, 6.0f));

		tilemap->ImportTileMap("res/assets/tilemaps/BattleCityMap.tmx");

		engine::ResourceManager::Get()->GetTexture("res/assets/BattleCityMapSprites.png")
			.SetFilter(engine::Texture::FilterType::Nearest);
	}

	{
		Player* player = CreateEntity<Player>();

		player->SetTankColor(Tank::TankColor::Yellow);

		player->SetPosition(math::Vector3(-10.0f, 0.0f, 0.0f));
		player->SetScale(math::Vector3(5.0f, 5.0f, 1.0f));
		player->SetBounds(engine::Bounds(player->GetScale()));

		std::vector<Bullet*> playerBullets;

		for (int i = 0; i < 5; i++)
		{
			Bullet* bullet = CreateEntity<Bullet>();
			bullet->SetTag("PlayerBullet");
			playerBullets.push_back(bullet);
		}

		player->LoadBullets(playerBullets);
	}

	{
		Enemy* enemy = CreateEntity<Enemy>();
		enemy->SetTag("Enemy");

		enemy->SetPosition(math::Vector3(12.0f, 21.0f, 0.0f));
		enemy->SetScale(math::Vector3(5.0f, 5.0f, 1.0f));
		enemy->SetBounds(engine::Bounds(enemy->GetScale()));

		engine::Texture& enemyTex = engine::ResourceManager::Get()->GetTexture("res/assets/images.png");

		enemy->SetTexture(enemyTex);
	}
}
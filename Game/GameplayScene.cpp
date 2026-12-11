#include "GameplayScene.h"

#include "ResourceManager.h"

#include "Player.h"
#include "Enemy.h"
#include "GameManager.h"

#include "Triangle.h"
#include "Square.h"

#include "RegularPolygon.h"
#include "Polygon.h"

#include "TileMap.h"

void GameplayScene::Setup()
{
	GameManager* manager = CreateEntity<GameManager>();

	{
		Player* player = CreateEntity<Player>();
		player->SetTag("Player");

		player->SetPosition(math::Vector3(-10.0f, 0.0f, 0.0f));
		player->SetScale(math::Vector3(10.0f, 10.0f, 1.0f));
		player->SetBounds(engine::Bounds(player->GetScale()));

		engine::Texture& playerTex = engine::ResourceManager::Get()->GetTexture("res/assets/spritesheet.png");
		player->SetTexture(playerTex);

		engine::Animation idleAnim = engine::Animation(0.5f);

		idleAnim.AddFrames(math::Rect(math::Vector2(0.0f, 0.0f), math::Vector2(2 * 200.0f, 246.0f)), math::Vector2(1200.0f, 1233.0f), 2);

		player->AddAnimation(idleAnim);

		engine::Animation runAnim = engine::Animation(1.5f);

		runAnim.AddFrames(
			math::Rect(math::Vector2(0.0f, 0.0f), math::Vector2(1200.0f, 1233.0f)),
			math::Vector2(1200.0f, 1233.0f),
			math::Vector2(6.0f, 5.0f)
		);

		player->AddAnimation(runAnim);
	}

	{
		Enemy* enemy = CreateEntity<Enemy>();
		enemy->SetTag("Enemy");

		enemy->SetPosition(math::Vector3(10.0f, 0.0f, 0.0f));
		enemy->SetScale(math::Vector3(10.0f, 10.0f, 1.0f));
		enemy->SetBounds(engine::Bounds(enemy->GetScale()));

		engine::Texture& enemyTex = engine::ResourceManager::Get()->GetTexture("res/assets/images.png");

		enemy->SetTexture(enemyTex);
	}

	
	//{
	//	engine::Triangle* shape = CreateEntity<engine::Triangle>();

	//	shape->SetPosition(math::Vector3(-20.0f, 10.0f, 0.0f));
	//	shape->SetScale(math::Vector3(10.0f, 10.0f, 1.0f));
	//	shape->SetBounds(engine::Bounds(shape->GetScale()));

	//	shape->SetTint(utils::Color(0.0f, 0.0f, 1.0f, 0.5f));
	//}

	//{
	//	engine::RegularPolygon* regularPolygon = CreateEntity<engine::RegularPolygon>(5);

	//	regularPolygon->SetPosition(math::Vector3(30.0f, 20.0f, 0.0f));
	//	regularPolygon->SetScale(math::Vector3(15.0f, 15.0f, 1.0f));
	//	regularPolygon->SetBounds(engine::Bounds(regularPolygon->GetScale() * 2.0f));

	//	regularPolygon->SetTint(utils::Color(0.75f, 0.0f, 0.75f, 0.5f));
	//}

	//{
	//	engine::Polygon* polygon = CreateEntity<engine::Polygon>();

	//	polygon->SetPosition(math::Vector3(-10.0f, -25.0f, 0.0f));
	//	polygon->SetScale(math::Vector3(15.0f, 15.0f, 1.0f));
	//	polygon->SetBounds(engine::Bounds(polygon->GetScale()));

	//	polygon->SetTint(utils::Color(0.0f, 0.75f, 0.75f, 0.5f));

	//	polygon->AddPoint(math::Vector2(-1.5f, 1.0f));
	//	polygon->AddPoint(math::Vector2(1.5f, 1.0f));
	//	polygon->AddPoint(math::Vector2(1.5f, -1.0f));
	//	polygon->AddPoint(math::Vector2(-2.5f, -3.0f));
	//}

	{
		engine::TileMap* tilemap = CreateEntity<engine::TileMap>();

		tilemap->SetPosition(math::Vector3(0.0f, 0.0f, 0.0f));
		tilemap->SetScale(math::Vector3(1.0f, 1.0f, 1.0f));

		tilemap->SetTexture(engine::ResourceManager::Get()->GetTexture("res/assets/tilemapPack.png"));

		tilemap->SetTint(utils::Color(0.0f, 0.75f, 0.75f, 0.5f));

		tilemap->SetTileDimensions(math::Vector2(5.0f, 5.0f));
		tilemap->SetDimensions(math::Vector2(10.0f,10.0f));

		for (int i = 0; i < 10; i++)
		{
			tilemap->GetTile(0, 1, i)->SetCollision(true);
		}
	}
}
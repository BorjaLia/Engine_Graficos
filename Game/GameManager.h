#pragma once

#include "Entity.h"
#include "Player.h"

class GameManager : public engine::Entity
{
public:
	GameManager();
	~GameManager();

	void Initialize() override;
	void Start() override;
	void Update() override;
	void Draw() override;

	static void SetPlayerCount(int playerCount) { playerAmount = playerCount; };
	static int GetPlayerCount() { return playerAmount; };

private:

	Player* playerOne = nullptr;
	Player* playerTwo = nullptr;

	static int playerAmount;
};
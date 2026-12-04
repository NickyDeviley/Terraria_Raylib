#ifndef PLAYER_H
#define PLAYER_H

// Include cabecalhos
#include "Principal/Managers/InputManager.h"
#include "Principal/Managers/PhysicsManager.h"
#include "Principal/Hitbox.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>

// INFO (Nicky): Struct que representa o player no jogo
typedef struct GamePlayer
{
	uint8_t sizeX;
	uint8_t sizeY;
	uint16_t screenPosX;
	uint16_t screenPosY;
	float worldPosX;
	float worldPosY;
	float worldLastPosX;
	float worldLastPosY;
	int8_t isColliding;
	int8_t speed;
	Color playerColor;				// Temporary
	PlayerHitbox hitb;
} Player;

// Player
extern Player* player;

// Methods from Player
void createPlayer(void);
void deletePlayer(void);

void upPlayer(PlayerInput *);
void movePlayerX(float x);
void movePlayerY(float y);

void drawPlayer(void);

// INLINE METHODS
inline void updateCollision()
{
	player->hitb = { player->worldPosX, player->worldPosY,
				     player->worldPosX + player->sizeX,
				     player->worldPosY + player->sizeY };
}

#endif

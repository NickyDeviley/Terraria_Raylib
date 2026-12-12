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
	int8_t isColliding;
	float speed;
	Color playerColor;				// Temporary
	PlayerHitbox hitb;
} Player;

// Player
extern Player* player;

// Methods from Player
void createPlayer(int16_t, int16_t, int32_t, int32_t);
void deletePlayer(void);
void upPlayer(PlayerInput *, float);
void movePlayerX(float, float);
void movePlayerY(float, float);
void updatePlayerScreenPosition(int32_t, int32_t);

void drawPlayer(void);

// INLINE METHODS
inline void updateCollision()
{
	player->hitb = { player->worldPosX, player->worldPosY,
				     player->worldPosX + player->sizeX,
				     player->worldPosY + player->sizeY };
}

#endif

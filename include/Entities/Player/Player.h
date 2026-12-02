#ifndef PLAYER_H
#define PLAYER_H

// Include cabecalhos
#include "Entities/Direction.h"
#include "Principal/Hitbox.h"
#include "raylib.h"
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
	bool isColliding;
	int8_t speed;
	Color playerColor;				// Temporary
	PlayerHitbox hitb;
	Direction direction {RIGHT};

} Player;

// Player
extern Player* player;

// Methods from Player
void createPlayer(void);
void deletePlayer(void);
void drawPlayer(void);
void movePlayer(void);

// INLINE METHODS
inline void updateCollision()
{
	player->hitb = { player->worldPosX, player->worldPosY,
				     player->worldPosX + player->sizeX,
				     player->worldPosY + player->sizeY };
}

#endif

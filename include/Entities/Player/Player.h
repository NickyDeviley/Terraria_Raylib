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
	int8_t onGround;
	float Xspeed;
	float Yspeed;
	Color playerColor;				// Temporary
	//Image playerSet;
	//int16_t frameX
	//int16_t frameY
	PlayerHitbox hitb;
} Player;

// Player
extern Player* player;

// Methods from Player
void createPlayer(int16_t, int16_t,						// Allocate Player in memory
				  int32_t, int32_t);
void deletePlayer(void);								// Deallocate player from memory
void upPlayer(PlayerInput *, float);					// Update player logic
void movePlayerX(float, float);							// Move player in horizontal
void movePlayerY(float, float);							// Move Player in vertical
bool tryStepUp(TileHitbox *);							// Verify if player can step up the block
void updatePlayerScreenPosition(int32_t, int32_t);		// update the screen position of player

void drawPlayer(void);

// INLINE METHODS
inline void updateCollision()
{
	player->hitb = { player->worldPosX, player->worldPosY,
				     player->worldPosX + player->sizeX,
				     player->worldPosY + player->sizeY };
}

#endif

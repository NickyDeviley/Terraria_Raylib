#include "Entities/Player/Player.h"
#include "Config.h"
#include "Principal/Managers/InputManager.h"
#include "Principal/Managers/PhysicsManager.h"
#include "Principal/Hitbox.h"
#include "raylib.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Player pointer
Player *player{};

// INFO (Nicky): Allocate the memory and save the player pointer
void createPlayer(int16_t worldWidth, int16_t worldHeight,
				  int32_t screenWidth, int32_t screenHeight)
{
	// Allocate Player in memory
	player = (Player*) std::malloc(sizeof(Player));

	// Add the values
	player->sizeX = NM_PLAYER_SIZE_X * NM_SIZE_SCALE;
	player->sizeY = NM_PLAYER_SIZE_Y * NM_SIZE_SCALE;
	player->screenPosX = (screenWidth / 2) - (player->sizeX / 2);
	player->screenPosY = (screenHeight / 2) - (player->sizeY / 2);
	player->worldPosX = 0.0f;//(worldWidth * tileSize) / 2;
	player->worldPosY = 0.0f;
	player->isColliding = 1;
	player->onGround = 0;
	player->Xspeed = 1000.0;
	player->Yspeed = 1000.0;
	player->playerColor = BLACK;
	player->hitb = { player->worldPosX, player->worldPosY,
					 player->worldPosX + player->sizeX,
					 player->worldPosY + player->sizeY };
}

// INFO (Nicky): Deallocate the player
void deletePlayer()
{
	free(player);
	player = nullptr;

	// DEBUG
	// std::cout << "Player Deletado!" << std::endl;
}

// INFO (Nicky): Draw the Player on the screen
void drawPlayer()
{
	DrawRectangle(player->screenPosX,
				  player->screenPosY,
				  player->sizeX,
				  player->sizeY,
				  player->playerColor);
}

// INFO (Nicky): Handle the player inputs
void upPlayer(PlayerInput *input, float deltaTime)
{
	movePlayerX(input->movement.x, deltaTime);
	movePlayerY(input->movement.y, deltaTime);

	if (input->turnOffCollision.flags & BUTTON_PRESSED)
	{
		player->isColliding *= -1;
	}
}

void movePlayerX(float moveDirection, float deltaTime)
{
	// Move Player
	player->worldPosX += moveDirection * player->Xspeed * deltaTime;
	float dx {moveDirection * player->Xspeed * deltaTime};

	// Update the hitbox position
	updateCollision();

	// Verify if player already collide
	if (player->isColliding > 0)
	{
		// Check Collision
		for (int tileHitboxIndex = 0;
			 tileHitboxIndex < worldTilesHitbox.size();
			 ++tileHitboxIndex)
		{
			if (checkCollision(&(player->hitb), &worldTilesHitbox[tileHitboxIndex]))
			{
				if (dx > 0)		 // Moving Right
				{
					// Veificar se o jogador pode subir
					if (tryStepUp(&worldTilesHitbox[tileHitboxIndex]))
					{
						// Teleporto o jogador para cima do tile
						player->worldPosY = (worldTilesHitbox[tileHitboxIndex].Y - player->sizeY);
					}
					else 
					{
						// Teleporto o jogador para trás
						player->worldPosX = (worldTilesHitbox[tileHitboxIndex].X - player->sizeX);
					}
				}
				else if (dx < 0) // Moving Left
				{
					// Verificar se o jogador pode subir
					if (tryStepUp(&worldTilesHitbox[tileHitboxIndex]))
					{
						// Teleporto o jogador para cima do tile
						player->worldPosY = (worldTilesHitbox[tileHitboxIndex].Y - player->sizeY);
					}
					else
					{
						// Teleporto o jogador para trás
						player->worldPosX = worldTilesHitbox[tileHitboxIndex].supD;
					}
				}
				updateCollision();
			}
		}
	}
}

void movePlayerY(float moveDirection, float deltaTime)
{
	// Move Player
	/*
	if (input->jump.flags & BUTTON_PRESSED)
	{
		const float GRAVITY = 5000.0f;
		const float maxFall = 4000.0f;
		const float jumpStrength = -4500.0f;

		player->onGround = 0;
		if (player->onGround != 0)
		{
			player->Yspeed = jumpStrength;
		}

		player->Yspeed += GRAVITY * deltaTime;
		if (player->Yspeed > maxFall)
		{
			player->Yspeed = maxFall;
		}
	}

	player->worldPosY += player->Yspeed * deltaTime;
	*/
	player->worldPosY += moveDirection * player->Yspeed * deltaTime;
	float dy = moveDirection * player->Yspeed * deltaTime;

	updateCollision();

	if (player->isColliding > 0)
	{
		// Check Collision
		for (Hitbox& tileHb : worldTilesHitbox)
		{
			if (checkCollision(&(player->hitb), &tileHb))
			{
				if (dy > 0)			// Moving Down
				{
					player->worldPosY = (tileHb.Y - player->sizeY);
					player->onGround = 1;
				}
				else if (dy < 0)	// Moving Up
				{
					player->worldPosY = tileHb.infE;
				}
				updateCollision();
			}
		}
	}
}

bool tryStepUp(TileHitbox *tileHb)
{
	// Get the height what player need to up
	float upHeight {(player->worldPosY + player->sizeY) - tileHb->Y};

	if (upHeight > tileSize)
	{
		return(false);
	}
	return(true);
}

void updatePlayerScreenPosition(int32_t screenWidth, int32_t screenHeight)
{
	player->screenPosX = (screenWidth / 2) - (player->sizeX / 2);
	player->screenPosY = (screenHeight / 2) - (player->sizeY / 2);
}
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
void createPlayer()
{
	// Allocate Player in memory
	player = (Player*) malloc(sizeof(Player));

	// Add the values
	player->sizeX = NM_PLAYER_SIZE_X * NM_SIZE_SCALE;
	player->sizeY = NM_PLAYER_SIZE_Y * NM_SIZE_SCALE;
	player->screenPosX = (NM_WINDOW_WIDTH / 2) - (player->sizeX / 2);
	player->screenPosY = (NM_WINDOW_HEIGHT / 2) - (player->sizeY / 2);
	player->worldPosX = 0;
	player->worldPosY = 0;
	player->worldLastPosX = player->worldPosX;
	player->worldLastPosY = player->worldPosY;
	player->isColliding = 1;
	player->speed = 10;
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
void upPlayer(PlayerInput *input)
{
	movePlayerX(input->movement.x);
	movePlayerY(input->movement.y);

	if (input->turnOffCollision.flags & BUTTON_PRESSED)
	{
		player->isColliding *= -1;
	}
}

void movePlayerX(float x)
{
	// Move Player
	player->worldPosX += x * player->speed;
	float dx = x * player->speed;

	updateCollision();

	if (player->isColliding > 0)
	{
		// Check Collision
		int32_t wantedPositionX{ 0 };
		for (Hitbox& tileHb : worldTilesHitbox)
		{
			if (checkCollision(&(player->hitb), &tileHb))
			{
				if (dx > 0)		// Moving Right	
				{
					player->worldPosX = (tileHb.X - player->sizeX);
				}
				else if (dx < 0) // Moving Left
				{
					player->worldPosX = tileHb.supD;
				}
				updateCollision();
			}
		}
	}
}

void movePlayerY(float y)
{
	// Move Player
	player->worldPosY += y * player->speed;
	float dy = y * player->speed;

	updateCollision();
	
	if (player->isColliding > 0)
	{
		// Check Collision
		for (Hitbox& tileHb : worldTilesHitbox)
		{
			if (checkCollision(&(player->hitb), &tileHb))
			{
				if (dy > 0)		// Moving Down
				{
					player->worldPosY = (tileHb.Y - player->sizeY);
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
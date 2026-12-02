#include "Entities/Player/Player.h"
#include "Config.h"
#include "Entities/Direction.h"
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
	player = (Player*) malloc(sizeof(Player));
	player->sizeX = NM_PLAYER_SIZE_X * NM_SIZE_SCALE;
	player->sizeY = NM_PLAYER_SIZE_Y * NM_SIZE_SCALE;
	player->screenPosX = (NM_WINDOW_WIDTH / 2) - (player->sizeX / 2);
	player->screenPosY = (NM_WINDOW_HEIGHT / 2) - (player->sizeY / 2);
	player->worldPosX = 0;
	player->worldPosY = 0;
	player->worldLastPosX = player->worldPosX;
	player->worldLastPosY = player->worldPosY;
	player->isColliding = false;
	player->speed = 10;
	player->playerColor = BLACK;
	player->direction = RIGHT;
	player->hitb = { player->worldPosX, player->worldPosY,
					 player->worldPosX + player->sizeX,
					 player->worldPosY + player->sizeY };
}

// INFO (Nicky): Deallocate the player
void deletePlayer()
{
	free(player);
	player = nullptr;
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

void movePlayer()
{
	// TODO (Nicky): Atualizar metodo para utilizar
	// um map e os códigos da tecla com ponteiros
	// de métodos
	if (IsKeyDown(KEY_RIGHT))
	{
		player->direction = Direction::RIGHT;
		player->worldPosX += player->speed;
	}
	if (IsKeyDown(KEY_LEFT))
	{
		player->direction = Direction::LEFT;
		player->worldPosX -= player->speed;
	}
	if (IsKeyDown(KEY_UP))
	{
		player->direction = Direction::UP;
		player->worldPosY -= player->speed;
	}
	if (IsKeyDown(KEY_DOWN))
	{
		player->direction = Direction::DOWN;
		player->worldPosY += player->speed;
	}

	updateCollision();
}
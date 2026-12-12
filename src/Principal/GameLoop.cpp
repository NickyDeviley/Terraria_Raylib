#include "Principal/GameLoop.h"
#include "Config.h"

// Player
#include "Entities/Player/Player.h"

// Managers
#include "Principal/Managers/PhysicsManager.h"
#include "Principal/Managers/InputManager.h"
#include "Principal/Managers/EntityManager.h"
#include "Principal/Managers/WorldManager.h"
#include "Principal/Managers/TileManager.h"

// EXTRA
#include "Principal/Hitbox.h"

// Libraries
#include "raylib.h"
#include <iostream>
#include <stdint.h>

// Protótipos das funções
internalMethod void createWindow(void);
internalMethod void draw(int16_t, int16_t);
internalMethod void update(int16_t, int16_t);
internalMethod void drawDebug(int16_t);
internalMethod void initGame(int16_t, int16_t, int32_t, int32_t, int64_t);
internalMethod void exitGame(void);

// Variables
float deltaFPS { 1.0 / NM_FPS };
float deltaUPS { 1.0 / NM_UPS };
int64_t seed { 123456789 };

// INFO (Nicky): Método principal que controla o loop do jogo,
// taxa de quadros e taxa de atualização
void gameLoop(void)
{
	createWindow();

	// std::chrono::steady_clock::time_point
	timePoint actualTime{ std::chrono::high_resolution_clock::now() };
	timePoint lastFrame{ std::chrono::high_resolution_clock::now() };
	timePoint lastUpdate{ std::chrono::high_resolution_clock::now() };
	duration timePassedF{};
	duration timePassedU{};

	timePoint lastCheck{ std::chrono::high_resolution_clock::now() };
	uint8_t FPSCounter{ 0 };
	uint8_t UPSCounter{ 0 };

	// Iniciate the Game
	initGame(SMALL_WIDTH, SMALL_HEIGHT,	// TEMPORARY 
			 GetScreenWidth(), 
			 GetScreenHeight(), 
			 seed);
	
	// INFO (Nicky): GameLoop
	while (!WindowShouldClose())
	{
		actualTime = std::chrono::high_resolution_clock::now();
		timePassedF = actualTime - lastFrame;
		timePassedU = actualTime - lastUpdate;

		// INFO (Nicky): If to update the Game Logic
		if (timePassedU >= DELTA_UPS)
		{
			update(SMALL_WIDTH, SMALL_HEIGHT);	// TEMPORARY

			lastUpdate = actualTime;
			++UPSCounter;
		}

		updatePlayerScreenPosition(GetScreenWidth(), GetScreenHeight());

		// INFO (Nicky): If to update the frame
		if (timePassedF >= DELTA_FPS)
		{
			draw(SMALL_WIDTH, SMALL_HEIGHT);	// TEMPORARY

			lastFrame = actualTime;
			++FPSCounter;
		}

		/* DEBUG
		if ((std::chrono::steady_clock::now() - lastCheck) >= (nanoSec)NM_ONE_NANOSECOND)
		{
			lastCheck = std::chrono::steady_clock::now();
			std::cout << "FPS: " << static_cast<int>(FPSCounter) << std::endl;
			std::cout << "UPS: " << static_cast<int>(UPSCounter) << std::endl;
			FPSCounter = 0;
			UPSCounter = 0;
		}
		*/
	}

	exitGame();
	CloseWindow();
}

internalMethod
void createWindow()
{
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(NM_WINDOW_WIDTH, NM_WINDOW_HEIGHT, "Terraria Clone");
}

// NOTE (Nicky): Method to draw all the graphics
// and assets from the game
internalMethod
void draw(int16_t worldWidth, int16_t worldHeight)
{
	BeginDrawing();
	ClearBackground(RAYWHITE);

	// Draw the world
	drawWorld(worldWidth,
			  worldHeight,
			  GetScreenWidth(),
			  GetScreenHeight());

	// Draw the entities

	// Draw the Player
	drawPlayer();
	
	// DEBUG
	drawDebug(worldWidth);

	EndDrawing();
}

internalMethod
void update(int16_t worldWidth, int16_t worldHeight)
{
// PLAYER LOGIC/PHYSICS

	// Get the Player Input
	readPlayerInput(&playerI);

	// Update Player based on input
	upPlayer(&playerI, deltaFPS);

	// Get the center point of player hitbox
	int32_t playerCenterX{ (int32_t)player->worldPosX + (player->sizeX / 2) };
	int32_t playerCenterY{ (int32_t)player->worldPosY + (player->sizeY / 2) };

	// Identify the index X and Y of the tile
	int32_t playerIndexPositionX{ playerCenterX / tileSize };
	int32_t playerIndexPositionY{ playerCenterY / tileSize };

	// Identify the tiles Next to the Player
	// and calculate the HitBox
	calcHitboxNextToThePlayer(playerIndexPositionX,
							  playerIndexPositionY,
							  worldWidth,			
							  worldHeight);
// PLAYER LOGIC/PHYSICS
}

internalMethod 
void drawDebug(int16_t worldWidth)
{
	// Player Position
	DrawText(TextFormat("PosX: %.2f \nPosY: %.2f",
						player->worldPosX / tileSize, 
						player->worldPosY / tileSize),
						50, 50, 10, DARKGRAY);

	int playerPosition{(int)(player->worldPosX / tileSize)};
	int Yposition {0};
	int Xposition {0};
	int outOfWindow {0};
	int lastOfWindow {0};
	for(int i = 0; i < worldWidth; ++i)
	{
		Yposition = worldSurfaceHeight[i];
		for (int j = lastOfWindow; j < outOfWindow; ++j)
		{
			Yposition += 50;
		}
		if (Xposition >= GetScreenWidth())
		{
			Xposition = 0;
			++outOfWindow;
		}

		if (playerPosition == i)
		{
			DrawRectangle(Xposition, Yposition, 10, 10, RED);
		}
		else
		{
			DrawRectangle(Xposition, Yposition, 1, 1, PINK);
		}
		++Xposition;
	}
}

internalMethod
void initGame(int16_t worldWidth, 
			  int16_t worldHeight, 
			  int32_t screenWidth,
			  int32_t screenHeight,
			  int64_t seed)
{
	tileInput();
	createPlayer(worldWidth, worldHeight, screenWidth, screenHeight);
	generateWorld(sizeOfTheWorld, seed);
	getTileSheet();
}

internalMethod
void exitGame(void)
{
	// Deallocate the entities
	deletePlayer();

	// Deallocate the world and tiles
	closeWorld();
	deleteTiles();

}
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
#include <thread>

// Protótipos das funções
internalMethod void createWindow(int32_t, int32_t);
internalMethod void draw(GameConfig *,int16_t, int16_t);
internalMethod void update(GameConfig *,int16_t, int16_t);
internalMethod void drawDebug(int16_t);
internalMethod void initGame(GameConfig **, int32_t, int32_t, int64_t);
internalMethod void exitGame(void);

// Variables
//float deltaFPS { 1.0 / NM_FPS };
//float deltaUPS { 1.0 / NM_UPS };
GameConfig* configuration {};
int64_t seed { 123456789 };

// INFO (Nicky): Método principal que controla o loop do jogo,
// taxa de quadros e taxa de atualização
void gameLoop(void)
{
	// TEMPORARY
	sizeOfTheWorld = wSize::LARGE;
	// TEMPORARY

	int worldWidth {0};
	int worldHeight {0};
	switch (sizeOfTheWorld)
	{
	case SMALL: {
		worldWidth = SMALL_WIDTH;
		worldHeight = SMALL_HEIGHT;
	} break;
	case MEDIUM: {
		worldWidth = MEDIUM_WIDTH;
		worldHeight = MEDIUM_HEIGHT;
	} break;
	case LARGE: {
		worldWidth = LARGER_WIDTH;
		worldHeight = LARGER_HEIGHT;
	} break;
	};

	// Create the window
	createWindow(NM_WINDOW_WIDTH,
				 NM_WINDOW_HEIGHT);

	// Iniciate the Game
	initGame(&configuration,
			 worldWidth,
			 worldHeight,
			 seed);

	// INFO (Nicky): GameLoop
	while (!WindowShouldClose())
	{
		configuration->actualTime = std::chrono::high_resolution_clock::now();
		configuration->timePassedF = configuration->actualTime - configuration->lastFrame;
		configuration->timePassedU = configuration->actualTime - configuration->lastUpdate;

		// NOTE (Nicky): Move the if to a method with a loop

		// INFO (Nicky): Update the Game Logic
		if (configuration->timePassedU >= DELTA_UPS)
		{
			update(configuration, worldWidth, worldHeight);	// TEMPORARY

			configuration->lastUpdate = configuration->actualTime;
		}

		updatePlayerScreenPosition(GetScreenWidth(), GetScreenHeight());

		// Update window size if the player resizable
		configuration->screenWidth = GetScreenWidth();
		configuration->screenHeight = GetScreenHeight();

		// NOTE (Nicky): Move the if to a method with a loop

		// INFO (Nicky): Update the frame
		if (configuration->timePassedF >= DELTA_FPS)
		{
			draw(configuration, worldWidth, worldHeight);	// TEMPORARY

			configuration->lastFrame = configuration->actualTime;
		}
	}

	exitGame();
	CloseWindow();
}

internalMethod
void createWindow(int32_t screenWidth, int32_t screenHeight)
{
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(screenWidth, screenHeight, "Terraria Clone");
}

// INFO (Nicky): Method to draw all the graphics
// and assets from the game
internalMethod
void draw(GameConfig *config, 
		  int16_t worldWidth, 
		  int16_t worldHeight)
{
	BeginDrawing();
	ClearBackground(RAYWHITE);

	// Draw the world
	drawWorld(worldWidth,
			  worldHeight,
			  config->screenWidth,
			  config->screenHeight);

	// Draw the entities

	// Draw the Player
	drawPlayer();
	
	// DEBUG
	drawDebug(worldWidth);

	EndDrawing();
}

internalMethod
void update(GameConfig *config, 
			int16_t worldWidth, 
			int16_t worldHeight)
{
// PLAYER LOGIC/PHYSICS

	// Get the Player Input
	readPlayerInput(&playerI);

	// Update Player based on input
	upPlayer(&playerI, config->deltaFPS);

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
void initGame(GameConfig **config,
			   int32_t worldWidth,
			   int32_t worldHeight,
			   int64_t seed)
{
	*config = (GameConfig *) malloc(sizeof(GameConfig));
	
	(*config)->actualTime = std::chrono::high_resolution_clock::now();
	(*config)->lastFrame = std::chrono::high_resolution_clock::now();
	(*config)->lastUpdate = std::chrono::high_resolution_clock::now();

	(*config)->deltaFPS = 1.0 / NM_FPS;
	(*config)->deltaUPS = 1.0 / NM_UPS;
	(*config)->screenWidth = NM_WINDOW_WIDTH;		// Initial value 1280
	(*config)->screenHeight = NM_WINDOW_HEIGHT;		// Initial value 768

	tileInput();
	
	createPlayer(worldWidth, worldHeight, 
				(*config)->screenWidth, 
				(*config)->screenHeight);
	
	createWorld(sizeOfTheWorld, 
				worldWidth,
				worldHeight, 
				seed);
	getTileSheet();
}

void deleteConfiguration()
{
	free(configuration);
	configuration = nullptr;
}

internalMethod
void exitGame()
{
	// Deallocate the entities
	deletePlayer();

	// Deallocate the world and tiles
	deleteWorld();
	deleteTiles();

	// Dealloc the configurations
	deleteConfiguration();
}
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
internalMethod void draw(void);
internalMethod void update(void);
internalMethod void drawDebug(void);
internalMethod void initGame(void);
internalMethod void exitGame(void);

// Temporary
wSize sizeOfTheWorld{SMALL};

// Variable to handle the player Input
PlayerInput playerI{};

// EXP (Nicky): Método principal que controla o loop do jogo,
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
	initGame();
	
	// NOTE (Nicky): GameLoop
	while (!WindowShouldClose())
	{
		actualTime = std::chrono::high_resolution_clock::now();
		timePassedF = actualTime - lastFrame;
		timePassedU = actualTime - lastUpdate;

		// NOTE (Nicky): If to update the Game Logic
		if (timePassedU >= DELTA_UPS)
		{
			update();

			lastUpdate = actualTime;
			++UPSCounter;
		}

		// NOTE (Nicky): If to update the frame
		if (timePassedF >= DELTA_FPS)
		{
			draw();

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
void draw()
{
	BeginDrawing();
	ClearBackground(RAYWHITE);

	// Draw the world
	drawWorld();

	// Draw the entities

	// Draw the Player
	drawPlayer();
	
	// DEBUG
	drawDebug();

	EndDrawing();
}

internalMethod
void update()
{
// PLAYER LOGIC/PHYSICS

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
							  SMALL_WIDTH,			// Temporary
							  SMALL_HEIGHT);		// Temporary

	// Get the Player Input
	readPlayerInput(&playerI);

	// Update Player based on input
	upPlayer(&playerI);

// PLAYER LOGIC/PHYSICS
}

internalMethod 
void drawDebug()
{
	// Player Position
	DrawText(TextFormat("PosX: %.2f \nPosY: %.2f",
						player->worldPosX, player->worldPosY),
						50, 50, 10, DARKGRAY);
}

internalMethod
void initGame(void)
{
	tileInput();
	createPlayer();
	generateWorld(sizeOfTheWorld);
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
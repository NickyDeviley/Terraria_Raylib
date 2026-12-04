#include "Principal/Managers/WorldManager.h"
#include "Config.h"
#include "Entities/Player/Player.h"
#include "Principal/Managers/TileManager.h"
#include "raylib.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <random>

// world Pointer
InfoTile *world {};

// Methods to generate the world
internalMethod int8_t allocateWorld(int32_t);

// Methods used to create the terrain
internalMethod void terrainWorm(int16_t, int16_t);
internalMethod void longCaveWorm(void);
internalMethod void shortCaveWorm(void);
internalMethod void cheeseCaveWorm(void);

// INFO (Nicky): Method to create the world when
// the player creates a new one
void generateWorld(wSize worldProportions)
{
	// Create the pointer to receive the
	// world address in heap memory
	int8_t isWorldInstanciate {0};

	switch (worldProportions)
	{
		case SMALL: {
			isWorldInstanciate = allocateWorld(smallWorldSize);
		} break;
		case MEDIUM: {
			isWorldInstanciate = allocateWorld(mediumWorldSize);
		} break;
		case LARGE: {
			isWorldInstanciate = allocateWorld(largeWorldSize);
		} break;
	};

	// Verify if the world is allocated on memory
	// and return a error if it's not
	if (isWorldInstanciate != 0)
	{
		std::cout << "ERRO AO GERAR O MUNDO!" << std::endl;
	}

	// Continue the world generation

	// Generate the Surface
	terrainWorm(SMALL_WIDTH, SMALL_HEIGHT);

}

// INFO (Nicky): Method to draw the world of the game
void drawWorld()
{
	// Calculate the câmera position on the world
	const int32_t camX = (player->worldPosX - player->screenPosX);
	const int32_t camY = (player->worldPosY - player->screenPosY);

	// col = coluna
	// row = linha
	int32_t startCol { (camX / tileSize) - 1 };
	int32_t endCol { ((camX + NM_WINDOW_WIDTH) / tileSize) + 1 };
	int32_t startRow { (camY / tileSize) - 1 };
	int32_t endRow { ((camY + NM_WINDOW_HEIGHT) / tileSize) + 1 };

	// Limit
	// NOTE (Nicky): Change the size and make this automatic
	if (startCol < 0) {startCol = 0;}
	if (startRow < 0) {startRow = 0;}
	if (endCol >= SMALL_WIDTH) {endCol = SMALL_WIDTH - 1;}
	if (endRow >= SMALL_HEIGHT) {endRow = SMALL_HEIGHT - 1;}

	int32_t index {0};
	for (int i = startRow; i <= endRow; ++i)
	{
		for (int j = startCol; j <= endCol; ++j)
		{
			// Calc position of the tiles on world
			int32_t tileWorldPosX = j * tileSize;
			int32_t tileWorldPosY = i * tileSize;

			// Calc position of the tiles on screen
			int32_t tileScreenX = tileWorldPosX - camX;
			int32_t tileScreenY = tileWorldPosY - camY;

			if (tileScreenX > (tileSize * (-1)) &&
				tileScreenX < NM_WINDOW_WIDTH &&
				tileScreenY >(tileSize * (-1)) &&
				tileScreenY < NM_WINDOW_HEIGHT)
			{
				// NOTE (Nicky): Substituir condicional
				// por um vector/array/map de tiles e
				// deixar o calculo da index automático
				// baseado no tamanho do mundo
				index = (i * SMALL_WIDTH) + j;
				for (int qtdTile = 0; qtdTile < instanciateTiles.size(); ++qtdTile)
				{
					if (world[index].tileID == instanciateTiles[qtdTile].ID &&
						world[index].tileID != TileType::air)
					{
						Rectangle source {(float)world[index].frameX, 
										  (float)world[index].frameY,
										  (float)tileSize, (float)tileSize};

						DrawTextureRec(tileSheet, 
									   source,
									  {(float)tileScreenX,
									   (float)tileScreenY},
									   RAYWHITE);
					}
				}
			}
		}
	}
}

// INFO (Nicky): Method to allocate the world
// on the heap memory
internalMethod 
int8_t allocateWorld(int32_t worldFullSize)
{
	world = (InfoTile *) calloc((size_t)worldFullSize, sizeof(InfoTile));
	if (world == NULL)
	{
		std::cout << "ERRO AO ALOCAR O MUNDO NA HEAP!" << std::endl;
		return(-1);
	}
	std::cout << "Mundo Alocado!" << std::endl;
	return(0);
}

// INFO (Nicky): Method to load the world from a text archive
// eventually i will update to use a binary personal files
int8_t openSavedWorld(int32_t* world)
{
	// Create the aux variables
	int32_t index{ 0 };
	const char* fileLoc{ RESOURCES_PATH "Maps/World01.txt" };

	// Open archive
	FILE* map{ fopen(fileLoc, "r") };

	// Verify if the file is open
	if (map == NULL)
	{
		std::cout << "\nERRO AO CARREGAR O MAPA!" << std::endl;
		return(-1);	// FAILURE
	}

	// Read the saved line
	while (fscanf(map, "%d", &(world[index])) != EOF)
	{
		++index;
	}

	fclose(map);

	return(0);	// SUCCESS
}

// INFO (Nicky): Method to generate the surface of the world
internalMethod 
void terrainWorm(int16_t worldWidth, int16_t worldHeight)
{
	// Prepare the surface limits
	int16_t surfaceSuperiorLimit {(worldHeight / 2) - 150};	// 450
	int16_t surfaceInferiorLimit {(worldHeight / 2) - 100};	// 500

	// Get random number between the limits to
	// generate the surface irregular
	std::mt19937 generator(std::random_device{}());
	std::uniform_int_distribution<int> firstTileRandomPosition(surfaceSuperiorLimit,
															  (surfaceInferiorLimit - 30));
	std::uniform_int_distribution<int> lastTileRandomPosition(surfaceInferiorLimit,
															  surfaceInferiorLimit + 30);
	std::uniform_int_distribution<int> littleCurves(0, 1);
	std::uniform_int_distribution<int> roughCurves(-1, 3);
	std::uniform_int_distribution<int> upOrDown(0, 100);

	// Move the worm from left side of the map
	// to the right side of the map and put
	// dirt tiles
	int32_t index {0};
	int firstTilePosition { firstTileRandomPosition(generator) };
	int lastTilePosition { lastTileRandomPosition(generator)};
	int upOrDownAux {0};
	int littleCurvesAux {0};
	int roughCurvesAux {0};
	int randomSprite {0};

	for (int32_t i = 0; i < worldWidth; ++i)
	{
		for (int32_t j = firstTilePosition;
			 j < lastTilePosition;
			 ++j)
		{
			// Transform a 2D position in a 1D index
			index = i + j * worldWidth;
			randomSprite = littleCurves(generator);

			if (j == firstTilePosition)
			{
				world[index].tileID = TileType::grass;
				world[index].frameX = 64;
				world[index].frameY = (randomSprite != 0) ? 32 : 0 ;
			}
			else
			{
				// Filled the world with dirt tiles
				world[index].tileID = TileType::dirt;
				world[index].frameX = 0;
				world[index].frameY = (randomSprite != 0) ? 32 : 0;
			}
		}

		// Defining the surface
		upOrDownAux = upOrDown(generator);
		littleCurvesAux = littleCurves(generator);
		if (upOrDownAux < 25 && firstTilePosition < (surfaceInferiorLimit - 3))
		{
			firstTilePosition += littleCurvesAux; // Desce a posição do tile
		}
		else if (upOrDownAux > 75 && firstTilePosition > surfaceSuperiorLimit)
		{
			firstTilePosition -= littleCurvesAux; // Sobe a posição do tile
		}


		upOrDownAux = upOrDown(generator);
		roughCurvesAux = roughCurves(generator);
		if (upOrDownAux < 30 && lastTilePosition < (surfaceInferiorLimit + 30))
		{
			lastTilePosition += roughCurvesAux;	// Desce a posição do tile
		}
		else if (upOrDownAux > 70 && lastTilePosition > (surfaceInferiorLimit + 3))
		{
			lastTilePosition -= roughCurvesAux;	// Sobe a posição do tile
		}
	}

	// Filled the rest to below with stones
}

// INFO (Nicky): Method to generate the caves
internalMethod 
void longCaveWorm()
{}

// INFO (Nicky): Method to generate short Caves
internalMethod 
void shortCaveWorm()
{}

// INFO (Nicky): Method to generate some rounded caves
internalMethod 
void cheeseCaveWorm()
{}

// INFO (Nicky): Method to saved the world and 
// deallocate the memory
void closeWorld()
{
	// Save the map in archive


	// Free Memory
	free(world);
	world = nullptr;

	// DEBUG
	//std::cout << "Mundo Deletado!" << std::endl;
}
#include "Principal/Managers/WorldManager.h"
#include "Config.h"
#include "Entities/Player/Player.h"
#include "Principal/Managers/TileManager.h"
#include "World/WorldGen.h"
#include "raylib.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <vector>
#include <random>

InfoTile *world {};						// World Pointer
wSize sizeOfTheWorld{ SMALL };			// Handle the World Size Selected by the Player
std::vector<int> worldSurfaceHeight;
std::vector<int> terrainThickness;

// Methods to generate the world
internalMethod int8_t allocateWorld(int32_t);

// INFO (Nicky): Method to create the world when
// the player creates a new one
void generateWorld(wSize worldProportions, int64_t seed)
{
	// Create the var to verify if the allocation was
	// made correctly
	int8_t isWorldInstanciate {0};

	// Allocate world based on the size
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

	// Verify if the world was allocated on memory
	// and return a error if wasn't
	if (isWorldInstanciate != 0)
	{
		std::cout << "ERRO AO GERAR O MUNDO!" << std::endl;
	}

	// Generate the Surface
	terrainWorm(SMALL_WIDTH, SMALL_HEIGHT, seed);

}

// INFO (Nicky): Method to draw the world of the game
void drawWorld(int16_t worldWidth, int16_t worldHeight)
{
	// Calculate the camera position on the world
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
	if (endCol >= worldWidth) {endCol = worldWidth - 1;}
	if (endRow >= worldHeight) {endRow = worldHeight - 1;}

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
				tileScreenY > (tileSize * (-1)) &&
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
						world[index].tileID != TileID::air)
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
	// Using Calloc
	//world = (InfoTile *) std::calloc((size_t)worldFullSize, sizeof(InfoTile));
	
	// Using Malloc
	world = (InfoTile *) std::malloc(worldFullSize * sizeof(InfoTile));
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
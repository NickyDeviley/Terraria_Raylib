#include "Principal/Managers/TileManager.h"
#include "Config.h"
#include "raylib.h"
#include <iostream>
#include <stdio.h>
#include <stdint.h>
#include <vector>

// vector for the instanciate tiles
std::vector<ObjectTile> instanciateTiles;
uint8_t tileSize{ NM_TILE_SIZE * NM_SIZE_SCALE };
Texture2D tileSheet;

// EXP (Nicky): Função que cria os tiles
internalMethod
void createTile(TileID ID,
				std::string name,
				bool isSolid,
				uint8_t rigidValue)
{
	// Generate a tile with the informations
	ObjectTile newTile {ID, name, isSolid, rigidValue};

	// Put the tile on the vector
	instanciateTiles.push_back(newTile);
}

// EXP (Nicky): Method to instanciate the tiles
// using a text file
int8_t tileInput(void)
{
	// Create the aux variables
	const char* fileLoc{ RESOURCES_PATH "Tiles/TileInfo.txt" };

	// Open archive
	FILE* tileInformation{ fopen(fileLoc, "r") };

	// Verify if the file is open
	if (tileInformation == NULL)
	{
		std::cout << "\nERRO AO CARREGAR TILES!" << std::endl;
		return(-1);
	}

	// Aux Variables
	char line[256] {};
	char tileName[16] {};
	unsigned int isSolid {false};
	unsigned int ID {0};
	unsigned int rigidValue {0};

	// Read the next Line
	while (fgets(line, sizeof(line), tileInformation) != NULL)
	{
		// NOTE (Nicky): If the game has more tiles
		// is needed to modify this line
		int camposLidos = sscanf(line,
								 "%u;%15[^;];%u;%u",
								 &ID,
								 tileName,
								 &isSolid,
								 &rigidValue);
		
		// Identify if the informations has readed
		if (camposLidos != 4)
		{
			std::cout << "ERRO AO CARREGAR OS TILES" << std::endl;
			fclose(tileInformation);
			return(-1);	// FAILURE
		}

		// NOTE (Nicky): We use one image first, after
		// a time we change to a tileMap
		// Get Tile Map
		// Crop the Images

		// Generate a NEW Tile
		createTile((TileID) ID, tileName, isSolid, rigidValue);

	}

	fclose(tileInformation);
	return(0);	// SUCCESS
}

// clear the memory
void deleteTiles()
{
	instanciateTiles.clear();

	// DEBUG
	//std::cout << "Tiles Deletados!" << std::endl;
}

void getTileSheet()
{
	Image tileImage = LoadImage(RESOURCES_PATH "Tiles/Tiles.png");

	ImageResizeNN(&tileImage, 64 * NM_SIZE_SCALE, 64 * NM_SIZE_SCALE);

	tileSheet = LoadTextureFromImage(tileImage);
	SetTextureFilter(tileSheet, TEXTURE_FILTER_POINT);

	UnloadImage(tileImage);
}
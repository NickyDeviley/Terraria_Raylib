#ifndef TILEMANAGER_H
#define TILEMANAGER_H

#include "Config.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>
#include <vector>

typedef enum TileType : uint8_t
{
	air = 0,
	dirt,
	grass,
	stone,
	sand
} TileID;

// EXP (Nicky): Struct que representa os tiles individuais
typedef struct IndividualTile
{
	TileID ID;					// Identificador do tile
	std::string name;			// Nome do tile
	bool isSolid;				// O bloco é sólido
	uint8_t rigidValue;			// O quão difícil é quebrar esse tile
	//Color tColor;				// Cor que presenta o tile (Temporário)
	//Image tileImage;			// Imagem do tile
} ObjectTile, Tile;

int8_t tileInput(void);
void deleteTiles(void);
void getTileSheet(void);

// vector for the instanciate Tiles
extern std::vector<ObjectTile> instanciateTiles;
extern uint8_t tileSize;
extern Texture2D tileSheet;

#endif
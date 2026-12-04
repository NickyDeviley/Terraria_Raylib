#ifndef WORLDMANAGER_H
#define WORLDMANAGER_H

#include "Config.h"
#include "Entities/Player/Player.h"
#include "Principal/Managers/TileManager.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>

// INFO (Nicky): Struct to represent the tiles in
// the world map
typedef struct MapTile
{
	TileID tileID = air;
	//uint8_t wasllID;
	uint16_t frameX;
	uint16_t frameY;

} InfoTile;

typedef enum worldSize
{
	SMALL,
	MEDIUM,
	LARGE
} wSize;

// Worlds Different Sizes
#define SMALL_WIDTH 4200
#define SMALL_HEIGHT 1200
const int32_t smallWorldSize{ SMALL_WIDTH * SMALL_HEIGHT };		//  5.040.000

#define MEDIUM_WIDTH 6400
#define MEDIUM_HEIGHT 1800
const int32_t mediumWorldSize{ MEDIUM_WIDTH * MEDIUM_HEIGHT };	// 11.520.000

#define LARGER_WIDTH 8400
#define LARGER_HEIGHT 2400
const int32_t largeWorldSize{ LARGER_WIDTH * LARGER_HEIGHT };	// 20.160.000

// Methods
void generateWorld(wSize);
int8_t openSavedWorld(int32_t *);
void drawWorld(void);
void closeWorld(void);

// World Pointer
extern InfoTile *world;

#endif
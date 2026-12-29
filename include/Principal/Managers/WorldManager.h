#ifndef WORLDMANAGER_H
#define WORLDMANAGER_H

#include "Config.h"
#include "Entities/Player/Player.h"
#include "Principal/Managers/TileManager.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>
#include <vector>

// INFO (Nicky): Struct to represent the tiles in
// the world map
typedef struct MapTile
{
	TileID tileID = air;
	//uint8_t wallID;
	int16_t frameX = tileSize * (-1);	// Temporary
	int16_t frameY = tileSize * (-1);	// Temporary

} InfoTile;

typedef enum worldSize
{
	SMALL,
	MEDIUM,
	LARGE
} wSize;

typedef enum miniBiomes
{
	none = 0,
	plains,
	littleMountain,
	valley
} terrain;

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
void createWorld(wSize, int16_t, int16_t, int64_t);
int8_t openSavedWorld(int32_t *);
void drawWorld(int16_t, int16_t, int32_t, int32_t);
void deleteWorld(void);

// World Pointer
extern InfoTile *world;
extern wSize sizeOfTheWorld;
extern std::vector<int> worldSurfaceHeight;
extern std::vector<int> terrainThickness;

#endif
#ifndef WORLDGEN_H
#define WORLDGEN_H

#include "Principal/Managers/WorldManager.h"
#include <stdint.h>

#define RandomNumber std::uniform_int_distribution<int> 

typedef enum WorldGenerationPhase
{
	GENERATING_SURFACE = 0,
	GENERATING_STONE,
	DIGGING_LONG_CAVERNS,
	DIGGING_SHORT_CAVERNS,
	DIGGING_CHEESE_CAVERNS
} WorldGenStep;

typedef enum terrainBiome : int8_t
{
	NONE = 0,
	PLAIN,
	LITTLE_MOUNTAIN,
	VALLEY
} miniBiome;

struct TerrainBehavior
{
	terrainBiome biome;				// The biome affect all of the
									// other variables

	int8_t movementChanceUP;		// How the chance of the inclination
	int8_t movementChanceDOWN;		// Affect the column

	int8_t directionChangeChance;	// chance to change the
									// direction Up or Down

	int16_t biomeWidth;				// Horizontal Size of the biome
	int16_t minHeight;				// Lower limit to dirt blocks surface
	int16_t midHeight;				// Medium limit to dirt blocks surface
	int16_t maxHeight;				// Higher limit to dirt blocks surface

	int8_t inclination;				// The inclination determinate how
									// much the terrain is change.

	int8_t speedTerrain;			// The speed determinate how many
									// Columns the inclination affect
};

// World Gen method
void generateWorld(int16_t,
				   int16_t,
				   int64_t);

// Surface Generator
void terrainWorm(int16_t,
				 int16_t,
				 int64_t);

// Fill world with rocks
void fillWorldUnderground(int16_t,
						  int16_t,
						  int64_t);

// Cave Generators
void longCaveWorm(int16_t,
				  int16_t,
				  int64_t);

void shortCaveWorm(int16_t,
				   int16_t,
				   int64_t);

void cheeseCaveWorm(int16_t,
					int16_t,
					int64_t);

extern WorldGenStep worldGenPhase;

#endif
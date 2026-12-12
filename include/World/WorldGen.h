#ifndef WORLDGEN_H
#define WORLDGEN_H

#include "Principal/Managers/WorldManager.h"
#include <stdint.h>

#define RandomNumber std::uniform_int_distribution<int> 

typedef enum terrainBiome : int8_t
{
	NONE = 0,
	PLAIN,
	LITTLE_MOUNTAIN,
	VALLEY
} miniBiome;

struct TerrainBehavior
{
	terrainBiome biome;		// The biome affect all of the
							// other variables

	int8_t movementChanceUP;	// How the chance of the inclination
								// Affect the column
	int8_t movementChanceDOWN;

	int8_t directionChangeChance;	// chance to change the
									// direction Up or Down

	int16_t biomeWidth;		// Horizontal Size of the biome
	int16_t minHeight;		// Lower limit to dirt blocks surface
	int16_t midHeight;		// Medium limit to dirt blocks surface
	int16_t maxHeight;		// Higher limit to dirt blocks surface

	int8_t inclination;		// The inclination determinate how
							// much the terrain is change.

	int8_t speedTerrain;	// The speed determinate how many
							// Columns the inclination affect
};

// Surface Generator
void terrainWorm(int16_t, int16_t, int64_t);

// Cave Generators
void longCaveWorm(void);
void shortCaveWorm(void);
void cheeseCaveWorm(void);

#endif
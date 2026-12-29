#include "World/WorldGen.h"
#include "Config.h"
#include "Principal/Managers/TileManager.h"
#include "raylib.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <vector>
#include <random>

WorldGenStep worldGenPhase {};

// Surface Little Biomes
internalMethod TerrainBehavior 
generateNone(TerrainBehavior,
			 RandomNumber&,
			 std::mt19937&);

internalMethod TerrainBehavior 
generatePlain(TerrainBehavior,
			  RandomNumber&,
			  std::mt19937&);

internalMethod TerrainBehavior 
generateLittleMountain(TerrainBehavior,
					   RandomNumber&,
					   RandomNumber&,
					   std::mt19937&,
					   int8_t);

internalMethod TerrainBehavior 
generateValley(TerrainBehavior,
			   RandomNumber&,
			   RandomNumber&,
			   std::mt19937&,
			   int8_t);

internalMethod TerrainBehavior 
generateUnderSurface(TerrainBehavior,
					 RandomNumber&,
					 RandomNumber&,
					 std::mt19937&);

internalMethod TerrainBehavior 
resetLimits(TerrainBehavior, int16_t);

// O algoritmo decide aleatóriamente um
// número entre um limite mínimo e máximo para
// gerar quantidade X de cada mini bioma no mapa.

// Logo em seguida o código sorteia aleatóriamente
// pontos do mapa para gerar todos esses biomas,
// então ele cria a superfície padrão até o
// índice específico, então chama o método
// que cria o novo bioma.

// INFO (Nicky): Method to generate thw entire world
void generateWorld(int16_t worldWidth,
				   int16_t worldHeight,
				   int64_t seed)
{
	// Generate Surface and Changing the world Generation first phase
	worldGenPhase = WorldGenStep::GENERATING_SURFACE;
	terrainWorm(worldWidth, 
				worldHeight, 
				seed);

	// Fill the rest of world with stone and Change the world 
	// Generating second Phase
	worldGenPhase = WorldGenStep::GENERATING_STONE;
	fillWorldUnderground(worldWidth,
						 worldHeight,
						 seed);

	// Digging the long caves
	worldGenPhase = WorldGenStep::DIGGING_LONG_CAVERNS;
	longCaveWorm(worldWidth, 
				 worldHeight, 
				 seed);

	// Digging the short caves
	worldGenPhase = WorldGenStep::DIGGING_SHORT_CAVERNS;
	shortCaveWorm(worldWidth,
				  worldHeight,
				  seed);

	// Digging the cheese caves
	worldGenPhase = WorldGenStep::DIGGING_CHEESE_CAVERNS;
	cheeseCaveWorm(worldWidth,
				   worldHeight,
				   seed);

}

// INFO (Nicky): Method to generate the surface of the world
void terrainWorm(int16_t worldWidth,
				 int16_t worldHeight,
				 int64_t seed)
{
	// The variable used to determinate the generation
	// of the terrain
	TerrainBehavior behavior{};

	// Prepare the surface limits
	behavior.maxHeight = (worldHeight / 2) - 150;	// S: 450 | M: 750 | L: 1050
	behavior.midHeight = (worldHeight / 2) - 100;	// S: 500 | M: 800 | L: 1100
	behavior.minHeight = (worldHeight / 2) - 50;	// S: 550 | M: 850 | L: 1150
	behavior.biome = miniBiome::NONE;
	
	// Get random number between the limits to
	// generate the surface irregular
	std::mt19937 generator(seed);
	RandomNumber firstTileRandomPosition(behavior.maxHeight,		// 450 | 750 | 1050
										(behavior.midHeight - 3));	// 497 | 797 | 1097

	RandomNumber lastTileRandomPosition(behavior.midHeight + 3,		// 503 | 803 | 1103
									   (behavior.minHeight));		// 550 | 850 | 1150
	RandomNumber littleCurves(0, 1);
	RandomNumber mediumCurves(1, 2);
	RandomNumber roughCurves(1, 4);
	RandomNumber biomeRaffle(1, 3);
	RandomNumber biomeSizeRaffle(5, 10);
	RandomNumber upOrDown(0, 100);
	RandomNumber positionOfBiomes((worldWidth / 8), worldWidth - (worldWidth / 8));

	// Calculate the total of mini biomes on the map
	int8_t totalBiomes {(int8_t) (worldWidth / 100) / 3};  // 14 | 21 | 28
	int8_t biomeMaxWidth { 0 };

	// Generate a vector to handle the position of the biomes on the map
	std::vector<int> biomesPosition;
	std::vector<int>::iterator biomeIndex;
	for (int i = 0; i < totalBiomes; ++i)
	{
		biomesPosition.push_back(positionOfBiomes(generator));
	}

	int32_t index{ 0 };
	int firstTilePosition{ firstTileRandomPosition(generator) };
	int lastTilePosition{ lastTileRandomPosition(generator) };
	int randomSprite{ 0 };

	// Move the worm from left side of the map
	// to the right side of the map and put dirt tiles
	for (int32_t i = 0; i < worldWidth; ++i)
	{
		// Save the surface height and the terrain Thickness
		// in each column
		worldSurfaceHeight.push_back(firstTilePosition);
		terrainThickness.push_back(lastTilePosition - firstTilePosition);

		// Fills a coloum of the world
		for (int16_t j = firstTilePosition; j < lastTilePosition; ++j)
		{
			// Transform a 2D position in a 1D index
			index = i + j * worldWidth;
			randomSprite = littleCurves(generator);
			if (j == firstTilePosition)
			{
				// The surface tiles is grass
				world[index].tileID = TileType::grass;
				world[index].frameX = 64;
				world[index].frameY = (randomSprite != 0) ? 32 : 0;
			}
			else
			{
				// Filled the world with dirt tiles
				world[index].tileID = TileType::dirt;
				world[index].frameX = 0;
				world[index].frameY = (randomSprite != 0) ? 32 : 0;
			}			
		}

		// Verify if the actual position could receive a biome
		for (biomeIndex = biomesPosition.begin(); 
			 biomeIndex != biomesPosition.end();)
		{
			if (*biomeIndex == i && 
				behavior.biomeWidth == 0)
			{
				// Raffle a new biome and the size
				behavior.biome = (miniBiome) biomeRaffle(generator);
				behavior.biomeWidth = biomeSizeRaffle(generator) * 10;
				biomeMaxWidth = behavior.biomeWidth;
				biomeIndex = biomesPosition.erase(biomeIndex);
			}
			else
			{ 
				++biomeIndex;
			}
		}

		// Verify if the biome is end
		if (behavior.biomeWidth == 0)
		{
			behavior = resetLimits(behavior, worldHeight);
		}

		// Call the respective Method for some biome
		switch (behavior.biome)
		{
			case NONE: { // Generate Surface with none Biome
				behavior = generateNone(behavior,
									    littleCurves,
									    generator);
			} break;
			case PLAIN: { // Generate Surface with plain Biome
				behavior = generatePlain(behavior,
										 littleCurves,
										 generator);
			} break;
			case LITTLE_MOUNTAIN: {	// Generate Surface with Little Mountain Biome
				behavior = generateLittleMountain(behavior, littleCurves, 
												  roughCurves, generator, 
												  biomeMaxWidth);
			} break;
			case VALLEY: {	// Generate surface with valley biome
				behavior = generateValley(behavior, littleCurves,
										  roughCurves, generator,
										  biomeMaxWidth);
			} break;
			default: {} break;
		}

		// Raffle the chance of the tile positio up or down
		behavior.directionChangeChance = upOrDown(generator);

		// Determinate the first tile of the coloum using the behaviors
		if (behavior.directionChangeChance < behavior.movementChanceUP &&
			firstTilePosition > behavior.maxHeight )
		{
			firstTilePosition -= behavior.inclination; // Tile UP
		}
		else if (behavior.directionChangeChance > behavior.movementChanceDOWN &&
			firstTilePosition < behavior.midHeight - 3)
		{
			firstTilePosition += behavior.inclination; // Tile DOWN
		}

		// Generate Under Surface -	Always equal
		behavior = generateUnderSurface(behavior,
										upOrDown,
										roughCurves,
										generator);

		behavior.directionChangeChance = upOrDown(generator);
		// SURFACE LAST TILE
		if (behavior.directionChangeChance < behavior.movementChanceDOWN &&
			lastTilePosition < behavior.minHeight)
		{
			lastTilePosition += behavior.inclination;	// Tile Down
		}
		else if (behavior.directionChangeChance > behavior.movementChanceUP &&
				 lastTilePosition > behavior.midHeight + 3)
		{
			lastTilePosition -= behavior.inclination;	// Tile Up
		}
	}
}

void fillWorldUnderground(int16_t worldWidth, 
						  int16_t worldHeight,
						  int64_t seed)
{
	RandomNumber littleCurves(0, 1);
	std::mt19937 generator(seed);

	int32_t index{ 0 };
	int randomSprite{ 0 };

	// Filled the rest with stones
	for (uint16_t worldColumn = 0; worldColumn < worldWidth; ++worldColumn)
	{
		// Fills a entire column of world
		for (int16_t worldLine = (worldSurfaceHeight[worldColumn] + terrainThickness[worldColumn]);
			worldLine < worldHeight; ++worldLine)
		{
			// Transform a 2D position in a 1D index
			index = worldColumn + worldLine * worldWidth;
			randomSprite = littleCurves(generator);

			// Filled the world with stone tiles
			world[index].tileID = TileType::stone;
			world[index].frameX = 32;
			world[index].frameY = (randomSprite != 0) ? 32 : 0;
		}
	}
}

// INFO (Nicky): Method to generate the caves
void longCaveWorm(int16_t worldWidth,
				  int16_t worldHeight,
				  int64_t seed)
{
	std::mt19937 generator(seed);
	RandomNumber littleCurves(0, 1);
	RandomNumber mediumCurves(1, 2);
	RandomNumber roughCurves(1, 4);
	RandomNumber biomeRaffle(1, 3);
	RandomNumber biomeSizeRaffle(5, 10);
	RandomNumber upOrDown(0, 100);
	RandomNumber positionOfBiomes((worldWidth / 8), worldWidth - (worldWidth / 8));

}

// INFO (Nicky): Method to generate short Caves
void shortCaveWorm(int16_t worldWidth,
				   int16_t worldHeight,
				   int64_t seed)
{}

// INFO (Nicky): Method to generate some rounded caves
void cheeseCaveWorm(int16_t worldWidth,
					int16_t worldHeight,
					int64_t seed)
{}

// Generate Surface without a biome
internalMethod TerrainBehavior 
generateNone(TerrainBehavior behavior,
			 RandomNumber& littleCurves,
			 std::mt19937& generator)
{

	// Defining the surface for none biome
	behavior.inclination = littleCurves(generator);
	behavior.movementChanceUP = 9;
	behavior.movementChanceDOWN = 91;
	
	return(behavior);
}

// INFO (Nicky): Method to create plains
internalMethod TerrainBehavior 
generatePlain(TerrainBehavior behavior,
			  RandomNumber& littleCurves,
			  std::mt19937& generator)
{

	behavior.inclination = littleCurves(generator);
	behavior.movementChanceUP = 2;
	behavior.movementChanceDOWN = 97;

	--behavior.biomeWidth;
	return(behavior);
}

// INFO (Nicky): Method to create little mountains
internalMethod TerrainBehavior 
generateLittleMountain(TerrainBehavior behavior,
					   RandomNumber& littleCurves,
					   RandomNumber& roughCurves,
					   std::mt19937& generator,
					   int8_t biomeMaxWidth)
{
	int auxCurves = roughCurves(generator);

	behavior.inclination = littleCurves(generator);
	
	// If the biome is in 1/4 up is more easely
	if (behavior.biomeWidth >= biomeMaxWidth - (biomeMaxWidth / 4))
	{
		behavior.movementChanceUP = 90;
		behavior.movementChanceDOWN = 99;
	}

	// Unless if the biome is in 4/4 down is more easely
	else if (behavior.biomeWidth <= (biomeMaxWidth / 4))
	{
		behavior.movementChanceUP = 1;
		behavior.movementChanceDOWN = 10;
	}

	// and if the biome is in 2/4 or 3/4 they keep
	// a regular surface
	else 
	{
		behavior.movementChanceUP = 19;
		behavior.movementChanceDOWN = 79;
	}

	--behavior.biomeWidth;
	return(behavior);
}

// INFO (Nicky): Method to create valleys on terrain
internalMethod
TerrainBehavior generateValley(TerrainBehavior behavior,
							   RandomNumber& littleCurves,
							   RandomNumber& roughCurves,
							   std::mt19937& generator,
							   int8_t biomeMaxWidth)
{

	int auxCurves = roughCurves(generator);

	behavior.inclination = littleCurves(generator);

	// If the biome is in 1/4 down is more easely
	if (behavior.biomeWidth >= biomeMaxWidth - (biomeMaxWidth / 4))
	{
		behavior.movementChanceUP = 1;
		behavior.movementChanceDOWN = 10;
	}

	// Unless if the biome is in 4/4  is more easely
	else if (behavior.biomeWidth <= (biomeMaxWidth / 4))
	{
		behavior.movementChanceUP = 90;
		behavior.movementChanceDOWN = 99;
	}

	// and if the biome is in 2/4 or 3/4 they keep
	// a regular surface
	else
	{
		behavior.movementChanceUP = 19;
		behavior.movementChanceDOWN = 79;
	}

	--behavior.biomeWidth;
	return(behavior);
}

// INFO (Nicky): Method to create the dirt tiles of under
// surface, before the underground biome
internalMethod TerrainBehavior 
generateUnderSurface(TerrainBehavior behavior,
					 RandomNumber& upOrDown,
					 RandomNumber& roughCurves,
					 std::mt19937& generator)
{
	// Defining the terrain
	behavior.inclination = roughCurves(generator);
	behavior.movementChanceUP = upOrDown(generator);
	behavior.movementChanceDOWN = upOrDown(generator);

	return(behavior);
}

// INFO (Nicky): Method to reset the limits of height, if i want to
// generate a great mountain or a great valley i use this to reset
// the limits after the terrain is created.
internalMethod TerrainBehavior
resetLimits(TerrainBehavior behavior, int16_t worldHeight)
{
	// Prepare the surface limits
	behavior.maxHeight = (worldHeight / 2) - 150;	// S: 450 | M: 750 | L: 1050
	behavior.midHeight = (worldHeight / 2) - 100;	// S: 500 | M: 800 | L: 1100
	behavior.minHeight = (worldHeight / 2) - 50;	// S: 550 | M: 850 | L: 1150
	behavior.biome = miniBiome::NONE;

	return(behavior);
}
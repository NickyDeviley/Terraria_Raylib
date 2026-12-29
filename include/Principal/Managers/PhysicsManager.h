#ifndef PHYSICSMANAGER_H
#define PHYSICSMANAGER_H

#include "Config.h"
#include "Principal/Managers/TileManager.h"
#include "Principal/Hitbox.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>
#include <vector>

// Variables
extern std::vector<Hitbox> worldTilesHitbox;

// EXP (Nicky): Method to create the hitbox of the tiles
// using the index X and Y
inline TileHitbox calcWorldHitBox(int32_t X, int32_t Y)
{
	TileHitbox hitbox{(float)X * tileSize,
					  (float)Y * tileSize,
					  (float)(X * tileSize) + tileSize,
					  (float)(Y * tileSize) + tileSize};
	return(hitbox);
}

// INFO (Nicky): Method to verify if had a collision
inline bool checkCollision(Hitbox* hitbox1, Hitbox* hitbox2)
{
	return(hitbox1->X < hitbox2->supD &&
		   hitbox1->supD > hitbox2->X &&
		   hitbox1->Y < hitbox2->infE &&
		   hitbox1->infE > hitbox2->Y);
}

// INFO (Nicky): Method to apply gravity in entities
//inline void entitiesGravity() {}

void calcHitboxNextToThePlayer(int32_t, int32_t, 
							   int32_t, int32_t);


#endif
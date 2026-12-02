#ifndef PHYSICSMANAGER_H
#define PHYSICSMANAGER_H

#include "Config.h"
#include "Principal/Managers/TileManager.h"
#include "Principal/Hitbox.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>
#include <vector>

// EXP (Nicky): Método que cria e retorna as hitbox dos tiles
// usando seus índices no array do mundo como base.
inline TileHitbox calcWorldHitBox(int32_t X, int32_t Y)
{
	TileHitbox hitbox{(float)X * tileSize,
					  (float)Y * tileSize,
					  (float)(X * tileSize) + tileSize,
					  (float)(Y * tileSize) + tileSize};
	return(hitbox);
}

// EXP (Nicky): Método que calcula se duas hitbox se colidiram
inline bool CheckCollision(Hitbox* hitbox1, Hitbox* hitbox2)
{
	return(hitbox1->X <= hitbox2->supD &&
		   hitbox1->supD >= hitbox2->X &&
		   hitbox1->Y <= hitbox2->infE &&
		   hitbox1->infE >= hitbox2->Y);
}

void calcHitboxNextToThePlayer(int32_t, int32_t);

// O array de Hitbox
extern std::vector<Hitbox> worldTilesHitbox;

#endif
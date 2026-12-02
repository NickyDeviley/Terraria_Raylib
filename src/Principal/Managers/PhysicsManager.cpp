#include "Principal/Managers/PhysicsManager.h"
#include "Config.h"
#include "Principal/Managers/WorldManager.h"
#include "Principal/Managers/TileManager.h"
#include "Principal/Hitbox.h"
#include "raylib.h"
#include <iostream>
#include <stdint.h>

// Vector de hitbox
std::vector<Hitbox>worldTilesHitbox;

void calcHitboxNextToThePlayer(int32_t X, int32_t Y)
{
	// Clear the hitboxes
	worldTilesHitbox.clear();

	// Encounter all the tiles Index
	// and Generate all the hitbox
	int32_t hitbox_X {0};
	int32_t hitbox_Y {0};
	for (int i = -2; i <= 2; ++i)
	{
		hitbox_Y = Y + i;
		for (int j = -2; j <= 2; ++j)
		{
			hitbox_X = X + j;
			if (hitbox_Y < 0 || hitbox_Y >= SMALL_HEIGHT) {continue;}
			if (hitbox_X < 0 || hitbox_X >= SMALL_WIDTH) {continue;}

			for (uint8_t qtdTiles = 0; 
				 qtdTiles < instanciateTiles.size(); 
				 ++qtdTiles)
			{
				// NOTE (Nicky): Using the macro "SMALL_WIDTH" to test
				// i going to change and make this automatic
				if (world[(hitbox_Y * SMALL_WIDTH) + hitbox_X].tileID == instanciateTiles[qtdTiles].ID)
				{
					if (instanciateTiles[qtdTiles].isSolid == true)
					{
						worldTilesHitbox.push_back( calcWorldHitBox(hitbox_X, hitbox_Y) );
					}
				}
			}
		}
	}
}
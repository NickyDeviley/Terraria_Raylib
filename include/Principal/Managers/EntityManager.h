#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "Entities/Player/Player.h"
#include "Principal/Managers/PhysicsManager.h"
#include "Principal/Hitbox.h"
#include "Config.h"
#include "raylib.h"
#include <iostream>
#include <stdio.h>
#include <vector>

// EXP (Nicky): struct that represents the game entities
typedef struct GameEntity 
{
	uint8_t ID;
	uint8_t speed;
	EntityHitbox hitb;
	Direction dir;
} Entity, Enemy, NPC;

void drawEntities(void);

// Entities
extern Enemy *listOfEnemies;

#endif        
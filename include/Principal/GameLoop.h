#ifndef GAMELOOP_H
#define GAMELOOP_H

#include <Principal/Managers/InputManager.h>
#include <Config.h>
#include <stdint.h>

// INFO (Nicky): Struct to handle all the game configuration
// informations
typedef struct GameInformations
{
	// Timer Variables
	TimePoint actualTime;
	TimePoint lastFrame;
	TimePoint lastUpdate;
	Duration timePassedF;
	Duration timePassedU;

	// Int and Float variables
	float deltaFPS;
	float deltaUPS;
	int32_t screenWidth;
	int32_t screenHeight;

} GameInfo, GameConfig;

// Variables, Pointers, Objects, ...
extern GameConfig *configuration;
extern PlayerInput playerI;
extern int64_t seed;

// Methods
void gameLoop(void);

void deleteConfiguration(void);

#endif
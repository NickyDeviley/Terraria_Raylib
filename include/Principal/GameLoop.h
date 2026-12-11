#ifndef GAMELOOP_H
#define GAMELOOP_H

#include <Principal/Managers/InputManager.h>
#include <stdint.h>

// Variables, Pointers, Objects, ...
extern PlayerInput playerI;
extern int64_t seed;

// Methods
void gameLoop(void);

#endif
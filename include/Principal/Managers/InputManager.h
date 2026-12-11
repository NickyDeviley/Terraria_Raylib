#ifndef INPUTMANAGER_H
#define INPUTMANAGER_H

#include "Config.h"
#include "raylib.h"
#include <iostream>
#include <functional>
#include <stdlib.h>
#include <stdint.h>

enum buttonFlags
{
	BUTTON_DOWN		= 1 << 0,	// Botão segurado	 1 - 00000001
	BUTTON_PRESSED	= 1 << 1,	// Botão pressionado 2 - 00000010
	BUTTON_RELEASED	= 1 << 2	// Botão solto		 4 - 00000100
};

struct ButtonState
{
	uint8_t flags = 0;
};

struct PlayerInput
{
	Vector2 movement;

	ButtonState attack;
	ButtonState jump;
	ButtonState turnOffCollision;
};

void updateButton(ButtonState *, bool);
void readPlayerInput(PlayerInput *);

extern PlayerInput playerI;


#endif
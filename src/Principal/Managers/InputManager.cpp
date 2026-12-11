#include "Principal/Managers/InputManager.h"
#include "Config.h"
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <stdlib.h>
#include <stdint.h>

// Handle the Player Input
PlayerInput playerI;

// Vou implementar um sistema de inputs semelhante ao que
// é utilizado no jogo Half-Life, utilizando operaçÕes
// bitwise e struct. Com comentários descritivos para
// ajudar no entendimento.

void updateButton(ButtonState* button, bool isDown)
{
	// Use a AND bit operator to see if the button
	// was hold
	bool wasDown = button->flags & BUTTON_DOWN;

	// Clean other bits and save only the actual
	// operation (button_down in this case)
	button->flags &= BUTTON_DOWN;

	// Verify if the button is down
	if (isDown)
	{
		// If the button keeps down active the
		// button_down bit
		button->flags |= BUTTON_DOWN;

		// If the button is not down he was
		// pressed and we active the bit
		if (!wasDown)
		{
			button->flags |= BUTTON_PRESSED;
		}
	}

	// If the Button is not down
	else
	{
		// Turn the bit off
		button->flags &= ~BUTTON_DOWN;

		// And if the button was down
		// means the player released
		// and we turn the bit on
		if (wasDown)
		{
			button->flags |= BUTTON_RELEASED;
		}
	}
}

void readPlayerInput(PlayerInput* input)
{
	// Read the horizontal movement
	input->movement.x = (float)IsKeyDown(KEY_D) - (float)IsKeyDown(KEY_A);

	// Read the vertical movement (temporary)
	input->movement.y = (float)IsKeyDown(KEY_S) - (float)IsKeyDown(KEY_W);

	// If the player is moving
	if (Vector2Length(input->movement) > 1.0f)
	{
		input->movement = Vector2Normalize(input->movement);
	}

	// Other player buttons
	updateButton(&input->attack, IsMouseButtonDown(MOUSE_BUTTON_LEFT));
	updateButton(&input->jump, IsKeyDown(KEY_SPACE));
	
	// DEBUG
	updateButton(&input->turnOffCollision, IsKeyDown(KEY_P));
}
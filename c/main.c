#include "keyboard.h"
#include <stdbool.h>
#include <stdio.h>

int main(void)
{
	static const int ESC_KEY = 27;

	keyboard_init();

	printf("Reading keyboard input. Press ESC to exit.\n");
	while (true)
	{
		if (key_pressed())
		{
			int key = get_key();
			if (key == ESC_KEY) break;
			printf("Key pressed: %c\n", key);
		}
	}

	keyboard_cleanup();

	return 0;
}

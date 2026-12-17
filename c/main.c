#include "keyboard.h"
#include <stdio.h>

int main(void)
{
	keyboard_init();

	printf("Reading keyboard input. Press ESC to exit.\n");
	while (true)
	{
		if (key_pressed())
		{
			int key = get_key();
			if (key == KEY_ESC) break;
			if (key == KEY_NONE) continue;

			const char* name = key_to_string(key);
			if (name != NULL)
				printf("Key pressed: %s\n", name);
			else
				printf("Key pressed: %c\n", key);
		}
	}

	keyboard_cleanup();

	return 0;
}

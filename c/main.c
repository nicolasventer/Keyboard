#include "keyboard.h"
#include <stdio.h>

int main(void)
{
	keyboard_init();

	printf("Reading keyboard input. Press ESC to exit.\n");
	while (true)
	{
		const struct KeyInfo* info = read_key(false);
		if (!info->is_key_pressed) continue;
		if (info->key == KEY_ESC) break;
		if (info->key == KEY_NONE) continue;

		printf("Key pressed: %s\n", key_to_string(info->key));
	}

	keyboard_cleanup();

	return 0;
}

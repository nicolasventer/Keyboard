#include "Keyboard.hpp"
#include <iostream>

int main()
{
	Keyboard keyboard;

	std::cout << "Reading keyboard input. Press ESC to exit.\n";
	while (true)
	{
		const KeyInfo& info = keyboard.readKey(false);
		if (!info.isKeyPressed) continue;
		if (info.key == KEY_ESC) break;
		if (info.key == KEY_NONE) continue;

		std::cout << "Key pressed: " << keyToString(info.key) << std::endl;
	}

	return 0;
}

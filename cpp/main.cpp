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

		if (const char* name = keyToString(info.key))
			std::cout << "Key pressed: " << name << std::endl;
		else
			std::cout << "Key pressed: " << static_cast<char>(info.key) << std::endl;
	}

	return 0;
}

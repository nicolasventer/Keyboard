#include "Keyboard.hpp"
#include <iostream>

int main()
{
	Keyboard keyboard;

	std::cout << "Reading keyboard input. Press ESC to exit.\n";
	while (true)
	{
		if (keyboard.keyPressed())
		{
			int key = keyboard.getKey();
			if (key == KEY_ESC) break;
			if (key == KEY_NONE) continue;

			if (const char* name = keyToString(key))
				std::cout << "Key pressed: " << name << std::endl;
			else
				std::cout << "Key pressed: " << static_cast<char>(key) << std::endl;
		}
	}

	return 0;
}

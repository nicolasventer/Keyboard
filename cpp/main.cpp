#include "Keyboard.hpp"
#include <iostream>

int main()
{
	static const int ESC_KEY = 27;
	Keyboard keyboard;

	std::cout << "Reading keyboard input. Press ESC to exit.\n";
	while (true)
	{
		if (keyboard.keyPressed())
		{
			int key = keyboard.getKey();
			if (key == ESC_KEY) break;
			std::cout << "Key pressed: " << static_cast<char>(key) << std::endl;
		}
	}

	return 0;
}

# Keyboard

Single-header C and C++ library for reading terminal keys, including arrows, function keys, and editing keys, without waiting for Enter.

## Features

- Read a key
- Blocking or non-blocking read
- Special keys: Backspace, Tab, Enter, Esc, Up, Down, Left, Right, Home, End, Page Up, Page Down, Insert, Delete, F1–F12
- `keyToString` / `key_to_string`
- Fully cross-platform (Windows and Linux, macOS compatible)
- Single header

<details open>
<summary>C++</summary>

## Example

[cpp/main.cpp](cpp/main.cpp)

```cpp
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
```

## API

```cpp
// On POSIX, leaves canonical mode and turns echo off, and saves the previous
// terminal settings. The destructor calls cleanup(). On Windows, leaves console mode alone.
Keyboard();

// True when a key is waiting. Does not consume it.
bool keyPressed();

// Blocks until a key is available, then returns the decoded key.
int getKey();

// If a key is waiting, writes it to key and returns true. Otherwise returns false.
bool getKeyIfPresseed(int& key);

// Restores the terminal settings saved by the constructor. The destructor calls this.
void cleanup();

// POSIX only. Milliseconds to wait after Esc before reporting KEY_ESC. Default is 50.
// On Windows this member is not declared.
static int ESCAPE_TIMEOUT_MS;

// Name of a control or special key, or nullptr for a printable character.
const char* keyToString(int key);
```

</details>

<details>
<summary>C</summary>

## Example

[c/main.c](c/main.c)

```c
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
```

## API

```c
/* On POSIX, leaves canonical mode and turns echo off, and saves the previous
   terminal settings. On Windows, leaves console mode alone. */
void keyboard_init(void);

/* True when a key is waiting. Does not consume it. */
bool key_pressed(void);

/* Blocks until a key is available, then returns the decoded key. */
int get_key(void);

/* If a key is waiting, writes it to *key and returns true. Otherwise returns false. */
bool get_key_if_pressed(int* key);

/* Restores the terminal settings saved by keyboard_init.
   Call this before the program exits. */
void keyboard_cleanup(void);

/* POSIX only. Milliseconds to wait after Esc before reporting KEY_ESC. Default is 50.
   On Windows this variable is not declared. */
int ESCAPE_TIMEOUT_MS;

/* Name of a control or special key, or NULL for a printable character. */
const char* key_to_string(int key);
```

</details>

## Requirements

No external dependencies.

## License

This project is licensed under the MIT License.
See [`LICENSE`](LICENSE) for details.

# Keyboard

C and C++ library for reading terminal keys, including arrows, function keys, and editing keys, without waiting for Enter.

- **C++ Single Header** — [`cpp/Keyboard.hpp`](cpp/Keyboard.hpp)
- **C (1 header and 1 source)** — [`c/keyboard.h`](c/keyboard.h) and [`c/keyboard.c`](c/keyboard.c)

## Features

- Read a key
- Blocking or non-blocking read
- Special keys: Backspace, Tab, Enter, Esc, Up, Down, Left, Right, Home, End, Page Up, Page Down, Insert, Delete, F1–F12
- `keyToString` / `key_to_string`
- Fully cross-platform (Windows and Linux, macOS compatible)
- Minimalist API
- C and C++ implementation
- Header-only C++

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
```

## API

```cpp
struct KeyInfo
{
	int key;
	bool isKeyPressed;
	bool isKeyNewlyPressed;
};

// On POSIX, leaves canonical mode and turns echo off, and saves the previous
// terminal settings. The destructor calls cleanup(). On Windows, leaves console mode alone.
Keyboard::Keyboard();

// If bBlockingRead is false, returns immediately when no key is waiting.
// If bBlockingRead is true, waits until a key is available.
// Consumes and decodes one key when one is available.
// Updates the stored sample and returns a const reference to it.
// isKeyPressed is true when a key was consumed.
// isKeyNewlyPressed is true when that key differs from the last consumed key.
// The last consumed key is not updated when no key is waiting.
const KeyInfo& Keyboard::readKey(bool bBlockingRead);

// Restores the terminal settings saved by the constructor. The destructor calls this.
void Keyboard::cleanup();

// POSIX only. Milliseconds to wait after Esc before reporting KEY_ESC. Default is 50.
// On Windows this member is not declared.
static int Keyboard::ESCAPE_TIMEOUT_MS;

// Name of a control or special key, or nullptr for a printable character.
const char* keyToString(int key);
```

</details>

<details>
<summary>C</summary>

## Example

[c/main.c](c/main.c)

Compile and link [`c/keyboard.c`](c/keyboard.c) with the program (`gcc -o main main.c keyboard.c` from `c/`).

```c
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

		const char* name = key_to_string(info->key);
		if (name != NULL)
			printf("Key pressed: %s\n", name);
		else
			printf("Key pressed: %c\n", info->key);
	}

	keyboard_cleanup();

	return 0;
}
```

## API

```c
struct KeyInfo
{
	int key;
	bool is_key_pressed;
	bool is_key_newly_pressed;
};

/* On POSIX, leaves canonical mode and turns echo off, and saves the previous
   terminal settings. On Windows, leaves console mode alone. */
void keyboard_init(void);

/* If b_blocking_read is false, returns immediately when no key is waiting.
   If b_blocking_read is true, waits until a key is available.
   Consumes and decodes one key when one is available.
   Updates the stored sample and returns a const pointer to it.
   is_key_pressed is true when a key was consumed.
   is_key_newly_pressed is true when that key differs from the last consumed key.
   The last consumed key is not updated when no key is waiting. */
const struct KeyInfo* read_key(bool b_blocking_read);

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

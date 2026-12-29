#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>

/* Characters and control keys keep their ASCII value (BS=8, Tab=9, LF=10, Esc=27).
   Special keys start at 256. KEY_NONE means no recognized key. */
enum Key
{
	KEY_NONE = -1,

	KEY_BACKSPACE = 8,
	KEY_TAB = 9,
	KEY_ENTER = 10,
	KEY_ESC = 27,

	KEY_UP = 256,
	KEY_DOWN,
	KEY_LEFT,
	KEY_RIGHT,
	KEY_HOME,
	KEY_END,
	KEY_PAGE_UP,
	KEY_PAGE_DOWN,
	KEY_INSERT,
	KEY_DELETE,
	KEY_F1,
	KEY_F2,
	KEY_F3,
	KEY_F4,
	KEY_F5,
	KEY_F6,
	KEY_F7,
	KEY_F8,
	KEY_F9,
	KEY_F10,
	KEY_F11,
	KEY_F12
};

struct KeyInfo
{
	int key;
	bool is_key_pressed;
	bool is_key_newly_pressed;
};

#ifndef _WIN32
/* Milliseconds to wait after Esc before treating it as KEY_ESC. */
extern int ESCAPE_TIMEOUT_MS;
#endif

/* POSIX: leave canonical mode and stop echoing, so each key is
   available immediately. Windows console input already works this way. */
void keyboard_init(void);

/* Restore the terminal settings saved by keyboard_init. */
void keyboard_cleanup(void);

/* If b_blocking_read is false, returns immediately when no key is waiting.
   If b_blocking_read is true, waits until a key is available.
   Consumes and decodes one key when one is available.
   Updates the stored sample and returns a const pointer to it.
   is_key_pressed is true when a key was consumed.
   is_key_newly_pressed is true when that key differs from last_key_pressed.
   last_key_pressed is not updated when no key is waiting. */
const struct KeyInfo* read_key(bool b_blocking_read);

/* Name of a key. KEY_NONE is "None". Any key not in the enum is a
   one-character string. */
const char* key_to_string(int key);

#endif // KEYBOARD_H

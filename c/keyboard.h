#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>
#include <stddef.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>

static struct termios oldt;
#endif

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
	bool is_key_just_pressed;
};

/* Name of a special key, or NULL for a printable character. */
static inline const char* key_to_string(int key)
{
	switch (key)
	{
	case KEY_ESC:		return "Esc";
	case KEY_ENTER:		return "Enter";
	case KEY_BACKSPACE: return "Backspace";
	case KEY_TAB:		return "Tab";
	case KEY_UP:		return "Up";
	case KEY_DOWN:		return "Down";
	case KEY_LEFT:		return "Left";
	case KEY_RIGHT:		return "Right";
	case KEY_HOME:		return "Home";
	case KEY_END:		return "End";
	case KEY_PAGE_UP:	return "PageUp";
	case KEY_PAGE_DOWN: return "PageDown";
	case KEY_INSERT:	return "Insert";
	case KEY_DELETE:	return "Delete";
	case KEY_F1:		return "F1";
	case KEY_F2:		return "F2";
	case KEY_F3:		return "F3";
	case KEY_F4:		return "F4";
	case KEY_F5:		return "F5";
	case KEY_F6:		return "F6";
	case KEY_F7:		return "F7";
	case KEY_F8:		return "F8";
	case KEY_F9:		return "F9";
	case KEY_F10:		return "F10";
	case KEY_F11:		return "F11";
	case KEY_F12:		return "F12";
	default:			return NULL;
	}
}

/* Enter arrives as '\n' or '\r'. Backspace arrives as 8 or 127 (DEL). */
static int normalize_char(int c)
{
	if (c == '\n' || c == '\r') return KEY_ENTER;
	if (c == 8 || c == 127) return KEY_BACKSPACE;
	return c;
}

#ifdef _WIN32
/* Extended keys: _getch returns 0 or 224, then a scan code. */
static int map_windows_scan(int scan)
{
	switch (scan)
	{
	case 72:  return KEY_UP;
	case 80:  return KEY_DOWN;
	case 75:  return KEY_LEFT;
	case 77:  return KEY_RIGHT;
	case 71:  return KEY_HOME;
	case 79:  return KEY_END;
	case 73:  return KEY_PAGE_UP;
	case 81:  return KEY_PAGE_DOWN;
	case 82:  return KEY_INSERT;
	case 83:  return KEY_DELETE;
	case 59:  return KEY_F1;
	case 60:  return KEY_F2;
	case 61:  return KEY_F3;
	case 62:  return KEY_F4;
	case 63:  return KEY_F5;
	case 64:  return KEY_F6;
	case 65:  return KEY_F7;
	case 66:  return KEY_F8;
	case 67:  return KEY_F9;
	case 68:  return KEY_F10;
	case 133: return KEY_F11;
	case 134: return KEY_F12;
	default:  return KEY_NONE;
	}
}
#else
/* Milliseconds to wait after Esc before treating it as KEY_ESC. */
static int ESCAPE_TIMEOUT_MS = 50;

static int read_byte(void)
{
	unsigned char c;

	if (read(STDIN_FILENO, &c, 1) == 1) return (int)c;

	return -1;
}

static bool byte_ready(int timeout_ms)
{
	fd_set set;
	struct timeval timeout;

	FD_ZERO(&set);
	FD_SET(STDIN_FILENO, &set);

	timeout.tv_sec = (time_t)(timeout_ms / 1000);
	timeout.tv_usec = (suseconds_t)((timeout_ms % 1000) * 1000);

	return select(STDIN_FILENO + 1, &set, NULL, NULL, &timeout) > 0;
}

/* CSI: Esc [ ... final
   final is A/B/C/D/H/F, or '~' with a numeric code (the first parameter).
   Parameters after ';' are modifiers (Shift, Alt, Ctrl) and are ignored. */
static int map_csi(int final_byte, int code)
{
	switch (final_byte)
	{
	case 'A': return KEY_UP;
	case 'B': return KEY_DOWN;
	case 'C': return KEY_RIGHT;
	case 'D': return KEY_LEFT;
	case 'H': return KEY_HOME;
	case 'F': return KEY_END;
	case '~':
		switch (code)
		{
		case 1:
		case 7:	 return KEY_HOME;
		case 2:	 return KEY_INSERT;
		case 3:	 return KEY_DELETE;
		case 4:
		case 8:	 return KEY_END;
		case 5:	 return KEY_PAGE_UP;
		case 6:	 return KEY_PAGE_DOWN;
		case 11: return KEY_F1;
		case 12: return KEY_F2;
		case 13: return KEY_F3;
		case 14: return KEY_F4;
		case 15: return KEY_F5;
		case 17: return KEY_F6;
		case 18: return KEY_F7;
		case 19: return KEY_F8;
		case 20: return KEY_F9;
		case 21: return KEY_F10;
		case 23: return KEY_F11;
		case 24: return KEY_F12;
		default: return KEY_NONE;
		}
	default: return KEY_NONE;
	}
}

/* SS3: Esc O x, used by some terminals for arrows and F1-F4. */
static int map_ss3(int c)
{
	switch (c)
	{
	case 'A': return KEY_UP;
	case 'B': return KEY_DOWN;
	case 'C': return KEY_RIGHT;
	case 'D': return KEY_LEFT;
	case 'H': return KEY_HOME;
	case 'F': return KEY_END;
	case 'P': return KEY_F1;
	case 'Q': return KEY_F2;
	case 'R': return KEY_F3;
	case 'S': return KEY_F4;
	default:  return KEY_NONE;
	}
}

/* After Esc: timeout -> KEY_ESC.
   'O' -> SS3. '[' -> CSI. Anything else is not a known sequence. */
static int read_escape_sequence(void)
{
	int second;
	int code;
	int current;
	int i;
	bool in_number;
	bool first_param;

	if (!byte_ready(ESCAPE_TIMEOUT_MS)) return KEY_ESC;

	second = read_byte();
	if (second < 0) return KEY_ESC;
	if (second == 'O')
	{
		if (!byte_ready(ESCAPE_TIMEOUT_MS)) return KEY_NONE;
		return map_ss3(read_byte());
	}
	if (second != '[') return KEY_NONE;

	code = 0;
	current = 0;
	in_number = false;
	first_param = true;

	for (i = 0; i < 32; i++)
	{
		int c;

		if (!byte_ready(ESCAPE_TIMEOUT_MS)) return KEY_NONE;

		c = read_byte();
		if (c < 0) return KEY_NONE;
		if (c >= '0' && c <= '9')
		{
			in_number = true;
			current = current * 10 + (c - '0');
			continue;
		}
		/* Keep only the first parameter; that is the key code. */
		if (c == ';')
		{
			if (first_param && in_number) code = current;
			first_param = false;
			current = 0;
			in_number = false;
			continue;
		}
		/* 0x40-0x7E is a CSI final byte and ends the sequence. */
		if (c >= 0x40 && c <= 0x7E)
		{
			if (first_param && in_number) code = current;
			return map_csi(c, code);
		}
	}

	return KEY_NONE;
}
#endif

/* POSIX: leave canonical mode and stop echoing, so each key is
   available immediately. Windows console input already works this way. */
void keyboard_init(void)
{
#ifndef _WIN32
	struct termios newt;

	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;

	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
#endif
}

/* Restore the terminal settings saved by keyboard_init. */
void keyboard_cleanup(void)
{
#ifndef _WIN32
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif
}

/* True when a key is waiting. Does not consume it. */
static bool key_pressed(void)
{
#ifdef _WIN32
	return _kbhit() != 0;
#else
	fd_set set;
	struct timeval timeout = {0, 0};

	FD_ZERO(&set);
	FD_SET(STDIN_FILENO, &set);

	return select(STDIN_FILENO + 1, &set, NULL, NULL, &timeout) > 0;
#endif
}

/* Blocks until a key is available, then returns the decoded key. */
static int get_key(void)
{
#ifdef _WIN32
	int c = _getch();
	if (c == 0 || c == 224) return map_windows_scan(_getch());
	return normalize_char(c);
#else
	int c = read_byte();
	if (c < 0) return KEY_NONE;
	if (c == KEY_ESC) return read_escape_sequence();
	return normalize_char(c);
#endif
}

/* Latest sample from read_key. Starts as KEY_NONE, not pressed. */
static struct KeyInfo last_key_info = { KEY_NONE, false, false };

/* If b_blocking_read is false, returns immediately when no key is waiting.
   If b_blocking_read is true, waits until a key is available.
   Consumes and decodes one key when one is available.
   Updates last_key_info and returns a const pointer to it.
   is_key_pressed is true when a key was consumed.
   is_key_just_pressed is true when that key was not already pressed
   with the same code on the previous sample. */
const struct KeyInfo* read_key(bool b_blocking_read)
{
	if (!b_blocking_read && !key_pressed())
	{
		last_key_info.key = KEY_NONE;
		last_key_info.is_key_pressed = false;
		last_key_info.is_key_just_pressed = false;
		return &last_key_info;
	}

	int key = get_key();
	last_key_info.is_key_just_pressed = !last_key_info.is_key_pressed || key != last_key_info.key;
	last_key_info.key = key;
	last_key_info.is_key_pressed = true;
	return &last_key_info;
}

#endif // KEYBOARD_H

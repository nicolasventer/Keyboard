#pragma once

#ifdef _WIN32
#include <conio.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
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

/* Name of a key. KEY_NONE is "None". Any key not in the enum is a
   one-character string. */
const char* keyToString(int key);

struct KeyInfo
{
	int key;
	bool isKeyPressed;
	bool isKeyNewlyPressed;
};

class Keyboard
{
public:
#ifndef _WIN32
	/* Milliseconds to wait after Esc before treating it as KEY_ESC. */
	inline static int ESCAPE_TIMEOUT_MS = 50;
#endif

	/* POSIX: leave canonical mode and stop echoing, so each key is
	   available immediately. Windows console input already works this way. */
	Keyboard();
	Keyboard(const Keyboard&) = default;
	Keyboard(Keyboard&&) = delete;
	Keyboard& operator=(const Keyboard&) = default;
	Keyboard& operator=(Keyboard&&) = delete;
	~Keyboard();

	/* Restore the terminal settings saved by the constructor. */
	void cleanup();

	/* If bBlockingRead is false, returns immediately when no key is waiting.
	   If bBlockingRead is true, waits until a key is available.
	   Consumes and decodes one key when one is available.
	   Updates lastKeyInfo and returns a const reference to it.
	   isKeyPressed is true when a key was consumed.
	   isKeyNewlyPressed is true when that key differs from lastKeyPressed.
	   lastKeyPressed is not updated when no key is waiting. */
	const KeyInfo& readKey(bool bBlockingRead);

private:
	/* Latest sample from readKey. Starts as KEY_NONE, not pressed. */
	KeyInfo lastKeyInfo{.key = KEY_NONE, .isKeyPressed = false, .isKeyNewlyPressed = false};

	/* Last consumed key. Unchanged when no key is waiting. Starts as KEY_NONE. */
	int lastKeyPressed = KEY_NONE;

	/* True when a key is waiting. Does not consume it. */
	bool keyPressed();

	/* Blocks until a key is available, then returns the decoded key. */
	int getKey();

	/* Enter arrives as '\n' or '\r'. Backspace arrives as 8 or 127 (DEL). */
	static int normalizeChar(int c);

#ifdef _WIN32
	/* Extended keys: _getch returns 0 or 224, then a scan code. */
	static int mapWindowsScan(int scan);
#else
	int readByte();

	bool byteReady(int timeoutMs);

	/* CSI: Esc [ ... final
	   final is A/B/C/D/H/F, or '~' with a numeric code (the first parameter).
	   Parameters after ';' are modifiers (Shift, Alt, Ctrl) and are ignored. */
	static int mapCsi(int finalByte, int code);

	/* SS3: Esc O x, used by some terminals for arrows and F1-F4. */
	static int mapSs3(int c);

	/* After Esc: timeout -> KEY_ESC.
	   'O' -> SS3. '[' -> CSI. Anything else is not a known sequence. */
	int readEscapeSequence();

	termios oldt{};
#endif
};

#pragma region Implementations

inline const char* keyToString(int key)
{
	static char keyChar[] = "_";

	switch (key)
	{
	case KEY_NONE:		return "None";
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
	default:			keyChar[0] = static_cast<char>(key); return keyChar;
	}
}

inline Keyboard::Keyboard()
{
#ifndef _WIN32
	tcgetattr(STDIN_FILENO, &oldt);
	termios newt = oldt;

	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
#endif
}

inline Keyboard::~Keyboard() { cleanup(); }

inline void Keyboard::cleanup()
{
#ifndef _WIN32
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif
}

inline const KeyInfo& Keyboard::readKey(bool bBlockingRead)
{
	if (!bBlockingRead && !keyPressed())
	{
		lastKeyInfo.key = KEY_NONE;
		lastKeyInfo.isKeyPressed = false;
		lastKeyInfo.isKeyNewlyPressed = false;
		return lastKeyInfo;
	}

	int key = getKey();
	lastKeyInfo.isKeyNewlyPressed = key != lastKeyPressed;
	lastKeyPressed = key;
	lastKeyInfo.key = key;
	lastKeyInfo.isKeyPressed = true;
	return lastKeyInfo;
}

inline bool Keyboard::keyPressed()
{
#ifdef _WIN32
	return _kbhit() != 0;
#else
	fd_set set;
	FD_ZERO(&set);
	FD_SET(STDIN_FILENO, &set);

	timeval timeout{0, 0};

	return select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout) > 0;
#endif
}

inline int Keyboard::getKey()
{
#ifdef _WIN32
	int c = _getch();
	if (c == 0 || c == 224) return mapWindowsScan(_getch());
	return normalizeChar(c);
#else
	int c = readByte();
	if (c < 0) return KEY_NONE;
	if (c == KEY_ESC) return readEscapeSequence();
	return normalizeChar(c);
#endif
}

inline int Keyboard::normalizeChar(int c)
{
	if (c == '\n' || c == '\r') return KEY_ENTER;
	if (c == 8 || c == 127) return KEY_BACKSPACE;
	return c;
}

#ifdef _WIN32
inline int Keyboard::mapWindowsScan(int scan)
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
inline int Keyboard::readByte()
{
	unsigned char c;
	if (read(STDIN_FILENO, &c, 1) == 1) return c;
	return -1;
}

inline bool Keyboard::byteReady(int timeoutMs)
{
	fd_set set;
	FD_ZERO(&set);
	FD_SET(STDIN_FILENO, &set);

	timeval timeout{timeoutMs / 1000, (timeoutMs % 1000) * 1000};
	return select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout) > 0;
}

inline int Keyboard::mapCsi(int finalByte, int code)
{
	switch (finalByte)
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

inline int Keyboard::mapSs3(int c)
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

inline int Keyboard::readEscapeSequence()
{
	if (!byteReady(ESCAPE_TIMEOUT_MS)) return KEY_ESC;

	int second = readByte();
	if (second < 0) return KEY_ESC;
	if (second == 'O')
	{
		if (!byteReady(ESCAPE_TIMEOUT_MS)) return KEY_NONE;
		return mapSs3(readByte());
	}
	if (second != '[') return KEY_NONE;

	int code = 0;
	int current = 0;
	bool inNumber = false;
	bool firstParam = true;

	for (int i = 0; i < 32; i++)
	{
		if (!byteReady(ESCAPE_TIMEOUT_MS)) return KEY_NONE;

		int c = readByte();
		if (c < 0) return KEY_NONE;
		if (c >= '0' && c <= '9')
		{
			inNumber = true;
			current = current * 10 + (c - '0');
			continue;
		}
		/* Keep only the first parameter; that is the key code. */
		if (c == ';')
		{
			if (firstParam && inNumber) code = current;
			firstParam = false;
			current = 0;
			inNumber = false;
			continue;
		}
		/* 0x40-0x7E is a CSI final byte and ends the sequence. */
		if (c >= 0x40 && c <= 0x7E)
		{
			if (firstParam && inNumber) code = current;
			return mapCsi(c, code);
		}
	}

	return KEY_NONE;
}
#endif

#pragma endregion

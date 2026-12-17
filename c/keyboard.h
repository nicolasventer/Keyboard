#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

static struct termios oldt;
#endif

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

void keyboard_cleanup(void)
{
#ifndef _WIN32
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif
}

bool key_pressed(void)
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

int get_key(void)
{
#ifdef _WIN32
	return _getch();
#else
	unsigned char c;

	if (read(STDIN_FILENO, &c, 1) == 1) return c;

	return -1;
#endif
}

bool get_key_if_pressed(int* key)
{
	if (!key_pressed()) return false;
	*key = get_key();
	return true;
}

#endif // KEYBOARD_H
#include <ncurses.h>
#include "card.hpp"

int main() {
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);

	Flashcard app("cards.txt");
	app.load();
	app.run();

	endwin();
	return 0;
}


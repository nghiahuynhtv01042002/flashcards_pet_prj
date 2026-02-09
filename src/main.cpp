#include <ncurses.h>
#include "model/card.hpp"
#include "core/FlashcardApp.hpp"
int main() {
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);

	FlashcardApp app("cards.txt");
	app.run();

	endwin();
	return 0;
}


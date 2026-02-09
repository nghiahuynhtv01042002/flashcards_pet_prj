#include "ui/NcursesUI.hpp"
#include <ncurses.h>
#include <string>
#include <vector>
int NcursesUI::drawMenu(const std::string& title,
	const std::vector<std::string>& choices)
{
	int highlight = 0;

	while (true) {
		clear();
		mvprintw(2, (COLS - title.size()) / 2, "%s", title.c_str());

		for (size_t i = 0; i < choices.size(); i++) {
			if ((int)i == highlight) {
				attron(A_REVERSE);
				mvprintw(4 + i, 4, " > %s ", choices[i].c_str());
				attroff(A_REVERSE);
			} else {
				mvprintw(4 + i, 4, "   %s ", choices[i].c_str());
			}
		}

		refresh();
		int c = getch();

		switch (c) {
			case KEY_UP:
				highlight = (highlight == 0) ? choices.size() - 1 : highlight - 1;
				break;
			case KEY_DOWN:
				highlight = (highlight == (int)choices.size() - 1) ? 0 : highlight + 1;
				break;
			case 10: // Enter
				return highlight;
		}
	}
}

std::string NcursesUI::getInput(const char* prompt) {
	char buf[256];
	mvprintw(LINES -1 , 2, "%s", prompt);
	echo();
	curs_set(1);
	refresh();
	getnstr(buf, 255);
	noecho();
	curs_set(0);
	return std::string(buf);
}

std::string NcursesUI::getInput(int row, const char* prompt) {
	char buf[256];
	mvprintw(row, 2, "%s", prompt);
	echo();
	curs_set(1);
	refresh();
	getnstr(buf, 255);
	noecho();
	curs_set(0);
	return std::string(buf);
}

std::string NcursesUI::getInput(int row,int col , const char* prompt) {
	char buf[256];
	mvprintw(row, col, "%s", prompt);
	echo();
	curs_set(1);
	refresh();
	getnstr(buf, 255);
	noecho();
	curs_set(0);
	return std::string(buf);
}

int  NcursesUI::getChar() {
	return getch();
}


void NcursesUI::message(const std::string& msg) {
	mvprintw(LINES -1 ,COLS, "%s", msg.c_str());
	refresh();
	
}
void NcursesUI::message(int line, int col,const std::string& msg) {
	mvprintw(line, col, "%s", msg.c_str());
	refresh();
}
void NcursesUI::clearScreen() {
	clear();
	refresh();
}

void NcursesUI::refreshScreen() {
	refresh();
}

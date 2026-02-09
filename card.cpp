#include "card.hpp"
#include <cstring>
#include <ncurses.h>
#include <fstream>
#include <sstream>
#include <cctype>


Flashcard::Flashcard(const std::string& db) : db_file(db) {}

void Flashcard::load() {
	cards.clear();
	std::ifstream file(db_file);
	std::string line;

	while (std::getline(file, line)) {
		std::stringstream ss(line);
		Card c;
		std::getline(ss, c.word, '|');
		std::getline(ss, c.meaning);
		if (!c.word.empty())
			cards.push_back(c);
	}
}

void Flashcard::save() const {
	std::ofstream file(db_file);
	for (const auto& card : cards) {
		bool has_alnum =  false;
		for (const auto& c: card.word) {
			if (std::isalnum(c)) {
				has_alnum = true;
			}
		}
		if (has_alnum) {
			file << card.word << "|" << card.meaning << "\n";
		}
	}
}

int Flashcard::menu(const std::vector<std::string>& choices) {
	int highlight = 0;
	std::string menu_title = "=== FLASHCARD MENUCONFIG ===";

	while (true) {
		clear();
		mvprintw(2, (COLS - menu_title.size()) / 2, "%s", menu_title.c_str());

		for (size_t i = 0; i < choices.size(); i++) {
			if (i == (size_t)highlight) {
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
			case 10:
				return highlight;
		}
	}
}

void Flashcard::run() {
	std::vector<std::string> choices = {
		"Study", "Add Card", "Edit Card", "Delete Card", "Exit"
	};

	while (true) {
		int choice = menu(choices);
		switch (choice) {
			case 0: study(); break;
			case 1: add(); break;
			case 2: edit(); break;
			case 3: remove(); break;
			case 4: return;
		}
	}
}

std::string Flashcard::input(int row, const char* prompt) {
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

void Flashcard::study() {
	clear();
	if (cards.empty()) {
		mvprintw(2, 2, "Empty deck! Press any key...");
		getch();
		return;
	}
	mvprintw(2, 2, "Study Mode");
	std::vector<std::string> choices = {
		"Flash cards", "List pair", "Practice", "Back"
	};
	int mod = menu(choices);
	if (mod == 0) {
		for (auto& c : cards) {
			clear();
			mvprintw(2, 2, "WORD: %s", c.word.c_str());
			mvprintw(10, 2, "[Enter] Show meaning | [Any] Next");
			refresh();
			if (getch() == 10) {
				mvprintw(4, 2, "MEANING: %s", c.meaning.c_str());
				refresh();
				getch();
			}
		}
	}
}

void Flashcard::add() {
	clear();
	Card c;
	c.word = input(2, "Enter Word: ");
	bool has_alnum_word = false;
	for (unsigned char ch : c.word) {
		if (std::isalnum(ch)) {
			has_alnum_word = true;
			break;
		}
	}
	if (!has_alnum_word) {
		mvprintw(4, 2, "Invalid word! Press any key...");
		getch();
	}
	c.meaning = input(6, "Enter Meaning: ");
	
	bool has_alnum_meaning = false;
	for (unsigned char ch : c.meaning) {
		if (std::isalnum(ch)) {
			has_alnum_meaning = true;
			break;
		}
	}

	if (!has_alnum_meaning) {
		mvprintw(8, 2, "Invalid meaning! Press any key...");
		getch();
		return;
	}
	cards.push_back(c);
	save();
}



void Flashcard::edit() {
	if (cards.empty()) return;

	std::vector<std::string> list;
	for (auto& c : cards) list.push_back(c.word);
	list.push_back("Back");

	int idx = menu(list);
	if (idx < (int)cards.size()) {
		clear();
		mvprintw(2, 2, "Editing Card: %s", cards[idx].word.c_str());
		int mod = menu({"Edit Word", "Edit Meaning","Edit Word and Meaning","Back"});
		clear();
		if (mod == 0) {
			cards[idx].word = input(4, "New word: ");
		} else if (mod == 1) {
			cards[idx].meaning = input(6, "New meaning: ");
		} else if (mod == 2) {
			cards[idx].word = input(4, "New word: ");
			cards[idx].meaning = input(6, "New meaning: ");
		}
		save();
	}
}

void Flashcard::remove() {
	if (cards.empty()) return;

	std::vector<std::string> list;
	for (auto& c : cards) list.push_back(c.word);
	list.push_back("Back");

	int idx = menu(list);
	if (idx < (int)cards.size()) {
		cards.erase(cards.begin() + idx);
		save();
	}
}


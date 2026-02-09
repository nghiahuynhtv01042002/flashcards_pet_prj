#include "action/AddAction.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"
#include "model/card.hpp"

const char* AddAction::name() const{
	return "Add Card";
}

void AddAction::run(Deck& deck, NcursesUI& ui){
	ui.clearScreen();
	Card c;
	c.word = ui.getInput(2, "Enter Word: ");
	bool has_alnum_word = false;
	for (unsigned char ch : c.word) {
		if (std::isalnum(ch)) {
			has_alnum_word = true;
			break;
		}
	}
	if (!has_alnum_word) {
		ui.message(4, 2, "Invalid word! Press any key...");
		ui.getChar();
	}
	c.meaning = ui.getInput(6, "Enter Meaning: ");
	
	bool has_alnum_meaning = false;
	for (unsigned char ch : c.meaning) {
		if (std::isalnum(ch)) {
			has_alnum_meaning = true;
			break;
		}
	}

	if (!has_alnum_meaning) {
		ui.message(8, 2, "Invalid meaning! Press any key...");
		ui.getChar();
		return;
	}
	deck.cards().push_back(c);
	deck.save();
}

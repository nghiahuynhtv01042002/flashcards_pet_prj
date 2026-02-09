#include "action/DeleteAction.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"


const char* DeleteAction::name() const {
	return "Delete Card";
}

void DeleteAction::run(Deck& deck, NcursesUI& ui) {
	if (deck.cards().empty()) {
		ui.message("Empty deck!");
		return;
	}

	for (auto& c : deck.cards()) {
		ui.message("WORD: " + c.word);
		// logic study ở đây
	}
}
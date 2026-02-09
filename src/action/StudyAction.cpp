#include "action/StudyAction.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

const char* StudyAction::name() const  {
	return "Study";
}

void StudyAction::run(Deck& deck, NcursesUI& ui)  {
	if (deck.cards().empty()) {
		ui.message("Empty deck!");
		return;
	}

	for (auto& c : deck.cards()) {
		ui.message("WORD: " + c.word);
		// logic study ở đây
	}
}


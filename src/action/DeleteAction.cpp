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

	std::vector<std::string> list;
	for (auto& c : deck.cards()) list.push_back(c.word);
	list.push_back("Back");

	int idx = ui.drawMenu("Delete Card",list);
	if (idx < (int)deck.cards().size()) {
		deck.cards().erase(deck.cards().begin() + idx);
		deck.save();
	}
}
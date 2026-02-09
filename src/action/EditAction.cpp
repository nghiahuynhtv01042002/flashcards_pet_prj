#include "action/EditAction.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

const char* EditAction::name() const {
	return "Edit Card";
}

void EditAction::run(Deck& deck, NcursesUI& ui) {
	if (deck.cards().empty()) {
		ui.message("Empty deck!");
		return;
	}

	std::vector<std::string> list;
	for (auto& c : deck.cards()) list.push_back(c.word);
	list.push_back("Back");

	int idx = ui.drawMenu("Edit Card", list);
	if (idx < (int)deck.cards().size()) {
		ui.clearScreen();
		ui.message(2, 2, "Editing Card: " + deck.cards()[idx].word);
		int mod = ui.drawMenu("Edit Options", {"Edit Word", "Edit Meaning","Edit Word and Meaning","Back"});
		ui.clearScreen();
		if (mod == 0) {
			deck.cards()[idx].word = ui.getInput(4, "New word: ");
		} else if (mod == 1) {
			deck.cards()[idx].meaning = ui.getInput(6, "New meaning: ");
		} else if (mod == 2) {
			deck.cards()[idx].word = ui.getInput(4, "New word: ");
			deck.cards()[idx].meaning = ui.getInput(6, "New meaning: ");
		}
		deck.save();
	}
}


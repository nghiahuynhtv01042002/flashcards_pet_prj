#include "action/Action.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

class AddAction : public Action {
public:
	const char* name() const override {
		return "Add Card";
	}

	void run(Deck& deck, NcursesUI& ui) override {
		if (deck.cards().empty()) {
			ui.message("Empty deck!");
			return;
		}

		for (auto& c : deck.cards()) {
			ui.message("WORD: " + c.word);
			// logic study ở đây
		}
	}
};
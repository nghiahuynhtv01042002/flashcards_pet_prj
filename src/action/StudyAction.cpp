#include "action/StudyAction.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

const char* StudyAction::name() const  {
	return "Study";
}

void StudyAction::run(Deck& deck, NcursesUI& ui)  {
	ui.clearScreen();
	if (deck.cards().empty()) {
		ui.message("Empty deck!");
		ui.getInput("press any key to continue...");
		return;
	}
	
	ui.message(2, 2, "Study Mode");
	std::vector<std::string> choices = {
		"Flash cards", "List pair", "Practice", "Back"
	};
	
	int choice = ui.drawMenu("Study Options", choices);
	ui.refreshScreen();
	switch (choice) {
		case 0:
			// Flash cards logic here
			ui.getInput("Not implemented yet!");
			ui.refreshScreen();
			break;
		case 1:
			// List pair logic here
			ui.getInput("Not implemented yet!");
			ui.refreshScreen();
			break;
		case 2:
			// Practice logic here
			ui.getInput("Not implemented yet!");
			ui.refreshScreen();
			break;
		case 3:
			return; // Back
	}
	
}


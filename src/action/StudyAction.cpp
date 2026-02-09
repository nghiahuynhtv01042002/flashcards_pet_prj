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
			flashCards(deck, ui);
			break;
		case 1:
			// List pair logic here
			listPairs(deck, ui);
			break;
		case 2:
			// Practice logic here
			practice(deck, ui);
			break;
		case 3:
			return; // Back
	}
	
}

void StudyAction::flashCards(Deck& deck, NcursesUI& ui) {
	for (auto& c : deck.cards()) {
		ui.clearScreen();;
		ui.message(2, 2, "WORD: " + c.word);
		ui.message(10, 2, "[Enter] Show meaning | [Any] Next");
		ui.refreshScreen();
		if (ui.getChar() == 10) {
			ui.message(4, 2, "MEANING: " + c.meaning);
			ui.refreshScreen();
			ui.getChar();
		}
	}
}

void StudyAction::listPairs(Deck& deck, NcursesUI& ui) {
	if (deck.cards().empty()) {
		ui.message("Empty deck!");
		return;
	}
	std::vector<std::string> list;
	for (auto& c : deck.cards()) {
		std::string category = "WORD: " + c.word + " - MEANING: " + c.meaning;
		list.push_back(category);
	}
	
	ui.drawMenu("List Pairs", list);
	ui.getChar();
	return;
}
Deck& dummy_func(Deck& deck) {
	return deck;
}

void StudyAction::practice(Deck& deck, NcursesUI& ui) {
	dummy_func(deck);
	ui.getInput("Not implemented yet!");
	ui.refreshScreen();
}
#include "action/StudyAction.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"
#include <algorithm>
#include <random>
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
	auto& cards = deck.cards();
	if (cards.empty()) return;

	int i = 0;
	bool showMeaning = false;

	while (true) {
		ui.clearScreen();
		ui.message(2, 2, "CARD " + std::to_string(i + 1) + "/" + std::to_string(cards.size()));
		ui.message(4, 2, "WORD: " + cards[i].word);

		if (showMeaning) {
			ui.message(6, 2, "MEANING: " + cards[i].meaning);
		}
		ui.message(10, 2,"[Enter] Show/Hide | (<-/p) Prev | (->/n) Next | (q) Quit");
		ui.refreshScreen();
		int ch = ui.getChar();
		if (ch == 'q') {
			break;
		} 
		else if (ch == 10) { // Enter
			showMeaning = !showMeaning;
		} 
		else if (ch == KEY_RIGHT || ch == 'n') {
			if (i < (int)cards.size() - 1) {
				i++;
				showMeaning = false;
			}
		} 
		else if (ch == KEY_LEFT || ch == 'p') {
			if (i > 0) {
				i--;
				showMeaning = false;
			}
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

void StudyAction::practice(Deck& deck, NcursesUI& ui) {
	auto& cards = deck.cards();
	if (cards.empty()) return;

	std::vector<int> indices(cards.size());
	for (int i = 0; i < (int)cards.size(); ++i)
		indices[i] = i;

	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(indices.begin(), indices.end(), g);

	int score = 0;
	int total = indices.size();

	for (int turn = 0; turn < total; ++turn) {
		const auto& card = cards[indices[turn]];

		ui.clearScreen();
		ui.message(2, 2, "Practice Mode");
		ui.message(4, 2, "Question " +
			std::to_string(turn + 1) + "/" +
			std::to_string(total));
		ui.message(6, 2, "WORD: " + card.word);

		std::string answer = ui.getInput("Your meaning: ");

		size_t pos = answer.find_first_not_of(" \t\n\r");
		if (pos != std::string::npos)
			answer.erase(0, pos);
		else
			answer.clear();

		ui.clearScreen();
		if (answer == card.meaning) {
			score++;
			ui.message(4, 2, "Correct");
		} else {
			ui.message(4, 2, "Wrong");
			ui.message(6, 2, "Correct meaning: " + card.meaning);
		}

		ui.message(10, 2, "Press any key to continue...");
		ui.getChar();
	}

	ui.clearScreen();
	ui.message(4, 2, "Practice Finished");
	ui.message(6, 2, "Score: " +
		std::to_string(score) + "/" +
		std::to_string(total));
	ui.message(10, 2, "Press any key to return...");
	ui.getChar();
}
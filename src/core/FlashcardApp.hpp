#pragma once
#include "action/Action.hpp"
#include "model/deck.hpp"
#include "ui/NcursesUI.hpp"
#include <vector>
#include <memory>
class FlashcardApp {
public:
	FlashcardApp(const std::string& db);

	void run();

private:
	Deck deck;
	NcursesUI ui;
	std::vector<std::unique_ptr<Action>> actions;
};

#include "core/FlashcardApp.hpp"
#include "action/Action.hpp"
#include "action/AddAction.hpp"
#include "action/EditAction.hpp"
#include "action/DeleteAction.hpp"
#include "action/StudyAction.hpp"

FlashcardApp::FlashcardApp(const std::string& db) : deck(db) {
	// load deck
	// deck.load();
	// register actions
	actions.push_back(std::make_unique<AddAction>());
	actions.push_back(std::make_unique<EditAction>());
	actions.push_back(std::make_unique<DeleteAction>());
	actions.push_back(std::make_unique<StudyAction>());
}
void FlashcardApp::run() {
	while (true) {
		std::vector<std::string> actionNames;
		for (const auto& action : actions) {
			actionNames.push_back(action->name());
		}
		actionNames.push_back("Exit");
		int choice = ui.drawMenu("=== FLASHCARD MENU ===", actionNames);
		if (choice == (int)actions.size()) {
			break; // Exit selected
		} else if (choice >= 0 && choice < (int)actions.size()) {
			actions[choice]->run(deck, ui);
		}
	}
}



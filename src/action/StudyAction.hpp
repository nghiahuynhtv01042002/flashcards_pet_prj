#pragma once

#include "action/Action.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

class StudyAction : public Action {
public:
	~StudyAction() = default;
	const char* name() const  ;
	void run(Deck& deck, NcursesUI& ui) ;
private:
	void flashCards(Deck& deck, NcursesUI& ui);
	void listPairs(Deck& deck, NcursesUI& ui);
	void practice(Deck& deck, NcursesUI& ui);
};

#pragma once

#include "action/Action.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

class StudyAction : public Action {
public:
public:
	~StudyAction() = default;
	const char* name() const  ;
	void run(Deck& deck, NcursesUI& ui) ;
};

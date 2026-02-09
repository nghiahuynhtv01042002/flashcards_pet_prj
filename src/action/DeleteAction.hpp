#pragma once
#include "action/Action.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

class DeleteAction : public Action {
public:
public:
	~DeleteAction() = default;
	const char* name() const ;
	void run(Deck& deck, NcursesUI& ui) ;
};
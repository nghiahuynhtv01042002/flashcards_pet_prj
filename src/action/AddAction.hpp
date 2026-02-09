#pragma once
#include "action/Action.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

class AddAction : public Action {
public:
	~AddAction() = default;
	const char* name() const;
	void run(Deck& deck, NcursesUI& ui);
};
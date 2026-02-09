#pragma once

#include "action/Action.hpp"
#include <ncurses.h>
#include <string>
#include "model/deck.hpp"

class EditAction : public Action {
public:
public:
	~EditAction() = default;
	const char* name() const;
	void run(Deck& deck, NcursesUI& ui);
};
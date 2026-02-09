#pragma once
#include "model/deck.hpp"
#include "ui/NcursesUI.hpp"
#include <memory>
class Action {
public:
	virtual ~Action() = default;
	virtual const char* name() const = 0;
	virtual void run(Deck& deck, NcursesUI& ui) = 0;
};

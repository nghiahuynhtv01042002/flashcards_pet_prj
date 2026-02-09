#pragma once
#include <vector>
#include <string>
#include "model/card.hpp"
#include <sstream>
#include <fstream>
class Deck {
public:
	void load(const std::string& file);
	void save(const std::string& file) const;

	std::vector<Card>& cards();
	const std::vector<Card>& cards() const;

private:
	std::vector<Card> _cards;
};

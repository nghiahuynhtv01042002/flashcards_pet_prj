#pragma once
#include <vector>
#include <string>
#include "model/card.hpp"
#include <sstream>
#include <fstream>
class Deck {
public:
	Deck(const std::string& file);
	void load();
	void save() const;
	const std::string& file();
	std::vector<Card>& cards();
	const std::vector<Card>& cards() const;
	const std::string& file() const;
private:

	std::vector<Card> _cards;
	std::string _file;
};

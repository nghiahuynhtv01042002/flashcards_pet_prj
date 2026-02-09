#include "model/deck.hpp"
#include <fstream>
#include <sstream>
#include <cctype>

void Deck::load(const std::string& file) {
    _cards.clear();
    std::ifstream fs(file);
    std::string line;

    while (std::getline(fs, line)) {
        std::stringstream ss(line);
        Card c;
        std::getline(ss, c.word, '|');
        std::getline(ss, c.meaning);
        if (!c.word.empty())
            _cards.push_back(c);
    }
}

void Deck::save(const std::string& file) const {
    std::ofstream fs(file);
    for (const auto& card : _cards) {
        bool has_alnum = false;
        for (unsigned char ch : card.word) {
            if (std::isalnum(ch)) {
                has_alnum = true;
                break;
            }
        }
        if (has_alnum) {
            fs << card.word << "|" << card.meaning << "\n";
        }
    }
}

std::vector<Card>& Deck::cards() {
	return _cards;
}

const std::vector<Card>& Deck::cards() const {
	return _cards;
}
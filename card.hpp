#ifndef FLASHCARD_H
#define FLASHCARD_H

#include <vector>
#include <string>

struct Card {
	std::string word;
	std::string meaning;
};

class Flashcard {
public:
	explicit Flashcard(const std::string& db);

	void load();
	void save() const;
	void run();

private:
	std::vector<Card> cards;
	std::string db_file;

	int menu(const std::vector<std::string>& choices);
	std::string input(int row, const char* prompt);
	void study();
	void add();
	void edit();
	void remove();
};

#endif


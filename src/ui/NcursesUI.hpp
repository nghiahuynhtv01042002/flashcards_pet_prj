#pragma once
#include "ui/UI.hpp"
#include <string>
#include <vector>
class NcursesUI : public UI {
public:
	int drawMenu(const std::string& title, const std::vector<std::string>& choices);
	std::string getInput(const char* prompt);
	std::string getInput(int row, const char* prompt);
	std::string getInput(int row, int col, const char* prompt);
	void getChar();
	void message(const std::string& msg);
	void message(int line, int col,const std::string& msg);
	void clearScreen();
	void refreshScreen();
};

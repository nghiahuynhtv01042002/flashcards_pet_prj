#pragma once
#include "ui/UI.hpp"
#include <string>
#include <vector>
class NcursesUI : public UI {
public:
	int drawMenu(const std::string& title, const std::vector<std::string>& choices);
	std::string getInput(int row, const char* prompt);
	void message(const std::string& msg);
	void message(int line, int col,const std::string& msg);
	void clearScreen();
};

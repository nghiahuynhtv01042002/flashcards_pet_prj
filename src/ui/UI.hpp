#pragma once
#include <string>
#include <vector>
class UI {
public:
	virtual int drawMenu(const std::string& title, const std::vector<std::string>& choices) = 0;
	virtual std::string getInput(int row, const char* prompt) = 0;
	virtual void message(const std::string& msg) = 0;
	void message(int line, int col,const std::string& msg);
	virtual void clearScreen() = 0;;
};

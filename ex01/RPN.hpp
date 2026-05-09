#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <string>
#include <limits>

class Rpn
{
	private:
		std::stack<long> rpnStack;
		const std::string expression;
		int spaceFlag;
	public:
		Rpn();
		Rpn(const std::string str);
		Rpn(const Rpn &obj);
		Rpn& operator =(const Rpn &obj);
		~Rpn();
		int calcule();
	private:
		int pushDigit(char c);
		int handleOperation(char c);
};

#endif


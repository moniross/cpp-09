#include "RPN.hpp"

Rpn::Rpn() : expression("")
{
	spaceFlag = -1;
}

Rpn::Rpn(const std::string str) : expression(str)
{
	spaceFlag = -1;
}

Rpn::Rpn(const Rpn &obj) : expression(obj.expression)
{
	rpnStack = obj.rpnStack;
	spaceFlag = obj.spaceFlag;
}

Rpn& Rpn::operator =(const Rpn &obj)
{
	if (this != &obj)
	{
		rpnStack = obj.rpnStack;
		spaceFlag = obj.spaceFlag;
	}
	return *this;
}

Rpn::~Rpn()
{
}

int Rpn::pushDigit(char c)
{
	if (spaceFlag == 0)
	{
		std::cout << "Error" << std::endl;
		return (1);
	}
	int nb = c - '0';
	rpnStack.push(nb);
	spaceFlag = 0;
	return 0;
}

int Rpn::handleOperation(char c)
{
	if (spaceFlag == 0)
	{
		std::cout << "Error" << std::endl;
		return (1);
	}
	spaceFlag = 0;
	if (rpnStack.size() < 2)
	{
		std::cout << "Error" << std::endl;
		return (1);
	}
	int nb1 = rpnStack.top();
	rpnStack.pop();
	int nb2 = rpnStack.top();
	rpnStack.pop();
	long long res;
	switch (c)
	{
		case '+': res = static_cast<long long>(nb2) + nb1; break;
		case '-': res = static_cast<long long>(nb2) - nb1; break;
		case '*': res = static_cast<long long>(nb2) * nb1; break;
		case '/':
			if (nb1 == 0)
			{
				std::cout << "Error" << std::endl;
				return 1;
			}
			res = static_cast<long long>(nb2) / nb1;
			break;
	}
	if (res < std::numeric_limits<int>::min() || res > std::numeric_limits<int>::max())
	{
		std::cout << "Error" << std::endl;
		return 1;
	}
	rpnStack.push(res);
	return 0;
}

int Rpn::calcule()
{
	if (expression.empty())
	{
		std::cout << "Error: empty argument" << std::endl;
		return (1);
	}
	for (size_t i = 0; i < expression.length(); i++)
	{
		char c = expression[i];
		if (isdigit(c))
		{
			if (pushDigit(c) == 1)
				return 1;
		}
		else if (c == '+' || c == '-' || c == '*' || c == '/')
		{
			if (handleOperation(c) == 1)
				return 1;
		}
		else if (c == ' ')
		{
			spaceFlag = 1;
			continue;
		}
		else
		{
			std::cout << "Error" << std::endl;
			return (1);
		}
	}
	if (rpnStack.size() != 1)
	{
		std::cout << "Error" << std::endl;
		return (1);
	}
	std::cout << rpnStack.top() << std::endl;
	return 0;
}

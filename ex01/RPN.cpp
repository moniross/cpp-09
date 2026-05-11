#include "RPN.hpp"

Rpn::Rpn() : spaceFlag(-1)
{
}

Rpn::Rpn(const std::string str) : expression(str), spaceFlag(-1)
{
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
		std::cerr << "Error" << std::endl;
		return (1);
	}
	spaceFlag = 0;
	long nb = c - '0';
	rpnStack.push(nb);
	return 0;
}

static void add(long a, long b, long &res)
{
	if ((b > 0 && a > std::numeric_limits<long>::max() - b) ||
		(b < 0 && a < std::numeric_limits<long>::min() - b))
		throw std::runtime_error("Error");
	res = a + b;
}

static void sub(long a, long b, long &res)
{
	if ((b > 0 && a < std::numeric_limits<long>::min() + b) ||
		(b < 0 && a > std::numeric_limits<long>::max() + b))
		throw std::runtime_error("Error");
	res = a - b;
}

static void mul(long a, long b, long &res)
{
	if (a != 0 && b != 0)
	{
		if (a > std::numeric_limits<long>::max() / b ||
			a < std::numeric_limits<long>::min() / b)
			throw std::runtime_error("Error");
	}
	res = a * b;
}

static void div(long a, long b, long &res)
{
	if (b == 0)
		throw std::runtime_error("Error");
	if (a == std::numeric_limits<long>::min() && b == -1)
		throw std::runtime_error("Error");
	res = a / b;
}

int Rpn::handleOperation(char c)
{
	if (spaceFlag == 0)
		throw std::runtime_error("Error");
	spaceFlag = 0;
	if (rpnStack.size() < 2)
		throw std::runtime_error("Error");
	long b = rpnStack.top();
	rpnStack.pop();
	long a = rpnStack.top();
	rpnStack.pop();
	long res;
	switch (c)
	{
		case '+':
			add(a, b, res); break;
		case '-':
			sub(a, b, res); break;
		case '*':
			mul(a, b, res); break;
		case '/':
			div(a, b, res); break;
	}
	rpnStack.push(res);
	return 0;
}

int Rpn::calcule()
{
	if (expression.empty())
	{
		std::cerr << "Error: empty argument" << std::endl;
		return (1);
	}
	for (size_t i = 0; i < expression.length(); i++)
	{
		char c = expression[i];
		if (std::isdigit(c))
		{
			if (pushDigit(c) == 1)
				return 1;
		}
		else if (c == '+' || c == '-' || c == '*' || c == '/')
		{
			try
			{
				handleOperation(c);
			}
			catch(const std::exception &e)
			{
				std::cout << e.what() << std::endl;
				return 1;
			}
		}
		else if (c == ' ')
		{
			spaceFlag = 1;
			continue;
		}
		else
		{
			std::cerr << "Error" << std::endl;
			return (1);
		}
	}
	if (rpnStack.size() != 1)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	std::cout << rpnStack.top() << std::endl;
	return 0;
}

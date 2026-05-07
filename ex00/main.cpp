#include "BitcoinExchange.hpp"

int main(int argc, char **argv)
{
	try
	{
		if (argc != 2)
			throw std::runtime_error("Error: could not open file.");
		BitcoinExchange obj(argv[1]);
		obj.readData();
		obj.readInput();
	}
	catch(const std::exception& e)
	{
		std::cout << e.what() << std::endl;
		return 1;
	}
	return 0;
}

// understand upper bound deeply how it work under the hood
// handle leap year  year % 400 = 0 || (year % 4 = 0 && year %10 != 0)

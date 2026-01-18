#include "BitcoinExchange.hpp"

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cout << "Error: could not open file." << std::endl;
		return (1);
	}
	BitcoinExchange obj(argv[1]);
	if (obj.readData() == 1)
		return 1;
	if (obj.readInput() == 1)
		return 1;
	return 0;
}

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <cctype>

class BitcoinExchange
{
	private:
		std::map<std::string, double> data;
		const std::string inputFile;
	public:
		BitcoinExchange();
		BitcoinExchange(const std::string str);
		BitcoinExchange(const BitcoinExchange &obj);
		BitcoinExchange& operator= (const BitcoinExchange &obj);
		~BitcoinExchange();
		int readInput();
		int readData();
};

#endif

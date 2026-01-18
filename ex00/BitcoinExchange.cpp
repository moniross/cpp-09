#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() : inputFile("")
{
}

BitcoinExchange::BitcoinExchange(const std::string str) : inputFile(str)
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &obj)
{
	data = obj.data;
}

BitcoinExchange& BitcoinExchange::operator= (const BitcoinExchange &obj)
{
	if (this != &obj)
	{
		data = obj.data;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

int haveSpaces(std::string &str)
{
	for (size_t i = 0; i < str.length(); i++)
	{
		if (isspace(str[i]))
			return 1;
	}
	return 0;
}

int parseDate(std::string &date)
{
	std::stringstream ss(date);
	std::string yearString;
	std::string monthString;
	std::string dayString;

	int year;
	int month;
	int day;
	if (haveSpaces(date))
	{
		std::cout << "Error: invalid date, extra spaces." << std::endl;
		return 0;
	}
	if (!std::getline(ss, yearString, '-'))
	{
		std::cout << "Error: invalid date." << std::endl;
		return 0;
	}
	if (!std::getline(ss, monthString, '-'))
	{
		std::cout << "Error: invalid date." << std::endl;
		return 0;
	}
	if (!std::getline(ss, dayString))
	{
		std::cout << "Error: invalid date." << std::endl;
		return 0;
	}
	std::stringstream ssYear(yearString);
	std::stringstream ssMonth(monthString);
	std::stringstream ssDay(dayString);


	ssYear >> year;
	ssMonth >> month;
	ssDay >> day;

	if (ssYear.fail() || year <= 0)
	{
		std::cout << "Error: invalid date." << std::endl;
		return 0;
	}
	if (ssMonth.fail() || month <= 0 || month > 12)
	{
		std::cout << "Error: invalid date." << std::endl;
		return 0;
	}
	if (ssDay.fail() || !ssDay.eof() || day <= 0 || day > 31)
	{
		std::cout << "Error: invalid date." << std::endl;
		return 0;
	}
	return 1;
}

int BitcoinExchange::readInput()
{
	std::ifstream input(inputFile.c_str());
	if(!input.is_open() || inputFile.empty())
	{
		std::cout << "Error: cannot open file or empty file" << std::endl;
		return (1);
	}
	std::string line;
	std::string date;
	std::string ValueString;
	double value;

	if (data.empty()) {
		std::cout << "Error: data.csv is empty!" << std::endl;
		return 1;
	}
	int firstLine = 0;
	while (std::getline(input, line))
	{
		if (firstLine == 0 && line == "date | value")
		{
			firstLine = 1;
			continue;
		}
		firstLine = 1;
		size_t pos = line.find('|');
		if (pos == std::string::npos || pos == 0)
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		date = line.substr(0, pos - 1);
		std::string firstSpace = line.substr(pos - 1, 1);
		std::string secondSpace = line.substr(pos + 1, 1);
		if (firstSpace != " " || secondSpace != " ")
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		ValueString = line.substr(pos + 2);
		if (haveSpaces(ValueString))
		{
			std::cout << "Error: bad input, extra spaces => " << line << std::endl;
			continue;
		}
		std::stringstream ss(ValueString);
		ss >> value;
		if (ss.fail() || !ss.eof())
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (value < 0 )
		{
			std::cout << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000)
		{
			std::cout << "Error: too large a number." << std::endl;
			continue;
		}
		if (!parseDate(date))
			continue;
		std::map<std::string, double>::iterator it = data.upper_bound(date);
		if (it != data.begin())
			--it;
		double dataValue = it->second;
		std::cout << date << " => " << dataValue * value << std::endl;
	}
	input.close();
	return (0);
}

int BitcoinExchange::readData()
{
	std::ifstream input("data.csv");
	if(!input.is_open())
	{
		std::cout << "Error: cannot open file" << std::endl;
		return (1);
	}
	std::string line;
	std::string date;
	std::string RateString;
	double rate;
	std::getline(input, line);
	while (std::getline(input, line))
	{
		std::stringstream ss(line);
		if (!std::getline(ss, date, ','))
			continue;
		if (!std::getline(ss, RateString))
			continue;
		std::stringstream(RateString) >> rate;
		data[date] = rate;
	}
	input.close();
	return (0);
}


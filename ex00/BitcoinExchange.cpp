#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{}

BitcoinExchange::BitcoinExchange(const std::string str) : inputFile(str)
{}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &obj)
: data(obj.data), inputFile(obj.inputFile) 
{}

BitcoinExchange& BitcoinExchange::operator= (const BitcoinExchange &obj)
{
	if (this != &obj)
	{
		data = obj.data;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange()
{}

int haveSpaces(std::string &str)
{
	for (size_t i = 0; i < str.length(); i++)
	{
		if (isspace(str[i]))
			return 1;
	}
	return 0;
}

bool checkMonthRange(int year, int month, int day)
{
	if (year <= 0 || month <= 0 || month > 12 || day <= 0 || day > 31)
		return false;
	bool isLeap = false;
	if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
		isLeap = true;
	int range;
	if (month == 2)
		range = isLeap ? 29 : 28;
	else if (month < 8)
	{
		range = 31;
		if (month % 2 == 0 )
			range = 30;
	}
	else
	{
		range = 30;
		if (month % 2 == 0 )
			range = 31;
	}
	return day <= range;
}


bool parseDate(std::string &date)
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
		return false;
	}
	if (!std::getline(ss, yearString, '-')
		|| !std::getline(ss, monthString, '-')
		|| !std::getline(ss, dayString))
	{
		std::cout << "Error: invalid date." << std::endl;
		return false;
	}
	std::stringstream ssYear(yearString);
	std::stringstream ssMonth(monthString);
	std::stringstream ssDay(dayString);

	ssYear >> year;
	ssMonth >> month;
	ssDay >> day;

	if (ssYear.fail() || !ssYear.eof()
		|| ssMonth.fail() || !ssMonth.eof()
		|| ssDay.fail() || !ssDay.eof())
	{
		std::cout << "Error: invalid date." << std::endl;
		return false;
	}
	if (!checkMonthRange(year, month, day))
	{
		std::cout << "Error: invalid date range." << std::endl;
		return false;
	}
	return true;
}

int BitcoinExchange::readInput()
{
	std::ifstream input(inputFile.c_str());
	if(!input.is_open() || inputFile.empty())
		throw std::runtime_error("Error: cannot open file or empty file");
	std::string line;
	std::string date;
	std::string ValueString;
	double value;

	if (data.empty())
		throw std::runtime_error("Error: data.csv is empty!");
	std::getline(input, line);
	if (line != "date | value")
		std::cout << "Error: missing or invalid header in input file." << line << std::endl;
	while (std::getline(input, line))
	{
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
		std::cout << date << " => " << value * it->second << std::endl;
	}
	input.close();
	return (0);
}

int BitcoinExchange::readData()
{
	std::ifstream input("data.csv");
	if(!input.is_open())
		throw std::runtime_error("Error: cannot open data file");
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

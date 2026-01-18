#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include <sstream>
#include <limits>
#include <utility>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <exception>

class PmergeMe
{
	private:
		std::vector<int> ve;
		std::deque<int> de;
	public:
		PmergeMe();
		PmergeMe(int argc, char **argv);
		PmergeMe(const PmergeMe& obj);
		PmergeMe& operator= (const PmergeMe& obj);
		~PmergeMe();
		void sortVector();
		void sortDeque();
		void handleSorting();
		void mergeInsertion(std::vector<int>& container);
		void mergeInsertion(std::deque<int>& container);
};

#endif

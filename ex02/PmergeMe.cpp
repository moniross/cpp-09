#include "PmergeMe.hpp"


PmergeMe::PmergeMe()
{
	throw std::invalid_argument("Error: no arguments");
}

PmergeMe::PmergeMe(int argc, char **argv)
{
	if (argc < 2)
	{
		throw std::invalid_argument("Error");
	}
	int i = 1;
	long long nb;
	while (i < argc)
	{
		std::stringstream ss(argv[i]);
		ss >> nb;
		if (ss.fail() || !ss.eof() || isspace(argv[i][0]))
		{
			throw std::invalid_argument("Error: bad input");
		}
		if (nb < std::numeric_limits<int>::min() || nb > std::numeric_limits<int>::max())
		{
			throw std::invalid_argument("Error: number out of integer range");
		}
		if (nb < 0)
		{
			throw std::invalid_argument("Error: negative number");
		}
		ve.push_back(nb);
		de.push_back(nb);
		i++;
	}
}

PmergeMe::PmergeMe(const PmergeMe& obj)
{
	ve = obj.ve;
	de = obj.de;
}

PmergeMe& PmergeMe::operator= (const PmergeMe& obj)
{
	if (this != &obj)
	{
		ve = obj.ve;
		de = obj.de;
	}
	return *this;
}

PmergeMe::~PmergeMe()
{
}

int jacobsthal(int nb)
{
	if (nb == 0)
		return 0;
	if (nb == 1)
		return 1;
	return jacobsthal(nb - 1) + 2 * jacobsthal(nb - 2);
}

void PmergeMe::mergeInsertion(std::vector<int>& container)
{
	size_t size = container.size();
	if (size <= 1)
		return;

	int straggler = -1;
	if (size % 2 != 0)
	{
		straggler = container.back();
		container.pop_back();
		size--;
	}
	std::vector<std::pair<int, int> > pairs(size / 2);
	size_t i = 0;
	int j = 0;

	while (i < size)
	{
		if (container[i] >= container[i + 1])
			pairs[j] = std::make_pair(container[i], container[i + 1]);
		else
			pairs[j] = std::make_pair(container[i + 1], container[i]);
		i = i + 2;
		j++;
	}
	std::vector<int> winners;
	std::vector<int> losers;
	for (size_t i = 0; i < size / 2; i++)
	{
		winners.push_back(pairs[i].first);
		losers.push_back(pairs[i].second);
	}
	
	mergeInsertion(winners);
	std::vector<int> mainChain = winners;

	 std::vector<int> pendChain;
	 for (size_t i = 0; i < mainChain.size(); i++)
	 {
		for (size_t j = 0; j < size / 2; j++)
		{
			if ( mainChain[i] == pairs[j].first)
			{
				pendChain.push_back(pairs[j].second);
				break;
			}
		}
	 }

	mainChain.insert(mainChain.begin(), pendChain[0]);
	std::vector<int> jacobsthalSeq;
	int jIndex = 3;
	
	while (jacobsthal(jIndex) < (int)pendChain.size())
	{
		jacobsthalSeq.push_back(jacobsthal(jIndex));
		jIndex++;
	}
	jacobsthalSeq.push_back(jacobsthal(jIndex));
	int insertedIndex = 0;
	for (size_t seqIndex = 0; seqIndex < jacobsthalSeq.size(); seqIndex++)
	{
		int jacobsthalValue = jacobsthalSeq[seqIndex];
		if (jacobsthalValue >= (int)pendChain.size())
			jacobsthalValue = pendChain.size() - 1;
		for (int maxIndex = jacobsthalValue; maxIndex > insertedIndex; maxIndex--)
		{
			int pendValue = pendChain[maxIndex];
			
			int partnerValue = -1;
			for (size_t k = 0; k < size / 2; k++)
			{
				if (pendValue == pairs[k].second)
				{
					partnerValue = pairs[k].first;
					break;
				}
			}
			
			if (partnerValue == -1)
			{
				std::cerr << "Error: partner not found for " << pendValue << std::endl;
				continue;
			}
			std::vector<int>::iterator it = std::find(mainChain.begin(), mainChain.end(), partnerValue);
			if (it == mainChain.end())
			{
				std::cerr << "Error: partner " << partnerValue << " not in mainChain" << std::endl;
				continue;
			}
			std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), it, pendValue);
			mainChain.insert(pos, pendValue);
		}
		insertedIndex = jacobsthalValue;
	}

	if (straggler != -1)
	{
		std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}
	container = mainChain;
}


void PmergeMe::mergeInsertion(std::deque<int>& container)
{
	size_t size = container.size();
	if (size <= 1)
		return;

	int straggler = -1;
	if (size % 2 != 0)
	{
		straggler = container.back();
		container.pop_back();
		size--;
	}
	std::vector<std::pair<int, int> > pairs(size / 2);
	size_t i = 0;
	int j = 0;

	while (i < size)
	{
		if (container[i] >= container[i + 1])
			pairs[j] = std::make_pair(container[i], container[i + 1]);
		else
			pairs[j] = std::make_pair(container[i + 1], container[i]);
		i = i + 2;
		j++;
	}
	std::deque<int> winners;
	std::deque<int> losers;
	for (size_t i = 0; i < size / 2; i++)
	{
		winners.push_back(pairs[i].first);
		losers.push_back(pairs[i].second);
	}
	
	mergeInsertion(winners);
	std::deque<int> mainChain = winners;

	 std::deque<int> pendChain;
	 for (size_t i = 0; i < mainChain.size(); i++)
	 {
		for (size_t j = 0; j < size / 2; j++)
		{
			if ( mainChain[i] == pairs[j].first)
			{
				pendChain.push_back(pairs[j].second);
				break;
			}
		}
	 }

	mainChain.insert(mainChain.begin(), pendChain[0]);
	std::deque<int> jacobsthalSeq;
	int jIndex = 3;
	
	while (jacobsthal(jIndex) < (int)pendChain.size())
	{
		jacobsthalSeq.push_back(jacobsthal(jIndex));
		jIndex++;
	}
	jacobsthalSeq.push_back(jacobsthal(jIndex));
	int insertedIndex = 0;
	for (size_t seqIndex = 0; seqIndex < jacobsthalSeq.size(); seqIndex++)
	{
		int jacobsthalValue = jacobsthalSeq[seqIndex];
		if (jacobsthalValue >= (int)pendChain.size())
			jacobsthalValue = pendChain.size() - 1;
		for (int maxIndex = jacobsthalValue; maxIndex > insertedIndex; maxIndex--)
		{
			int pendValue = pendChain[maxIndex];
			
			int partnerValue = -1;
			for (size_t k = 0; k < size / 2; k++)
			{
				if (pendValue == pairs[k].second)
				{
					partnerValue = pairs[k].first;
					break;
				}
			}
			
			if (partnerValue == -1)
			{
				std::cerr << "Error: partner not found for " << pendValue << std::endl;
				continue;
			}
			std::deque<int>::iterator it = std::find(mainChain.begin(), mainChain.end(), partnerValue);
			if (it == mainChain.end())
			{
				std::cerr << "Error: partner " << partnerValue << " not in mainChain" << std::endl;
				continue;
			}
			std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), it, pendValue);
			mainChain.insert(pos, pendValue);
		}
		insertedIndex = jacobsthalValue;
	}

	if (straggler != -1)
	{
		std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}
	container = mainChain;
}

void PmergeMe::sortVector()
{
	if (ve.size() < 2)
		return;
	mergeInsertion(ve);
}

void PmergeMe::sortDeque()
{
	if (ve.size() < 2)
		return;
	mergeInsertion(de);
}

void PmergeMe::handleSorting()
{
	size_t size = ve.size();
	std::cout << "Before: ";
	for (size_t i = 0; i < size; i++)
	{
		std::cout << ve[i] << " ";
	}
	std::cout << std::endl;

	std::clock_t vecStart = std::clock();
	sortVector();
	std::clock_t vecEnd = std::clock();

	std::clock_t deqStart = std::clock();
	sortDeque();
	std::clock_t deqEnd = std::clock();

	std::cout << "After: ";
	for (size_t i = 0; i < ve.size(); i++)
	{
		std::cout << ve[i] << " ";
	}
	std::cout << std::endl;

	double microSeconds = static_cast<double> (vecEnd - vecStart) / CLOCKS_PER_SEC * 1000000;
	std::cout << "Time to process a range of " << size << " elements with std::vector : " << std::fixed  << std::setprecision(5) << microSeconds << " us" << std::endl;

	microSeconds = static_cast<double> (deqEnd - deqStart) / CLOCKS_PER_SEC * 1000000;
	std::cout << "Time to process a range of " << size << " elements with std::deque : " << std::fixed  << std::setprecision(5)  << microSeconds << " us" << std::endl;
}

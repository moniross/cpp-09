#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
	try
	{
		PmergeMe obj(argc, argv);
		obj.handleSorting();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return 1;
	}
	return 0;
}

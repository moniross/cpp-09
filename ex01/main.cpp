#include "RPN.hpp"

int main(int argc , char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Error: must be one argument" << std::endl;
		return (1);
	}
	Rpn obj(argv[1]);
	return(obj.calcule());
}

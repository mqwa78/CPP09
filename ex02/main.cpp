
# include "PmergeMe.hpp"
# include <sys/time.h>

double	getTimeUs()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000.0 + tv.tv_usec);
}


int		main(int ac, char **av)
{
	if (ac < 2)
	{
		std::cerr << "Error: empty input." << std::endl;
		return (1);
	}

	try
	{
		PmergeMe	pm;

		//Vector
		pm.createVector(ac, av);
		std::cout << "Before: ";
		pm.printVector();
		double startVec = getTimeUs();
		pm.sortVec();
		double endVec = getTimeUs();
		std::cout << "After: ";
		pm.printVector();
		std::cout << "Time to process a range of "
				  << (ac - 1)
				  << " elements with std::vector : "
				  << (endVec - startVec)
				  << " us"
				  << std::endl;

		//std::cout << std::endl;

		//Deque
		pm.createDeque(ac, av);
		//std::cout << "Before: ";
		//pm.printDeque();
		double startDeq = getTimeUs();
		pm.sortDeq();
		double endDeq = getTimeUs();
		//std::cout << "After: ";
		//pm.printDeque();
		std::cout << "Time to process a range of "
				  << (ac - 1)
				  << " elements with std::deque : "
				  << (endDeq - startDeq)
				  << " us"
				  << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
	return (0);
}
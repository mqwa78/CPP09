
# include "RPN.hpp"

int		main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << "error: need one argument" << std::endl;
		return (1);
	}
	
	try
	{
		RPN		rpn;
		int		res = rpn.execute(av[1]);
		std::cout << "resultat: " << res << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cerr << "Fatal error: " << e.what() << std::endl;
		return (1);
	}
	
	return (0);
}
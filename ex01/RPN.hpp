
#ifndef RPN_HPP
# define RPN_HPP

# include <iostream>
# include <sstream>
# include <string>
# include <stack>
# include <exception>

class RPN
{
	public:
			RPN();
			RPN(const RPN & other);
			RPN		&operator=(const RPN & other);
			~RPN();

			int		execute(const std::string &arg);
	
	private:
			std::stack<int>	_stack;

			bool	_isOperator(char c) const;
			int		_calcule(char op, int op1, int op2) const;
	
	//	Exceptions
	class EmptyArgument : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("empty argument");
				}
	};
	class WrongArgument : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("wrong argument");
				}
	};
	class DivideZero : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("division by zero");
				}
	};
};

#endif
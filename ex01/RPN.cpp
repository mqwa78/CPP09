
# include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN & other) : _stack(other._stack) {}

RPN	&RPN::operator=(const RPN & other)
{
	if (this != &other)
		_stack = other._stack;
	return (*this);
}

bool	RPN::_isOperator(char c) const
{
	return (c == '*' || c == '/' || c == '-' || c == '+');
}

int		RPN::_calcule(char op, int op1, int op2) const
{
	if (op == '+')
		return (op1 + op2);
	else if (op == '-')
		return (op1 - op2);
	else if (op == '*')
		return (op1 * op2);
	else if (op == '/')
		return (op1 / op2);
	else
		throw WrongArgument();
}

int		RPN::execute(const std::string &arg)
{
	if (arg.empty())
		throw EmptyArgument();

	while (!_stack.empty())
    	_stack.pop();

	std::stringstream	ss(arg);
	std::string			token;
	while (ss >> token)
	{
		if (token.size() != 1)
			throw WrongArgument();

		char	c = token[0];
		if (isdigit(c))
			_stack.push(c - '0');
		else if (_isOperator(c))
		{
			if (_stack.size() < 2)
				throw WrongArgument();

			int	op2 = _stack.top();
			_stack.pop();
			int	op1 = _stack.top();
			_stack.pop();

			if (c == '/' && op2 == 0)
				throw DivideZero();
			
			int	res = _calcule(c, op1, op2);
			_stack.push(res);
		}
		else
			throw WrongArgument();
	}

	if (_stack.size() != 1)
        throw WrongArgument();
	return (_stack.top());
}

RPN::~RPN() {}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ismherna <ismherna@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 23:38:56 by ismherna          #+#    #+#             */
/*   Updated: 2025/03/20 23:38:57 by ismherna         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

#include <climits>
#include <sstream>

namespace
{
	bool	isNumeric(char c)
	{
		return (c >= '0' && c <= '9');
	}

	bool	isOperator(char c)
	{
		return (c == '+' || c == '-' || c == '*' || c == '/');
	}
}

RPN::RPN(std::string str) : _value(0)
{
	std::istringstream	input(str);
	std::string			token;

	while (input >> token)
	{
		if (token.size() == 1 && isOperator(token[0]))
		{
			if (_stack.size() < 2)
				throw InvalidExpression();

			long	operand1 = _stack.top();
			_stack.pop();

			long	operand2 = _stack.top();
			_stack.pop();
			long	result = 0;

			if (token[0] == '+')
				result = operand2 + operand1;
			else if (token[0] == '-')
				result = operand2 - operand1;
			else if (token[0] == '*')
				result = operand2 * operand1;
			else
			{
				if (operand1 == 0)
					throw InvalidExpression();
				result = operand2 / operand1;
			}
			if (result > INT_MAX || result < INT_MIN)
				throw InvalidExpression();
			_stack.push(static_cast<int>(result));
		}
		else if (token.size() == 1 && isNumeric(token[0]))
			_stack.push(token[0] - '0');
		else
			throw InvalidExpression();
	}
	if (_stack.size() != 1)
		throw InvalidExpression();
	_value = _stack.top();
}

RPN::RPN(const RPN& src)
{
	*this = src;
}

RPN& RPN::operator=(const RPN& rhs)
{
	if (this != &rhs)
	{
		this->_stack = rhs._stack;
		this->_value = rhs._value;
	}
	return *this;
}

RPN::~RPN()
{}

int RPN::getValue() const
{
	return _value;
}

const char* RPN::InvalidExpression::what() const throw()
{
	return "Invalid expression";
}

std::ostream& operator<<(std::ostream& o, const RPN& ref)
{
	o << ref.getValue();
	return o;
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ismherna <ismherna@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 23:38:48 by ismherna          #+#    #+#             */
/*   Updated: 2025/03/20 23:38:49 by ismherna         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

#include <iostream>

int main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << RED "Error: invalid number of arguments. Usage: ./RPN \"[expression]\"" RESET << std::endl;
		return (1);
	}
	try
	{
		RPN rpn(av[1]);
		std::cout << rpn << std::endl;
	}
	catch (std::exception& e)
	{
		std::cerr << RED "Error: " << e.what() << RESET << std::endl;
		return (1);
	}
	return (0);
}

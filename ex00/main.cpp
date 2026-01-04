/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 01:01:29 by mqwa              #+#    #+#             */
/*   Updated: 2026/01/04 20:57:41 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Usage: ./btc <input_file.txt>" << std::endl;
		return 1;
	}
	(void)argv;
	try
	{
		BitcoinExchange btc;

		// Pour tester que les données sont bien chargées :
	/*const std::map<std::string, double>& data = btc.getData();
		std::cout << "=== Data loaded from data.csv ===" << std::endl;
		for (std::map<std::string, double>::const_iterator it = data.begin(); it != data.end(); ++it)
		{
			std::cout << it->first << " : " << it->second << std::endl;
		}
		std::cout << "=================================" << std::endl;
	*/

		// Test de la fonction execute() avec le fichier passé en argument
		btc.execute(argv[1]);
	}
	catch (const std::exception &e)
	{
		std::cerr << "Fatal error: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}

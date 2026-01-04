/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:28:55 by mqwa              #+#    #+#             */
/*   Updated: 2025/09/01 02:39:32 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <map>
# include <fstream>
# include <sstream>
# include <exception>
# include <string>

class BitcoinExchange
{
		public:
				//	Constructors
				BitcoinExchange();
				BitcoinExchange(const BitcoinExchange & cpy);
				BitcoinExchange	&operator=(const BitcoinExchange & other);
				~BitcoinExchange();

				//	Member Functions
				void	execute(const char *fileName);
				const std::map<std::string, double>	&getData() const;

		private:
				std::map<std::string, double>	_data;
				void		_readData();
				bool		_countComma(const std::string & file) const;
				bool		_countPipes(const std::string & file) const;
				bool		_checkDate(const std::string & date) const;
				std::string	_trim(const std::string &str);
				void		_convert(const std::string &date, double price);
	
	//	Exceptions
	class CouldNotOpenFile : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Could not open file");
				}
	};

	class InvalidColumn : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Invalid column");
				}
	};

	class InvalidLineFormat : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Invalid line format");
				}
	};

	class InvalidPriceFormat : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Invalid price format");
				}
	};

	class NegativePrice : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Invalid negative price");
				}
	};

	class TooHighPrice : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Invalid too high price");
				}
	};

	class InvalidDateFormat : public std::exception
	{
		public:
				virtual const char *what() const throw()
				{
					return ("Invalid date format");
				}
	};
};

#endif

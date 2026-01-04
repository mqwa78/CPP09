/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:45:03 by mqwa              #+#    #+#             */
/*   Updated: 2026/01/04 21:03:27 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "BitcoinExchange.hpp"

//	Operators

BitcoinExchange::BitcoinExchange()
{
	_readData();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange & cpy) : _data(cpy._data) {}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange & other)
{
	if (this != &other)
		_data = other._data;
	return (*this);
}

BitcoinExchange::~BitcoinExchange() {}

//	Member Functions

const std::map<std::string, double>	&BitcoinExchange::getData() const
{
	return (_data);
}	

std::string	BitcoinExchange::_trim(const std::string &str)
{
	size_t first = str.find_first_not_of(" \t");
	if (first == std::string::npos)
		return "";
	size_t last = str.find_last_not_of(" \t");
	return str.substr(first, last - first + 1);
}

bool	BitcoinExchange::_countComma(const std::string & file) const
{
	size_t		count = 0;
	for (size_t i = 0; i < file.size(); i++)
	{
		if (file[i] == ',')
			count++;
	}
	return (count == 1);
}

bool	BitcoinExchange::_countPipes(const std::string & file) const
{
	size_t		count = 0;
	for (size_t i = 0; i < file.size(); i++)
	{
		if (file[i] == '|')
			count++;
	}
	return (count == 1);
}

bool	BitcoinExchange::_checkDate(const std::string & date) const
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < date.size(); i++)
	{
		if (i == 4 || i == 7)
			continue;
		if (!isdigit(date[i]))
			return (false);
	}
	if (date[5] == '0' && date[6] == '0')
		return (false);
	if ((date[5] == '1' && date[6] > '2') || date[5] > '1')
		return (false);
	if (date[8] == '0' && date[9] == '0')
		return (false);
	if ((date[8] == '3' && date[9] > '1') || date[8] > '3')
		return (false);
	return (true);
}

void	BitcoinExchange::_readData()
{
	std::ifstream	file("data.csv");
	if (!file.is_open())
		throw CouldNotOpenFile();
	std::string	line;
	std::getline(file, line);
	if (line != "date,exchange_rate")
		throw InvalidColumn();

	while (std::getline(file, line))
	{
		if (line.empty() || !_countComma(line))
			throw InvalidLineFormat();
		std::string	date, price;
		std::istringstream	stream(line);
		std::getline(stream, date, ',');
		std::getline(stream, price);
	
		if (!_checkDate(date))
			throw InvalidDateFormat();

		double	value;
		std::istringstream	priceStream(price);
		if (!(priceStream >> value))
			throw InvalidPriceFormat();
		if (value < 0)
			throw NegativePrice();
		_data[date] = value;
	}
	file.close();
}

void	BitcoinExchange::_convert(const std::string &date, double price)
{
	std::map<std::string, double>::const_iterator it = _data.find(date);
    if (it == _data.end())
    {
        it = _data.lower_bound(date);
        if (it == _data.begin() && it->first != date)
        {
            std::cerr << "Error: no exchange rate available before or on" << date << std::endl;
            return;
        }
        if (it != _data.begin())
            --it;
    }
    std::cout << date << " | " << price << " | " << price * it->second << std::endl;
}

void	BitcoinExchange::execute(const char *fileName)
{
	std::ifstream	file(fileName);
	if (!file.is_open())
		throw CouldNotOpenFile();
	std::string	line;
	std::getline(file, line);
	if (line != "date | value")
		throw InvalidColumn();
	
	while (std::getline(file, line))
	{
		try
		{
			if (line.empty() || !_countPipes(line))
				throw InvalidLineFormat();
			std::string	date, price;
			std::istringstream	stream(line);
			std::getline(stream, date, '|');
			std::getline(stream, price);
			date = _trim(date);
			price = _trim(price);

			if (!_checkDate(date))
				throw InvalidDateFormat();

			double	value;
			std::istringstream	priceStream(price);
			if (!(priceStream >> value))
				throw InvalidPriceFormat();
			if (value < 0)
				throw NegativePrice();
			if (value > 1000)
				throw TooHighPrice();
			_convert(date, value);
		}

		catch(const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}	
	}
	file.close();
}

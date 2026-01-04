/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 14:50:58 by mqwa              #+#    #+#             */
/*   Updated: 2026/01/04 17:28:50 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <string>
# include <exception>
# include <algorithm>
# include <climits>
# include <cstdlib>
# include <vector>
# include <deque>

class PmergeMe
{

	public:
			PmergeMe();
			PmergeMe(const PmergeMe &other);
			PmergeMe	&operator=(const PmergeMe &other);
			~PmergeMe();

			//Vector
			void	createVector(int ac, char **av);
			void	sortVec();
			void	printVector() const;

			//Deque
			void	createDeque(int ac, char **av);
			void	sortDeq();
			void	printDeque() const;

	private:
			std::vector<int>	_vec;
			std::deque<int>		_deq;

			//Vector
			bool	isDoublonVec(int nb) const;
			void	fordJohnsonSort(std::vector<int>& vec);
			void	binaryInsert(std::vector<int>& sorted, int value) const;

			//Deque
			bool	isDoublonDeq(int nb) const;
			void	fordJohnsonSort(std::deque<int>& deque);
			void	binaryInsert(std::deque<int>& sorted, int value) const;
};

#endif
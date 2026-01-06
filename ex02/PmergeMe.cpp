
# include "PmergeMe.hpp"

//	**************| CANONIQUE |*******************

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vec(other._vec), _deq(other._deq) {}

PmergeMe&	PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vec = other._vec;
		_deq = other._deq;
	}
	return (*this);
}

PmergeMe::~PmergeMe() {}

//	**************| VECTOR |*******************

void	PmergeMe::printVector() const
{
	for (size_t i = 0; i < _vec.size(); ++i)
	{
		std::cout << _vec[i];
		if (i + 1 < _vec.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

bool	PmergeMe::isDoublonVec(int nb) const
{
	return (std::find(_vec.begin(), _vec.end(), nb) != _vec.end());
}

void PmergeMe::binaryInsert(std::vector<int>& sorted, int value) const
{
	int left = 0;
	int right = sorted.size();

	while (left < right)
	{
		int mid = (left + right) / 2;
		if (sorted[mid] < value)
			left = mid + 1;
		else
			right = mid;
	}
	sorted.insert(sorted.begin() + left, value);
}

void PmergeMe::fordJohnsonSort(std::vector<int>& vec)
{
	if (vec.size() <= 1)
		return;

	std::vector<int> main;
	std::vector<int> pend;

	// 1. Création des paires
	for (size_t i = 0; i + 1 < vec.size(); i += 2)
	{
		if (vec[i] < vec[i + 1])
		{
			pend.push_back(vec[i]);
			main.push_back(vec[i + 1]);
		}
		else
		{
			pend.push_back(vec[i + 1]);
			main.push_back(vec[i]);
		}
	}

	// Élément impair
	if (vec.size() % 2 != 0)
		main.push_back(vec.back());

	// 2. Tri récursif des grands éléments
	fordJohnsonSort(main);

	// 3. Insertion des petits éléments
	std::vector<bool>   used(pend.size(), false);

	size_t  j1 = 0, j2 = 1;
	for (size_t count = 0; count < pend.size(); ++count)
	{
		size_t idx;
		if (count == 0)
			idx = 0;
		else if (count == 1)
			idx = 1;
		else
			idx = j1 + 2 * j2;

		if (idx >= pend.size())
			break;

		binaryInsert(main, pend[idx]);
		used[idx] = true;

		// mise à jour de Jacobsthal
		if (count > 1)
		{
			size_t tmp = j2;
			j2 = idx;
			j1 = tmp;
		}
	}

	for (size_t i = 0; i < pend.size(); ++i)
	{
		if (!used[i])
			binaryInsert(main, pend[i]);
	}

	// 4. Copier le résultat trié dans vec
	vec = main;
}

void	PmergeMe::sortVec()
{
	fordJohnsonSort(_vec);
}

void	PmergeMe::createVector(int ac, char **av)
{
	long	tmp;
	int		nb;
	char	*end = NULL;

	_vec.clear();
	for (int i = 1; i < ac; i++)
	{
		if (!av[i] || !av[i][0])
			throw std::invalid_argument("Error: empty input.");
		tmp = strtol(av[i], &end, 10);
		if (end[0])
			throw std::invalid_argument("Error: not a number.");
		if (tmp <= 0)
			throw std::invalid_argument("Error: not a positive number.");
		if (tmp > INT_MAX)
			throw std::invalid_argument("Error: int overflow");

		nb = static_cast<int>(tmp);
		if (isDoublonVec(nb))
			throw std::invalid_argument("Error: doublon.");
		_vec.push_back(nb);
	}
	if (_vec.size() == 0)
		throw std::invalid_argument("Error: empty vector.");
}

//	**************| DEQUE |*******************

void PmergeMe::printDeque() const
{
	for (size_t i = 0; i < _deq.size(); ++i)
	{
		std::cout << _deq[i];
		if (i + 1 < _deq.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

bool PmergeMe::isDoublonDeq(int nb) const
{
	return (std::find(_deq.begin(), _deq.end(), nb) != _deq.end());
}

void PmergeMe::binaryInsert(std::deque<int>& sorted, int value) const
{
	int left = 0;
	int right = sorted.size();

	while (left < right)
	{
		int mid = (left + right) / 2;
		if (sorted[mid] < value)
			left = mid + 1;
		else
			right = mid;
	}
	sorted.insert(sorted.begin() + left, value);
}

void PmergeMe::fordJohnsonSort(std::deque<int>& deq)
{
	if (deq.size() <= 1)
		return;

	std::deque<int> main;
	std::deque<int> pend;

	// 1. Création des paires
	for (size_t i = 0; i + 1 < deq.size(); i += 2)
	{
		if (deq[i] < deq[i + 1])
		{
			pend.push_back(deq[i]);
			main.push_back(deq[i + 1]);
		}
		else
		{
			pend.push_back(deq[i + 1]);
			main.push_back(deq[i]);
		}
	}

	// Élément impair
	if (deq.size() % 2 != 0)
		main.push_back(deq.back());

	// 2. Tri récursif des grands éléments
	fordJohnsonSort(main);

	// 3. Insertion des petits éléments
	std::deque<bool>   used(pend.size(), false);

	size_t  j1 = 0, j2 = 1;
	for (size_t count = 0; count < pend.size(); ++count)
	{
		size_t idx;
		if (count == 0)
			idx = 0;
		else if (count == 1)
			idx = 1;
		else
			idx = j1 + 2 * j2;

		if (idx >= pend.size())
			break;

		binaryInsert(main, pend[idx]);
		used[idx] = true;

		// mise à jour de Jacobsthal
		if (count > 1)
		{
			size_t tmp = j2;
			j2 = idx;
			j1 = tmp;
		}
	}

	for (size_t i = 0; i < pend.size(); ++i)
	{
		if (!used[i])
			binaryInsert(main, pend[i]);
	}
	// 4. Copier le résultat trié dans deq
	deq = main;
}

void PmergeMe::sortDeq()
{
	fordJohnsonSort(_deq);
}

void PmergeMe::createDeque(int ac, char **av)
{
	long tmp;
	int nb;
	char *end = NULL;

	_deq.clear();
	for (int i = 1; i < ac; i++)
	{
		if (!av[i] || !av[i][0])
			throw std::invalid_argument("Error: empty input.");
		tmp = strtol(av[i], &end, 10);
		if (end[0])
			throw std::invalid_argument("Error: not a number.");
		if (tmp <= 0)
			throw std::invalid_argument("Error: not a positive number.");
		if (tmp > INT_MAX)
			throw std::invalid_argument("Error: int overflow");

		nb = static_cast<int>(tmp);
		if (isDoublonDeq(nb))
			throw std::invalid_argument("Error: doublon.");
		_deq.push_back(nb);
	}

	if (_deq.size() == 0)
		throw std::invalid_argument("Error: empty deque.");
}

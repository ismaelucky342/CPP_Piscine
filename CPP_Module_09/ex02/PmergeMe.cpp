/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ismherna <ismherna@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 23:45:59 by ismherna          #+#    #+#             */
/*   Updated: 2026/11/16 12:00:00 by ismherna         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <algorithm>
#include <climits>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>

namespace
{
	struct Item
	{
		int		value;
		size_t	tag;
	};

	Item	makeItem(int value, size_t tag)
	{
		Item	item;

		item.value = value;
		item.tag = tag;
		return (item);
	}

	struct ItemLess
	{
		bool	operator()(Item const &a, Item const &b) const
		{
			return (a.value < b.value);
		}
	};

	template <typename Container>
	typename Container::iterator	findTag(Container &chain, size_t tag)
	{
		typename Container::iterator	it = chain.begin();

		while (it != chain.end() && it->tag != tag)
			++it;
		return (it);
	}

	/*
	** Ford-Johnson (merge-insertion). Every Item carries a tag that is unique
	** inside its list, so after the recursive call we can recover which
	** smaller element was paired with each (now sorted) larger one.
	*/
	template <typename Container>
	void	fordJohnson(Container &items)
	{
		size_t		n = items.size();
		size_t		m = n / 2;
		bool		hasStraggler = (n % 2 != 0);
		Container	bigs;
		Container	smalls;
		Container	next;

		if (n < 2)
			return ;
		for (size_t k = 0; k < m; ++k)
		{
			Item const	&a = items[2 * k];
			Item const	&b = items[2 * k + 1];

			if (ItemLess()(a, b))
			{
				smalls.push_back(a);
				bigs.push_back(b);
			}
			else
			{
				smalls.push_back(b);
				bigs.push_back(a);
			}
			next.push_back(makeItem(bigs[k].value, k));
		}
		fordJohnson(next);

		Container	mains;
		Container	pend;

		for (size_t j = 0; j < m; ++j)
		{
			mains.push_back(bigs[next[j].tag]);
			pend.push_back(smalls[next[j].tag]);
		}
		if (hasStraggler)
			pend.push_back(items[n - 1]);

		Container	chain;

		chain.push_back(pend[0]);
		for (size_t j = 0; j < m; ++j)
			chain.push_back(mains[j]);

		size_t	total = pend.size();
		size_t	previous = 1;
		size_t	first = 1;
		size_t	second = 3;

		while (previous < total)
		{
			size_t	high = std::min(second, total);

			for (size_t i = high; i > previous; --i)
			{
				typename Container::iterator	limit = chain.end();

				if (i <= m)
					limit = findTag(chain, mains[i - 1].tag);
				chain.insert(std::lower_bound(chain.begin(), limit,
					pend[i - 1], ItemLess()), pend[i - 1]);
			}
			previous = high;
			size_t	following = second + 2 * first;
			first = second;
			second = following;
		}
		items.swap(chain);
	}

	template <typename ItemContainer, typename ValueContainer>
	void	mergeInsertionSort(ValueContainer &values)
	{
		ItemContainer	items;

		for (size_t i = 0; i < values.size(); ++i)
			items.push_back(makeItem(values[i], i));
		fordJohnson(items);
		for (size_t i = 0; i < values.size(); ++i)
			values[i] = items[i].value;
	}

	bool	parsePositiveInt(std::string const &text, int &value)
	{
		long	result;

		if (text.empty())
			return (false);
		result = 0;
		for (size_t i = 0; i < text.size(); ++i)
		{
			int	digit;

			if (!std::isdigit(static_cast<unsigned char>(text[i])))
				return (false);
			digit = text[i] - '0';
			if (result > (INT_MAX - digit) / 10)
				return (false);
			result = result * 10 + digit;
		}
		value = static_cast<int>(result);
		return (true);
	}
}

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(int ac, char **av)
{
	if (ac < 2)
		throw InvalidInput();
	for (int i = 1; i < ac; ++i)
	{
		std::string	text(av[i]);
		int			value;

		if (!parsePositiveInt(text, value) || value <= 0)
			throw InvalidInput();
		add(value);
	}
	if (_vector.empty())
		throw InvalidInput();

	print("Before:");
	clock_t	startVector = std::clock();
	sortVector();
	clock_t	endVector = std::clock();
	clock_t	startDeque = std::clock();
	sortDeque();
	clock_t	endDeque = std::clock();

	print("After:");
	double	timeVector = 1000000.0 * static_cast<double>(endVector - startVector) / CLOCKS_PER_SEC;
	double	timeDeque = 1000000.0 * static_cast<double>(endDeque - startDeque) / CLOCKS_PER_SEC;
	std::cout << std::fixed << std::setprecision(5);
	std::cout << CYAN << "Time to process a range of " << _vector.size()
		<< " elements with std::vector : " << timeVector << " us" << RESET << std::endl;
	std::cout << CYAN << "Time to process a range of " << _deque.size()
		<< " elements with std::deque : " << timeDeque << " us" << RESET << std::endl;
}

PmergeMe::PmergeMe(PmergeMe const &src)
{
	*this = src;
}

PmergeMe &PmergeMe::operator=(PmergeMe const &src)
{
	if (this != &src)
	{
		_vector = src._vector;
		_deque = src._deque;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{
}

void	PmergeMe::add(int n)
{
	_vector.push_back(n);
	_deque.push_back(n);
}

void	PmergeMe::sortVector()
{
	mergeInsertionSort<std::vector<Item> >(_vector);
}

void	PmergeMe::sortDeque()
{
	mergeInsertionSort<std::deque<Item> >(_deque);
}

void	PmergeMe::print(std::string const &label) const
{
	std::cout << YELLOW << label << RESET << " ";
	for (size_t i = 0; i < _vector.size(); ++i)
		std::cout << _vector[i] << " ";
	std::cout << std::endl;
}

const char* PmergeMe::InvalidInput::what() const throw()
{
	return ("Invalid input");
}


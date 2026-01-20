#ifndef ARRAY_HPP
# define ARRAY_HPP

#include <exception>
#include <cstddef>

template <typename T>
class Array
{
private:
	T*				_elements;
	unsigned int	_size;

public:
	// Constructeur par défaut (tableau vide)
	Array() : _elements(NULL), _size(0)
	{
	}

	// Constructeur avec taille
	Array(unsigned int n) : _elements(new T[n]), _size(n)
	{
	}

	// Constructeur de copie (deep copy)
	Array(Array const & src) : _elements(NULL), _size(0)
	{
		*this = src;
	}

	// Opérateur d'affectation (deep copy)
	Array & operator=(Array const & rhs)
	{
		if (this != &rhs)
		{
			delete[] _elements;
			
			_size = rhs._size;
			_elements = new T[_size];
			
			for (unsigned int i = 0; i < _size; i++)
				_elements[i] = rhs._elements[i];
		}
		return *this;
	}

	// Destructeur
	~Array()
	{
		delete[] _elements;
	}

	// Opérateur [] (accès en lecture/écriture)
	T & operator[](unsigned int index)
	{
		if (index >= _size)
			throw std::exception();
		return _elements[index];
	}

	// Opérateur [] const (accès en lecture seule)
	T const & operator[](unsigned int index) const
	{
		if (index >= _size)
			throw std::exception();
		return _elements[index];
	}

	// Fonction size()
	unsigned int size() const
	{
		return _size;
	}
};

#endif

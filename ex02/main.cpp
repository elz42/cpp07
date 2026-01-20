#include <iostream>
#include <string>
#include "Array.hpp"

#define RESET	"\033[0m"
#define RED		"\033[31m"
#define GREEN	"\033[32m"
#define YELLOW	"\033[33m"
#define BLUE	"\033[34m"

class Point
{
public:
	int x;
	int y;
	
	Point() : x(0), y(0) {}
	Point(int x, int y) : x(x), y(y) {}
};

void printSeparator(std::string title)
{
	std::cout << std::endl << BLUE << "===== " << title << " =====" << RESET << std::endl;
}

int main()
{
	// Test 1 : Constructeur par défaut (tableau vide)
	printSeparator("Test 1: Constructeur par défaut");
	{
		Array<int> empty;
		std::cout << "Taille du tableau vide : " << empty.size() << std::endl;
	}

	// Test 2 : Constructeur avec taille
	printSeparator("Test 2: Constructeur avec taille");
	{
		Array<int> arr(5);
		std::cout << "Taille : " << arr.size() << std::endl;
		std::cout << "Valeurs par défaut : ";
		for (unsigned int i = 0; i < arr.size(); i++)
			std::cout << arr[i] << " ";
		std::cout << std::endl;
	}

	// Test 3 : Remplissage et lecture
	printSeparator("Test 3: Remplissage et lecture");
	{
		Array<int> arr(5);
		for (unsigned int i = 0; i < arr.size(); i++)
			arr[i] = i * 10;
		
		std::cout << "Valeurs après remplissage : ";
		for (unsigned int i = 0; i < arr.size(); i++)
			std::cout << arr[i] << " ";
		std::cout << std::endl;
	}

	// Test 4 : Constructeur de copie (deep copy)
	printSeparator("Test 4: Constructeur de copie");
	{
		Array<int> original(3);
		original[0] = 42;
		original[1] = 21;
		original[2] = 84;
		
		Array<int> copy(original);
		
		std::cout << "Original : ";
		for (unsigned int i = 0; i < original.size(); i++)
			std::cout << original[i] << " ";
		std::cout << std::endl;
		
		std::cout << "Copie : ";
		for (unsigned int i = 0; i < copy.size(); i++)
			std::cout << copy[i] << " ";
		std::cout << std::endl;
		
		// Modification de la copie
		copy[0] = 999;
		
		std::cout << GREEN << "Après modification de la copie[0] = 999 :" << RESET << std::endl;
		std::cout << "Original[0] : " << original[0] << " (doit rester 42)" << std::endl;
		std::cout << "Copie[0] : " << copy[0] << " (doit être 999)" << std::endl;
	}

	// Test 5 : Opérateur d'affectation (deep copy)
	printSeparator("Test 5: Opérateur d'affectation");
	{
		Array<int> arr1(3);
		arr1[0] = 10;
		arr1[1] = 20;
		arr1[2] = 30;
		
		Array<int> arr2(5);
		arr2 = arr1;
		
		std::cout << "arr1 : ";
		for (unsigned int i = 0; i < arr1.size(); i++)
			std::cout << arr1[i] << " ";
		std::cout << std::endl;
		
		std::cout << "arr2 (après affectation) : ";
		for (unsigned int i = 0; i < arr2.size(); i++)
			std::cout << arr2[i] << " ";
		std::cout << std::endl;
		
		// Modification de arr2
		arr2[1] = 888;
		
		std::cout << GREEN << "Après modification de arr2[1] = 888 :" << RESET << std::endl;
		std::cout << "arr1[1] : " << arr1[1] << " (doit rester 20)" << std::endl;
		std::cout << "arr2[1] : " << arr2[1] << " (doit être 888)" << std::endl;
	}

	// Test 6 : Exception (index hors limites)
	printSeparator("Test 6: Exception index hors limites");
	{
		Array<int> arr(5);
		
		try
		{
			std::cout << "Tentative d'accès à arr[10]..." << std::endl;
			arr[10] = 42;
			std::cout << RED << "ERREUR : Aucune exception levée !" << RESET << std::endl;
		}
		catch (std::exception & e)
		{
			std::cout << GREEN << "Exception attrapée : index invalide ✓" << RESET << std::endl;
		}
		
		try
		{
			std::cout << "Tentative d'accès à arr[5] (limite)..." << std::endl;
			arr[5] = 42;
			std::cout << RED << "ERREUR : Aucune exception levée !" << RESET << std::endl;
		}
		catch (std::exception & e)
		{
			std::cout << GREEN << "Exception attrapée : index invalide ✓" << RESET << std::endl;
		}
	}

	// Test 7 : Avec std::string
	printSeparator("Test 7: Avec std::string");
	{
		Array<std::string> strings(3);
		strings[0] = "Hello";
		strings[1] = "World";
		strings[2] = "!";
		
		std::cout << "Tableau de strings : ";
		for (unsigned int i = 0; i < strings.size(); i++)
			std::cout << strings[i] << " ";
		std::cout << std::endl;
		
		// Test de copie avec strings
		Array<std::string> stringsCopy(strings);
		stringsCopy[0] = "Bonjour";
		
		std::cout << "Original[0] : " << strings[0] << " (doit rester Hello)" << std::endl;
		std::cout << "Copie[0] : " << stringsCopy[0] << " (doit être Bonjour)" << std::endl;
	}

	// Test 8 : Classe personnalisée
	printSeparator("Test 8: Classe personnalisée");
	{
		Array<Point> points(3);
		points[0] = Point(1, 2);
		points[1] = Point(3, 4);
		points[2] = Point(5, 6);
		
		std::cout << "Points : ";
		for (unsigned int i = 0; i < points.size(); i++)
			std::cout << "(" << points[i].x << "," << points[i].y << ") ";
		std::cout << std::endl;
	}

	// Test 9 : Tableau vide et exception
	printSeparator("Test 9: Tableau vide et exception");
	{
		Array<int> empty;
		
		try
		{
			std::cout << "Tentative d'accès à empty[0]..." << std::endl;
			empty[0] = 42;
			std::cout << RED << "ERREUR : Aucune exception levée !" << RESET << std::endl;
		}
		catch (std::exception & e)
		{
			std::cout << GREEN << "Exception attrapée : tableau vide ✓" << RESET << std::endl;
		}
	}

	printSeparator("Tous les tests terminés");
	
	return 0;
}

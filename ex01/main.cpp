#include <iostream>
#include <string>
#include "PhoneBook.hpp"

int	main(void)
{
	PhoneBook	phoneBook;
	std::string	command;

	while (true)
	{
		std::cout << "Enter a command (ADD, SEARCH, EXIT): ";
		if (!std::getline(std::cin, command))
		{
			std::cout << std::endl;
			break ;
		}
		if (command == "ADD" && !phoneBook.add())
			break ;
		else if (command == "SEARCH" && !phoneBook.search())
			break ;
		else if (command == "EXIT")
			break ;
	}
	return (0);
}

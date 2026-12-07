#include <iostream>
#include <iomanip>
#include <cctype>
#include "PhoneBook.hpp"

PhoneBook::PhoneBook(void) : _count(0), _next(0)
{
}

PhoneBook::~PhoneBook(void)
{
}

static bool	isBlank(const std::string &str)
{
	std::string::size_type	i;

	i = 0;
	while (i < str.length())
	{
		if (!std::isspace(static_cast<unsigned char>(str[i])))
			return (false);
		i++;
	}
	return (true);
}

static bool	isPrintable(const std::string &str)
{
	std::string::size_type	i;

	i = 0;
	while (i < str.length())
	{
		if (!std::isprint(static_cast<unsigned char>(str[i])))
			return (false);
		i++;
	}
	return (true);
}

static bool	isPhoneNumber(const std::string &str)
{
	std::string::size_type	i;

	i = 0;
	if (str[0] == '+')
		i = 1;
	if (i >= str.length())
		return (false);
	while (i < str.length())
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			return (false);
		i++;
	}
	return (true);
}

bool	PhoneBook::_readLine(const std::string &prompt, std::string &line)
{
	std::cout << prompt;
	if (!std::getline(std::cin, line))
	{
		std::cout << std::endl;
		return (false);
	}
	return (true);
}

bool	PhoneBook::_readField(const std::string &prompt, std::string &value,
			bool isPhone)
{
	while (true)
	{
		if (!_readLine(prompt, value))
			return (false);
		if (isBlank(value))
			std::cout << "This field can't be empty." << std::endl;
		else if (!isPrintable(value))
			std::cout << "This field contains invalid characters."
				<< std::endl;
		else if (isPhone && !isPhoneNumber(value))
			std::cout << "Only digits are allowed (optional leading '+')."
				<< std::endl;
		else
			return (true);
	}
}

bool	PhoneBook::add(void)
{
	Contact		contact;
	std::string	value;

	if (!_readField("First name: ", value, false))
		return (false);
	contact.setFirstName(value);
	if (!_readField("Last name: ", value, false))
		return (false);
	contact.setLastName(value);
	if (!_readField("Nickname: ", value, false))
		return (false);
	contact.setNickname(value);
	if (!_readField("Phone number: ", value, true))
		return (false);
	contact.setPhoneNumber(value);
	if (!_readField("Darkest secret: ", value, false))
		return (false);
	contact.setDarkestSecret(value);
	_contacts[_next] = contact;
	_next = (_next + 1) % _maxContacts;
	if (_count < _maxContacts)
		_count++;
	std::cout << "Contact saved." << std::endl;
	return (true);
}

std::string	PhoneBook::_truncate(const std::string &str)
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

void	PhoneBook::_printTable(void) const
{
	int	i;

	std::cout << std::right
		<< "|" << std::setw(10) << "Index"
		<< "|" << std::setw(10) << "First name"
		<< "|" << std::setw(10) << "Last name"
		<< "|" << std::setw(10) << "Nickname" << "|" << std::endl;
	i = 0;
	while (i < _count)
	{
		std::cout
			<< "|" << std::setw(10) << i
			<< "|" << std::setw(10) << _truncate(_contacts[i].getFirstName())
			<< "|" << std::setw(10) << _truncate(_contacts[i].getLastName())
			<< "|" << std::setw(10) << _truncate(_contacts[i].getNickname())
			<< "|" << std::endl;
		i++;
	}
}

void	PhoneBook::_printContact(int index) const
{
	const Contact	&contact = _contacts[index];

	std::cout << "First name:     " << contact.getFirstName() << std::endl;
	std::cout << "Last name:      " << contact.getLastName() << std::endl;
	std::cout << "Nickname:       " << contact.getNickname() << std::endl;
	std::cout << "Phone number:   " << contact.getPhoneNumber() << std::endl;
	std::cout << "Darkest secret: " << contact.getDarkestSecret()
		<< std::endl;
}

bool	PhoneBook::search(void) const
{
	std::string	line;

	if (_count == 0)
	{
		std::cout << "The phonebook is empty." << std::endl;
		return (true);
	}
	_printTable();
	if (!_readLine("Index: ", line))
		return (false);
	if (line.length() != 1 || line[0] < '0' || line[0] - '0' >= _count)
	{
		std::cout << "Invalid index." << std::endl;
		return (true);
	}
	_printContact(line[0] - '0');
	return (true);
}

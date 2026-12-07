#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include <string>
# include "Contact.hpp"

class PhoneBook
{
	public:
		PhoneBook(void);
		~PhoneBook(void);

		bool				add(void);
		bool				search(void) const;

	private:
		static const int	_maxContacts = 8;

		Contact				_contacts[_maxContacts];
		int					_count;
		int					_next;

		static bool			_readLine(const std::string &prompt,
								std::string &line);
		static bool			_readField(const std::string &prompt,
								std::string &value, bool isPhone);
		static std::string	_truncate(const std::string &str);
		void				_printTable(void) const;
		void				_printContact(int index) const;
};

#endif

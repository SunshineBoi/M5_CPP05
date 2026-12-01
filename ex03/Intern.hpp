#ifndef INTERN_HPP
# define INTERN_HPP

# include <string>
# include <exception>
# include <iostream>
# include "AForm.hpp"

class Intern
{
public:
	Intern();
	Intern(const Intern& other);
	Intern& operator=(const Intern& other);
	~Intern();

	class UnknownFormException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};

	AForm*	makeForm(const std::string& name_form, const std::string& target_form) const;
};

#endif

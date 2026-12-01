#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

typedef	AForm* (*FormCreation)(const std::string& target_form);

Intern::Intern() {}

Intern::Intern(const Intern& other)
{
	(void)other;
}

Intern&	Intern::operator=(const Intern& other)
{
	(void)other;
	return (*this);
}

Intern::~Intern() {}

const char*	Intern::UnknownFormException::what() const throw()
{
	return ("unknown form name");
}

static AForm*	createShrubbery(const std::string& target_form)
{
	return (new ShrubberyCreationForm(target_form));
}

static AForm*	createRobotomy(const std::string& target_form)
{
	return (new RobotomyRequestForm(target_form));
}

static AForm*	createPresidential(const std::string& target_form)
{
	return (new PresidentialPardonForm(target_form));
}

AForm*	Intern::makeForm(const std::string& name_form, const std::string& target_form) const
{
	const int	size = 3;

	std::string names[size] = {"shrubbery creation", "robotomy request", "presidential pardon"};
	FormCreation forms[size] = {createShrubbery, createRobotomy, createPresidential};

	for (int i = 0; i < size; i++)
	{
		if (name_form == names[i])
		{
			AForm* f = forms[i](target_form);
			std::cout
				<< "Intern creates "
				<< f->getName() << std::endl;
			return (f);
		}
	}
	throw Intern::UnknownFormException();
}

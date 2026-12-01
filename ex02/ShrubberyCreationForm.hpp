#ifndef SHRUBBERY_CREATION_FORM_HPP
# define SHRUBBERY_CREATION_FORM_HPP

# include "AForm.hpp"

class ShrubberyCreationForm : public AForm
{
	private:
	std::string	_target;

	protected:
	virtual void	executeAction() const;

	public:
	ShrubberyCreationForm();
	ShrubberyCreationForm(const std::string& target);
	ShrubberyCreationForm(const ShrubberyCreationForm& other);
	ShrubberyCreationForm& operator=(const ShrubberyCreationForm& other);
	~ShrubberyCreationForm();

	class FileOpenException : public std::exception
	{
		public:
		virtual const char* what() const throw();
	};

	std::string		getTarget() const;
};

#endif
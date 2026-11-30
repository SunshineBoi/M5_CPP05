#ifndef FORM_HPP
# define FORM_HPP

# include <string>
# include <iostream>
# include <exception>

class Bureaucrat;

class Form
{
private:
	const std::string	_name;
	bool				_is_signed;
	const int			_grade_to_sign;
	const int			_grade_to_exec;
public:
	Form();
	Form(const std::string& name, int grade_to_sign, int grade_to_exec);
	Form(const Form& other);
	Form& operator=(const Form& other);
	~Form();

	class GradeTooLowException : public std::exception
	{
		public:
		virtual const char*	what() const throw();
	};
	class GradeTooHighException : public std::exception
	{
		public:
		virtual const char*	what() const throw();
	};

	std::string	getName() const;
	bool		isSigned() const;
	int			getGradeToSign() const;
	int			getGradeToExec() const;
	void		beSigned(const Bureaucrat& b);
};

std::ostream& operator<<(std::ostream& os, const Form& f);

#endif
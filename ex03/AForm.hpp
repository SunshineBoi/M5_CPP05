#ifndef AForm_HPP
# define AForm_HPP

# include <string>
# include <iostream>
# include <exception>

class Bureaucrat;

class AForm
{
private:
	const std::string	_name;
	bool				_is_signed;
	const int			_grade_to_sign;
	const int			_grade_to_exec;
	
protected:
	virtual void	executeAction() const = 0;
	
public:
	AForm();
	AForm(const std::string& name, int grade_to_sign, int grade_to_exec);
	AForm(const AForm& other);
	AForm& operator=(const AForm& other);
	virtual ~AForm();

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
	class FormNotSignedException : public std::exception
	{
		public:
		virtual const char* what() const throw();
	};
	class ExecGradeTooLowException : public std::exception
	{
		public:
		virtual const char*	what() const throw();
	};

	std::string		getName() const;
	bool			isSigned() const;
	int				getGradeToSign() const;
	int				getGradeToExec() const;
	void			beSigned(const Bureaucrat& b);

	void			execute(Bureaucrat const & executor) const;
};

std::ostream& operator<<(std::ostream& os, const AForm& f);

#endif
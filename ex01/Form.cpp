#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form()
	: _name("NEW FORM"), _is_signed(false), _grade_to_sign(42), _grade_to_exec(42) {}

Form::Form(const std::string& name, int grade_to_sign, int grade_to_exec)
	: _name(name), _is_signed(false), _grade_to_sign(grade_to_sign), _grade_to_exec(grade_to_exec)
{
	if (grade_to_sign < 1 || grade_to_exec < 1)
		throw Form::GradeTooHighException();
	else if (grade_to_sign > 150 || grade_to_exec > 150)
		throw Form::GradeTooLowException();
}

Form::Form(const Form& other)
	: _name(other._name), _is_signed(false), _grade_to_sign(other._grade_to_sign), _grade_to_exec(other._grade_to_exec) {}

Form& Form::operator=(const Form& other)
{
	if (this != &other)
	{
		_is_signed = other._is_signed;
	}
	return (*this);
}

Form::~Form() {}

const char*	Form::GradeTooLowException::what() const throw()
{
	return ("grade is too low");
}

const char*	Form::GradeTooHighException::what() const throw()
{
	return ("grade is too high");
}

std::string	Form::getName() const
{
	return (this->_name);
}

bool	Form::isSigned() const
{
	return (this->_is_signed);
}

int	Form::getGradeToSign() const
{
	return (this->_grade_to_sign);
}

int	Form::getGradeToExec() const
{
	return (this->_grade_to_exec);
}

void	Form::beSigned(const Bureaucrat& b)
{
	int	b_grade = b.getGrade();
	int	f_grade = this->getGradeToSign();

	if (b_grade <= f_grade)
		this->_is_signed = true;
	else
		throw Form::GradeTooLowException();
}

std::ostream&	operator<<(std::ostream& os, const Form& f)
{
	os
		<< "Form \"" << f.getName() << "\" ("
		<< (f.isSigned() ? "signed" : "not signed")
		<< "), grade to sign " << f.getGradeToSign()
		<< ", grade to execute " << f.getGradeToExec()
		<< ".";
	return (os);
}

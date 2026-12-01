#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm()
	: _name("NEW AForm"), _is_signed(false), _grade_to_sign(42), _grade_to_exec(42) {}

AForm::AForm(const std::string& name, int grade_to_sign, int grade_to_exec)
	: _name(name), _is_signed(false), _grade_to_sign(grade_to_sign), _grade_to_exec(grade_to_exec)
{
	if (grade_to_sign < 1 || grade_to_exec < 1)
		throw AForm::GradeTooHighException();
	else if (grade_to_sign > 150 || grade_to_exec > 150)
		throw AForm::GradeTooLowException();
}

AForm::AForm(const AForm& other)
	: _name(other._name), _is_signed(false), _grade_to_sign(other._grade_to_sign), _grade_to_exec(other._grade_to_exec) {}

AForm& AForm::operator=(const AForm& other)
{
	if (this != &other)
	{
		_is_signed = other._is_signed;
	}
	return (*this);
}

AForm::~AForm() {}

const char*	AForm::GradeTooLowException::what() const throw()
{
	return ("grade is too low");
}

const char*	AForm::GradeTooHighException::what() const throw()
{
	return ("grade is too high");
}

const char*	AForm::FormNotSignedException::what() const throw()
{
	return ("form is not signed");
}

const char*	AForm::ExecGradeTooLowException::what() const throw()
{
	return ("execution grade is too low");
}

std::string	AForm::getName() const
{
	return (this->_name);
}

bool	AForm::isSigned() const
{
	return (this->_is_signed);
}

int	AForm::getGradeToSign() const
{
	return (this->_grade_to_sign);
}

int	AForm::getGradeToExec() const
{
	return (this->_grade_to_exec);
}

void	AForm::beSigned(const Bureaucrat& b)
{
	int	b_grade = b.getGrade();
	int	f_grade = this->getGradeToSign();

	if (b_grade <= f_grade)
		this->_is_signed = true;
	else
		throw AForm::GradeTooLowException();
}

// design of choice: checks stay in base class
// once pass the checks, run derived class' implementation of executeAction()
void	AForm::execute(Bureaucrat const & executor) const
{
	bool	form_is_signed = this->isSigned();
	int		executor_grade = executor.getGrade();
	int 	grade_to_exec = this->getGradeToExec();
	
	if (!form_is_signed)
		throw FormNotSignedException();
	if (executor_grade > grade_to_exec)
		throw ExecGradeTooLowException();
	executeAction();
}

std::ostream&	operator<<(std::ostream& os, const AForm& f)
{
	os
		<< f.getName() << " ("
		<< (f.isSigned() ? "signed" : "not signed")
		<< "), grade to sign " << f.getGradeToSign()
		<< ", grade to execute " << f.getGradeToExec()
		<< ".";
	return (os);
}

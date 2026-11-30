#include "Bureaucrat.hpp"
#include "Form.hpp"

Bureaucrat::Bureaucrat() 
	: _name("Bureaucrat"), _grade(42) {}

Bureaucrat::Bureaucrat(const std::string& name, int grade)
	: _name(name), _grade(grade)
{
	if (grade < 1)
	{
		throw (GradeTooHighException());
	}
	else if (grade > 150)
	{
		throw (GradeTooLowException());
	}
}

Bureaucrat::Bureaucrat(const Bureaucrat& other)
	: _name(other._name), _grade(other._grade) {}

Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other)
{
	if (&other != this)
	{
		_grade = other._grade;
	}
	return (*this);
}

Bureaucrat::~Bureaucrat() {}

const char* Bureaucrat::GradeTooLowException::what() const throw()
{
	return ("grade is too low");
}

const char* Bureaucrat::GradeTooHighException::what() const throw()
{
	return ("grade is too high");
}

void	Bureaucrat::upGrade()
{
	if (_grade == 1)
		throw (GradeTooHighException());
	else
		_grade -= 1;
}

void	Bureaucrat::downGrade()
{
	if (_grade == 150)
		throw (GradeTooLowException());
	else
		_grade += 1;
}

std::string Bureaucrat::getName() const
{
	return (this->_name);
}

int	Bureaucrat::getGrade() const
{
	return (this->_grade);
}

void	Bureaucrat::signForm(Form& f) const
{
	try
	{
		f.beSigned(*this);
		std::cout
			<< this->getName()
			<< " signed "
			<< f.getName() << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout
			<< this->getName()
			<< " couldn't sign "
			<< f.getName()
			<< " because "
			<< e.what()
			<< "." << std::endl;
	}
}

std::ostream& operator<<(std::ostream& os, const Bureaucrat& b)
{
	os
		<< b.getName()
		<< ", bureaucrat grade "
		<< b.getGrade()
		<< ".";
	return os;
}

#include <iostream>
#include "Bureaucrat.hpp"

/*
 * Print a title line before each test, so the output shows which
 * test each line belongs to.
 */
static void	print_title(const std::string& title)
{
	std::cout << std::endl << "--- " << title << " ---" << std::endl;
}

int	main(void)
{
	Bureaucrat	john("John Cena", 42);

	/*
	 * Test: a valid bureaucrat.
	 * Expect: "John Cena, bureaucrat grade 42." and no exception.
	 */
	print_title("valid bureaucrat");
	std::cout << john << std::endl;

	/*
	 * Test: the copy constructor.
	 * Expect: the copy has the same name and the same grade as john.
	 */
	print_title("copy constructor");
	{
		Bureaucrat	bob(john);
		std::cout << bob << std::endl;
	}

	/*
	 * Test: the copy assignment operator.
	 * Expect: ann gets the grade of john (42) and keeps her own name,
	 * because _name is const.
	 */
	print_title("copy assignment");
	{
		Bureaucrat	ann("Anne", 1);
		std::cout << "before: " << ann << std::endl;
		ann = john;
		std::cout << "after:  " << ann << std::endl;
	}

	/*
	 * Test: grade 0 and grade -1 at construction.
	 * Expect: GradeTooHighException. The bureaucrat is not created,
	 * so the line after the constructor does not print.
	 */
	print_title("grade 0 at construction");
	try
	{
		Bureaucrat	zero("Mr. Zero", 0);
		std::cout << zero << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}
	print_title("grade -1 at construction");
	try
	{
		Bureaucrat	minus("Mr. Minus", -1);
		std::cout << minus << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}

	/*
	 * Test: grade 151 at construction.
	 * Expect: GradeTooLowException, caught as std::exception.
	 */
	print_title("grade 151 at construction");
	try
	{
		Bureaucrat	charles("Charles", 151);
		std::cout << charles << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}

	/*
	 * Test: catch the exact nested type.
	 * Expect: the catch of Bureaucrat::GradeTooLowException gets the
	 * exception. No catch of std::exception is necessary.
	 */
	print_title("catch the exact type");
	try
	{
		Bureaucrat	delta("Delta", 151);
		std::cout << delta << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException& e)
	{
		std::cout << "caught GradeTooLowException: " << e.what() << std::endl;
	}

	/*
	 * Test: upGrade() inside the range.
	 * Expect: grade 42 becomes grade 41, because grade 1 is the highest.
	 */
	print_title("upGrade inside the range");
	try
	{
		john.upGrade();
		std::cout << john << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}

	/*
	 * Test: upGrade() at grade 1.
	 * Expect: GradeTooHighException, and the grade stays 1.
	 * superman is declared before the try, so it still exists after
	 * the catch.
	 */
	print_title("upGrade at grade 1");
	Bureaucrat	superman("Superman", 1);
	try
	{
		superman.upGrade();
		std::cout << "not printed" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}
	std::cout << superman << std::endl;

	/*
	 * Test: downGrade() at grade 150.
	 * Expect: GradeTooLowException, and the grade stays 150.
	 */
	print_title("downGrade at grade 150");
	Bureaucrat	lastman("Last Man", 150);
	try
	{
		lastman.downGrade();
		std::cout << "not printed" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}
	std::cout << lastman << std::endl;

	return (0);
}

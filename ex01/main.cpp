#include <iostream>
#include "Bureaucrat.hpp"
#include "Form.hpp"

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
	/*
	 * Test: a valid form.
	 * Expect: all four values, and the form is not signed.
	 */
	print_title("valid form");
	{
		Form	tax("Tax Return", 50, 25);
		std::cout << tax << std::endl;
	}

	/*
	 * Test: grades outside 1 to 150 at construction.
	 * Expect: Form::GradeTooHighException for grade 0,
	 * Form::GradeTooLowException for grade 151. No form is printed.
	 */
	print_title("grade to sign 0");
	try
	{
		Form	bad("Bad Form", 0, 25);
		std::cout << bad << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}
	print_title("grade to execute 151");
	try
	{
		Form	bad("Bad Form", 50, 151);
		std::cout << bad << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "caught: " << e.what() << std::endl;
	}

	/*
	 * Test: catch the exact nested type of Form.
	 * Expect: the catch of Form::GradeTooLowException gets the exception.
	 * The catch of Bureaucrat::GradeTooLowException does not, because the
	 * two classes are different types.
	 */
	print_title("catch the exact type of Form");
	try
	{
		Form	bad("Bad Form", 151, 25);
		std::cout << bad << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException& e)
	{
		std::cout << "wrong catch: " << e.what() << std::endl;
	}
	catch (Form::GradeTooLowException& e)
	{
		std::cout << "caught Form::GradeTooLowException: " << e.what() << std::endl;
	}

	/*
	 * Test: a bureaucrat with grade 1 signs a form with grade 50 to sign.
	 * Expect: "Top signed Tax Return", then the form prints as signed.
	 */
	print_title("grade 1 signs");
	{
		Bureaucrat	top("Top", 1);
		Form		tax("Tax Return", 50, 25);
		top.signForm(tax);
		std::cout << tax << std::endl;
	}

	/*
	 * Test: the grade of the bureaucrat is equal to the grade to sign.
	 * Expect: "Ann signed Tax Return". An equal grade is enough.
	 */
	print_title("grade 50 signs, equal grade");
	{
		Bureaucrat	ann("Ann", 50);
		Form		tax("Tax Return", 50, 25);
		ann.signForm(tax);
		std::cout << tax << std::endl;
	}

	/*
	 * Test: the grade of the bureaucrat is one below the grade to sign.
	 * Expect: "Joe couldn't sign Tax Return because grade is too low.",
	 * and the form stays not signed.
	 */
	print_title("grade 51 cannot sign");
	{
		Bureaucrat	joe("Joe", 51);
		Form		tax("Tax Return", 50, 25);
		joe.signForm(tax);
		std::cout << tax << std::endl;
	}

	/*
	 * Test: the copy constructor and the copy assignment operator.
	 * Expect: the copy has the same name and grades, and is not signed
	 * (the copy constructor does not copy the signed flag).
	 * operator= copies only the signed flag: "Leave Request" keeps its
	 * own name and grades, and becomes signed.
	 */
	print_title("copies");
	{
		Bureaucrat	bob("Bob", 1);
		Form		tax("Tax Return", 50, 25);
		Form		leave("Leave Request", 100, 90);

		bob.signForm(tax);
	
		Form		copy(tax);  // copy is unsigned
		std::cout << "copy:  " << copy << std::endl;

		leave = tax;  // tax is signed, so leave becomes signed
		std::cout << "leave: " << leave << std::endl;
	}

	return (0);
}

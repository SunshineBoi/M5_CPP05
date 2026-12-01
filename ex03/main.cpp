#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"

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
	 * Seed the random numbers one time, for the robotomy.
	 */
	std::srand(std::time(NULL));

	/*
	 * Test: the example from the subject.
	 * Expect: "Intern creates Robotomy Request Form", then the form
	 * prints through operator<< with grades 72 and 45.
	 * The caller owns the form, so the test deletes it.
	 */
	print_title("subject example: robotomy request");
	{
		Intern	someRandomIntern;
		AForm*	rrf;

		rrf = someRandomIntern.makeForm("robotomy request", "Bender");
		std::cout << *rrf << std::endl;
		delete rrf;
	}

	/*
	 * Test: the three form names, then sign and execute each form.
	 * Expect: one "Intern creates" line per form. A form from the intern
	 * works like a form from ex02: "home_shrubbery" is created, the
	 * robotomy runs, and Ford is pardoned.
	 */
	print_title("three names, signed and executed");
	{
		Intern				intern;
		Bureaucrat			boss("Boss", 1);
		const std::string	names[3] = {
			"shrubbery creation", "robotomy request", "presidential pardon"
		};
		const std::string	targets[3] = { "home", "Marvin", "Ford" };

		for (int i = 0; i < 3; i++)
		{
			AForm*	form = intern.makeForm(names[i], targets[i]);
			boss.signForm(*form);
			boss.executeForm(*form);
			delete form;
		}
	}

	/*
	 * Test: an unknown form name.
	 * Expect: makeForm() throws Intern::UnknownFormException. The catch
	 * prints the error. The lines after makeForm() in the try do not run,
	 * and no form is created, so nothing is deleted.
	 */
	print_title("unknown name: coffee");
	{
		Intern	intern;

		try
		{
			AForm*	form = intern.makeForm("coffee", "Bender");
			std::cout << "not printed: " << *form << std::endl;
			delete form;
		}
		catch (const std::exception& e)
		{
			std::cout << "Intern cannot create coffee: " << e.what() << std::endl;
		}
	}

	/*
	 * Test: the name must match exactly.
	 * Expect: "Robotomy Request" (upper case) is not a known name,
	 * so it gives the same error as "coffee".
	 */
	print_title("unknown name: Robotomy Request (upper case)");
	{
		Intern	intern;

		try
		{
			AForm*	form = intern.makeForm("Robotomy Request", "Bender");
			delete form;
		}
		catch (const std::exception& e)
		{
			std::cout << "Intern cannot create Robotomy Request: " << e.what() << std::endl;
		}
	}

	/*
	 * Test: a copy of an intern.
	 * Expect: the copy creates forms like the original. Intern has no
	 * attributes, so the copy constructor and operator= copy nothing.
	 */
	print_title("copy of an intern");
	{
		Intern	original;
		Intern	copy(original);
		Intern	assigned;

		assigned = original;
		AForm*	a = copy.makeForm("presidential pardon", "Arthur");
		AForm*	b = assigned.makeForm("shrubbery creation", "garden");
		std::cout << *a << std::endl << *b << std::endl;
		delete a;
		delete b;
	}

	return (0);
}

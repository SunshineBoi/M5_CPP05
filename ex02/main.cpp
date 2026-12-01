#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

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
	 * Test: AForm is abstract.
	 * "AForm f;" does not compile, so this test cannot run it.
	 * Expect: a ShrubberyCreationForm prints through an AForm reference,
	 * with the name and grades 145 and 137 from the AForm part.
	 */
	print_title("shrubbery form through an AForm reference");
	{
		ShrubberyCreationForm	shrub("garden");
		AForm&					ref = shrub;
		std::cout << ref << std::endl;
	}

	/*
	 * Test: execute a form that is not signed.
	 * Expect: "not signed" error. The file "unsigned_shrubbery" is not created.
	 */
	print_title("execute an unsigned form");
	{
		Bureaucrat				boss("Boss", 1);
		ShrubberyCreationForm	shrub("unsigned");
		boss.executeForm(shrub);
	}

	/*
	 * Test: grade 146 signs a form that needs grade 145.
	 * Expect: "grade is too low". The form stays unsigned.
	 */
	print_title("grade 146 signs (needs 145)");
	{
		Bureaucrat				intern("Intern", 146);
		ShrubberyCreationForm	shrub("park");
		intern.signForm(shrub);
		std::cout << shrub << std::endl;
	}

	/*
	 * Test: grade 140 can sign (145) but cannot execute (137).
	 * Expect: the signature works, the execution gives an error,
	 * and the file "lowgrade_shrubbery" is not created.
	 */
	print_title("grade 140 signs, then executes (needs 137)");
	{
		Bureaucrat				clerk("Clerk", 140);
		ShrubberyCreationForm	shrub("lowgrade");
		clerk.signForm(shrub);
		clerk.executeForm(shrub);
	}

	/*
	 * Test: grade 137 executes a form that needs grade 137.
	 * Expect: an equal grade is enough. "home_shrubbery" is created.
	 */
	print_title("grade 137 executes (needs 137)");
	{
		Bureaucrat				clerk("Clerk", 137);
		ShrubberyCreationForm	shrub("home");
		clerk.signForm(shrub);
		clerk.executeForm(shrub);
	}

	/*
	 * Test: the file cannot be created (the folder does not exist).
	 * Expect: "file failed to open". executeForm() catches the exception
	 * two levels up, and does not print "executed".
	 */
	print_title("file cannot be created");
	{
		Bureaucrat				boss("Boss", 1);
		ShrubberyCreationForm	shrub("nofolder/home");
		boss.signForm(shrub);
		boss.executeForm(shrub);
	}

	/*
	 * Test: copies of a signed form.
	 * Expect: the copy constructor gives an unsigned form (choice from ex01),
	 * so its execution fails. Assignment copies the signature, so the
	 * execution of "copied" works and "copied_shrubbery" is created.
	 */
	print_title("copies of a signed form");
	{
		Bureaucrat				boss("Boss", 1);
		ShrubberyCreationForm	signed_form("copied");
		boss.signForm(signed_form);

		ShrubberyCreationForm	copy(signed_form);
		std::cout << "copy:     " << copy << std::endl;
		boss.executeForm(copy);

		ShrubberyCreationForm	assigned("assigned");
		assigned = signed_form;
		std::cout << "assigned: " << assigned << std::endl;
		boss.executeForm(assigned);
	}

	/*
	 * Test: robotomy grades (72 to sign, 45 to execute).
	 * Expect: grade 46 signs, but cannot execute. Grade 45 executes.
	 */
	print_title("robotomy: grade 46, then grade 45");
	{
		Bureaucrat			low("Low", 46);
		Bureaucrat			exact("Exact", 45);
		RobotomyRequestForm	robot("Bender");

		std::cout << robot << std::endl;
		low.signForm(robot);
		low.executeForm(robot);
		exact.executeForm(robot);
	}

	/*
	 * Test: robotomy success rate.
	 * Expect: drilling noise each time, then success about half of the
	 * time. The result changes on each run, because main seeds rand once.
	 */
	print_title("robotomy: ten executions");
	{
		Bureaucrat			boss("Boss", 1);
		RobotomyRequestForm	robot("Bender");

		boss.signForm(robot);
		for (int i = 0; i < 10; i++)
			boss.executeForm(robot);
	}

	/*
	 * Test: pardon grades (25 to sign, 5 to execute).
	 * Expect: grade 26 cannot sign. Grade 6 signs, but cannot execute.
	 * Grade 5 executes and prints the pardon.
	 */
	print_title("pardon: grade 26, grade 6, then grade 5");
	{
		Bureaucrat				clerk("Clerk", 26);
		Bureaucrat				deputy("Deputy", 6);
		Bureaucrat				chief("Chief", 5);
		PresidentialPardonForm	pardon("Arthur");

		std::cout << pardon << std::endl;
		clerk.signForm(pardon);
		deputy.signForm(pardon);
		deputy.executeForm(pardon);
		chief.executeForm(pardon);
	}

	/*
	 * Test: the three forms through AForm pointers.
	 * Expect: one loop signs and executes all three. Each form does its
	 * own action, because executeAction() is virtual.
	 */
	print_title("three forms through AForm pointers");
	{
		Bureaucrat				boss("Boss", 1);
		ShrubberyCreationForm	shrub("office");
		RobotomyRequestForm		robot("Marvin");
		PresidentialPardonForm	pardon("Ford");
		AForm*					forms[3] = { &shrub, &robot, &pardon };

		for (int i = 0; i < 3; i++)
		{
			boss.signForm(*forms[i]);
			boss.executeForm(*forms[i]);
		}
	}

	return (0);
}

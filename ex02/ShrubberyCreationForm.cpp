#include "ShrubberyCreationForm.hpp"
#include <fstream>

static const char*	TREE =
	"              .-~~~~~-.\n"
	"          .-~~   *     ~~-.\n"
	"        (    o     *     o  )\n"
	"     .-~   *    o    *    o  ~-.\n"
	"   (   o    *    o    *    o    )\n"
	"    ~-.___   \\    |    /   ___.-~\n"
	"            \\ \\   |   / /\n"
	"             \\ \\  |  / /\n"
	"              \\ \\ | / /\n"
	"                 |||\n"
	"                 |||\n"
	"          _______|||_______\n";

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("Shrubbery Creation Form", 145, 137), _target("new") {}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
	: AForm("Shrubbery Creation Form", 145, 137), _target(target) {}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other)
	: AForm(other), _target(other._target) {}  // AForm copy ctor copies its own part

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return (*this);
}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

const char*	ShrubberyCreationForm::FileOpenException::what() const throw()
{
	return ("file failed to open");
}

std::string	ShrubberyCreationForm::getTarget() const
{
	return (this->_target);
}

void	ShrubberyCreationForm::executeAction() const
{
	// create new file target_shrubbery and writes ascii trees
	std::ofstream	file((this->getTarget() + "_shrubbery").c_str());
	if (!file.is_open())
		throw FileOpenException();
	file << TREE;
}

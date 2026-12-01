*This project has been created as part of the 42 curriculum by kong.*

# CPP Module 05 — Exceptions

## Description

This module is about **exceptions** in C++. It builds one small
bureaucracy: bureaucrats with a grade, forms that they sign and execute,
and an intern who fills in the forms. Every invalid grade, and every
action that is not allowed, is reported with an exception that a caller
catches and explains.

Each exercise builds on the one before it:

| Exercise | Topic | Classes |
|---|---|---|
| `ex00` | A grade from 1 to 150, checked with exceptions | `Bureaucrat` |
| `ex01` | A form that a bureaucrat signs | `Bureaucrat`, `Form` |
| `ex02` | An abstract form and three concrete forms that do an action | `Bureaucrat`, `AForm`, `ShrubberyCreationForm`, `RobotomyRequestForm`, `PresidentialPardonForm` |
| `ex03` | An intern who creates a form from its name | The `ex02` classes, `Intern` |

A bureaucrat signs a form, then executes it. The form checks the grade
and the signature, and does its action:

```
Boss signed Presidential Pardon Form
Ford has been pardoned by Zaphod Beeblebrox.
Boss executed Presidential Pardon Form
```

When a check fails, the bureaucrat prints the reason that the exception
gives:

```
Clerk couldn't execute Shrubbery Creation Form because execution grade is too low.
```

The intern creates a form from its name:

```
Intern creates Robotomy Request Form
Intern cannot create coffee: unknown form name
```

## Instructions

Each exercise has its own `Makefile`, which builds one program:

| Exercise | Program | Argument |
|---|---|---|
| `ex00` | `bureaucrat` | None |
| `ex01` | `form` | None |
| `ex02` | `forms` | None |
| `ex03` | `intern` | None |

To build and run an exercise:

1. Go to the exercise directory, for example `cd ex02`.
2. Run `make`.
3. Run the program, for example `./forms`.

To check for memory errors, run the program with valgrind:

```sh
valgrind --leak-check=full ./forms     # ex02
valgrind --leak-check=full ./intern    # ex03
```

The `Makefile` rules:

```sh
make        # build the program; the object files go into build/
make clean  # remove the build/ directory
make fclean # remove the build/ directory and the program
make re     # run fclean, then build again
```

The compiler flags are `c++ -Wall -Wextra -Werror -std=c++98`.

About the tests:

- Each `main.cpp` runs its tests in separate blocks. Each block starts
  with a title line: `--- <test name> ---`.
- A comment above each block tells what the test checks and what to expect.
- A test that expects an error prints the message from `what()`. The
  program then continues with the next test.

The tests of `ex00`:

| Test | Expected |
|---|---|
| A valid bureaucrat, a copy, an assignment | `John Cena, bureaucrat grade 42.`; the assignment copies the grade, not the name |
| Grade 0, -1 or 151 at construction | `caught: cpp05: grade is too high` or `... too low` |
| Catch the exact nested type | `caught GradeTooLowException: ...` |
| `upGrade()` from 42, and at grade 1 | Grade 41; at grade 1 an error, and the grade stays 1 |
| `downGrade()` at grade 150 | An error, and the grade stays 150 |

The tests of `ex01`:

| Test | Expected |
|---|---|
| A valid form | `Form "Tax Return" (not signed), grade to sign 50, grade to execute 25.` |
| Grade to sign 0, grade to execute 151 | `caught: grade is too high` or `... too low` |
| Grade 1 and grade 50 sign (50 is needed) | `<name> signed Tax Return` |
| Grade 51 signs | `Joe couldn't sign Tax Return because grade is too low.` |
| A copy and an assignment of a signed form | The copy is not signed; the assignment copies the signature |

The tests of `ex02`:

| Test | Expected |
|---|---|
| A form printed through an `AForm&` | `Shrubbery Creation Form (not signed), grade to sign 145, grade to execute 137.` |
| Execute a form that is not signed | `... because form is not signed.` |
| Grade 146 signs, grade 140 executes, grade 137 executes a shrubbery | Too low, too low, then `home_shrubbery` is created |
| A target in a directory that does not exist | `... because file failed to open.` |
| A copy and an assignment of a signed form | The copy cannot be executed; the assignment can |
| Robotomy at grade 46 and 45, then ten executions | `drilling noise...`, then success or failure; the results change on each run |
| Pardon at grade 26, 6 and 5 | Only grade 5 executes it |
| The three forms in one loop through `AForm*` | Each form does its own action |

The tests of `ex03`:

| Test | Expected |
|---|---|
| `makeForm("robotomy request", "Bender")` (the subject example) | `Intern creates Robotomy Request Form` |
| The three names, then sign and execute each form | One `Intern creates` line and one action for each form |
| `"coffee"`, and `"Robotomy Request"` in upper case | `Intern cannot create ...: unknown form name` |
| A copy and an assignment of an intern | Both create forms |

The shrubbery tests create files with the name `<target>_shrubbery` in the
exercise directory. `make fclean` does not remove them.

## Technical Concepts

The concepts are grouped by exercise. The overview first explains
exceptions, because every exercise uses them.

### Overview: exceptions

- **Exception** — an object that a function *throws* when it cannot do
  its job. The normal flow stops, and the program jumps to the nearest
  `catch` that matches the type of the object.

```cpp
try
{
    Bureaucrat b("Bob", 151);   // the constructor throws
    std::cout << b << std::endl;   // skipped
}
catch (const std::exception& e)
{
    std::cout << "caught: " << e.what() << std::endl;
}
```

- **The module rule** — the subject: *"exception classes do not have to be
  designed in Orthodox Canonical Form"*, and each invalid grade throws an
  exception that the caller catches.
- **Nested exception class** — an exception class declared inside the class
  that throws it, so its full name says where it comes from:
  `Bureaucrat::GradeTooLowException`.
- **`what()`** — the virtual function of `std::exception` that returns the
  message. Each exception class overrides it:

```cpp
class GradeTooLowException : public std::exception
{
public:
    virtual const char* what() const throw();
};
```

- **`throw()` after the function** — a C++98 *exception specification*:
  `what()` promises that it throws nothing. It must match the declaration
  in `std::exception`, or the override does not compile.
- **Catch by reference** — `catch (const std::exception& e)` catches every
  class that inherits from `std::exception`, and `e.what()` calls the
  version of the real class. A catch by value copies only the
  `std::exception` part, so `what()` gives the generic message.
- **Look out for a `what()` without a body** — the declaration alone
  compiles, but the link fails with *undefined reference to vtable*. Every
  virtual function that is declared needs a body.
- **Look out for `public` before `std::exception`** — in a `class`, the
  base class is private by default. The class then is not a
  `std::exception` for the code outside it, so `catch (const
  std::exception&)` does not match, and the program stops:

| Declaration | `catch (const std::exception& e)` |
|---|---|
| `class E : std::exception` | Does not match: *terminate called after throwing an instance of 'E'* |
| `class E : public std::exception` | Matches |

### ex00 — Bureaucrat

#### 1. The grade and its checks

- **The scale** — grade 1 is the highest and 150 the lowest. To *increment*
  a grade moves it toward 1, so `upGrade()` subtracts 1:

| Call | Grade before | Grade after |
|---|---|---|
| `upGrade()` | 3 | 2 |
| `downGrade()` | 3 | 4 |
| `upGrade()` | 1 | Throws `GradeTooHighException`, stays 1 |
| `downGrade()` | 150 | Throws `GradeTooLowException`, stays 150 |

- **Check before the change** — the function throws before it changes the
  grade, so a failed call leaves the object as it was.
- **A throw in the constructor** — the object is never created, so there is
  no invalid bureaucrat to use later.

#### 2. A constant name and the copy assignment

- **`const` member** — `_name` is set once, in the initializer list of the
  constructor, and never changes:

```cpp
Bureaucrat::Bureaucrat(const std::string& name, int grade)
    : _name(name), _grade(grade)
{
    // the grade checks
}
```

- **Copy assignment** — `operator=` cannot change a `const` member, so it
  copies only the grade. The test shows `Anne` with the grade of the other
  bureaucrat.

#### 3. `operator<<` without `friend`

- **Free function** — `operator<<` has `std::ostream` on its left, so it
  cannot be a member of `Bureaucrat`. `friend` is forbidden, so it reads
  the object through the public getters:

```cpp
std::ostream& operator<<(std::ostream& os, const Bureaucrat& b)
{
    os << b.getName() << ", bureaucrat grade " << b.getGrade() << ".";
    return os;
}
```

- **Return the stream** — so the calls chain: `std::cout << b << std::endl`.

### ex01 — Form

#### 1. Two classes that need each other

- **Forward declaration** — `class Bureaucrat;` tells the compiler that the
  class exists, without its content. `Form.hpp` needs only that, because
  it uses `Bureaucrat` only as a reference. The `.cpp` includes the full
  header, because it calls `getGrade()`:

| File | Needs | Uses |
|---|---|---|
| `Form.hpp` | The name `Bureaucrat` | `class Bureaucrat;` |
| `Form.cpp` | The members of `Bureaucrat` | `#include "Bureaucrat.hpp"` |
| `Bureaucrat.hpp` | The name `Form` | `class Form;` |

- **Why not include both headers** — two headers that include each other
  make a loop. The include guards stop the loop, but then one class is
  used before it is declared.

#### 2. One class throws, the other catches

- **`Form::beSigned()`** — signs the form if the grade is high enough, which
  means a number that is less than or equal to the grade to sign.
  Otherwise it throws `Form::GradeTooLowException`.
- **`Bureaucrat::signForm()`** — calls `beSigned()` inside a `try`, so the
  bureaucrat decides what to print:

```cpp
try
{
    f.beSigned(*this);
    std::cout << getName() << " signed " << f.getName() << std::endl;
}
catch (const std::exception& e)
{
    std::cout << getName() << " couldn't sign " << f.getName()
              << " because " << e.what() << "." << std::endl;
}
```

- **The success line is inside the `try`** — after a throw it is skipped,
  so only one of the two lines prints.

#### 3. Copies of a form

- **Technical choice: a copy is not signed** — the copy constructor copies
  the name and the grades, and starts with `_is_signed` set to `false`. A
  copy is a new form, which nobody has signed yet.
- **Copy assignment** — the name and the grades are `const`, so
  `operator=` can only copy the signature. The assigned form is signed if
  the other one is.

### ex02 — Abstract form and concrete forms

#### 1. The abstract class `AForm`

- **Pure virtual function** — a virtual function with `= 0` and no body in
  the base class. A class with at least one is *abstract*: no object of it
  can be created.

```cpp
AForm                   f;                // error: cannot declare 'f' to be of abstract type 'AForm'
ShrubberyCreationForm   shrub("home");    // works: the real object is a concrete form
AForm&                  ref = shrub;      // works: a reference creates no object
AForm*                  ptr = &shrub;     // works: the same, as a pointer
```

- **Why `AForm.cpp` still exists** — every concrete form contains an
  `AForm` part. The constructor, the getters, `beSigned()` and `execute()`
  of `AForm` run for that part.
- **References and pointers** — code written for `AForm&` or `AForm*` works
  with every concrete form. `signForm()` and `executeForm()` take an
  `AForm&`, and `ex03` returns an `AForm*`.
- **Look out for a parameter by value** — `void f(AForm form)` does not
  compile, because it creates an `AForm` copy.

#### 2. One fixed `execute()`, one action for each form

- **Template method** — a design pattern: the base class fixes the steps,
  and each derived class writes one step. `AForm::execute()` does the
  checks for every form, then calls `executeAction()`, which each form
  writes:

```cpp
void AForm::execute(Bureaucrat const & executor) const
{
    if (!isSigned())
        throw FormNotSignedException();
    if (executor.getGrade() > getGradeToExec())
        throw ExecGradeTooLowException();
    executeAction();   // virtual: the version of the real form runs
}
```

- **The subject** — *"You must check that the form is signed and that
  the grade of the bureaucrat attempting to execute the form is high
  enough"*. With the checks in the base class, they are written once.
- **`execute()` is not virtual** — a concrete form cannot replace it, so it
  cannot skip the checks.
- **`executeAction()` is `protected`** — a public action can be called
  directly, with no checks. `protected` lets `AForm::execute()` call it and
  blocks every call from outside:

```cpp
shrub.executeAction();   // error: 'executeAction' is protected within this context
```

- **`const`** — the subject gives `execute()` as `const`, so
  `executeAction()` is `const` too. A `const` function can call only
  `const` members.
- **`virtual` in the concrete class is optional** — a function that
  overrides a virtual function is virtual by itself.
- **Look out for signing in `execute()`** — signing and executing are two
  separate actions of the caller. `FormNotSignedException` is for a caller
  that skips the signature.

#### 3. An exception through the layers

- **Propagation** — a `throw` goes up through the calls until it reaches
  the first matching `catch`. That `catch` does not have to be one level
  above the `throw`:

```
Bureaucrat::executeForm(form)
  try {
    form.execute(*this)
      AForm::execute()
        not signed?       -> throw FormNotSignedException --------+
        grade too low?    -> throw ExecGradeTooLowException ------+
        executeAction()                                           |
          ShrubberyCreationForm::executeAction()                  |
            cannot open?  -> throw FileOpenException -------------+
    print "<bureaucrat> executed <form>"   (skipped on a throw)   |
  }                                                               |
  catch (const std::exception& e)  <------------------------------+
    print "<bureaucrat> couldn't execute <form> because <what>."
```

- **Stack unwinding** — on the way up, the rest of each function is
  skipped, and its local objects are destroyed. An open `std::ofstream`
  closes its file.
- **One `catch`** — the lower layers have no `try`. An exception caught
  inside `execute()` never reaches `executeForm()`, which then prints
  `executed` for a form that failed.

#### 4. A concrete form

- **Fixed name and grades** — each class passes them to the `AForm`
  constructor. The target is the only parameter:

| Form | Grade to sign | Grade to execute | Action |
|---|---|---|---|
| `ShrubberyCreationForm` | 145 | 137 | Writes ASCII trees into `<target>_shrubbery` |
| `RobotomyRequestForm` | 72 | 45 | Drilling noises, then success 50% of the time |
| `PresidentialPardonForm` | 25 | 5 | Prints the pardon |

```cpp
RobotomyRequestForm::RobotomyRequestForm(const std::string& target)
    : AForm("Robotomy Request Form", 72, 45), _target(target) {}
```

- **Copies** — the copy constructor passes `other` to `AForm(other)`, and
  `operator=` calls `AForm::operator=(other)`. The attributes of `AForm`
  are private, so only `AForm` can copy them.
- **Why the name does not use the target** — the name is `const` and the
  target is copied by `operator=`. A name built from the target would then
  name a different target after an assignment.
- **`getTarget()` returns a copy** — a `const` function cannot return a
  non-const reference to a member.
- **Look out for the destructor** — it has no initializer list. The
  destructor of `AForm` runs by itself after it.

#### 5. Writing a file: `std::ofstream`

- **`std::ofstream`** — from `<fstream>`. It writes to a file the way
  `std::cout` writes to the screen, and closes the file when it is
  destroyed:

```cpp
std::ofstream file((getTarget() + "_shrubbery").c_str());
if (!file.is_open())
    throw FileOpenException();
file << TREE;
```

- **`.c_str()`** — in C++98, the constructor takes a `const char*`, not a
  `std::string`.
- **`is_open()`** — `false` when the file cannot be created, for example in
  a directory that does not exist.
- **The tree** — one `static const char*` at the top of the `.cpp`. `static`
  keeps the name in that file, and `\\` writes one `\` into the file.

#### 6. Random numbers: the robotomy

- **`std::rand() % 2`** — 0 or 1, so each execution has a 50% chance. *50%
  of the time* is a probability: ten executions do not always give five
  successes.
- **`std::srand(std::time(NULL))`** — once, at the start of `main`. Without
  a seed, every run gives the same results.
- **Look out for `srand` at file scope** — a statement cannot stand outside
  a function: *expected constructor, destructor, or type conversion before
  '(' token*.
- **A failed robotomy is not an exception** — the form was executed, and
  the operation did not work. A throw would make `executeForm()` print
  `couldn't execute`.

### ex03 — Intern

#### 1. A table of creator functions

- **The rule** — the subject rejects *"an excessive if/elseif/else
  structure"*.
- **The table** — two arrays in the same order: the form names, and
  pointers to functions that create each form. One loop finds the name
  and calls the function at the same index:

```cpp
typedef AForm* (*FormCreation)(const std::string& target);

static AForm* createRobotomy(const std::string& target)
{
    return (new RobotomyRequestForm(target));
}

const int    size = 3;
std::string  names[size] = {"shrubbery creation", "robotomy request", "presidential pardon"};
FormCreation forms[size] = {createShrubbery, createRobotomy, createPresidential};

for (int i = 0; i < size; i++)
    if (name == names[i])
        return (forms[i](target));   // after "Intern creates <form>"
throw UnknownFormException();
```

- **Pointer to a function** — holds the address of a function, and calls it
  like the function itself. Read the declaration from the name outwards:
  `forms` is an array of pointers to functions that take a `const
  std::string&` and return an `AForm*`.
- **Look out for the parentheses** — without them, the `*` belongs to the
  return type:

```cpp
AForm* *forms[3](const std::string&);   // error: declaration of 'forms' as array of functions
AForm* (*forms[3])(const std::string&); // an array of 3 pointers to functions
```

- **`typedef`** — gives the pointer type a name, so the array declaration
  stays short.
- **Look out for the loop bound** — the bound is the number of items. On an
  array of strings, `names->length()` is the length of the first string,
  not the number of strings.
- **Look out for `int size`** — an array whose size is not a constant is a
  *variable length array*. g++ accepts it as an extension, but it is not
  C++98, and `-pedantic` rejects it. Use `const int`.

#### 2. An unknown name

- **Technical choice: an exception** — the subject asks for *"an explicit
  error message"*. `makeForm()` throws `Intern::UnknownFormException`, and
  the caller's `catch` prints it. `makeForm()` then never returns a
  pointer that is not a form:

| Choice | The caller |
|---|---|
| Return `NULL` | Must check the pointer before each use; a missed check crashes |
| Throw (this project) | Puts the call in a `try`; the lines after the call are skipped |

- **No unique characteristics** — the subject says that the intern has no
  name, no grade and nothing special. `Intern` has no attributes. A nested
  exception class is a type, not data, so it does not change that.
- **No leak on the throw** — `makeForm()` throws before any `new`.

#### 3. Who deletes the form

- **The caller owns the form** — `makeForm()` creates it with `new`, so the
  caller deletes it:

```cpp
AForm* rrf = someRandomIntern.makeForm("robotomy request", "Bender");
boss.signForm(*rrf);
boss.executeForm(*rrf);
delete rrf;   // ~RobotomyRequestForm() runs first, then ~AForm()
```

- **Virtual destructor** — `~AForm()` is `virtual`. Without it, a `delete`
  through an `AForm*` does not run the destructor of the real form, which
  is undefined behavior.

#### 4. Printing a form or a pointer

- **`operator<<` takes a form** — its parameter is `const AForm&`. A pointer
  does not match it, so the built-in `operator<<` for pointers prints the
  address:

| Code | Type | Prints |
|---|---|---|
| `std::cout << f` | `AForm*` | The address: `0x55d1c2a3eeb0` |
| `std::cout << *f` | `AForm&` | `Robotomy Request Form (not signed), grade to sign 72, grade to execute 45.` |
| `std::cout << f->getName()` | `std::string` | `Robotomy Request Form` |

## Resources

**References**

- [cppreference — Exceptions](https://en.cppreference.com/w/cpp/language/exceptions)
- [cppreference — throw expression](https://en.cppreference.com/w/cpp/language/throw)
- [cppreference — try block](https://en.cppreference.com/w/cpp/language/try_catch)
- [cppreference — std::exception](https://en.cppreference.com/w/cpp/error/exception)
- [cppreference — Dynamic exception specification](https://en.cppreference.com/w/cpp/language/except_spec)
- [cppreference — Nested classes](https://en.cppreference.com/w/cpp/language/nested_types)
- [cppreference — Constructors and member initializer lists](https://en.cppreference.com/w/cpp/language/constructor)
- [cppreference — Abstract class](https://en.cppreference.com/w/cpp/language/abstract_class)
- [cppreference — virtual function specifier](https://en.cppreference.com/w/cpp/language/virtual)
- [cppreference — Access specifiers](https://en.cppreference.com/w/cpp/language/access)
- [cppreference — std::basic_ofstream](https://en.cppreference.com/w/cpp/io/basic_ofstream)
- [cppreference — std::rand](https://en.cppreference.com/w/cpp/numeric/random/rand)
- [cppreference — Pointers to functions](https://en.cppreference.com/w/cpp/language/pointer#Pointers_to_functions)
- [Refactoring Guru — Template Method](https://refactoring.guru/design-patterns/template-method)

**AI usage**

AI was used throughout this project as a learning and review tool.
Specific uses:

- **Conceptual explanation**
  - How an exception goes from `throw` to the first matching `catch`, through more than one function
  - Why a pure virtual function makes `AForm` abstract, and why `AForm.cpp` still exists
  - Why an `AForm&` or `AForm*` can refer to a concrete form
  - Why `virtual` is optional on an override
  - How `std::ofstream` writes the shrubbery file
  - Why `operator<<` prints an address for an `AForm*`
  - Why a private base class stops the `catch`
- **Design review**
  - The checks in `AForm::execute()` and the protected `executeAction()` (template method)
  - Fixed form names instead of names built from the target
  - A failed robotomy as a message, not an exception
  - Where `std::srand` is called
  - The table of names and creator functions in `Intern`
  - An exception for an unknown form name
- **Code review**
  - Checked each class against the subject PDF
  - Compiled with `-std=c++98`, and ran the tests with valgrind and sanitizers
  - Reviewed the exception classes, the copy members and the `Intern` loop
  - Wrote the `Makefile` files, the test `main.cpp` files and `operator<<` of the forms

The final decisions were made manually. AI was used to ask questions,
review drafts, and reason through edge cases.

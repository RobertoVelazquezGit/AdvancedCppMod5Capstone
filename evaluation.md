What is the primary purpose of using exception handling in C++ instead of traditional error codes?
To prevent the need for any error checking throughout the codebase
To improve program execution speed by skipping error-prone code sections
To eliminate all runtime errors from the program automatically
To separate error handling logic from core program logic, resulting in cleaner and more maintainable code #

When creating a custom exception class in C++, which of the following is an essential best practice?
The custom exception should be declared as a struct rather than a class for better performance
The custom exception should inherit from std::exception and override the what() method to provide specific error information #
The custom exception should avoid inheriting from any standard library classes to maintain independence
The custom exception should only include a constructor without any methods for retrieving error details

What happens during the stack unwinding process when an exception is thrown in C++?
The program terminates immediately without executing any remaining code
Stack frames unwind sequentially until a compatible catch block is found, allowing for proper cleanup and exception handling #
The exception is logged to a file and the program continues normal execution
All variables in the program are reset to their default values

Which debugging tool is specifically designed to detect memory leaks and memory management errors in C++ applications?
Valgrind #
Visual Studio Debugger
Catch2
GDB (GNU Debugger)

What is the primary benefit of using dependency injection when designing testable C++ code?
It increases the execution speed of the application by reducing function calls
It decouples components by managing dependencies externally, allowing easy substitution with mocks or stubs during testing #
It eliminates the need for writing test cases entirely
It automatically generates unit tests for all classes in the application

Which testing framework is specifically mentioned as being favored for its straightforward syntax and ability to craft concise unit tests in C++?
pytest
Mocha
Catch2 #
JUnit

What is one of the key capabilities that AI code review tools provide to enhance the software development process?
AI tools completely replace the need for human code reviewers
AI tools automatically implement all code changes without developer oversight
AI tools guarantee that code will have zero defects after review
AI tools identify style deviations, security vulnerabilities, and anti-patterns while providing automated suggestions for improvements #

Which of the following represents an anti-pattern that AI tools can effectively detect in C++ code?
Following separation of concerns in code architecture
Excessive use of global variables that can lead to unpredictable behavior and maintainability issues #
Using encapsulation and proper class design principles
Implementing polymorphic interfaces for extensibility

What is the recommended approach when using GDB to debug a C++ program effectively?
Set strategic breakpoints at critical code sections, inspect variable states, and analyze the call stack to trace execution flow #
Use GDB exclusively for syntax error detection before compilation
Modify the source code directly within GDB to fix errors during execution
Run the entire program without interruption and review logs afterward

Why is the separation of concerns principle important when designing testable C++ code?
It guarantees that no exceptions will be thrown during program execution
It eliminates the need for any debugging during the development process
It ensures each component has a distinct, focused responsibility, allowing modules to be tested independently and making bugs easier to identify #
It increases the total number of lines of code, making the project appear more substantial
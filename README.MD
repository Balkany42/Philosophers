*This project has been created as part of the 42 curriculum by mgrager.*

# Philosophers

# Description
The Philosophers project, part of the 42 school curriculum, explores the fundamentals of concurrent programming and process synchronization through the classic Dining Philosophers problem. The main objective is to understand how multiple threads or processes can safely share limited resources without causing deadlocks, race conditions, or starvation.

In this project, several philosophers sit around a table, alternating between thinking, eating, and sleeping. To eat, each philosopher must pick up two forks, which are shared with their neighbors. The challenge lies in designing a system that ensures all philosophers can eat without conflicts, while maintaining efficient resource management and avoiding situations where the program freezes or behaves unpredictably.

Through this implementation, the project introduces key concepts such as thread creation, mutexes, synchronization mechanisms, and precise timing control. It also emphasizes writing clean, robust, and well-structured code capable of handling edge cases and concurrency-related issues.


## Instructions
To compile the Philosophers project, use the provided Makefile. Simply run the command make in the project directory to build the executable. This will compile all required source files using the appropriate compiler flags. To clean the compiled objects and executable, use make clean or make fclean, and make re to rebuild the project from scratch.

No additional installation steps are required, as the project relies only on standard C libraries and system functions available on Unix-based systems.

To execute the program, run the generated executable followed by the required arguments:

./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

number_of_philosophers: the number of philosophers (and forks).
time_to_die: time in milliseconds before a philosopher dies if they do not start eating.
time_to_eat: time in milliseconds a philosopher spends eating.
time_to_sleep: time in milliseconds a philosopher spends sleeping.
number_of_times_each_philosopher_must_eat (optional): simulation stops when each philosopher has eaten at least this number of times.

Example:

./philo 5 800 200 200

This command runs the simulation with 5 philosophers, where each philosopher has 800 ms before dying, eats for 200 ms, and sleeps for 200 ms.

## Compilation
Compilation
The project is compiled using a Makefile containing at least the following rules:
all, clean, fclean, re.
Compilation command:
make or make bonus
This produces an executable named pipex.

## AI Usage
Per the subject instructions, strict guidelines regarding AI usage were followed.
AI has not been used for the completion of this project.

## Resources
Essential documentation
- man pages relatives to the project
- youtube videos
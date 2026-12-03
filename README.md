*This project has been created as part of the 42 curriculum by xupan, mlaurent.*

# Minishell

A simple UNIX shell developed as part of the 42 School curriculum.

## Description

Minishell is a project from the 42 Common Core. The goal is to create a simple shell inspired by Bash, implementing some of its core functionalities.

The project involves understanding how shells work, handling processes, managing file descriptors, and interacting with the operating system through system calls.

The shell is able to:

Display a prompt while waiting for user input.
Execute commands using the system's PATH.
Handle pipes and redirections.
Support environment variables.
Implement built-in commands.
Handle signals such as Ctrl-C, Ctrl-D, and Ctrl-\.

## Features

Command execution
Execute commands using absolute or relative paths.
Search for executables through the PATH environment variable.
Support command arguments.
Handle commands with or without environment variables.
Built-in commands

### The following built-ins are implemented:

echo	    Display text, with support for the -n option.
cd	        Change the current working directory.
pwd	        Display the current working directory.
export	    Create or modify environment variables.
unset	    Remove environment variables.
env	        Display environment variables.
exit	    Exit the shell.

### Redirections

The shell supports the following redirections:

Redirect standard input :                                     <	

Redirect standard output (overwrite) :                        >	

Redirect standard output (append) :                           >>	

Here-document (read input until a delimiter is encountered) : <<	

### Pipes

Support pipelines using |.
Connect the output of one command to the input of the next.
Support multiple commands in a pipeline.

Example:

bash
ls -l | grep minishell | wc -l

### Environment variables

Expand environment variables using $VARIABLE.
Expand $? to retrieve the exit status of the last executed command.
Handle environment variables inside command arguments.

### Signals

The shell handles the following signals:

Signal	Behavior
Ctrl-C (SIGINT)	Interrupt the current command or display a new prompt.
Ctrl-D	Exit the shell when entered on an empty prompt.
Ctrl-\ (SIGQUIT)	Ignored at the prompt; handled appropriately during command execution.

## Compilation

### Requirements
GCC and make

git clone https://github.com/Chromoshadow/Minishell.git
cd minishell
make

This generates the minishell executable.

### Available Makefile rules

Rule	Description
make	Compile the project.
make clean	Remove object files.
make fclean	Remove object files and the executable.
make re	Clean and recompile the project.

## Usage

Run the shell:

bash
./minishell

You will see a prompt:

bash
Minishell > 

You can now execute commands just like in a regular shell:

bash
Minishell > echo "Hello, World!"
Hello, World!

Minishell > pwd
/home/user/minishell

Minishell > export USER=42
Minishell > echo $USER
42

Minishell > ls -l | grep README
-rw-r--r-- 1 user user  README.md

Exit the shell using:

bash
Minishell > exit

## Concepts Learned

This project provides practical experience with:

Process creation and management (fork, execve, waitpid).
File descriptor manipulation (dup, dup2, close).
Pipes (pipe).
Input and output redirections.
Signal handling (sigaction, signal).
Environment variable management.
Parsing and tokenization.
Memory allocation and management.
Terminal interaction using the Readline library.

## References

Bash Reference Manual
GNU Readline Documentation
Linux Man Pages
42 School

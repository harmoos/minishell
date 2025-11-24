# 💻 minishell - The Custom Unix Shell

# 🌟 Overview

minishell is a 42 school project aimed at creating a simplified version of the Bash shell. The challenge involves implementing the core functionality of a command interpreter, including execution of external programs, handling of environment variables, and managing input/output redirection.

This project demonstrates a thorough understanding of Unix system calls, process creation (fork), inter-process communication (pipe), and environment management.

# ✨ Features

    Prompt & Command Line: Displays a custom prompt and reads commands from standard input.

    External Command Execution: Executes system binaries (e.g., ls, grep, cat) by searching the $PATH environment variable using execve.

    Pipes (|): Supports running multiple commands connected by pipes, routing the output of one command to the input of the next.

    I/O Redirections: Handles standard input/output redirection:

        <: Input redirection.

        >: Output redirection (truncates file).

        >>: Output redirection (appends to file).

    Here Document (Bonus <<): Implements the here document feature, taking input from the command line until a specified delimiter is encountered.

    Standard Built-in Commands: Implementation of core built-in functions:

        echo (with option -n)

        cd (with only a relative or absolute path)

        pwd

        export (without options)

        unset

        env

        exit

    Signal Handling (Bonus): Correctly handles signals such as Ctrl-C (SIGINT), Ctrl-D (EOF), and Ctrl-\ (SIGQUIT).

    Environment Variables: Correctly handles and expands variables prefixed with $ (e.g., $USER, $PATH).

    Error Management: Displays meaningful errors when commands are not found, permissions are denied, or syntax is incorrect.

# 🛠️ Installation & Usage

- Prerequisites

The project is built in C and relies only on standard Unix libraries.

- Building the Project

Compile: Run make to compile the executable.

    make

  This will generate the executable file named minishell.

- Running the Shell

Simply execute the compiled binary:

./minishell

The shell will launch, display your custom prompt (e.g., minishell$ ), and await commands.

Examples

Command	Description
- ls -l	Executes the external ls command.
- `cat file.txt	grep "keyword"`
- echo "hello" >> output.txt	Appends "hello" to output.txt.
- export VAR=value	Adds or modifies the environment variable VAR.
- grep $VAR < input.txt	Uses the expanded value of VAR as an argument.
- cat << END	Initiates a here document waiting for input until the word END.

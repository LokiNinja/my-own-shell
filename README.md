# my-own-shell

A Unix-like command-line shell written from scratch in modern C++23. This project explores shell internals, Unix process management, parsing, and resource ownership through a practical implementation.

Originally developed as part of the [CodeCrafters Build Your Own Shell challenge](https://codecrafters.io/), the project has completed all stages available at the time of completion and continues as an independent personal project.

## Features

- Interactive command prompt and command history
- Built-in commands and external program execution
- Executable lookup through `PATH`
- Single and double quoting and escape sequences
- Standard input, output, and error redirection
- Multi-command pipelines
- Background execution and job management
- Tab completion, including programmable command-based completion
- Shell variables and parameter expansion (`$name` and `${name}`)

## Architecture

The shell separates command parsing from execution, with dedicated components for the major responsibilities:

| Component | Responsibility |
| --- | --- |
| Lexer | Tokenizes input, recognizing quoting, escapes, operators, and variable expansions. |
| Parser | Converts tokens into an abstract syntax tree (AST). |
| Execution | Evaluates command nodes and coordinates built-ins, external processes, and pipelines. |
| File descriptor management | Uses RAII to manage descriptor lifetimes and redirection. |
| Background job registry | Tracks background processes and reaps completed children. |
| Completion | Provides interactive and programmable command completion. |

The implementation makes use of modern C++ features, including templates, generators, and RAII, alongside POSIX process and file descriptor APIs.

## Building

The project is developed on Linux (including WSL) using:

- A C++23-capable compiler (developed with GCC 14)
- CMake
- GNU Readline development libraries

On Ubuntu, install the necessary dependencies if they are not already available:

```sh
sudo apt install g++-14 cmake libreadline-dev
```

Configure and build from the repository root:

```sh
cmake -S . -B build -DCMAKE_CXX_COMPILER=g++-14
cmake --build build
```

The original CodeCrafters launcher can also be used from the repository root:

```sh
./your_program.sh
```

## Examples

```sh
echo "Hello, world!"
pwd
ls | grep cpp
echo hello > output.txt
cat output.txt
sleep 10 &
jobs
declare name=world
echo "Hello, ${name}!"
```

## Project Scope

This is an educational shell implementation, not a drop-in replacement for Bash or a fully POSIX-compliant shell. Its focus is understanding the mechanisms behind command interpretation and execution while developing a maintainable modern C++ codebase.

## Acknowledgments

[CodeCrafters](https://codecrafters.io/) for the original challenge and its incremental test suite.

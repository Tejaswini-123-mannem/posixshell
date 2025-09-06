# MyShell -- Custom Linux Shell

## 📌 Overview

**MyShell** is a custom Linux shell implemented in C++:
1.It supports essential shell features like command execution, built-in commands, piping, redirection, and command history.
2.The project is modular, with clear separation between parsing, built-inhandling, and system-level execution.

------------------------------------------------------------------------

## ✨ Features

-   Built-in Commands
    -   `cd` -- change directory
    -   `ls` -- list files (supports flags like `-a`, `-l`,`-al`,...)
    -   `pinfo` -- display process information\
    -   `echo`, `pwd`, `exit`, etc.
-   Command Execution
    -   Run external programs (e.g., `vim`, `gcc`, `cat`)
-   Foreground/background process
    -   gedit ,gedit&
-   I/O Redirection
    -   Input (`<`), Output (`>`), Append (`>>`)
-   Piping
    -   Supports multiple pipes (`cmd1 | cmd2 | cmd3`)
-   Autocomplete
    -   Tab-based autocomplete for commands and paths
-   Command History
    -   Stores history in `.myshell_history`

------------------------------------------------------------------------

## 🛠️ Build Instructions

1.  Extract the repository and navigate to it:
    bash:
    cd 2025201002_Assignment2
2.  Compile using `make`:
    bash:
    make
3.  This creates an executable:
    bash:
    myshell


------------------------------------------------------------------------

## 🚀 Usage

Run the shell:

  bash:
./myshell

Examples inside MyShell:

bash:
ls -l
cat file.txt | grep hello
pinfo
echo Hello World > out.txt


Exit the shell:

bash:
exit

------------------------------------------------------------------------

## 📂 Directory Structure

    2025201002_Assignment2/
    │── myshell               # Executable (after build)
    │── makefile              # Build script
    │── .myshell_history      # Stores command history
    │── include/              # Header files
    │   ├── prompt.h
    │   ├── builtins.h
    │   ├── runcommands.h
    │   ├── system.h
    │   └── autocomplete.h
    │── src/                  # Source code
    │   ├── main.cpp
    │   ├── builtins.cpp
    │   ├── prompt.cpp
    │   ├── runcommands.cpp
    │   ├── system.cpp
    │   ├── autocomplete.cpp
    │   └── dummy.cpp
    │── .vscode/              # Editor configs
    │── Readme                # Original notes




*This project has been created as part of the 42 curriculum by ipafnuto, boschwie.*

# Minishell

## Description

**Minishell** is a small UNIX shell written in **C**, modelled on the behaviour of **bash**.

It reads a command line, splits it into tokens, expands variables, handles quotes and redirections, then runs the resulting pipeline using `fork`, `execve`, `pipe` and `dup2`. The goal of the project is to understand what really happens between pressing <kbd>Enter</kbd> and seeing a program's output: processes, file descriptors, signals and terminal settings.

---

## Features

### Command line
- Interactive prompt with history (GNU **readline**)
- Commands resolved through `PATH`, or run by relative or absolute path
- Single quotes `'...'` (no interpretation) and double quotes `"..."` (only `$` is expanded)

### Expansions
- Environment variables: `$NAME`
- Last exit status: `$?`
- Shell PID: `$$`

### Redirections and pipes
| Operator | Meaning |
| :------- | :------ |
| `<`      | Redirect input from a file |
| `>`      | Redirect output to a file (truncate) |
| `>>`     | Redirect output to a file (append) |
| `<<`     | Heredoc: read input until a delimiter line (no expansion if the delimiter is quoted) |
| `\|`     | Pipe the output of one command into the next |

### Built-ins
| Command  | Description |
| :------- | :---------- |
| `echo`   | Print arguments, with `-n` support |
| `cd`     | Change the current directory |
| `pwd`    | Print the current directory |
| `export` | Set or list environment variables |
| `unset`  | Remove environment variables |
| `env`    | Print the environment |
| `exit`   | Exit the shell with an optional status |

### Signals
| Key | Behaviour |
| :-- | :-------- |
| <kbd>Ctrl</kbd>+<kbd>C</kbd>  | Discard the current line and show a new prompt |
| <kbd>Ctrl</kbd>+<kbd>D</kbd>  | Exit the shell |
| <kbd>Ctrl</kbd>+<kbd>\\</kbd> | Ignored at the prompt |

Child processes get the default signal behaviour back, as in bash.

---

## Instructions

### Requirements
- Linux
- `cc` and `make`
- GNU readline development headers (for example `libreadline-dev` on Debian/Ubuntu)

### Build

```bash
make
```

### Run

```bash
./minishell
```

Start it with `c` to get a coloured prompt showing `user@host:cwd` and the last exit status:

```bash
./minishell c
```

### Other Makefile rules

| Rule         | Description |
| :----------- | :---------- |
| `make run`   | Build and start the shell |
| `make runv`  | Run under **valgrind** (leaks and open file descriptors), using `valgrind.supp` to hide readline's own leaks |
| `make norm`  | Check the code with norminette |
| `make clean` / `fclean` / `re` | Usual cleanup and rebuild rules |

### Example

```text
$> export NAME=world
$> echo "hello $NAME" | tr a-z A-Z > out.txt
$> cat < out.txt
HELLO WORLD
$> cat << EOF
> exit status was $?
> EOF
exit status was 0
```

---

## How it works

Each line goes through the same steps:

1. **Read** (`src/input`): readline shows the prompt, the line is added to history, and basic syntax is checked.
2. **Lex** (`src/parsing/lexer_*`): a small state machine splits the line into words and operators (`|`, `<`, `>`, `>>`, `<<`) while respecting quotes.
3. **Expand** (`src/parsing/expansions_*`): `$NAME`, `$?` and `$$` are replaced, except inside single quotes, and the result is split into words again.
4. **Dequote** (`src/parsing/dequote*`): quotes are removed from each word once they are no longer needed.
5. **Build commands** (`src/command`): tokens are grouped into commands with their arguments and redirections. Heredocs are read before anything runs.
6. **Execute** (`src/execution`): a single built-in runs in the shell process itself, so `cd` and `export` keep their effect. Everything else is forked, connected through pipes and run with `execve`. The shell then waits for every child and keeps the exit status of the last one.

### Project structure

```
.
├── inc/              Headers
├── src/
│   ├── main/         Entry point, environment, signals, terminal settings
│   ├── input/        Prompt and read loop
│   ├── parsing/      Lexer, expansions, dequoting, PATH resolution
│   ├── command/      Command building, redirections, heredocs
│   ├── execution/    fork / execve / pipes / wait
│   ├── builtins/     echo, cd, pwd, export, unset, env, exit
│   ├── helpers/      String, list and memory utilities
│   └── error/        Error messages and exit codes
├── Makefile
└── valgrind.supp
```

---

## Resources

- [Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html), used as the reference for expected behaviour
- [GNU Readline documentation](https://tiswww.case.edu/php/chet/readline/rltop.html)
- Manual pages: `fork(2)`, `execve(2)`, `pipe(2)`, `dup2(2)`, `waitpid(2)`, `sigaction(2)`, `termios(3)`

<!-- TODO: add an "AI Usage" section here if AI tools were used during the project (required by 42 for new READMEs). -->

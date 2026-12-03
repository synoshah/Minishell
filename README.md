# Minishell

*This project has been created as part of the 42 curriculum by synoshah, jalosta-.*

## Description

Minishell is a bare bones Unix shell written in C, modeled after Bash.

The goal was to rebuild how a terminal actually works under the hood without using `system()` or high level shortcuts. When you type a command into a terminal, a lot happens before anything runs: quotes have to be resolved, `$VAR` values expanded, pipes wired between processes, and signals handled differently depending on whether the shell is waiting at a prompt or running a child process.

This project handles the full cycle manually—from reading a line of text to managing file descriptors and waiting on forked processes.

### What it does
- Reads input interactively with history support (`readline`)
- Tokenizes input and handles single (`'`) and double (`"`) quote rules
- Expands environment variables (`$VAR`) and the last exit status (`$?`)
- Catches syntax errors (unclosed quotes, stray pipes, broken redirections) before executing anything
- Handles input/output redirections (`<`, `>`, `>>`) and heredocs (`<<`)
- Chains multiple commands together using pipes (`|`)
- Runs built-in commands (`echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`) directly inside the shell process when needed
- Handles `Ctrl+C`, `Ctrl+\`, and `Ctrl+D` to match Bash behavior in interactive mode and during child execution

## How it works

Input moves through a straight pipeline before any command executes:

```text
shell_loop -> readline -> process_input -> lexer -> check_syntax -> parse_input -> execute_cmds

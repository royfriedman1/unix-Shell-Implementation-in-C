# OS HW1 – Unix Shell Implementation in C

Implementation of a Unix-like shell in C, written as part of the Operating Systems course (0368-2162) at Tel Aviv University.

The shell supports running external programs as foreground or background processes, manages up to 4 concurrent background jobs, and provides three built-in commands: `cd`, `jobs`, and `exit`. It uses `fork`/`execvp` for process creation, `waitpid` with `WNOHANG` for non-blocking background reaping, and tracks active jobs in a fixed-size array.

## Overview

**Key features:**
- Foreground and background process execution (via `&`)
- Built-in commands: `exit`, `cd`, `jobs`
- Background job tracking (up to 4 concurrent jobs)
- Automatic reaping of finished background processes
- Informative error messages via `errno`

## Files

| File | Description |
|------|-------------|
| `main.c` | Shell loop – input parsing, command dispatch, background reaping |
| `hw1shell.h` | Shared types, constants, and function declarations |
| `Makefile` | Build system |

## Build & Run

```bash
make
./hw1shell
```

## Built-in Commands

| Command | Description |
|---------|-------------|
| `exit` | Waits for all background jobs to finish, then exits |
| `cd <dir>` | Changes the current working directory |
| `jobs` | Prints all currently running background jobs (PID + command) |

## Example Usage

```
hw1shell$ ls -l
hw1shell$ sleep 10 &
hw1shell: pid 1234 started
hw1shell$ jobs
1234    sleep 10
hw1shell$ exit
```

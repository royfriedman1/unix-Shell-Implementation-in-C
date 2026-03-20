# mini-shell — Unix Shell in C

A lightweight Unix-like shell built from scratch in C, demonstrating 
low-level OS concepts: process creation, foreground/background execution, 
and job management — without using any shell libraries.

## How It Works
- `fork()` + `execvp()` for process creation
- `waitpid()` with `WNOHANG` for non-blocking background reaping
- Fixed-size job array for lightweight job tracking

## Features
- Run any external program as foreground or background process (`&`)
- Built-in commands: `cd`, `jobs`, `exit`
- Tracks up to 4 concurrent background jobs with automatic reaping
- Clean error handling via `errno`

## Build & Run
```bash
make
./hw1shell
```

## Example
```
hw1shell$ ls -l
hw1shell$ sleep 10 &
hw1shell: pid 1234 started
hw1shell$ jobs
1234    sleep 10
hw1shell$ exit
```

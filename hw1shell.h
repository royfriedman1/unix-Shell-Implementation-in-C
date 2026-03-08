#ifndef HW1SHELL_H
#define HW1SHELL_H

#include <sys/types.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 64
#define MAX_BG_JOBS 4

// Structure for background process tracking
typedef struct {
    pid_t pid;
    char command[MAX_LINE_LENGTH];
} BackgroundJob;

// Core parsing & logic
void parse_command(char *line, char **args, int *is_background);
int handle_internal_command(char **args, char* rawline);
int is_internal_command(const char *cmd);
void change_directory(char **args);
void print_jobs();
void cleanup_on_exit();

// External command execution
void run_external_command(char **args, int is_background, char *cmdline);

// Background job management
void add_background_job(pid_t pid, char *cmdline);
void remove_background_job(pid_t pid);
void reap_background_processes();

// Utility
void trim_whitespace(char *str);
void print_error(const char *msg);

#endif // HW1SHELL_H

// Background job tracking array and count
extern BackgroundJob bg_jobs[MAX_BG_JOBS];
extern int bg_count;


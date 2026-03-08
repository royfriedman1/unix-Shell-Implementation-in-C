#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <ctype.h>
#include <signal.h>
#include "hw1shell.h"

BackgroundJob bg_jobs[MAX_BG_JOBS];
int bg_count = 0;

int main()
{
    char line[MAX_LINE_LENGTH]; // Full input line from user
    char rawline[MAX_LINE_LENGTH]; //Copy of the input line for logging
    char *args[MAX_ARGS];       // Tokenized arguments
    int is_background;          // 1 if command ends with &, else 0

    while (1)
    {
        //Print shell prompt
        printf("hw1shell$ ");
        fflush(stdout);

        //Read user input
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            break; // EOF or error (e.g., Ctrl+D)
        }

        //Clean and skip empty lines
        trim_whitespace(line);
        if (line[0] == '\0')
            continue;

        //a. Backup original command for later log
        strncpy(rawline, line, MAX_LINE_LENGTH - 1);
        rawline[MAX_LINE_LENGTH - 1] = '\0';

        //b. Parse input into arguments and detect '&'
        parse_command(line, args, &is_background);
        if (args[0] == NULL)
            continue;

        //Handle internal commands
        if (is_internal_command(args[0]) && handle_internal_command(args, rawline))
        {
            continue; // Command was internal and handled
        }

        //Run external command
        run_external_command(args, is_background, rawline);

        //Reap completed background processes
        reap_background_processes();
    }

    //Final step before shell exits
    cleanup_on_exit();
    return 0;
}


//Checking if command is internal
int is_internal_command(const char *cmd) {
    const char *internal[] = {"exit", "jobs", "cd"};
    int n = sizeof(internal) / sizeof(internal[0]);

    for (int i = 0; i < n; i++) {
        if (strcmp(cmd, internal[i]) == 0)
            return 1;  //Found
    }
    return 0;  //Not found
}



void parse_command(char *line, char **args, int *is_background)
{
    *is_background = 0;
    int i = 0;
    char *token;
    char *saveptr;

    int len = strlen(line);
    if (len > 0 && line[len - 1] == '&')
    {
        *is_background = 1;
        line[len - 1] = '\0';
        trim_whitespace(line);
    }

    //Breaking the line into tokens and placing them in args
    token = strtok_r(line, " \t\n", &saveptr);

    while (token != NULL && i < MAX_ARGS - 1)
    {
        args[i] = token;
        i++;
        token = strtok_r(NULL, " \t\n", &saveptr);
    }

    args[i] = NULL;
}

int handle_internal_command(char **args, char* rawline)
{
    if (args[0] == NULL)
    {
        return 1;
    }
    
    //if an internal command was given with '&' it is an error
    if (rawline[strlen(rawline)-1] == '&')
    {
        fprintf(stderr, "hw1shell: invalid command\n");
        return 1;
    }
    

    // exit
    if (strcmp(args[0], "exit") == 0)
    {
        if (args[1] != NULL)
        {
            fprintf(stderr, "hw1shell: invalid command\n");
            return 1;
        }
        else
        {
            cleanup_on_exit();
            exit(0);
        }
    }

    // cd
    if (strcmp(args[0], "cd") == 0)
    {
        if (args[1] == NULL || args[2] != NULL)
        {
            fprintf(stderr, "hw1shell: invalid command\n");
        }
        else if (chdir(args[1]) != 0)
        {
            fprintf(stderr, "hw1shell: invalid command\n");
            print_error("chdir");
        }
        return 1; // internal command
    }

    // jobs
    if (strcmp(args[0], "jobs") == 0)
    {
        if (args[1] != NULL)
        {
            fprintf(stderr, "hw1shell: invalid command\n");
        }
        else
        {
            print_jobs();
        }
        return 1;
    }

    return 0;
}


void print_jobs()
{
    for (int i = 0; i < bg_count; i++)
    {
        printf("%d\t%s\n", bg_jobs[i].pid, bg_jobs[i].command);
    }
}

void run_external_command(char **args, int is_background, char *cmdline)
{
    pid_t pid = fork();

    if (pid < 0)
    {
        print_error("fork");
        return;
    }

    if (pid == 0)
    {
        //Child process
        execvp(args[0], args);
        //If exec fails:
        fprintf(stderr, "hw1shell: invalid command\n");
        print_error("execvp");
        exit(1);
    }
    else
    {
        //Parent process
        if (is_background)
        {
            if (bg_count >= MAX_BG_JOBS)
            {
                fprintf(stderr, "hw1shell: too many background commands running\n");
                //kill child
                kill(pid, SIGKILL);
                return;
            }
            printf("hw1shell: pid %d started\n", pid);
            add_background_job(pid, cmdline);
        }
        else
        {
            //Foreground: wait until it finishes
            int status;
            if (waitpid(pid, &status, 0) < 0)
            {
                print_error("waitpid");
            }
        }
    }
}

void add_background_job(pid_t pid, char *cmdline)
{
    if (bg_count >= MAX_BG_JOBS)
    {
        fprintf(stderr, "hw1shell: too many background commands running\n");
        kill(pid, SIGKILL);
        return;   
    }
    bg_jobs[bg_count].pid = pid;
    strncpy(bg_jobs[bg_count].command, cmdline, MAX_LINE_LENGTH-1);
    bg_jobs[bg_count].command[MAX_LINE_LENGTH-1] = '\0';
    bg_count++;
}


//Searching for the given pid in the list, then removing it by moving all jobs after it one position backwards.
void remove_background_job(pid_t pid)
{
    for (int i = 0; i < bg_count; i++)
    {
        if (bg_jobs[i].pid == pid)
        {
            for (int j = i; j < bg_count-1; j++)
            {
                bg_jobs[j] = bg_jobs[j+1];
            }
            bg_count--;
            break;
        } 
    }
}

void reap_background_processes()
{
    for (int i = 0; i < bg_count; i++)
    {
        pid_t result = waitpid(bg_jobs[i].pid, NULL, WNOHANG);
        if (result > 0)
        {
            printf("hw1shell: pid %d finished\n", result);
            remove_background_job(result);
        }
        else
        {
            i++;
        }
    }
}

void cleanup_on_exit()
{
    //Waiting for all background processes to die
    for (int i = 0; i < bg_count; i++)
    {
        waitpid(bg_jobs[i].pid, NULL, 0);
    }
    bg_count = 0;
}

void trim_whitespace(char *str)
{
    int len = strlen(str);
    int start = 0, end = len - 1;

    // Skip leading whitespace
    while (isspace((unsigned char)str[start]))
        start++;

    // Skip trailing whitespace
    while (end >= start && isspace((unsigned char)str[end]))
        end--;

    // Shift characters
    int j = 0;
    for (int i = start; i <= end; i++)
    {
        str[j++] = str[i];
    }
    str[j] = '\0';
}

void print_error(const char *msg)
{
    fprintf(stderr, "hw1shell: %s failed, errno is %d\n", msg, errno);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "header/execute.h"
#include "header/path.h"
#include "header/parse.h"
#include "header/history.h"
#include "header/exit.h"
#include "header/alias.h" 

#define MAX_TOKENS 1024

// Execute each individual command
// Does not handle redirection or piping
// Only takes in the command name and arguments
// Example: ls -l
void execute_command(char *command, char **my_environ)
{
    // Split the command into arguments
    char **args = split_string(command, ' ');
    if (args == NULL)
    {
        fprintf(stderr, "Error: Failed to split command.\n");
        return;
    }

    // Builtin command handling
    if (strcmp(args[0], "exit") == 0)
    {
        exit(0);
    }
    else if (strcmp(args[0], "cd") == 0)
    {
	    if (args[1] == NULL) {
            // No directory provided, change to HOME
            char *home = getenv("HOME");
            if (home == NULL) {
                fprintf(stderr, "cd: HOME environment variable not set\n");
            } else if (chdir(home) != 0) {
                perror("cd");
            }
        } else {
            // Change to specified directory
            if (chdir(args[1]) != 0) {
                perror("cd");
            }
        }
    }

    else if (strcmp(args[0], "alias") == 0)
    {
        handle_alias(args);
    }

    else if (strcmp(args[0], "myhistory") == 0)
    {
        show_history();
    }
    else
    {

        execvpe(args[0], args, my_environ);
    }
}

void execute_redirection(char *command, char **my_environ)
{
    // Split the command by redirection
    char **tokens = split_string(command, '>');

    char **tokens2 = split_string(tokens[0], '<');

    command = tokens2[0];

    if (tokens != NULL && tokens[1] != NULL)
    {
        // Open the file for writing
        FILE *file = fopen(tokens[1] + 1, "w");
        if (file == NULL)
        {
            perror("Error opening file");
            return;
        }
        // Redirect stdout to the file
        dup2(fileno(file), STDOUT_FILENO);
        fclose(file);
    }
    if (tokens2 != NULL && tokens2[1] != NULL)
    {
        // Open the file for reading
        FILE *file = fopen(tokens2[1] + 1, "r");
        if (file == NULL)
        {
            perror("Error opening file");
            return;
        }
        // Redirect stdin to the file
        dup2(fileno(file), STDIN_FILENO);
        fclose(file);
    }

    // Execute the command normally
    execute_command(command, my_environ);
}

void execute_pipe(char *command, char **my_environ)
{

    // If first command is path, then execute it
    if (strncmp(command, "path", 4) == 0)
    {
        path(split_string(command, ' '), my_environ);
        return;
    }


    // split the command into up to 3 commands by '|'
    char **cmds = split_string(command, '|');
    if (cmds == NULL)
    {
        fprintf(stderr, "Error: Failed to split command by pipe.\n");
        return;
    }

    int num_cmds = 0;
    while (cmds[num_cmds] != NULL)
        num_cmds++;


        if (num_cmds == 1)
    {
        // No pipe
        pid_t pid = fork();
        if (pid < 0)
        {
            perror("Fork failed");
            return;
        }
        else if (pid == 0)
        {
            execute_redirection(cmds[0], my_environ);
            exit(0);
        }
        else
        {
            int status;
            waitpid(pid, &status, 0);
            return;
        }
    }

    if (num_cmds > 3)
    {
        fprintf(stderr, "Error: Too many pipes (only up to 2 pipes / 3 commands supported).\n");
        return;
    }

    int pipefd[2][2]; // For up to two pipes
    pid_t pid;
    int i;

    for (i = 0; i < num_cmds; i++)
    {
        if (i < num_cmds - 1)
        {
            // Create a pipe for current command output
            if (pipe(pipefd[i]) == -1)
            {
                perror("Pipe failed");
                return;
            }
        }

        pid = fork();
        if (pid < 0)
        {
            perror("Fork failed");
            return;
        }
        else if (pid == 0)
        {
            // Child process
            if (i > 0)
            {
                // Not first command: read from previous pipe
                dup2(pipefd[i - 1][0], STDIN_FILENO);
            }
            if (i < num_cmds - 1)
            {
                // Not last command: write to current pipe
                dup2(pipefd[i][1], STDOUT_FILENO);
            }

            // Close all pipes in child
            if (i > 0)
            {
                close(pipefd[i - 1][0]);
                close(pipefd[i - 1][1]);
            }
            if (i < num_cmds - 1)
            {
                close(pipefd[i][0]);
                close(pipefd[i][1]);
            }

            // Execute the command
            execute_redirection(cmds[i], my_environ);
            exit(0);
        }

        // Parent process: close used pipes
        if (i > 0)
        {
            close(pipefd[i - 1][0]);
            close(pipefd[i - 1][1]);
        }
    }

    // Parent waits for all children
    for (i = 0; i < num_cmds; i++)
    {
        int status;
        wait(&status);
    }
}

void execute_line(char *line, char **my_environ)
{
    // Split the line by semicolon
    char **tokens = split_string(line, ';');
    if (tokens == NULL)
    {
        fprintf(stderr, "Error: Failed to split line.\n");
        return;
    }

    int should_exit = 0;

    for (int i = 0; tokens[i] != NULL; i++)
    {
        if (is_exit_command(tokens[i]))
        {
            should_exit =1;
            continue;
        }
        // Execute a bunch of piped commands
        execute_pipe(tokens[i], my_environ);
    }

    if(should_exit)
    {
        exit_shell();
    }
}



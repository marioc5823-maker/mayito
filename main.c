#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "header/execute.h"
#include "header/environment.h"
#include "header/parse.h"
#include "header/path.h"

#define MAX_LINE_LENGTH 1024

extern char **environ;

// Shell written in c
int main(int argc, char *argv[])
{
    char **my_environ = initialize_environment(environ);

    if (argc == 1)
    {
        // Interactive mode
        printf("Interactive mode activated.\n");
        char line[MAX_LINE_LENGTH];
        while (1)
        {
            printf("shell> ");

            // Read a line from standard input
            if (fgets(line, sizeof(line), stdin) == NULL)
            {
                break; // Exit on EOF
            }

            // Remove newline character if present
            line[strcspn(line, "\n")] = '\0';
            add_to_history(line);
            execute_line(line, my_environ);
        }
    }
    else if (argc == 2)
    {
        // Batch mode
        printf("Batch mode activated. Processing file: %s\n", argv[1]);
        printf("here");
        FILE *batchFile = fopen(argv[1], "r");

        char line[MAX_LINE_LENGTH];

        printf("here");
        if (batchFile == NULL)
        {
            printf("Error: Could not open the batch file.\n");
            return 1;
        }

        printf("here");
        // Read each line from the file
        while (fgets(line, sizeof(line), batchFile))
        {
            // Remove newline character if present
            line[strcspn(line, "\n")] = '\0';
            add_to_history(line);
            // Parse and execute the command
            execute_line(line, my_environ);
        }

        // Close the file
        fclose(batchFile);
    }
    else
    {
        // Usage statement
        printf("Usage: %s [batch_file]\n", argv[0]);
        printf("If no batch file is provided, the shell will run in interactive mode.\n");
    }
    clear_history();
    return 0;
}
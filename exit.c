#include <stdlib.h>
#include <string.h>
#include "header/exit.h"

// Checks 'exit' 
int is_exit_command(const char *command) {
    if (command == NULL) return 0;
    while (*command == ' ' || *command == '\t') command++; 
    return (strcmp(command, "exit") == 0);
}

// Exits the shell
void exit_shell() {
    exit(0);
}

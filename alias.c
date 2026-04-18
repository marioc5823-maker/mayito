#define MAX_LINE_LENGTH 1024

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header/alias.h"

//global alias table
static struct Alias alias_table[MAX_ALIASES];
static int alias_count = 0;

//initialize alias table
void init_aliases() {
    alias_count = 0;
}

//handle alias commands
void handle_alias(char **args) {
    if (args[1] == NULL) {
        //just "alias" — list all aliases
        for (int i = 0; i < alias_count; ++i) {
            printf("%s='%s'\n", alias_table[i].name, alias_table[i].command);
        }
    }
    else if (strcmp(args[1], "-c") == 0) {
        //clear all aliases
        alias_count = 0;
    }
    else if (strcmp(args[1], "-r") == 0) {
        if (args[2] == NULL) {
            fprintf(stderr, "alias: missing alias name to remove\n");
            return;
        }
        //remove a specific alias
        for (int i = 0; i < alias_count; ++i) {
            if (strcmp(alias_table[i].name, args[2]) == 0) {
                //shift aliases down
                for (int j = i; j < alias_count - 1; ++j) {
                    alias_table[j] = alias_table[j + 1];
                }
                alias_count--;
                return;
            }
        }
        fprintf(stderr, "alias: alias not found: %s\n", args[2]);
    }
    else {
        //create a new alias
        char *equal = strchr(args[1], '=');
        if (equal == NULL) {
            fprintf(stderr, "alias: Invalid format. Use alias name ='command'\n");
            return;
        }
        *equal = '\0';
        char *name = args[1];
        char *command = equal + 1;

        //remove single quotes
        if (command[0] == '\'') {
            command++;
            size_t len = strlen(command);
            if (command[len - 1] == '\'') {
                command[len - 1] = '\0';
            }
        }

        //add to alias table
        if (alias_count >= MAX_ALIASES) {
            fprintf(stderr, "alias: maximum number of aliases reached\n");
            return;
        }
        strncpy(alias_table[alias_count].name, name, MAX_ALIAS_NAME);
        strncpy(alias_table[alias_count].command, command, MAX_ALIAS_COMMAND);
        alias_count++;
    }
}

void substitute_alias(char **command) {
    if (*command == NULL) return;

    for (int i = 0; i < alias_count; ++i) {
        size_t len = strlen(alias_table[i].name);

        //match if the alias name matches exactly the first word
        if (strncmp(*command, alias_table[i].name, len) == 0 && ((*command)[len] == '\0' || (*command)[len] == ' ')) {
            //create a temporary buffer
            char temp[MAX_LINE_LENGTH];
            snprintf(temp, sizeof(temp), "%s%s", alias_table[i].command, *command + len);

            //copy temp back into the original command buffer
            strncpy(*command, temp, MAX_LINE_LENGTH - 1);
            (*command)[MAX_LINE_LENGTH - 1] = '\0';  //null-terminate just in case

            return;
        }
    }
}

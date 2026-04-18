#ifndef ALIAS_H
#define ALIAS_H

#define MAX_ALIASES 100
#define MAX_ALIAS_NAME 64
#define MAX_ALIAS_COMMAND 512

struct Alias {
    char name[MAX_ALIAS_NAME];
    char command[MAX_ALIAS_COMMAND];
};

void init_aliases();
void handle_alias(char **args);
void substitute_alias(char **command);

#endif


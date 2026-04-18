#ifndef EXECUTE_H
#define EXECUTE_H

void execute_command(char *command, char **my_environ);
void execute_redirection(char *command, char **my_environ);
void execute_pipe(char *command, char **my_environ);
void execute_line(char *line, char **my_environ);

#endif
#ifndef HISTORY_H
#define HISTORY_H

#define MAX_HISTORY 1000

void add_to_history(const char *command);
void show_history();
void clear_history();

#endif


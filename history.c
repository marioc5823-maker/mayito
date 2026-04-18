// history.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/history.h"

static char *history[MAX_HISTORY];
static int history_count = 0;

void add_to_history(const char *command)
{
    if (strlen(command) == 0)
        return;
    if (history_count < MAX_HISTORY)
    {
        history[history_count++] = strdup(command);
    }
}

void show_history()
{
    for (int i = 0; i < history_count; i++)
    {
        printf("%d: %s\n", i + 1, history[i]);
    }
}

void clear_history()
{
    for (int i = 0; i < history_count; i++)
    {
        free(history[i]);
    }
    history_count = 0;
}

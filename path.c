#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/path.h"

char **path(char **args, char **my_environ)
{

  // Finds the index of the path environment variable
  int pathIndex = -1;
  for (int j = 0; my_environ[j] != NULL; j++)
  {
    if (strncmp(my_environ[j], "PATH=", 5) == 0)
    {
      pathIndex = j;
      break;
    }
  }

  if (args[1] == NULL)
  {
    // PRINT PATH
    //  Print the path environment variable
    printf("Path: %s\n", my_environ[pathIndex]);
    fflush(stdout);
  }
  else if (strcmp(args[1], "+") == 0)
  {

    // ADD TO PATH
    //  Add a new path to the path environment variable
    my_environ[pathIndex] = realloc(my_environ[pathIndex], sizeof(char) * (strlen(my_environ[pathIndex]) + strlen(args[2]) + 2));
    strcat(my_environ[pathIndex], ":");
    strcat(my_environ[pathIndex], args[2]);
  }
  else if (strcmp(args[1], "-") == 0)
  {
    // REMOVE FROM PATH
    //  Remove a path from the path environment variable
    char *pathToRemove = args[2];
    char *newPath = malloc(strlen(my_environ[pathIndex]) + 1);
    char *token = strtok(my_environ[pathIndex], ":");
    int first = 1;
    while (token != NULL)
    {
      if (strcmp(token, pathToRemove) != 0)
      {
        if (!first)
        {
          strcat(newPath, ":");
        }
        strcat(newPath, token);
        first = 0;
      }
      token = strtok(NULL, ":");
    }
    free(my_environ[pathIndex]);
    my_environ[pathIndex] = newPath;
  }

  return my_environ;
}
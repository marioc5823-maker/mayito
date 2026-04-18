#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **initialize_environment(char **environ)
{

  // Initialize the environment variable array
  char **my_environ = malloc(sizeof(char *) * 2);
  if (my_environ == NULL)
  {
    perror("Failed to allocate memory for environment");
    exit(1);
  }

  // Copy all the environment variables to the new array
  int i;
  for (i = 0; environ[i] != NULL; i++)
  {
    my_environ[i] = malloc(strlen(environ[i]) + 1);
    if (my_environ[i] == NULL)
    {
      perror("Failed to allocate memory for environment variable");
      exit(1);
    }
    strcpy(my_environ[i], environ[i]);
  }

  // Set the second element to NULL to indicate the end of the array
  my_environ[i] = NULL;
  return my_environ;
}
#include <stdio.h>
#include <stdlib.h>

#include "header/parse.h"

#define MAX_TOKENS 1024

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **split_string(const char *str, char delimiter)
{
  if (str == NULL || delimiter == '\0')
  {
    return NULL;
  }

  size_t numTokens = 0;
  size_t strLength = strlen(str);
  size_t i;

  // Count the number of tokens (substrings)
  for (i = 0; i < strLength; i++)
  {
    if (str[i] == delimiter)
    {
      numTokens++;
    }
  }
  numTokens++; // Add 1 for the last token
  numTokens++; // Add 1 for the NULL terminator in the array

  // Allocate memory for the array of strings
  char **tokens = (char **)malloc(numTokens * sizeof(char *));
  if (tokens == NULL)
  {
    return NULL; // Memory allocation failed
  }

  size_t tokenIndex = 0;
  size_t tokenStart = 0;
  for (i = 0; i <= strLength; i++)
  { // Include the null terminator of str in the loop.
    if (str[i] == delimiter || str[i] == '\0')
    {
      size_t tokenLength = i - tokenStart;
      if (tokenLength > 0)
      { // prevent empty strings from being added
        // Allocate memory for the token string
        tokens[tokenIndex] = (char *)malloc((tokenLength + 1) * sizeof(char));
        if (tokens[tokenIndex] == NULL)
        {
          // Memory allocation failed; clean up previously allocated memory
          for (size_t j = 0; j < tokenIndex; j++)
          {
            free(tokens[j]);
          }
          free(tokens);
          return NULL;
        }
        // Copy the token string
        strncpy(tokens[tokenIndex], str + tokenStart, tokenLength);
        tokens[tokenIndex][tokenLength] = '\0'; // Null-terminate the token
        tokenIndex++;
      }
      tokenStart = i + 1;
    }
  }
  tokens[tokenIndex] = NULL; // Null-terminate the array of strings

  return tokens;
}
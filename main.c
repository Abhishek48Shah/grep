#include <regex.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#define SIZE 2024
bool isContains(char *pattern, char *str) {
  regex_t regex;
  int rc = regcomp(&regex, pattern, REG_EXTENDED);
  if (rc != 0) {
    char msg[SIZE];
    regerror(rc, &regex, msg, sizeof msg);
    fprintf(stderr, "regcomp: %s\n", msg);
    exit(EXIT_FAILURE);
  }
  int found = regexec(&regex, str, 0, NULL, 0) == 0;
  return found;
}
int main(int argc, char *argv[]) {
  FILE *fs = stdin;
  if (argc > 2) {
    fs = fopen(argv[2], "r");
    if (fs == NULL) {
      perror(argv[2]);
      exit(2);
    }
  }
  char *lineptr;
  size_t len = 0;
  ssize_t bytes_read;
  while ((bytes_read = getdelim(&lineptr, &len, '\n', fs)) > 0) {
    if (isContains(argv[1], lineptr)) {
      printf("%s", lineptr);
    }
  }
  return 0;
}

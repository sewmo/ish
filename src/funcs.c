#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/defs.h"
#include "../include/funcs.h"

void ish_loop(void) {
  char *line;
  char **args;
  int status = ISH_STATUS_NORMAL;

  while (status == ISH_STATUS_NORMAL) {
    line = ish_read_line();
    args = ish_parse_line(line);
    status = ish_launch(args);

    free(line);
    free(args);
  }
}

char *ish_read_line(void) {
  int bufsize = ISH_RL_BUFSIZE;
  int pos = 0;
  char *buffer = malloc(sizeof(char) * bufsize);
  int c;

  if (!buffer) {
    fprintf(stderr, "ish: line buffer allocation error\n");
    exit(2);
  }
  
  while (1) {
    c = getchar();

    if (c == EOF || c == '\n') {
      buffer[pos] = 0;
      return buffer;
    } else {
      buffer[pos] = c;
      pos++;
    }

    if (pos >= bufsize) {
      bufsize += ISH_RL_BUFSIZE;
      buffer = realloc(buffer, bufsize);
      if (!buffer) {
        fprintf(stderr, "ish: line buffer reallocation error\n");
        exit(2);
      }
    }
  }
}

char **ish_parse_line(char *line) {
  int bufsize = ISH_TOK_BUFSIZE;
  int pos = 0;
  char **tokens = malloc(bufsize * sizeof(char*));
  char *token;

  if (!tokens) {
    fprintf(stderr, "ish: token buffer allocation error\n");
    exit(2);
  }

  token = strtok(line, ISH_TOK_DELIM);
  while (token != NULL) {
    tokens[pos] = token;
    pos++;
    if (pos >= bufsize) {
      bufsize += ISH_TOK_BUFSIZE;
      tokens = realloc(tokens, bufsize * sizeof(char*));
      if (!tokens) {
        fprintf(stderr, "ish: token buffer reallocation error\n");
        exit(2);
      }
    }
    token = strtok(NULL, ISH_TOK_DELIM);
  }

  tokens[pos] = NULL;
  return tokens;
}

int ish_launch(char **args) {
  pid_t pid, wpid;
  int status;

  pid = fork();
  if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      perror("(execvp)");
    }
    exit(2);
  } else if (pid < 0) {
    // Error forking
    perror("(fork)");
    exit(2);
  } else {
    // Parent process
    while (!WIFEXITED(status) && !WIFSIGNALED(status)) {
      wpid = waitpid(pid, &status, WUNTRACED);
    }
  }

  return 1;
}

#include <stdio.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS_LENGTH 1024

#define TEXT_SYMBOL " % "
#define PATH_MAX 1024


int get_location(char* directory, size_t size) {
  if (getcwd(directory, size) != NULL) {
  } else {
    perror("get_location error");
    return -1;
  }

  return 0;
};


int read_input(char *line, int command_len, char* symbol, char* wd) {

    // Print inital line / text symbol
    fprintf(stdout, "%s%s", symbol, line);


  // Got to get this to read out the line, then take that line and start a new line with >
  while (fgets(line, command_len, stdin)) {
    fprintf(stdout, "Line: %s\n", line);
    fprintf(stdout, "%s%s", wd, symbol);

  };

 return 0;
};


int main(void) {
  char i[MAX_COMMAND_LENGTH];


  char cwd[PATH_MAX];
  get_location(cwd, sizeof(cwd));

  printf("%s", cwd);

  read_input(i, MAX_COMMAND_LENGTH, TEXT_SYMBOL, cwd);

  return 0;
};

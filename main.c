#include <stdio.h>



#define MAX_COMMAND_LENGTH 1024

#define TEXT_SYMBOL "> "


int read_input(char *line, int command_len, char* symbol) {

    // Print inital line / text symbol
    fprintf(stdout, "%s%s", symbol, line);


  // Got to get this to read out the line, then take that line and start a new line with >
  while (fgets(line, command_len, stdin)) {
    fprintf(stdout, "%s%s", symbol, line);
  };

 return 0;
};


int main(void) {
  char i[MAX_COMMAND_LENGTH];

  read_input(i, MAX_COMMAND_LENGTH, TEXT_SYMBOL);

  return 0;
};

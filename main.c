#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 1024

#define TEXT_SYMBOL " % "
#define PATH_MAX 1024
#define TOKEN_SEPS " \t"

// THIS IS THE MAIN WORKDING DIRECTORY
char cwd[PATH_MAX];

int get_location(char* directory, size_t size) {
  if (getcwd(directory, size) != NULL) {
  } else {
    perror("get_location error");
    return -1;
  }

  return 0;
};


typedef enum Builtin {
  CD,
  PWD,
  INVALID,
} Builtin;

Builtin builtin_code(char* cmd) {
  // To make text lowercase / normalize
  for (int i = 0; cmd[i]; i++) {
    cmd[i] = tolower(cmd[i]);
  };

  if (!strncmp(cmd, "cd", 2)) {
    return CD;
  } else if (!strncmp(cmd, "pwd", 3)) {
    return PWD;
  } else {
    return INVALID;
  };
};

int is_builtin(char* cmd) {
  // If command does not equal INVALID return index
  if (builtin_code(cmd) != INVALID) {
    return builtin_code(cmd);
  }

  // IF invalid return -1;
  return -1;
}



int l_read (char *line, char **args) {
  int i = 0;

  char *token = strtok(line, TOKEN_SEPS);

  while (token != NULL && i < MAX_ARGS - 1) {
    args[i++] = token;
    token = strtok(NULL, TOKEN_SEPS);
  }

  args[i] = NULL;

  return i;
};

void builtin_cd (char** args, size_t arg_count) {
  if (arg_count == 0) {
    printf("Missing path \n");
  };

  char* str_dir = args[0];
  int str_len = strnlen(str_dir, sizeof(str_dir));



  if (chdir(str_dir) != 0) {
      fprintf(stdout, "THIS IS STRDIR %s \n", str_dir);

      printf("Error Code: %d\n", errno);
      perror("Error");
  };


  get_location(cwd, sizeof(cwd));
  fprintf(stdout, "NEW DIRECTORY IS %s \n", cwd);
  return;
  };

void builtin_impl_pwd (char** args, size_t arg_count) {
  get_location(cwd, sizeof(cwd));

  fprintf(stdout, "%s \n", cwd);
};

void (*BUILTIN_FUNCTIONS[])(char** args, size_t arg_count) = {
  [ CD ] = builtin_cd,
  [ PWD ] = builtin_impl_pwd,
};

void execute_builtin(char* cmd, char** args, size_t arg_count) {
  int builtin_index = is_builtin(cmd);

  BUILTIN_FUNCTIONS[builtin_index](args, arg_count);
};

int handle_input(char *line, char **args) {

    // Print inital line / text symbol
    fprintf(stdout, "%s%s%s", cwd, TEXT_SYMBOL, line);

  // Got to get this to read out the line, then take that line and start a new line with >
  while (fgets(line, MAX_ARGS, stdin)) {
    int arg_count = l_read(line, args);

    
    // Used to log the args usedd (TODO: Remove)
     fprintf(stdout, "Arg Count: [%d] \n", arg_count);
    for (int i = 0 ; i < arg_count ; i++) {
      if (i == arg_count - 1) {
        fprintf(stdout, "%d : %s", i, args[i]);
        break;
      };

      fprintf(stdout, "%d : %s \n", i, args[i]);
    }

    if (is_builtin(args[0]) != INVALID) {
      fprintf(stdout, "BUILTIN CMD IS %s \n", args[0]);
      execute_builtin(args[0], (args + 1), arg_count - 1);
    };

    // TODO: Fork and run sys commands
    

    // Start the new line with cwd and symbol
    fprintf(stdout, "%s%s", cwd, TEXT_SYMBOL);
  };

 return 0;
};


int main(void) {
  char i[MAX_COMMAND_LENGTH];
  char *args[MAX_ARGS];


  get_location(cwd, sizeof(cwd));
  handle_input(i, args);

  return 0;
};

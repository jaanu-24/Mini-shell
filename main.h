/*                              MAIN.H                            */


#ifndef MAIN_H
#define MAIN_H
  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>

#define INTERNAL  0
#define EXTERNAL  1
#define ECHO      2

// Function prototypes
int check_command_type(char *);
int execute_external_command(char *);
int execute_internal_command(char *);
int echo(char *input);
char *get_current_dir_name();

#endif


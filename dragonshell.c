#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "process.h"
#include "builtincommands.h"
#include "externalcommands.h"

/**
 * @brief Tokenize a C string 
 * 
 * @param str - The C string to tokenize 
 * @param delim - The C string containing delimiter character(s) 
 * @param argv - A char* array that will contain the tokenized strings
 * Make sure that you allocate enough space for the array.
 */

// Removes quotation marks from any input
void remove_quotes(char* str) {
        char* src = str; // Pointer to read characters from
        char* dst = str; // Pointer to write characters to
        while (*src) {
                if (*src != '"') {
                        *dst = *src; // If the current character is not a double quote, it's copied to dst
                        dst++;
                }
                src++;
        }
        *dst = '\0'; // Null-terminate the final string
}

void tokenize(char* str, const char* delim, char ** argv) {
	char* token;
	token = strtok(str, delim);
	for(size_t i = 0; token != NULL; ++i){
		remove_quotes(token);
		argv[i] = token;
		token = strtok(NULL, delim);
	}
}

// To update the process table accordingly, this signal handler catches SIGCHLD, which indicates that a child process has changed state
void sigchld_handler(int signum) {
	pid_t pid;
    	int status;
	while ((pid = waitpid(-1, &status, WNOHANG | WUNTRACED)) > 0) {
		if (WIFEXITED(status) || WIFSIGNALED(status)) {
			remove_process(pid); // If the child process was terminated normally or by a signal (eg. ^C), it's removed from the table
		} else if (WIFSTOPPED(status)) {
			update_process_state(pid, 'T');
		}
	}
}

int main(int argc, char **argv) {
  // print the string prompt without a newline, before beginning to read
  // tokenize the input, run the command(s), and print the result
  // do this in a loop
  signal(SIGCHLD, sigchld_handler);

  signal(SIGINT, SIG_IGN); // Ensures the shell process itself ignores ^Z so the signal sent doesn't suspend the shell 
  signal(SIGTSTP, SIG_IGN); // Ensures the shell process itself ignores ^C so the signal sent doesn't terminate the shell

  char input[100];
  char original_input[100];
  printf("Welcome to Dragon Shell!\n\n");
  while (1) {
	  printf("dragonshell >");
	  int ret = scanf("%[^\n]", input);
	  int c;
	  int i = 0;
	  while ((c = getchar()) != '\n' && c != EOF);
	  if (ret != 1) {
		  continue;
	  }
	  // input is changed after passing it into the tokenize function. So, before that happens, input is copied to original_input, so the process table can print out the full, unchanged command
	  while (input[i] != '\0' && i < 100 - 1) {
		  original_input[i] = input[i];
		  i++;
	  }
	  original_input[i] = '\0';
	  char *tokens[13] = {NULL}; // Initialize the entire array with NULL
	  tokenize(input, " ", tokens); // tokenize input and store the result in tokens
	  if (tokens[0] == NULL) {
		  continue;
	  } else if (tokens[1] == NULL && strcmp(tokens[0], "pwd") == 0) {
		  pwd_command(); // pwd
	  } else if (strcmp(tokens[0], "cd") == 0 && tokens[1] != NULL && tokens[2] == NULL) {
		  cd_command(tokens[1]); // cd
	  } else if (strcmp(tokens[0], "cd") == 0 && tokens[1] == NULL) {
		  printf("Expected argument to \"cd\"\n"); // Error handling
		  continue;
	  } else if (strcmp(tokens[0], "jobs") == 0 && tokens[1] == NULL) {
		  jobs_command(); // jobs
	  } else if (strcmp(tokens[0], "exit") == 0 && tokens[1] == NULL) {
		  exit_command(); // exit
	  } else {
		  external_commands(tokens, original_input); // If the command is not one of the first four, it's an external program
	  }
  }
  return 0;
}
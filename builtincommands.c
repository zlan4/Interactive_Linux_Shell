#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <sys/wait.h>
#include "process.h"
#include "builtincommands.h"

// Handles the jobs command. It prints the linked list holding all the current running or suspended processes
void jobs_command() {
        Process *curr = process_list; // Linked list
        while (curr) {
                printf("%d %c %s\n", curr->pid, curr->state, curr->command); // Prints the processes' pid, state, and command
                curr = curr->next;
        }
}

// Handles the exit command without leaving behind orphan processes
void exit_command() {
        Process *current = process_list;
        while (current != NULL) {
                kill(current->pid, SIGTERM); // Iterates through the processes in the jobs table to terminate them
                current = current->next;
        }
	int status;
	pid_t pid;
	while ((pid = waitpid(-1, &status, 0)) > 0) {
		remove_process(pid); // Waits for all processes to terminate before removing them from the jobs table linked list
        }
	Process *curr = process_list;
        while (curr) {
                Process *tmp = curr;
                curr = curr->next;
                free(tmp); // Frees the linked list
        }
        _exit(0); // Exits gracefully
}

// Handles the pwd command, which prints the current working directory
void pwd_command() {
	char *cwd = getcwd(NULL, 0);
        if (cwd != NULL) {
                printf("%s\n", cwd);
        }
        free(cwd); // Memory is implicitly allocated so cwd must be freed
}

// Handles the cd command which changes the directory to the one passed in the first (and only) argument
void cd_command(char *newDirectory) {
        int directory;
        directory = chdir(newDirectory);
        if (directory == -1) {
                if (errno == ENOENT) {
                        printf("No such file or directory\n");
                }
        }
}

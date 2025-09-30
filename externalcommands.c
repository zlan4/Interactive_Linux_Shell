#include <sys/wait.h>
#include <fcntl.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "process.h"
#include "externalcommands.h"

void external_commands(char **tokens, char *original_input) {
        char *in_file = NULL;
        char *out_file = NULL;
        int background = 0;
        int i = 0;
        int pipe_index = -1;
        while (tokens[i] != NULL) {
                i++;
        }
        if (i > 0 && strcmp(tokens[i - 1], "&") == 0) {
                tokens[i - 1] = NULL; // Sets & to NULL so it's not read by execve
                background = 1; // If the last character is &, it's a background command
                i--;
        }
        for (int j = 0; j < i; j++) {
                if (tokens[j] != NULL && strcmp(tokens[j], "|") == 0) { // Pipe
                        pipe_index = j; // index of | in tokens
                        break;
                }
                if (tokens[j] != NULL && strcmp(tokens[j], "<") == 0 && tokens[j+1] != NULL) { // Input redirection
                        in_file = tokens[j+1]; // The file name is the next token after <
                        tokens[j] = NULL; // Set < to NULL so it's not read by execve
                }
                if (tokens[j] != NULL && strcmp(tokens[j], ">") == 0 && tokens[j+1] != NULL) { // Output redirection
                        out_file = tokens[j+1]; // The file name is the next token after >
                        tokens[j] = NULL; // Set > to NULL so it's not read by execve
                }
        }
        if (pipe_index != -1) { // Pipe command
                int fd[2];
                tokens[pipe_index] = NULL; // Sets | to NULL so it's not read by execve
                char **cmd1 = tokens; // Everything before |
                char **cmd2 = &tokens[pipe_index + 1]; // Everything after |
                if (pipe(fd) == -1) {
                        _exit(1); // Error handling
                }

                pid_t pid1 = fork(); // First command is forked
                if (pid1 == 0) {
			// Child processes inherit the parent's signal disposition (which was set to ignore). So, they're restored to the default action here so ^C and ^Z only affect child processes
                        signal(SIGINT, SIG_DFL);
                        signal(SIGTSTP, SIG_DFL);
                        close(fd[0]);
                        dup2(fd[1], 1); // stdout = fd[1]
                        close(fd[1]);
                        execve(cmd1[0], cmd1, NULL); // Execute first command
                        _exit(1); // If execve returns, it failed
                }
                pid_t pid2 = fork(); // Second command is forked
                if (pid2 == 0) {
                        signal(SIGINT, SIG_DFL);
                        signal(SIGTSTP, SIG_DFL);
                        close(fd[1]);
                        dup2(fd[0], 0); // stdin = fd[0]
                        close(fd[0]);
                        execve(cmd2[0], cmd2, NULL); // Execute second command
                        _exit(1);
                }
                close(fd[0]);
                close(fd[1]);
		// Wait for processes to terminate
                waitpid(pid1, NULL, 0);
                waitpid(pid2, NULL, 0);
                return;
        }
        if (pipe_index == -1) { // Not a pipe command
                pid_t cpid = fork();
                if (cpid == 0) { // Child process
			signal(SIGINT, SIG_DFL);
                       	signal(SIGTSTP, SIG_DFL);
                        if (in_file != NULL) { // Input redirection
                                int input_fd = open(in_file, O_RDONLY); // Open file and set to read only
                                if (input_fd == -1) {
                                        _exit(1); // Error handling
                                }
                                dup2(input_fd, 0); // redirect standard input
                                close(input_fd);
                        }
                        if (out_file != NULL) { // Output redirection
                                int output_fd = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644); // Open file and set to write only, allow file creation, allow overwriting, 0644 allows owner to read/write
                                dup2(output_fd, 1); // Output redirecting
                                close(output_fd);
                        }
                        execve(tokens[0], tokens, NULL); // Execute command
                        printf("dragonshell: Command not found\n"); // Error handling
                        _exit(1);
                } else if (cpid > 0) { // Parent process
                        if (background) { // Background command
                                add_process(cpid, original_input, 'R'); // The running job is added to the process table
                                printf("PID %d is sent to background\n", cpid);
                        } else {
                                int status;
                                waitpid(cpid, &status, WUNTRACED); // Wait for foreground process to terminate before returning control to user
                                if (WIFEXITED(status) || WIFSIGNALED(status)) {
                                        return;
                                }
                                if (WIFSTOPPED(status)) {
                                        add_process(cpid, original_input, 'T'); // If process is suspended, it's added to the process table with state T and the full command
                                        return;
                                }
                        }
                }
        }
}

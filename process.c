#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
#include "process.h"

Process *process_list = NULL;

// Add new process to linked list
void add_process(pid_t pid, const char *cmd, char state) {
        Process *new_process = malloc(sizeof(Process));
        new_process->pid = pid; // Process PID
        new_process->state = state; // R or T
        strncpy(new_process->command, cmd, sizeof(new_process->command) - 1); // Full command
        new_process->command[sizeof(new_process->command) - 1] = '\0';
        new_process->next = process_list;
        process_list = new_process;
}

// Removes processes from linked list
void remove_process(pid_t pid) {
        Process *curr = process_list;
        Process *prev = NULL;
        while (curr) {
                if (curr->pid == pid) {
                        if (prev) {
                                prev->next = curr->next;
                        } else {
                                process_list = curr->next;
                        }
                        free(curr); // Frees the removed entry
                        return;
                }
                prev = curr;
                curr = curr->next;
        }
}

// Update processs' state
void update_process_state(pid_t pid, char state) {
        Process *curr = process_list;
        while (curr) {
                if (curr->pid == pid) {
                        curr->state = state;
                        return;
                }
                curr = curr->next;
        }
}

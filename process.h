#ifndef PROCESS_H
#define PROCESS_H

#include <sys/types.h>

// Linked list storing the process table
typedef struct Process {
        pid_t pid;
        char state;
        char command[100];
        struct Process *next;
} Process;

extern Process *process_list;

void add_process(pid_t pid, const char *cmd, char state);
void remove_process(pid_t pid);
void update_process_state(pid_t pid, char state);

#endif

Interactive Linux Shell
- - - - - - - - - - - - - - - - - - - - - - - - - - - - -
Using system calls, the program (DragonShell) executes a small set of built-in commands in addition to external programs that can be found in the user-specified path.

Design Choices
- - - - - - - - - - - - - - - - - - - - - - - - - - - - -
1. I implemented different functions to handle each type of command (pwd, cd, jobs, exit, and external commands) to increase cohesion and improve modularity. This approach also enhances code organization, which in turn makes testing and maintenance much easier.

2. I created different C and header files to avoid cluttering dragonshell.c, which houses the main function. A main function should act as a high-level overview of the program's execution flow. So, a huge main function with complex code is difficult to debug and and pinpoint issues. Overall, it should be easy for the programmer/reader to grasp the program's overall purpose and structure at a glance.

3. I decided to use a linked list to keep track of running and suspended processes because they can grow and shrink dynamically. Memory can be simply allocated or deallocated as required for individual nodes. In addition, inserting or deleting nodes in a linked list is generally more efficient.

System Calls Used
- - - - - - - - - - - - - - - - - - - - - - - - - - - - -
1. kill()
2. waitpid()
3. _exit()
4. chdir()
5. getcwd()
6. signal()
7. pipe()
8. fork()
9. execve()
10. close()
11. open()
12. dup2()

Testing Implementation
- - - - - - - - - - - - - - - - - - - - - - - - - - - - -
In addition to testing my program with the examples provided in the assignment, I also created my own test cases to verify if my code was behaving as it should. For example, I wanted to ensure that my shell could execute a program in the current working directory. So, I created a simple C program called helloworld.c that prints "Hello World!" to the terminal. This test case confirms whether the shell can execute external commands without any issues.

I also needed to test if my shell was properly waiting for foreground executions to terminate before returning control to the user. So, I used the command /usr/bin/sleep 10. After pressing enter, the prompt > should not be visible to the user until 10 seconds have passed. This test case confirmed that my shell was waiting for foreground processes to finish before returning control to the user. I used the same command to test the ^Z and ^C keystrokes. If ^Z was entered after the command, the prompt > should be immediately displayed because the process has been suspended. Then, if the jobs command is entered, the full execution command, along with a process status of T and the PID should be printed to the terminal. If ^C was entered instead, the prompt > should be immediately visible again without exiting dragonshell because the ^Z and ^C signals should apply only to child processes and not the parent. Then, if the jobs command is entered, nothing should be printed because the process was terminated, and should be removed from the process table.

Finally, I created my own test cases to verify that my program could handle chained input and output redirection. I modified the helloworld.c program to take user input from stdin and print it to stdout. I then created a file with the string "Hello World Again!" and fed it as the input file to helloworld.c. I chose an output file name that did not exist to confirm whether a new file would be created, if it doesn't already exist. I repeated the same test with a different string in the input file to verify if the output file would be overwritten, which is the desired case. Overall, implementing these additional tests allowed me to identify the pitfalls of my code and develop a robust shell.

References
- - - - - - - - - - - - - - - - - - - - - - - - - - - - -
1. Linux man page section 2
2. Lecture notes
3. Lab presentations
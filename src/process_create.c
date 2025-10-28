/**
 * @file process_create.c
 * @brief Process creation functionality using fork() and execvp()
 * 
 * This module handles creating new processes by forking the current
 * process and executing the specified program with given arguments.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#include "../include/process_create.h"
#include "../include/utils.h"

/**
 * @brief Create a new process using fork() and execvp()
 * 
 * @param program Path to the program to execute
 * @param args Array of arguments (including program name)
 * @param argc Number of arguments
 * @return Process ID of the created process, or -1 on error
 */
pid_t create_process(const char *program, char *const args[], int argc) {
    pid_t pid;
    
    if (program == NULL || args == NULL || argc <= 0) {
        fprintf(stderr, "Error: Invalid arguments for process creation\n");
        return -1;
    }
    
    printf("Creating process: %s\n", program);
    printf("Arguments: ");
    for (int i = 0; i < argc; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");
    
    // Fork the current process
    pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return -1;
    }
    
    if (pid == 0) {
        // Child process
        printf("Child process (PID: %d) executing: %s\n", getpid(), program);
        
        // Execute the specified program
        if (execvp(program, args) == -1) {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        printf("Parent process created child with PID: %d\n", pid);
        
        // TODO: Add option to wait for child or continue immediately
        // For now, we'll continue immediately
    }
    
    return pid;
}

/**
 * @brief Create process and wait for it to complete
 * 
 * @param program Path to the program to execute
 * @param args Array of arguments
 * @param argc Number of arguments
 * @return Exit status of the child process, or -1 on error
 */
int create_process_and_wait(const char *program, char *const args[], int argc) {
    pid_t pid = create_process(program, args, argc);
    
    if (pid == -1) {
        return -1;
    }
    
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        return -1;
    }
    
    if (WIFEXITED(status)) {
        printf("Child process exited with status: %d\n", WEXITSTATUS(status));
        return WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        printf("Child process killed by signal: %d\n", WTERMSIG(status));
        return -1;
    }
    
    return -1;
}

/**
 * @brief Main entry point for process creation command
 * 
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error
 */
int process_create_main(int argc, char *argv[]) {
    if (argc < 1) {
        fprintf(stderr, "Error: No program specified for creation\n");
        return EXIT_FAILURE;
    }
    
    const char *program = argv[0];
    char *const *args = argv;
    
    pid_t pid = create_process(program, args, argc);
    
    if (pid == -1) {
        fprintf(stderr, "Failed to create process\n");
        return EXIT_FAILURE;
    }
    
    printf("Successfully created process with PID: %d\n", pid);
    return EXIT_SUCCESS;
}

/**
 * @brief Parse command line arguments for process creation
 * 
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @param program Output parameter for program path
 * @param args Output parameter for arguments array
 * @return Number of arguments parsed, or -1 on error
 */
int parse_create_args(int argc, char *argv[], char **program, char ***args) {
    if (argc < 1) {
        return -1;
    }
    
    *program = argv[0];
    *args = argv;
    
    return argc;
}

/**
 * @file process_create.h
 * @brief Header file for process creation functionality
 * 
 * This header defines the interface for creating new processes
 * using fork() and execvp() system calls.
 */

#ifndef PROCESS_CREATE_H
#define PROCESS_CREATE_H

#include <sys/types.h>

/**
 * @brief Create a new process using fork() and execvp()
 * 
 * @param program Path to the program to execute
 * @param args Array of arguments (including program name)
 * @param argc Number of arguments
 * @return Process ID of the created process, or -1 on error
 */
pid_t create_process(const char *program, char *const args[], int argc);

/**
 * @brief Create process and wait for it to complete
 * 
 * @param program Path to the program to execute
 * @param args Array of arguments
 * @param argc Number of arguments
 * @return Exit status of the child process, or -1 on error
 */
int create_process_and_wait(const char *program, char *const args[], int argc);

/**
 * @brief Main entry point for process creation command
 * 
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error
 */
int process_create_main(int argc, char *argv[]);

/**
 * @brief Parse command line arguments for process creation
 * 
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @param program Output parameter for program path
 * @param args Output parameter for arguments array
 * @return Number of arguments parsed, or -1 on error
 */
int parse_create_args(int argc, char *argv[], char **program, char ***args);

#endif /* PROCESS_CREATE_H */

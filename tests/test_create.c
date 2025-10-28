/**
 * @file test_create.c
 * @brief Test cases for process creation functionality
 * 
 * This file contains unit tests for the process creation module,
 * testing fork/exec functionality and error handling.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <assert.h>

#include "../include/process_create.h"
#include "../include/utils.h"

#define TEST_PROGRAM "/bin/echo"
#define TEST_ARGS {"echo", "Hello", "World", NULL}

/**
 * @brief Test basic process creation
 */
void test_create_process_basic(void) {
    printf("Testing basic process creation...\n");
    
    char *args[] = TEST_ARGS;
    pid_t pid = create_process(TEST_PROGRAM, args, 3);
    
    assert(pid > 0);
    printf("✓ Basic process creation successful (PID: %d)\n", pid);
    
    // Wait for child to complete
    int status;
    waitpid(pid, &status, 0);
}

/**
 * @brief Test process creation with invalid arguments
 */
void test_create_process_invalid_args(void) {
    printf("Testing process creation with invalid arguments...\n");
    
    pid_t pid = create_process(NULL, NULL, 0);
    assert(pid == -1);
    printf("✓ Invalid arguments handled correctly\n");
    
    char *args[] = {"test", NULL};
    pid = create_process("", args, 1);
    assert(pid == -1);
    printf("✓ Empty program path handled correctly\n");
}

/**
 * @brief Test process creation and wait
 */
void test_create_process_and_wait(void) {
    printf("Testing process creation and wait...\n");
    
    char *args[] = TEST_ARGS;
    int status = create_process_and_wait(TEST_PROGRAM, args, 3);
    
    assert(status == 0); // echo should exit with 0
    printf("✓ Process creation and wait successful\n");
}

/**
 * @brief Test process creation with non-existent program
 */
void test_create_process_nonexistent(void) {
    printf("Testing process creation with non-existent program...\n");
    
    char *args[] = {"nonexistent", "arg1", NULL};
    pid_t pid = create_process("/nonexistent/program", args, 2);
    
    assert(pid > 0); // fork should succeed
    
    // Wait for child to fail
    int status;
    waitpid(pid, &status, 0);
    
    assert(WIFEXITED(status) && WEXITSTATUS(status) != 0);
    printf("✓ Non-existent program handled correctly\n");
}

/**
 * @brief Test argument parsing
 */
void test_parse_create_args(void) {
    printf("Testing argument parsing...\n");
    
    char *argv[] = {"/bin/ls", "-la", "/tmp", NULL};
    char *program;
    char **args;
    
    int count = parse_create_args(3, argv, &program, &args);
    
    assert(count == 3);
    assert(strcmp(program, "/bin/ls") == 0);
    assert(strcmp(args[0], "/bin/ls") == 0);
    assert(strcmp(args[1], "-la") == 0);
    assert(strcmp(args[2], "/tmp") == 0);
    
    printf("✓ Argument parsing successful\n");
}

/**
 * @brief Test process creation main function
 */
void test_process_create_main(void) {
    printf("Testing process create main function...\n");
    
    char *argv[] = {TEST_PROGRAM, "Hello", "World", NULL};
    int result = process_create_main(3, argv);
    
    assert(result == 0);
    printf("✓ Process create main function successful\n");
}

/**
 * @brief Run all tests
 */
int main(void) {
    printf("Running process creation tests...\n");
    printf("================================\n");
    
    test_create_process_basic();
    test_create_process_invalid_args();
    test_create_process_and_wait();
    test_create_process_nonexistent();
    test_parse_create_args();
    test_process_create_main();
    
    printf("\n================================\n");
    printf("All process creation tests passed!\n");
    
    return 0;
}

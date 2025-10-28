/**
 * @file test_info.c
 * @brief Test cases for process information functionality
 * 
 * This file contains unit tests for the process information module,
 * testing /proc filesystem reading and PCB information display.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <assert.h>

#include "../include/process_info.h"
#include "../include/utils.h"

/**
 * @brief Test process existence check
 */
void test_process_exists(void) {
    printf("Testing process existence check...\n");
    
    // Test with current process (should exist)
    pid_t current_pid = getpid();
    int exists = process_exists(current_pid);
    assert(exists == 1);
    printf("✓ Current process existence check successful\n");
    
    // Test with non-existent PID (should not exist)
    exists = process_exists(999999);
    assert(exists == 0);
    printf("✓ Non-existent process check successful\n");
    
    // Test with invalid PID
    exists = process_exists(-1);
    assert(exists == 0);
    printf("✓ Invalid PID check successful\n");
}

/**
 * @brief Test process status reading
 */
void test_read_process_status(void) {
    printf("Testing process status reading...\n");
    
    pid_t current_pid = getpid();
    int result = read_process_status(current_pid);
    
    assert(result == 0);
    printf("✓ Process status reading successful\n");
}

/**
 * @brief Test process command line reading
 */
void test_read_process_cmdline(void) {
    printf("Testing process command line reading...\n");
    
    pid_t current_pid = getpid();
    int result = read_process_cmdline(current_pid);
    
    assert(result == 0);
    printf("✓ Process command line reading successful\n");
}

/**
 * @brief Test process memory reading
 */
void test_read_process_memory(void) {
    printf("Testing process memory reading...\n");
    
    pid_t current_pid = getpid();
    int result = read_process_memory(current_pid);
    
    assert(result == 0);
    printf("✓ Process memory reading successful\n");
}

/**
 * @brief Test process scheduling reading
 */
void test_read_process_scheduling(void) {
    printf("Testing process scheduling reading...\n");
    
    pid_t current_pid = getpid();
    int result = read_process_scheduling(current_pid);
    
    assert(result == 0);
    printf("✓ Process scheduling reading successful\n");
}

/**
 * @brief Test comprehensive process info display
 */
void test_display_process_info(void) {
    printf("Testing comprehensive process info display...\n");
    
    pid_t current_pid = getpid();
    int result = display_process_info(current_pid);
    
    assert(result == 0);
    printf("✓ Comprehensive process info display successful\n");
}

/**
 * @brief Test process info main function
 */
void test_process_info_main(void) {
    printf("Testing process info main function...\n");
    
    pid_t current_pid = getpid();
    int result = process_info_main(current_pid);
    
    assert(result == 0);
    printf("✓ Process info main function successful\n");
}

/**
 * @brief Test with non-existent process
 */
void test_nonexistent_process(void) {
    printf("Testing with non-existent process...\n");
    
    int result = display_process_info(999999);
    assert(result == -1);
    printf("✓ Non-existent process handled correctly\n");
}

/**
 * @brief Test with child process
 */
void test_child_process_info(void) {
    printf("Testing with child process...\n");
    
    pid_t pid = fork();
    assert(pid >= 0);
    
    if (pid == 0) {
        // Child process
        sleep(1); // Give parent time to read our info
        exit(0);
    } else {
        // Parent process
        sleep(1); // Give child time to start
        
        int result = display_process_info(pid);
        assert(result == 0);
        
        // Wait for child to complete
        int status;
        waitpid(pid, &status, 0);
        
        printf("✓ Child process info reading successful\n");
    }
}

/**
 * @brief Run all tests
 */
int main(void) {
    printf("Running process information tests...\n");
    printf("===================================\n");
    
    test_process_exists();
    test_read_process_status();
    test_read_process_cmdline();
    test_read_process_memory();
    test_read_process_scheduling();
    test_display_process_info();
    test_process_info_main();
    test_nonexistent_process();
    test_child_process_info();
    
    printf("\n===================================\n");
    printf("All process information tests passed!\n");
    
    return 0;
}

/**
 * @file test_edit.c
 * @brief Test cases for process editing functionality
 * 
 * This file contains unit tests for the process editing module,
 * testing parameter modification and privilege handling.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <assert.h>

#include "../include/process_edit.h"
#include "../include/utils.h"

/**
 * @brief Test parameter parsing
 */
void test_parse_parameter(void) {
    printf("Testing parameter parsing...\n");
    
    param_type_t param;
    
    param = parse_parameter("priority");
    assert(param == PARAM_PRIORITY);
    printf("✓ Priority parameter parsing successful\n");
    
    param = parse_parameter("nice");
    assert(param == PARAM_PRIORITY);
    printf("✓ Nice parameter parsing successful\n");
    
    param = parse_parameter("signal");
    assert(param == PARAM_SIGNAL);
    printf("✓ Signal parameter parsing successful\n");
    
    param = parse_parameter("affinity");
    assert(param == PARAM_AFFINITY);
    printf("✓ Affinity parameter parsing successful\n");
    
    param = parse_parameter("limits");
    assert(param == PARAM_LIMITS);
    printf("✓ Limits parameter parsing successful\n");
    
    param = parse_parameter("unknown");
    assert(param == PARAM_UNKNOWN);
    printf("✓ Unknown parameter parsing successful\n");
    
    param = parse_parameter(NULL);
    assert(param == PARAM_UNKNOWN);
    printf("✓ NULL parameter parsing successful\n");
}

/**
 * @brief Test priority setting (may require privileges)
 */
void test_set_process_priority(void) {
    printf("Testing process priority setting...\n");
    
    pid_t current_pid = getpid();
    
    // Try to set priority to 0 (should work for own process)
    int result = set_process_priority(current_pid, 0);
    
    if (result == 0) {
        printf("✓ Process priority setting successful\n");
    } else {
        printf("! Process priority setting failed (may require privileges)\n");
    }
    
    // Test invalid nice values
    result = set_process_priority(current_pid, -25);
    assert(result == -1);
    printf("✓ Invalid nice value (-25) handled correctly\n");
    
    result = set_process_priority(current_pid, 25);
    assert(result == -1);
    printf("✓ Invalid nice value (25) handled correctly\n");
}

/**
 * @brief Test priority getting
 */
void test_get_process_priority(void) {
    printf("Testing process priority getting...\n");
    
    pid_t current_pid = getpid();
    int nice_value = get_process_priority(current_pid);
    
    assert(nice_value >= -20 && nice_value <= 19);
    printf("✓ Process priority getting successful (nice: %d)\n", nice_value);
}

/**
 * @brief Test signal sending
 */
void test_send_process_signal(void) {
    printf("Testing process signal sending...\n");
    
    pid_t current_pid = getpid();
    
    // Send SIGUSR1 to ourselves (should succeed)
    int result = send_process_signal(current_pid, SIGUSR1);
    
    if (result == 0) {
        printf("✓ Process signal sending successful\n");
    } else {
        printf("! Process signal sending failed\n");
    }
}

/**
 * @brief Test CPU affinity setting
 */
void test_set_process_affinity(void) {
    printf("Testing process CPU affinity setting...\n");
    
    pid_t current_pid = getpid();
    int result = set_process_affinity(current_pid, 0x1);
    
    assert(result == 0); // Should always succeed (placeholder implementation)
    printf("✓ Process CPU affinity setting successful\n");
}

/**
 * @brief Test resource limits getting
 */
void test_get_process_limits(void) {
    printf("Testing process resource limits getting...\n");
    
    pid_t current_pid = getpid();
    int result = get_process_limits(current_pid);
    
    assert(result == 0);
    printf("✓ Process resource limits getting successful\n");
}

/**
 * @brief Test parameter editing
 */
void test_edit_process_parameter(void) {
    printf("Testing process parameter editing...\n");
    
    pid_t current_pid = getpid();
    
    // Test priority editing
    int result = edit_process_parameter(current_pid, PARAM_PRIORITY, "0");
    if (result == 0) {
        printf("✓ Priority parameter editing successful\n");
    } else {
        printf("! Priority parameter editing failed (may require privileges)\n");
    }
    
    // Test signal editing
    result = edit_process_parameter(current_pid, PARAM_SIGNAL, "10");
    if (result == 0) {
        printf("✓ Signal parameter editing successful\n");
    } else {
        printf("! Signal parameter editing failed\n");
    }
    
    // Test unknown parameter
    result = edit_process_parameter(current_pid, PARAM_UNKNOWN, "value");
    assert(result == -1);
    printf("✓ Unknown parameter editing handled correctly\n");
    
    // Test NULL value
    result = edit_process_parameter(current_pid, PARAM_PRIORITY, NULL);
    assert(result == -1);
    printf("✓ NULL value parameter editing handled correctly\n");
}

/**
 * @brief Test process edit main function
 */
void test_process_edit_main(void) {
    printf("Testing process edit main function...\n");
    
    pid_t current_pid = getpid();
    char pid_str[32];
    snprintf(pid_str, sizeof(pid_str), "%d", current_pid);
    
    char *argv[] = {pid_str, "priority", "0", NULL};
    int result = process_edit_main(3, argv);
    
    if (result == 0) {
        printf("✓ Process edit main function successful\n");
    } else {
        printf("! Process edit main function failed (may require privileges)\n");
    }
}

/**
 * @brief Test with invalid arguments
 */
void test_invalid_arguments(void) {
    printf("Testing with invalid arguments...\n");
    
    char *argv[] = {"invalid_pid", "priority", "0", NULL};
    int result = process_edit_main(3, argv);
    assert(result == EXIT_FAILURE);
    printf("✓ Invalid PID handled correctly\n");
    
    pid_t current_pid = getpid();
    char pid_str[32];
    snprintf(pid_str, sizeof(pid_str), "%d", current_pid);
    
    char *argv2[] = {pid_str, "unknown_param", "value", NULL};
    result = process_edit_main(3, argv2);
    assert(result == EXIT_FAILURE);
    printf("✓ Unknown parameter handled correctly\n");
    
    char *argv3[] = {pid_str, "priority", NULL};
    result = process_edit_main(2, argv3);
    assert(result == EXIT_FAILURE);
    printf("✓ Insufficient arguments handled correctly\n");
}

/**
 * @brief Run all tests
 */
int main(void) {
    printf("Running process editing tests...\n");
    printf("===============================\n");
    
    test_parse_parameter();
    test_set_process_priority();
    test_get_process_priority();
    test_send_process_signal();
    test_set_process_affinity();
    test_get_process_limits();
    test_edit_process_parameter();
    test_process_edit_main();
    test_invalid_arguments();
    
    printf("\n===============================\n");
    printf("All process editing tests passed!\n");
    printf("Note: Some tests may fail if run without appropriate privileges\n");
    
    return 0;
}

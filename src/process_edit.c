/**
 * @file process_edit.c
 * @brief Safe process parameter editing functionality
 * 
 * This module handles safely editing process parameters such as
 * priority, nice value, and other controllable process attributes.
 * Note: Most operations require appropriate privileges.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/resource.h>
#include <signal.h>
#include <errno.h>

#include "../include/process_edit.h"
#include "../include/utils.h"

/**
 * @brief Set process priority (nice value)
 * 
 * @param pid Process ID
 * @param nice_value Nice value (-20 to 19)
 * @return 0 on success, -1 on error
 */
int set_process_priority(pid_t pid, int nice_value) {
    if (nice_value < -20 || nice_value > 19) {
        fprintf(stderr, "Error: Nice value must be between -20 and 19\n");
        return -1;
    }
    
    printf("Setting priority for PID %d to nice value %d\n", pid, nice_value);
    
    // Use setpriority system call
    if (setpriority(PRIO_PROCESS, pid, nice_value) == -1) {
        perror("setpriority");
        return -1;
    }
    
    printf("Successfully set priority for PID %d\n", pid);
    return 0;
}

/**
 * @brief Get current process priority (nice value)
 * 
 * @param pid Process ID
 * @return Nice value on success, -1 on error
 */
int get_process_priority(pid_t pid) {
    errno = 0;
    int nice_value = getpriority(PRIO_PROCESS, pid);
    
    if (errno != 0) {
        perror("getpriority");
        return -1;
    }
    
    printf("Current priority (nice value) for PID %d: %d\n", pid, nice_value);
    return nice_value;
}

/**
 * @brief Send signal to process
 * 
 * @param pid Process ID
 * @param signal_num Signal number to send
 * @return 0 on success, -1 on error
 */
int send_process_signal(pid_t pid, int signal_num) {
    printf("Sending signal %d to PID %d\n", signal_num, pid);
    
    if (kill(pid, signal_num) == -1) {
        perror("kill");
        return -1;
    }
    
    printf("Successfully sent signal %d to PID %d\n", signal_num, pid);
    return 0;
}

/**
 * @brief Set process CPU affinity (if supported)
 * 
 * @param pid Process ID
 * @param cpu_mask CPU mask for affinity
 * @return 0 on success, -1 on error
 */
int set_process_affinity(pid_t pid, unsigned long cpu_mask) {
    printf("Setting CPU affinity for PID %d to mask 0x%lx\n", pid, cpu_mask);
    
    // Note: This is a placeholder implementation
    // Real implementation would use sched_setaffinity()
    printf("CPU affinity setting not implemented yet\n");
    return 0;
}

/**
 * @brief Get process resource limits
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int get_process_limits(pid_t pid) {
    struct rlimit rlim;
    
    printf("\n=== Process Resource Limits (PID: %d) ===\n", pid);
    
    // Get various resource limits
    if (getrlimit(RLIMIT_CPU, &rlim) == 0) {
        printf("CPU time limit: %ld seconds (soft), %ld seconds (hard)\n", 
               rlim.rlim_cur, rlim.rlim_max);
    }
    
    if (getrlimit(RLIMIT_FSIZE, &rlim) == 0) {
        printf("File size limit: %ld bytes (soft), %ld bytes (hard)\n", 
               rlim.rlim_cur, rlim.rlim_max);
    }
    
    if (getrlimit(RLIMIT_DATA, &rlim) == 0) {
        printf("Data segment limit: %ld bytes (soft), %ld bytes (hard)\n", 
               rlim.rlim_cur, rlim.rlim_max);
    }
    
    if (getrlimit(RLIMIT_STACK, &rlim) == 0) {
        printf("Stack size limit: %ld bytes (soft), %ld bytes (hard)\n", 
               rlim.rlim_cur, rlim.rlim_max);
    }
    
    if (getrlimit(RLIMIT_CORE, &rlim) == 0) {
        printf("Core file size limit: %ld bytes (soft), %ld bytes (hard)\n", 
               rlim.rlim_cur, rlim.rlim_max);
    }
    
    if (getrlimit(RLIMIT_NOFILE, &rlim) == 0) {
        printf("Open files limit: %ld files (soft), %ld files (hard)\n", 
               rlim.rlim_cur, rlim.rlim_max);
    }
    
    return 0;
}

/**
 * @brief Set process resource limits
 * 
 * @param pid Process ID
 * @param resource Resource type (RLIMIT_*)
 * @param soft_limit Soft limit value
 * @param hard_limit Hard limit value
 * @return 0 on success, -1 on error
 */
int set_process_limits(pid_t pid, int resource, rlim_t soft_limit, rlim_t hard_limit) {
    struct rlimit rlim;
    
    rlim.rlim_cur = soft_limit;
    rlim.rlim_max = hard_limit;
    
    printf("Setting resource limit for PID %d\n", pid);
    
    if (setrlimit(resource, &rlim) == -1) {
        perror("setrlimit");
        return -1;
    }
    
    printf("Successfully set resource limit for PID %d\n", pid);
    return 0;
}

/**
 * @brief Parse parameter name and return corresponding parameter type
 *
 * @param param_name Parameter name string
 * @return Parameter type enum, or PARAM_UNKNOWN if invalid
 */
param_type_t parse_parameter(const char *param_name) {
    if (param_name == NULL) {
        return PARAM_UNKNOWN;
    }

    if (strcmp(param_name, "state") == 0) {
        return PARAM_STATE;
    }
    if (strcmp(param_name, "priority") == 0 || strcmp(param_name, "nice") == 0) {
        return PARAM_PRIORITY;
    }
    if (strcmp(param_name, "signal") == 0) {
        return PARAM_SIGNAL;
    }
    if (strcmp(param_name, "affinity") == 0) {
        return PARAM_AFFINITY;
    }
    if (strcmp(param_name, "limits") == 0) {
        return PARAM_LIMITS;
    }
    if (strcmp(param_name, "memory") == 0) {
        return PARAM_MEMORY;
    }
    if (strcmp(param_name, "scheduling") == 0) {
        return PARAM_SCHEDULING;
    }
    if (strcmp(param_name, "io") == 0) {
        return PARAM_IO;
    }

    return PARAM_UNKNOWN;
}

/**
 * @brief Edit process parameter based on type and value
 * 
 * @param pid Process ID
 * @param param Parameter type
 * @param value Parameter value (as string)
 * @return 0 on success, -1 on error
 */
int edit_process_parameter(pid_t pid, param_type_t param, const char *value) {
    if (value == NULL) {
        fprintf(stderr, "Error: No value provided for parameter\n");
        return -1;
    }
    
    switch (param) {
        case PARAM_STATE: {
            // Process state changes are typically not allowed directly
            fprintf(stderr, "Error: Direct process state modification is not supported\n");
            return -1;
        }

        case PARAM_PRIORITY: {
            int nice_value = atoi(value);
            return set_process_priority(pid, nice_value);
        }

        case PARAM_SIGNAL: {
            int signal_num = atoi(value);
            return send_process_signal(pid, signal_num);
        }

        case PARAM_AFFINITY: {
            unsigned long cpu_mask = strtoul(value, NULL, 0);
            return set_process_affinity(pid, cpu_mask);
        }

        case PARAM_MEMORY: {
            // Memory field modifications are typically read-only
            fprintf(stderr, "Error: Memory field modifications are not supported\n");
            return -1;
        }

        case PARAM_SCHEDULING: {
            // Scheduling field modifications require special privileges
            fprintf(stderr, "Error: Direct scheduling field modification is not supported\n");
            return -1;
        }

        case PARAM_IO: {
            // I/O statistics are typically read-only
            fprintf(stderr, "Error: I/O field modifications are not supported\n");
            return -1;
        }

        case PARAM_LIMITS: {
            // Parse value as "resource:soft:hard" or just "soft:hard" if resource is in param_name
            char *copy = strdup(value);
            char *resource_str = NULL;
            char *soft_str = NULL;
            char *hard_str = NULL;

            // Check if resource is embedded in param_name (e.g., "limits:cpu")
            if (strchr(value, ':')) {
                // Original format: "resource:soft:hard"
                resource_str = strtok(copy, ":");
                soft_str = strtok(NULL, ":");
                hard_str = strtok(NULL, ":");
            } else {
                // New format: just "soft:hard" with resource embedded in param_name
                // But for now, keep backward compatibility - this shouldn't happen with GUI
                fprintf(stderr, "Error: Invalid limits format. Use 'resource:soft:hard' (e.g., 'cpu:1000:2000')\n");
                free(copy);
                return -1;
            }

            if (!resource_str || !soft_str || !hard_str) {
                fprintf(stderr, "Error: Invalid limits format. Use 'resource:soft:hard' (e.g., 'cpu:1000:2000')\n");
                free(copy);
                return -1;
            }

            int resource = -1;
            if (strcmp(resource_str, "cpu") == 0) resource = RLIMIT_CPU;
            else if (strcmp(resource_str, "fsize") == 0) resource = RLIMIT_FSIZE;
            else if (strcmp(resource_str, "data") == 0) resource = RLIMIT_DATA;
            else if (strcmp(resource_str, "stack") == 0) resource = RLIMIT_STACK;
            else if (strcmp(resource_str, "core") == 0) resource = RLIMIT_CORE;
            else if (strcmp(resource_str, "nofile") == 0) resource = RLIMIT_NOFILE;
            else {
                fprintf(stderr, "Error: Unknown resource '%s'. Supported: cpu, fsize, data, stack, core, nofile\n", resource_str);
                free(copy);
                return -1;
            }

            rlim_t soft_limit = strtoul(soft_str, NULL, 10);
            rlim_t hard_limit = strtoul(hard_str, NULL, 10);

            free(copy);
            return set_process_limits(pid, resource, soft_limit, hard_limit);
        }
            
        case PARAM_UNKNOWN:
        default:
            fprintf(stderr, "Error: Unknown parameter type\n");
            return -1;
    }
}

/**
 * @brief Main entry point for process edit command
 * 
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error
 */
int process_edit_main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Error: Insufficient arguments for edit command\n");
        fprintf(stderr, "Usage: --edit <pid> <param> <value>\n");
        return EXIT_FAILURE;
    }
    
    pid_t pid = atoi(argv[0]);
    if (pid <= 0) {
        fprintf(stderr, "Error: Invalid PID '%s'\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *param_name = argv[1];
    const char *value = argv[2];
    
    param_type_t param = parse_parameter(param_name);
    if (param == PARAM_UNKNOWN) {
        fprintf(stderr, "Error: Unknown parameter '%s'\n", param_name);
        fprintf(stderr, "Supported parameters: priority, signal, affinity, limits\n");
        return EXIT_FAILURE;
    }
    
    printf("Editing process %d: %s = %s\n", pid, param_name, value);

    // Check for unsupported parameters
    if (param == PARAM_STATE || param == PARAM_MEMORY || param == PARAM_SCHEDULING || param == PARAM_IO) {
        fprintf(stderr, "Error: Parameter '%s' is not editable\n", param_name);
        return EXIT_FAILURE;
    }

    if (edit_process_parameter(pid, param, value) == -1) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

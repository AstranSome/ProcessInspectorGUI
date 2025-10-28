/**
 * @file process_edit.h
 * @brief Header file for process editing functionality
 * 
 * This header defines the interface for safely editing process
 * parameters such as priority, nice value, and other attributes.
 */

#ifndef PROCESS_EDIT_H
#define PROCESS_EDIT_H

#include <sys/types.h>
#include <sys/resource.h>

/**
 * @brief Parameter types that can be edited
 */
typedef enum {
    PARAM_UNKNOWN = 0,
    PARAM_STATE,
    PARAM_PRIORITY,
    PARAM_SIGNAL,
    PARAM_AFFINITY,
    PARAM_LIMITS,
    PARAM_MEMORY,
    PARAM_SCHEDULING,
    PARAM_IO
} param_type_t;

/**
 * @brief Set process priority (nice value)
 * 
 * @param pid Process ID
 * @param nice_value Nice value (-20 to 19)
 * @return 0 on success, -1 on error
 */
int set_process_priority(pid_t pid, int nice_value);

/**
 * @brief Get current process priority (nice value)
 * 
 * @param pid Process ID
 * @return Nice value on success, -1 on error
 */
int get_process_priority(pid_t pid);

/**
 * @brief Send signal to process
 * 
 * @param pid Process ID
 * @param signal_num Signal number to send
 * @return 0 on success, -1 on error
 */
int send_process_signal(pid_t pid, int signal_num);

/**
 * @brief Set process CPU affinity (if supported)
 * 
 * @param pid Process ID
 * @param cpu_mask CPU mask for affinity
 * @return 0 on success, -1 on error
 */
int set_process_affinity(pid_t pid, unsigned long cpu_mask);

/**
 * @brief Get process resource limits
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int get_process_limits(pid_t pid);

/**
 * @brief Set process resource limits
 * 
 * @param pid Process ID
 * @param resource Resource type (RLIMIT_*)
 * @param soft_limit Soft limit value
 * @param hard_limit Hard limit value
 * @return 0 on success, -1 on error
 */
int set_process_limits(pid_t pid, int resource, rlim_t soft_limit, rlim_t hard_limit);

/**
 * @brief Parse parameter name and return corresponding parameter type
 * 
 * @param param_name Parameter name string
 * @return Parameter type enum, or PARAM_UNKNOWN if invalid
 */
param_type_t parse_parameter(const char *param_name);

/**
 * @brief Edit process parameter based on type and value
 * 
 * @param pid Process ID
 * @param param Parameter type
 * @param value Parameter value (as string)
 * @return 0 on success, -1 on error
 */
int edit_process_parameter(pid_t pid, param_type_t param, const char *value);

/**
 * @brief Main entry point for process edit command
 * 
 * @param argc Number of arguments
 * @param argv Array of arguments
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error
 */
int process_edit_main(int argc, char *argv[]);

#endif /* PROCESS_EDIT_H */

/**
 * @file process_info.h
 * @brief Header file for process information functionality
 * 
 * This header defines the interface for reading and displaying
 * Process Control Block (PCB) information from /proc filesystem.
 */

#ifndef PROCESS_INFO_H
#define PROCESS_INFO_H

#include <sys/types.h>

/**
 * @brief Check if a process with given PID exists
 * 
 * @param pid Process ID to check
 * @return 1 if process exists, 0 if not, -1 on error
 */
int process_exists(pid_t pid);

/**
 * @brief Read and display basic process information from /proc/<pid>/status
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_status(pid_t pid);

/**
 * @brief Read and display process command line from /proc/<pid>/cmdline
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_cmdline(pid_t pid);

/**
 * @brief Read and display process memory information from /proc/<pid>/statm
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_memory(pid_t pid);

/**
 * @brief Read and display process statistics from /proc/<pid>/stat
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_stat(pid_t pid);

/**
 * @brief Read and display process I/O statistics from /proc/<pid>/io
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_io(pid_t pid);

/**
 * @brief Read and display process limits from /proc/<pid>/limits
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_limits(pid_t pid);

/**
 * @brief Read and display process file descriptors from /proc/<pid>/fd
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_fds(pid_t pid);

/**
 * @brief Read and display process environment from /proc/<pid>/environ
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_environ(pid_t pid);

/**
 * @brief Read and display process scheduling information from /proc/<pid>/sched
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_scheduling(pid_t pid);

/**
 * @brief Display comprehensive process information
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int display_process_info(pid_t pid);

/**
 * @brief Main entry point for process info command
 * 
 * @param pid Process ID to inspect
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error
 */
int process_info_main(pid_t pid);

#endif /* PROCESS_INFO_H */

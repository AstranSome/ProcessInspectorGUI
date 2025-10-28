/**
 * @file process_info.c
 * @brief Process information reading from /proc/<pid>
 * 
 * This module handles reading and displaying Process Control Block (PCB)
 * information from the Linux /proc filesystem for a given process ID.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <errno.h>

#include "../include/process_info.h"
#include "../include/utils.h"

#define PROC_PATH_MAX 256
#define BUFFER_SIZE 1024

/**
 * @brief Check if a process with given PID exists
 * 
 * @param pid Process ID to check
 * @return 1 if process exists, 0 if not, -1 on error
 */
int process_exists(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    struct stat st;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d", pid);
    
    if (stat(proc_path, &st) == -1) {
        if (errno == ENOENT) {
            return 0; // Process doesn't exist
        }
        perror("stat");
        return -1; // Error checking
    }
    
    return 1; // Process exists
}

/**
 * @brief Read and display comprehensive process information from /proc/<pid>/status
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_status(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/status", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("=== Process Status (PID: %d) ===\n", pid);
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Display comprehensive PCB fields
        if (strncmp(buffer, "Name:", 5) == 0 ||
            strncmp(buffer, "Umask:", 6) == 0 ||
            strncmp(buffer, "State:", 6) == 0 ||
            strncmp(buffer, "Tgid:", 5) == 0 ||
            strncmp(buffer, "Ngid:", 5) == 0 ||
            strncmp(buffer, "Pid:", 4) == 0 ||
            strncmp(buffer, "PPid:", 5) == 0 ||
            strncmp(buffer, "TracerPid:", 10) == 0 ||
            strncmp(buffer, "Uid:", 4) == 0 ||
            strncmp(buffer, "Gid:", 4) == 0 ||
            strncmp(buffer, "FDSize:", 7) == 0 ||
            strncmp(buffer, "Groups:", 7) == 0 ||
            strncmp(buffer, "NStgid:", 7) == 0 ||
            strncmp(buffer, "NSpid:", 6) == 0 ||
            strncmp(buffer, "NSpgid:", 7) == 0 ||
            strncmp(buffer, "NSsid:", 6) == 0 ||
            strncmp(buffer, "VmPeak:", 7) == 0 ||
            strncmp(buffer, "VmSize:", 7) == 0 ||
            strncmp(buffer, "VmLck:", 6) == 0 ||
            strncmp(buffer, "VmPin:", 6) == 0 ||
            strncmp(buffer, "VmHWM:", 6) == 0 ||
            strncmp(buffer, "VmRSS:", 6) == 0 ||
            strncmp(buffer, "RssAnon:", 8) == 0 ||
            strncmp(buffer, "RssFile:", 8) == 0 ||
            strncmp(buffer, "RssShmem:", 9) == 0 ||
            strncmp(buffer, "VmData:", 7) == 0 ||
            strncmp(buffer, "VmStk:", 6) == 0 ||
            strncmp(buffer, "VmExe:", 6) == 0 ||
            strncmp(buffer, "VmLib:", 6) == 0 ||
            strncmp(buffer, "VmPTE:", 6) == 0 ||
            strncmp(buffer, "VmSwap:", 7) == 0 ||
            strncmp(buffer, "HugetlbPages:", 13) == 0 ||
            strncmp(buffer, "CoreDumping:", 12) == 0 ||
            strncmp(buffer, "THP_enabled:", 12) == 0 ||
            strncmp(buffer, "Threads:", 8) == 0 ||
            strncmp(buffer, "SigQ:", 5) == 0 ||
            strncmp(buffer, "SigPnd:", 7) == 0 ||
            strncmp(buffer, "ShdPnd:", 7) == 0 ||
            strncmp(buffer, "SigBlk:", 7) == 0 ||
            strncmp(buffer, "SigIgn:", 7) == 0 ||
            strncmp(buffer, "SigCgt:", 7) == 0 ||
            strncmp(buffer, "CapInh:", 7) == 0 ||
            strncmp(buffer, "CapPrm:", 7) == 0 ||
            strncmp(buffer, "CapEff:", 7) == 0 ||
            strncmp(buffer, "CapBnd:", 7) == 0 ||
            strncmp(buffer, "CapAmb:", 7) == 0 ||
            strncmp(buffer, "NoNewPrivs:", 11) == 0 ||
            strncmp(buffer, "Seccomp:", 8) == 0 ||
            strncmp(buffer, "Seccomp_filters:", 16) == 0 ||
            strncmp(buffer, "Speculation_Store_Bypass:", 25) == 0 ||
            strncmp(buffer, "Cpus_allowed:", 13) == 0 ||
            strncmp(buffer, "Cpus_allowed_list:", 18) == 0 ||
            strncmp(buffer, "Mems_allowed:", 13) == 0 ||
            strncmp(buffer, "Mems_allowed_list:", 18) == 0 ||
            strncmp(buffer, "voluntary_ctxt_switches:", 24) == 0 ||
            strncmp(buffer, "nonvoluntary_ctxt_switches:", 26) == 0) {
            printf("%s", buffer);
        }
    }
    
    fclose(fp);
    return 0;
}

/**
 * @brief Read and display process command line from /proc/<pid>/cmdline
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_cmdline(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/cmdline", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== Command Line ===\n");
    
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Replace null characters with spaces for display
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '\0') {
                buffer[i] = ' ';
            }
        }
        printf("Command: %s\n", buffer);
    }
    
    fclose(fp);
    return 0;

}

/**
 * @brief Read and display process memory information from /proc/<pid>/statm
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_memory(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    FILE *fp;
    unsigned long size, resident, share, text, lib, data, dt;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/statm", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== Memory Information ===\n");
    
    if (fscanf(fp, "%lu %lu %lu %lu %lu %lu %lu", 
               &size, &resident, &share, &text, &lib, &data, &dt) == 7) {
        printf("Total virtual memory: %lu pages (%lu KB)\n", size, size * 4);
        printf("Resident memory: %lu pages (%lu KB)\n", resident, resident * 4);
        printf("Shared memory: %lu pages (%lu KB)\n", share, share * 4);
        printf("Text segment: %lu pages (%lu KB)\n", text, text * 4);
        printf("Library: %lu pages (%lu KB)\n", lib, lib * 4);
        printf("Data/Stack: %lu pages (%lu KB)\n", data, data * 4);
        printf("Dirty pages: %lu pages (%lu KB)\n", dt, dt * 4);
    }
    
    fclose(fp);
    return 0;
}

/**
 * @brief Read and display process statistics from /proc/<pid>/stat
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_stat(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/stat", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== Process Statistics ===\n");
    
    // Read the entire stat file and parse key fields
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *token;
        char *saveptr;
        int field = 0;
        
        token = strtok_r(buffer, " ", &saveptr);
        while (token != NULL && field < 50) {
            switch (field) {
                case 0: printf("PID: %s\n", token); break;
                case 1: printf("Command: %s\n", token); break;
                case 2: printf("State: %s\n", token); break;
                case 3: printf("PPid: %s\n", token); break;
                case 4: printf("Process Group: %s\n", token); break;
                case 5: printf("Session: %s\n", token); break;
                case 6: printf("TTY: %s\n", token); break;
                case 7: printf("TTY Process Group: %s\n", token); break;
                case 8: printf("Flags: 0x%s\n", token); break;
                case 9: printf("Minor faults: %s\n", token); break;
                case 10: printf("Child minor faults: %s\n", token); break;
                case 11: printf("Major faults: %s\n", token); break;
                case 12: printf("Child major faults: %s\n", token); break;
                case 13: printf("User time: %s\n", token); break;
                case 14: printf("System time: %s\n", token); break;
                case 15: printf("Child user time: %s\n", token); break;
                case 16: printf("Child system time: %s\n", token); break;
                case 17: printf("Priority: %s\n", token); break;
                case 18: printf("Nice value: %s\n", token); break;
                case 19: printf("Number of threads: %s\n", token); break;
                case 20: printf("IT real value: %s\n", token); break;
                case 21: printf("Start time: %s\n", token); break;
                case 22: printf("Virtual memory size: %s KB\n", token); break;
                case 23: printf("Resident set size: %s pages\n", token); break;
                case 24: printf("RSS limit: %s\n", token); break;
                case 25: printf("Start code: %s\n", token); break;
                case 26: printf("End code: %s\n", token); break;
                case 27: printf("Start stack: %s\n", token); break;
                case 28: printf("ESP: %s\n", token); break;
                case 29: printf("EIP: %s\n", token); break;
                case 30: printf("Pending signals: %s\n", token); break;
                case 31: printf("Blocked signals: %s\n", token); break;
                case 32: printf("Ignored signals: %s\n", token); break;
                case 33: printf("Caught signals: %s\n", token); break;
                case 34: printf("Wchan: %s\n", token); break;
                case 35: printf("Swap pages: %s\n", token); break;
                case 36: printf("Child swap pages: %s\n", token); break;
                case 37: printf("Exit signal: %s\n", token); break;
                case 38: printf("Processor: %s\n", token); break;
                case 39: printf("Real-time priority: %s\n", token); break;
                case 40: printf("Scheduling policy: %s\n", token); break;
                case 41: printf("Delay accounting blkio ticks: %s\n", token); break;
                case 42: printf("Guest time: %s\n", token); break;
                case 43: printf("Child guest time: %s\n", token); break;
                case 44: printf("Start data: %s\n", token); break;
                case 45: printf("End data: %s\n", token); break;
                case 46: printf("Start brk: %s\n", token); break;
                case 47: printf("Arg start: %s\n", token); break;
                case 48: printf("Arg end: %s\n", token); break;
                case 49: printf("Env start: %s\n", token); break;
                case 50: printf("Env end: %s\n", token); break;
                case 51: printf("Exit code: %s\n", token); break;
            }
            field++;
            token = strtok_r(NULL, " ", &saveptr);
        }
    }
    
    fclose(fp);
    return 0;
}

/**
 * @brief Read and display process scheduling information from /proc/<pid>/sched
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_scheduling(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/sched", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== Scheduling Information ===\n");
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Display key scheduling fields
        if (strncmp(buffer, "se.exec_start", 13) == 0 ||
            strncmp(buffer, "se.vruntime", 11) == 0 ||
            strncmp(buffer, "se.sum_exec_runtime", 19) == 0 ||
            strncmp(buffer, "policy", 6) == 0 ||
            strncmp(buffer, "prio", 4) == 0 ||
            strncmp(buffer, "static_prio", 11) == 0 ||
            strncmp(buffer, "normal_prio", 11) == 0) {
            printf("%s", buffer);
        }
    }
    
    fclose(fp);
    return 0;
}

/**
 * @brief Read and display process I/O statistics from /proc/<pid>/io
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_io(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/io", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== I/O Statistics ===\n");
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Display all I/O fields
        if (strncmp(buffer, "rchar:", 6) == 0 ||
            strncmp(buffer, "wchar:", 6) == 0 ||
            strncmp(buffer, "syscr:", 6) == 0 ||
            strncmp(buffer, "syscw:", 6) == 0 ||
            strncmp(buffer, "read_bytes:", 11) == 0 ||
            strncmp(buffer, "write_bytes:", 12) == 0 ||
            strncmp(buffer, "cancelled_write_bytes:", 22) == 0) {
            printf("%s", buffer);
        }
    }
    
    fclose(fp);
    return 0;
}

/**
 * @brief Read and display process limits from /proc/<pid>/limits
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_limits(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/limits", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== Process Limits ===\n");
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }
    
    fclose(fp);
    return 0;
}

/**
 * @brief Read and display process file descriptors from /proc/<pid>/fd
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_fds(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char fd_path[PROC_PATH_MAX];
    char link_target[BUFFER_SIZE];
    DIR *dir;
    struct dirent *entry;
    int fd_count = 0;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/fd", pid);
    
    dir = opendir(proc_path);
    if (dir == NULL) {
        perror("opendir");
        return -1;
    }
    
    printf("\n=== File Descriptors ===\n");
    
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.') {
            int ret = snprintf(fd_path, sizeof(fd_path), "/proc/%d/fd/%s", pid, entry->d_name);
            if (ret < 0 || (size_t)ret >= sizeof(fd_path)) {
                fprintf(stderr, "Error: fd_path buffer too small\n");
                continue;
            }
            
            ssize_t len = readlink(fd_path, link_target, sizeof(link_target) - 1);
            if (len != -1) {
                link_target[len] = '\0';
                printf("FD %s -> %s\n", entry->d_name, link_target);
                fd_count++;
            }
        }
    }
    
    closedir(dir);
    printf("Total file descriptors: %d\n", fd_count);
    
    return 0;
}

/**
 * @brief Read and display process environment from /proc/<pid>/environ
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int read_process_environ(pid_t pid) {
    char proc_path[PROC_PATH_MAX];
    char buffer[BUFFER_SIZE];
    FILE *fp;
    int env_count = 0;
    
    snprintf(proc_path, sizeof(proc_path), "/proc/%d/environ", pid);
    
    fp = fopen(proc_path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("\n=== Environment Variables ===\n");
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Replace null characters with newlines for display
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '\0') {
                buffer[i] = '\n';
                break;
            }
        }
        printf("%s", buffer);
        env_count++;
    }
    
    fclose(fp);
    printf("Total environment variables: %d\n", env_count);
    
    return 0;
}

/**
 * @brief Display comprehensive process information
 * 
 * @param pid Process ID
 * @return 0 on success, -1 on error
 */
int display_process_info(pid_t pid) {
    if (!process_exists(pid)) {
        fprintf(stderr, "Error: Process with PID %d does not exist\n", pid);
        return -1;
    }
    
    printf("Process Inspector - Detailed Information for PID %d\n", pid);
    printf("================================================\n");
    
    if (read_process_status(pid) == -1) {
        return -1;
    }
    
    if (read_process_cmdline(pid) == -1) {
        return -1;
    }
    
    if (read_process_stat(pid) == -1) {
        return -1;
    }
    
    if (read_process_memory(pid) == -1) {
        return -1;
    }
    
    if (read_process_scheduling(pid) == -1) {
        return -1;
    }
    
    if (read_process_io(pid) == -1) {
        return -1;
    }
    
    if (read_process_limits(pid) == -1) {
        return -1;
    }
    
    if (read_process_fds(pid) == -1) {
        return -1;
    }
    
    if (read_process_environ(pid) == -1) {
        return -1;
    }
    
    printf("\n=== End of Process Information ===\n");
    return 0;
}

/**
 * @brief Main entry point for process info command
 * 
 * @param pid Process ID to inspect
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error
 */
int process_info_main(pid_t pid) {
    if (pid <= 0) {
        fprintf(stderr, "Error: Invalid PID %d\n", pid);
        return EXIT_FAILURE;
    }
    
    if (display_process_info(pid) == -1) {
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}

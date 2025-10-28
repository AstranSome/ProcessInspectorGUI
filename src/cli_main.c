/**
 * @file cli_main.c
 * @brief Command-line interface for process_inspector tool
 *
 * This file handles command-line argument parsing and dispatches
 * to appropriate modules based on user commands.
 *
 * Commands:
 *   --create <program> [args...]  : Create new process using fork/exec
 *   --info <pid>                 : Display PCB info for given PID
 *   --edit <pid> <param> <value> : Edit process parameter safely
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <errno.h>

#include "../include/process_create.h"
#include "../include/process_info.h"
#include "../include/process_edit.h"
#include "../include/utils.h"

#define VERSION "1.0.0"
#define MAX_ARGS 64

/**
 * @brief Print usage information
 */
void print_usage(const char *program_name) {
    printf("Process Inspector v%s\n", VERSION);
    printf("Usage: %s [OPTIONS]\n\n", program_name);
    printf("Commands:\n");
    printf("  --create <program> [args...]  Create new process using fork/exec\n");
    printf("  --info <pid>                  Display PCB info for given PID\n");
    printf("  --edit <pid> <param> <value>  Edit process parameter safely\n");
    printf("\nOptions:\n");
    printf("  -h, --help                   Show this help message\n");
    printf("  -v, --version                Show version information\n");
    printf("\nExamples:\n");
    printf("  %s --create /bin/ls -la\n", program_name);
    printf("  %s --info 1234\n", program_name);
    printf("  %s --edit 1234 priority 10\n", program_name);
}

/**
 * @brief Print version information
 */
void print_version(void) {
    printf("Process Inspector v%s\n", VERSION);
    printf("A Linux console tool for process inspection and management\n");
}

/**
 * @brief Parse command line arguments and execute appropriate action
 */
int main(int argc, char *argv[]) {
    int opt;
    int option_index = 0;

    static struct option long_options[] = {
        {"create", required_argument, 0, 'c'},
        {"info", required_argument, 0, 'i'},
        {"edit", required_argument, 0, 'e'},
        {"help", no_argument, 0, 'h'},
        {"version", no_argument, 0, 'v'},
        {0, 0, 0, 0}
    };

    if (argc < 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    while ((opt = getopt_long(argc, argv, "c:i:e:hv", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'c':
                // Handle --create command
                printf("Creating process: %s\n", optarg);
                // TODO: Implement process creation
                return process_create_main(argc - optind, &argv[optind]);

            case 'i':
                // Handle --info command
                printf("Getting info for PID: %s\n", optarg);
                pid_t pid = atoi(optarg);
                if (pid <= 0) {
                    fprintf(stderr, "Error: Invalid PID '%s'\n", optarg);
                    return EXIT_FAILURE;
                }
                return process_info_main(pid);

            case 'e':
                // Handle --edit command
                printf("Editing process: %s\n", optarg);
                // TODO: Parse additional arguments for parameter and value
                return process_edit_main(argc - optind, &argv[optind]);

            case 'h':
                print_usage(argv[0]);
                return EXIT_SUCCESS;

            case 'v':
                print_version();
                return EXIT_SUCCESS;

            case '?':
                print_usage(argv[0]);
                return EXIT_FAILURE;

            default:
                abort();
        }
    }

    // If we get here, no valid command was provided
    print_usage(argv[0]);
    return EXIT_FAILURE;
}
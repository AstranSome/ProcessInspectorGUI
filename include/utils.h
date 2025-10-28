/**
 * @file utils.h
 * @brief Header file for utility functions
 * 
 * This header defines helper functions for file I/O, string parsing,
 * and other common operations used throughout the project.
 */

#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/types.h>

/**
 * @brief Read entire file into a buffer
 * 
 * @param filepath Path to the file
 * @param buffer Output buffer (will be allocated)
 * @param size Output parameter for buffer size
 * @return 0 on success, -1 on error
 */
int read_file(const char *filepath, char **buffer, size_t *size);

/**
 * @brief Write buffer to file
 * 
 * @param filepath Path to the file
 * @param buffer Data to write
 * @param size Size of data
 * @return 0 on success, -1 on error
 */
int write_file(const char *filepath, const char *buffer, size_t size);

/**
 * @brief Check if file exists and is readable
 * 
 * @param filepath Path to the file
 * @return 1 if file exists and is readable, 0 otherwise
 */
int file_exists(const char *filepath);

/**
 * @brief Parse integer from string with error checking
 * 
 * @param str String to parse
 * @param value Output parameter for parsed value
 * @return 0 on success, -1 on error
 */
int parse_int(const char *str, int *value);

/**
 * @brief Parse unsigned integer from string with error checking
 * 
 * @param str String to parse
 * @param value Output parameter for parsed value
 * @return 0 on success, -1 on error
 */
int parse_uint(const char *str, unsigned int *value);

/**
 * @brief Parse PID from string with validation
 * 
 * @param str String to parse
 * @param pid Output parameter for parsed PID
 * @return 0 on success, -1 on error
 */
int parse_pid(const char *str, pid_t *pid);

/**
 * @brief Trim whitespace from string
 * 
 * @param str String to trim (modified in place)
 * @return Pointer to trimmed string
 */
char *trim_string(char *str);

/**
 * @brief Split string by delimiter
 * 
 * @param str String to split
 * @param delimiter Delimiter character
 * @param tokens Output array of tokens (will be allocated)
 * @param count Output parameter for number of tokens
 * @return 0 on success, -1 on error
 */
int split_string(const char *str, char delimiter, char ***tokens, int *count);

/**
 * @brief Free token array allocated by split_string
 * 
 * @param tokens Token array to free
 * @param count Number of tokens
 */
void free_tokens(char **tokens, int count);

/**
 * @brief Print error message with errno information
 * 
 * @param message Error message
 */
void print_error(const char *message);

/**
 * @brief Print debug message (if debug mode is enabled)
 * 
 * @param format Printf-style format string
 * @param ... Arguments for format string
 */
void debug_print(const char *format, ...);

#endif /* UTILS_H */

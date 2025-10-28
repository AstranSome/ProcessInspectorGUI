/**
 * @file utils.c
 * @brief Utility functions for file I/O and parsing
 * 
 * This module provides helper functions for common operations
 * like file reading, string parsing, and error handling.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <limits.h>
#include <errno.h>

#include "../include/utils.h"

#define BUFFER_SIZE 4096

/**
 * @brief Read entire file into a buffer
 * 
 * @param filepath Path to the file
 * @param buffer Output buffer (will be allocated)
 * @param size Output parameter for buffer size
 * @return 0 on success, -1 on error
 */
int read_file(const char *filepath, char **buffer, size_t *size) {
    FILE *fp;
    struct stat st;
    char *temp_buffer;
    
    if (filepath == NULL || buffer == NULL || size == NULL) {
        return -1;
    }
    
    // Get file size
    if (stat(filepath, &st) == -1) {
        perror("stat");
        return -1;
    }
    
    *size = st.st_size;
    
    // Allocate buffer
    temp_buffer = malloc(*size + 1);
    if (temp_buffer == NULL) {
        perror("malloc");
        return -1;
    }
    
    // Open and read file
    fp = fopen(filepath, "r");
    if (fp == NULL) {
        perror("fopen");
        free(temp_buffer);
        return -1;
    }
    
    size_t bytes_read = fread(temp_buffer, 1, *size, fp);
    fclose(fp);
    
    if (bytes_read != *size) {
        fprintf(stderr, "Warning: Expected %zu bytes, read %zu bytes\n", *size, bytes_read);
    }
    
    temp_buffer[*size] = '\0'; // Null terminate
    *buffer = temp_buffer;
    
    return 0;
}

/**
 * @brief Write buffer to file
 * 
 * @param filepath Path to the file
 * @param buffer Data to write
 * @param size Size of data
 * @return 0 on success, -1 on error
 */
int write_file(const char *filepath, const char *buffer, size_t size) {
    FILE *fp;
    
    if (filepath == NULL || buffer == NULL) {
        return -1;
    }
    
    fp = fopen(filepath, "w");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    size_t bytes_written = fwrite(buffer, 1, size, fp);
    fclose(fp);
    
    if (bytes_written != size) {
        fprintf(stderr, "Warning: Expected to write %zu bytes, wrote %zu bytes\n", 
                size, bytes_written);
        return -1;
    }
    
    return 0;
}

/**
 * @brief Check if file exists and is readable
 * 
 * @param filepath Path to the file
 * @return 1 if file exists and is readable, 0 otherwise
 */
int file_exists(const char *filepath) {
    if (filepath == NULL) {
        return 0;
    }
    
    return (access(filepath, R_OK) == 0);
}

/**
 * @brief Parse integer from string with error checking
 * 
 * @param str String to parse
 * @param value Output parameter for parsed value
 * @return 0 on success, -1 on error
 */
int parse_int(const char *str, int *value) {
    char *endptr;
    long temp;
    
    if (str == NULL || value == NULL) {
        return -1;
    }
    
    errno = 0;
    temp = strtol(str, &endptr, 10);
    
    if (errno != 0 || *endptr != '\0' || temp < INT_MIN || temp > INT_MAX) {
        return -1;
    }
    
    *value = (int)temp;
    return 0;
}

/**
 * @brief Parse unsigned integer from string with error checking
 * 
 * @param str String to parse
 * @param value Output parameter for parsed value
 * @return 0 on success, -1 on error
 */
int parse_uint(const char *str, unsigned int *value) {
    char *endptr;
    unsigned long temp;
    
    if (str == NULL || value == NULL) {
        return -1;
    }
    
    errno = 0;
    temp = strtoul(str, &endptr, 10);
    
    if (errno != 0 || *endptr != '\0' || temp > UINT_MAX) {
        return -1;
    }
    
    *value = (unsigned int)temp;
    return 0;
}

/**
 * @brief Parse PID from string with validation
 * 
 * @param str String to parse
 * @param pid Output parameter for parsed PID
 * @return 0 on success, -1 on error
 */
int parse_pid(const char *str, pid_t *pid) {
    int temp;
    
    if (parse_int(str, &temp) == -1) {
        return -1;
    }
    
    if (temp <= 0) {
        return -1; // Invalid PID
    }
    
    *pid = (pid_t)temp;
    return 0;
}

/**
 * @brief Trim whitespace from string
 * 
 * @param str String to trim (modified in place)
 * @return Pointer to trimmed string
 */
char *trim_string(char *str) {
    char *end;
    
    if (str == NULL) {
        return NULL;
    }
    
    // Trim leading whitespace
    while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\r') {
        str++;
    }
    
    if (*str == '\0') {
        return str;
    }
    
    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        end--;
    }
    
    end[1] = '\0';
    return str;
}

/**
 * @brief Split string by delimiter
 * 
 * @param str String to split
 * @param delimiter Delimiter character
 * @param tokens Output array of tokens (will be allocated)
 * @param count Output parameter for number of tokens
 * @return 0 on success, -1 on error
 */
int split_string(const char *str, char delimiter, char ***tokens, int *count) {
    char *str_copy;
    char *token;
    char **temp_tokens;
    int token_count = 0;
    int capacity = 10;
    
    if (str == NULL || tokens == NULL || count == NULL) {
        return -1;
    }
    
    // Make a copy of the string for tokenization
    str_copy = strdup(str);
    if (str_copy == NULL) {
        perror("strdup");
        return -1;
    }
    
    // Allocate initial token array
    temp_tokens = malloc(capacity * sizeof(char *));
    if (temp_tokens == NULL) {
        perror("malloc");
        free(str_copy);
        return -1;
    }
    
    // Tokenize the string
    token = strtok(str_copy, &delimiter);
    while (token != NULL) {
        if (token_count >= capacity) {
            capacity *= 2;
            temp_tokens = realloc(temp_tokens, capacity * sizeof(char *));
            if (temp_tokens == NULL) {
                perror("realloc");
                free(str_copy);
                return -1;
            }
        }
        
        temp_tokens[token_count] = strdup(token);
        if (temp_tokens[token_count] == NULL) {
            perror("strdup");
            // Clean up allocated memory
            for (int i = 0; i < token_count; i++) {
                free(temp_tokens[i]);
            }
            free(temp_tokens);
            free(str_copy);
            return -1;
        }
        
        token_count++;
        token = strtok(NULL, &delimiter);
    }
    
    free(str_copy);
    *tokens = temp_tokens;
    *count = token_count;
    
    return 0;
}

/**
 * @brief Free token array allocated by split_string
 * 
 * @param tokens Token array to free
 * @param count Number of tokens
 */
void free_tokens(char **tokens, int count) {
    if (tokens == NULL) {
        return;
    }
    
    for (int i = 0; i < count; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

/**
 * @brief Print error message with errno information
 * 
 * @param message Error message
 */
void print_error(const char *message) {
    if (message != NULL) {
        fprintf(stderr, "Error: %s", message);
        if (errno != 0) {
            fprintf(stderr, " (%s)", strerror(errno));
        }
        fprintf(stderr, "\n");
    }
}

/**
 * @brief Print debug message (if debug mode is enabled)
 * 
 * @param format Printf-style format string
 * @param ... Arguments for format string
 */
void debug_print(const char *format, ...) {
    static int debug_enabled = 0;
    
    // Check if debug is enabled via environment variable
    if (!debug_enabled) {
        debug_enabled = (getenv("PROCESS_INSPECTOR_DEBUG") != NULL);
    }
    
    if (debug_enabled) {
        va_list args;
        va_start(args, format);
        fprintf(stderr, "[DEBUG] ");
        vfprintf(stderr, format, args);
        va_end(args);
    }
}

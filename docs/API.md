# API Documentation

## Overview

This document describes the Application Programming Interface (API) for the Process Inspector tool. The API is organized into four main modules, each providing specific functionality for process management.

## Module: Process Creation (`process_create.h`)

### Functions

#### `create_process()`
```c
pid_t create_process(const char *program, char *const args[], int argc);
```

Creates a new process using `fork()` and `execvp()`.

**Parameters:**
- `program`: Path to the program to execute
- `args`: Array of arguments (including program name)
- `argc`: Number of arguments

**Returns:**
- Process ID of the created process on success
- -1 on error

**Example:**
```c
char *args[] = {"/bin/ls", "-la", "/tmp", NULL};
pid_t pid = create_process("/bin/ls", args, 3);
```

#### `create_process_and_wait()`
```c
int create_process_and_wait(const char *program, char *const args[], int argc);
```

Creates a new process and waits for it to complete.

**Parameters:**
- `program`: Path to the program to execute
- `args`: Array of arguments
- `argc`: Number of arguments

**Returns:**
- Exit status of the child process on success
- -1 on error

#### `process_create_main()`
```c
int process_create_main(int argc, char *argv[]);
```

Main entry point for process creation command.

**Parameters:**
- `argc`: Number of arguments
- `argv`: Array of arguments

**Returns:**
- `EXIT_SUCCESS` on success
- `EXIT_FAILURE` on error

#### `parse_create_args()`
```c
int parse_create_args(int argc, char *argv[], char **program, char ***args);
```

Parses command line arguments for process creation.

**Parameters:**
- `argc`: Number of arguments
- `argv`: Array of arguments
- `program`: Output parameter for program path
- `args`: Output parameter for arguments array

**Returns:**
- Number of arguments parsed on success
- -1 on error

## Module: Process Information (`process_info.h`)

### Functions

#### `process_exists()`
```c
int process_exists(pid_t pid);
```

Checks if a process with the given PID exists.

**Parameters:**
- `pid`: Process ID to check

**Returns:**
- 1 if process exists
- 0 if process does not exist
- -1 on error

#### `read_process_status()`
```c
int read_process_status(pid_t pid);
```

Reads and displays basic process information from `/proc/<pid>/status`.

**Parameters:**
- `pid`: Process ID

**Returns:**
- 0 on success
- -1 on error

**Displays:**
- Process name, state, PID, PPID
- User and group IDs
- Memory usage information
- Thread count and context switches

#### `read_process_cmdline()`
```c
int read_process_cmdline(pid_t pid);
```

Reads and displays process command line from `/proc/<pid>/cmdline`.

**Parameters:**
- `pid`: Process ID

**Returns:**
- 0 on success
- -1 on error

#### `read_process_memory()`
```c
int read_process_memory(pid_t pid);
```

Reads and displays process memory information from `/proc/<pid>/statm`.

**Parameters:**
- `pid`: Process ID

**Returns:**
- 0 on success
- -1 on error

**Displays:**
- Total virtual memory
- Resident memory
- Shared memory
- Text, library, data, and dirty pages

#### `read_process_scheduling()`
```c
int read_process_scheduling(pid_t pid);
```

Reads and displays process scheduling information from `/proc/<pid>/sched`.

**Parameters:**
- `pid`: Process ID

**Returns:**
- 0 on success
- -1 on error

**Displays:**
- Execution start time
- Virtual runtime
- Priority and scheduling policy

#### `display_process_info()`
```c
int display_process_info(pid_t pid);
```

Displays comprehensive process information by calling all information reading functions.

**Parameters:**
- `pid`: Process ID

**Returns:**
- 0 on success
- -1 on error

#### `process_info_main()`
```c
int process_info_main(pid_t pid);
```

Main entry point for process info command.

**Parameters:**
- `pid`: Process ID to inspect

**Returns:**
- `EXIT_SUCCESS` on success
- `EXIT_FAILURE` on error

## Module: Process Editing (`process_edit.h`)

### Types

#### `param_type_t`
```c
typedef enum {
    PARAM_UNKNOWN = 0,
    PARAM_PRIORITY,
    PARAM_SIGNAL,
    PARAM_AFFINITY,
    PARAM_LIMITS
} param_type_t;
```

Enumeration of supported parameter types for process editing.

### Functions

#### `set_process_priority()`
```c
int set_process_priority(pid_t pid, int nice_value);
```

Sets the process priority (nice value).

**Parameters:**
- `pid`: Process ID
- `nice_value`: Nice value (-20 to 19)

**Returns:**
- 0 on success
- -1 on error

**Note:** May require root privileges for other users' processes.

#### `get_process_priority()`
```c
int get_process_priority(pid_t pid);
```

Gets the current process priority (nice value).

**Parameters:**
- `pid`: Process ID

**Returns:**
- Nice value on success (-20 to 19)
- -1 on error

#### `send_process_signal()`
```c
int send_process_signal(pid_t pid, int signal_num);
```

Sends a signal to the specified process.

**Parameters:**
- `pid`: Process ID
- `signal_num`: Signal number to send

**Returns:**
- 0 on success
- -1 on error

**Note:** Requires permission to signal the target process.

#### `set_process_affinity()`
```c
int set_process_affinity(pid_t pid, unsigned long cpu_mask);
```

Sets the process CPU affinity.

**Parameters:**
- `pid`: Process ID
- `cpu_mask`: CPU mask for affinity

**Returns:**
- 0 on success
- -1 on error

**Note:** Currently a placeholder implementation.

#### `get_process_limits()`
```c
int get_process_limits(pid_t pid);
```

Gets process resource limits.

**Parameters:**
- `pid`: Process ID

**Returns:**
- 0 on success
- -1 on error

**Displays:**
- CPU time limit
- File size limit
- Data segment limit
- Stack size limit
- Core file size limit
- Open files limit

#### `set_process_limits()`
```c
int set_process_limits(pid_t pid, int resource, rlim_t soft_limit, rlim_t hard_limit);
```

Sets process resource limits.

**Parameters:**
- `pid`: Process ID
- `resource`: Resource type (RLIMIT_*)
- `soft_limit`: Soft limit value
- `hard_limit`: Hard limit value

**Returns:**
- 0 on success
- -1 on error

**Note:** May require root privileges.

#### `parse_parameter()`
```c
param_type_t parse_parameter(const char *param_name);
```

Parses parameter name and returns corresponding parameter type.

**Parameters:**
- `param_name`: Parameter name string

**Returns:**
- Parameter type enum
- `PARAM_UNKNOWN` if invalid

**Supported Parameters:**
- "priority" or "nice" → `PARAM_PRIORITY`
- "signal" → `PARAM_SIGNAL`
- "affinity" → `PARAM_AFFINITY`
- "limits" → `PARAM_LIMITS`

#### `edit_process_parameter()`
```c
int edit_process_parameter(pid_t pid, param_type_t param, const char *value);
```

Edits a process parameter based on type and value.

**Parameters:**
- `pid`: Process ID
- `param`: Parameter type
- `value`: Parameter value (as string)

**Returns:**
- 0 on success
- -1 on error

#### `process_edit_main()`
```c
int process_edit_main(int argc, char *argv[]);
```

Main entry point for process edit command.

**Parameters:**
- `argc`: Number of arguments
- `argv`: Array of arguments

**Returns:**
- `EXIT_SUCCESS` on success
- `EXIT_FAILURE` on error

## Module: Utilities (`utils.h`)

### Functions

#### `read_file()`
```c
int read_file(const char *filepath, char **buffer, size_t *size);
```

Reads entire file into a buffer.

**Parameters:**
- `filepath`: Path to the file
- `buffer`: Output buffer (will be allocated)
- `size`: Output parameter for buffer size

**Returns:**
- 0 on success
- -1 on error

**Note:** Caller must free the buffer.

#### `write_file()`
```c
int write_file(const char *filepath, const char *buffer, size_t size);
```

Writes buffer to file.

**Parameters:**
- `filepath`: Path to the file
- `buffer`: Data to write
- `size`: Size of data

**Returns:**
- 0 on success
- -1 on error

#### `file_exists()`
```c
int file_exists(const char *filepath);
```

Checks if file exists and is readable.

**Parameters:**
- `filepath`: Path to the file

**Returns:**
- 1 if file exists and is readable
- 0 otherwise

#### `parse_int()`
```c
int parse_int(const char *str, int *value);
```

Parses integer from string with error checking.

**Parameters:**
- `str`: String to parse
- `value`: Output parameter for parsed value

**Returns:**
- 0 on success
- -1 on error

#### `parse_uint()`
```c
int parse_uint(const char *str, unsigned int *value);
```

Parses unsigned integer from string with error checking.

**Parameters:**
- `str`: String to parse
- `value`: Output parameter for parsed value

**Returns:**
- 0 on success
- -1 on error

#### `parse_pid()`
```c
int parse_pid(const char *str, pid_t *pid);
```

Parses PID from string with validation.

**Parameters:**
- `str`: String to parse
- `pid`: Output parameter for parsed PID

**Returns:**
- 0 on success
- -1 on error

**Note:** Validates that PID is positive.

#### `trim_string()`
```c
char *trim_string(char *str);
```

Trims whitespace from string.

**Parameters:**
- `str`: String to trim (modified in place)

**Returns:**
- Pointer to trimmed string

#### `split_string()`
```c
int split_string(const char *str, char delimiter, char ***tokens, int *count);
```

Splits string by delimiter.

**Parameters:**
- `str`: String to split
- `delimiter`: Delimiter character
- `tokens`: Output array of tokens (will be allocated)
- `count`: Output parameter for number of tokens

**Returns:**
- 0 on success
- -1 on error

**Note:** Caller must free tokens using `free_tokens()`.

#### `free_tokens()`
```c
void free_tokens(char **tokens, int count);
```

Frees token array allocated by `split_string()`.

**Parameters:**
- `tokens`: Token array to free
- `count`: Number of tokens

#### `print_error()`
```c
void print_error(const char *message);
```

Prints error message with errno information.

**Parameters:**
- `message`: Error message

#### `debug_print()`
```c
void debug_print(const char *format, ...);
```

Prints debug message if debug mode is enabled.

**Parameters:**
- `format`: Printf-style format string
- `...`: Arguments for format string

**Note:** Debug mode is enabled by setting `PROCESS_INSPECTOR_DEBUG` environment variable.

## Error Handling

All functions follow consistent error handling patterns:

- **Return Values**: Functions return 0 on success, -1 on error, or specific error codes
- **Error Messages**: Error messages are printed to stderr with descriptive text
- **Errno Integration**: System errors include errno information when available
- **Resource Cleanup**: Allocated resources are properly cleaned up on error

## Thread Safety

The current implementation is not thread-safe. If thread safety is required:

- Use mutexes to protect shared data structures
- Avoid global variables
- Use thread-local storage where appropriate
- Implement proper synchronization for file I/O operations

## Memory Management

- **Allocation**: Functions that allocate memory document the responsibility for freeing
- **Cleanup**: All allocated resources should be freed by the caller
- **Buffer Management**: Fixed-size buffers are used where possible to prevent overflows
- **Error Handling**: Memory allocation failures are handled gracefully

# Design Overview

## Architecture

The Process Inspector tool is designed with a modular architecture that separates concerns into distinct components:

### Core Components

1. **Main Module** (`main.c`): Command-line interface and argument parsing
2. **Process Creation** (`process_create.c`): Fork/exec functionality
3. **Process Information** (`process_info.c`): `/proc` filesystem reading
4. **Process Editing** (`process_edit.c`): Safe parameter modification
5. **Utilities** (`utils.c`): Common helper functions

### Design Principles

- **Separation of Concerns**: Each module handles a specific aspect of process management
- **Error Handling**: Comprehensive error checking and reporting
- **Safety**: Input validation and privilege checking
- **Extensibility**: Easy to add new process parameters and operations

## Process Control Block (PCB) Information

The tool reads PCB information from the Linux `/proc` filesystem, which provides a virtual filesystem interface to kernel data structures.

### Key PCB Fields Read

#### From `/proc/<pid>/status`
- **Name**: Process name
- **State**: Process state (R, S, D, Z, T, W)
- **Tgid**: Thread group ID
- **Pid**: Process ID
- **PPid**: Parent process ID
- **Uid/Gid**: User and group IDs
- **VmSize**: Virtual memory size
- **VmRSS**: Resident set size
- **Threads**: Number of threads
- **Context Switches**: Voluntary and non-voluntary

#### From `/proc/<pid>/cmdline`
- **Command Line**: Full command line arguments (null-separated)

#### From `/proc/<pid>/statm`
- **Memory Pages**: Total, resident, shared, text, library, data, dirty pages

#### From `/proc/<pid>/sched`
- **Scheduling Info**: Execution start, virtual runtime, priority, policy

### Memory Layout Information

The tool displays memory usage in pages (typically 4KB on x86_64):
- **Virtual Memory**: Total address space used
- **Resident Memory**: Physical memory currently in use
- **Shared Memory**: Memory shared with other processes
- **Text Segment**: Executable code
- **Data/Stack**: Program data and stack space

## Process Creation Design

### Fork/Exec Pattern

The process creation follows the standard Unix fork/exec pattern:

1. **Fork**: Create a new process by duplicating the current process
2. **Exec**: Replace the child process image with the target program
3. **Wait**: Optionally wait for child completion

### Error Handling

- Fork failures are handled gracefully
- Exec failures are reported with appropriate error messages
- Invalid program paths are detected and reported
- Argument validation prevents buffer overflows

## Process Editing Design

### Parameter Types

The editing system supports different parameter types:

```c
typedef enum {
    PARAM_UNKNOWN = 0,
    PARAM_PRIORITY,    // Nice value (-20 to 19)
    PARAM_SIGNAL,      // Signal number
    PARAM_AFFINITY,    // CPU affinity mask
    PARAM_LIMITS       // Resource limits
} param_type_t;
```

### Safety Measures

- **Input Validation**: All parameters are validated before use
- **Range Checking**: Nice values are constrained to valid ranges
- **Privilege Checking**: Operations that require privileges are identified
- **Error Reporting**: Clear error messages for failed operations

### Privilege Requirements

Different operations have different privilege requirements:

- **Own Process**: Most operations work on the current process
- **Other User Processes**: May require root privileges
- **System Processes**: Often require root privileges
- **Signal Sending**: Requires permission to signal the target

## File I/O Design

### `/proc` Filesystem Access

The tool reads from various `/proc` files:

- **Sequential Reading**: Files are read sequentially for efficiency
- **Buffer Management**: Fixed-size buffers prevent memory issues
- **Error Handling**: File access errors are handled gracefully
- **Parsing**: Simple parsing for structured data

### Utility Functions

Common file operations are centralized in `utils.c`:

- **File Reading**: Complete file reading with error handling
- **String Parsing**: Safe integer parsing with validation
- **Memory Management**: Proper allocation and deallocation

## Error Handling Strategy

### Error Categories

1. **System Errors**: File access, process operations
2. **Validation Errors**: Invalid input parameters
3. **Privilege Errors**: Insufficient permissions
4. **Resource Errors**: Memory allocation failures

### Error Reporting

- **Consistent Format**: All errors follow the same reporting format
- **Error Codes**: Standard Unix error codes are used
- **User-Friendly Messages**: Clear descriptions for common errors
- **Debug Information**: Additional details available in debug mode

## Security Considerations

### Input Validation

- **Buffer Bounds**: All string operations respect buffer boundaries
- **Parameter Ranges**: Input parameters are validated against valid ranges
- **Path Traversal**: File paths are validated to prevent directory traversal
- **Injection Prevention**: Command arguments are properly escaped

### Privilege Management

- **Least Privilege**: Operations use minimal required privileges
- **Permission Checking**: Target process permissions are verified
- **Safe Defaults**: Conservative defaults for security-sensitive operations

## Performance Considerations

### Memory Usage

- **Fixed Buffers**: Use of fixed-size buffers prevents memory fragmentation
- **Efficient Parsing**: Simple parsing algorithms for `/proc` files
- **Resource Cleanup**: Proper cleanup of allocated resources

### I/O Efficiency

- **Sequential Reading**: `/proc` files are read sequentially
- **Minimal Parsing**: Only necessary fields are parsed
- **Caching**: Process existence is checked before expensive operations

## Extensibility Design

### Adding New Parameters

To add a new process parameter:

1. Add parameter type to `param_type_t` enum
2. Implement parsing in `parse_parameter()`
3. Add editing logic in `edit_process_parameter()`
4. Update help text and documentation

### Adding New Information Sources

To read additional PCB information:

1. Create new reading function in `process_info.c`
2. Add function prototype to `process_info.h`
3. Call from `display_process_info()`
4. Add corresponding test cases

## Testing Strategy

### Unit Testing

Each module has corresponding unit tests:

- **Isolation**: Tests run in isolation to prevent interference
- **Coverage**: Tests cover normal cases, edge cases, and error conditions
- **Assertions**: Clear assertions for expected behavior
- **Mocking**: System calls are tested with real processes when possible

### Integration Testing

- **End-to-End**: Full command-line interface testing
- **Error Paths**: Testing of error conditions and recovery
- **Privilege Testing**: Testing with different privilege levels

## Future Design Considerations

### Planned Enhancements

1. **Configuration Files**: Support for configuration files
2. **Process Monitoring**: Real-time process monitoring
3. **Batch Operations**: Support for multiple process operations
4. **Plugin System**: Extensible plugin architecture
5. **Remote Operations**: Network-based process management

### Scalability

- **Large Process Lists**: Efficient handling of many processes
- **High-Frequency Updates**: Real-time monitoring capabilities
- **Resource Efficiency**: Minimal resource usage for monitoring

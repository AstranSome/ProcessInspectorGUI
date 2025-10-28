# Process Inspector

A Linux GUI application for process inspection and management that can create new processes using fork/exec, read and display Process Control Block (PCB) information from `/proc/<pid>`, and safely edit process parameters. Features a user-friendly graphical interface with tabbed navigation.

## Features

- **Graphical User Interface**: User-friendly GTK3-based GUI with tabbed interface
- **Process Creation**: Create new processes using `fork()` and `execvp()`
- **Process Information**: Read and display comprehensive PCB information from `/proc/<pid>`
- **Process Editing**: Safely modify process parameters like priority, nice value, and signals
- **Process List**: View running processes with CPU/memory usage
- **Comprehensive Testing**: Unit tests for all major functionality
- **Clean Architecture**: Modular design with separate components for different operations

## Project Structure

```
process_inspector/
│
├── src/                    # Source code
│   ├── main.c             # CLI parsing and main entry point
│   ├── process_create.c   # Process creation functionality
│   ├── process_info.c     # Process information reading
│   ├── process_edit.c     # Process parameter editing
│   └── utils.c            # Utility functions
│
├── include/               # Header files
│   ├── process_create.h
│   ├── process_info.h
│   ├── process_edit.h
│   └── utils.h
│
├── tests/                 # Unit tests
│   ├── test_create.c
│   ├── test_info.c
│   └── test_edit.c
│
├── build/                 # Compiled outputs
├── docs/                  # Documentation
├── Makefile              # Build system
└── README.md             # This file
```

## Building

### Prerequisites

- GCC compiler
- Make build system
- GTK3 development libraries (`libgtk-3-dev` on Ubuntu/Debian)
- Linux system with `/proc` filesystem

### Build Commands

```bash
# Build the GUI application (default)
make

# Build the CLI version (if needed)
make cli

# Build and run all tests
make test

# Build with debug information
make debug

# Build optimized release version
make release

# Clean build artifacts
make clean

# Install system-wide (requires sudo)
make install

# Uninstall
make uninstall
```

## Usage

### Graphical User Interface

Simply run the application:

```bash
./build/process_inspector_gui
```

The GUI provides four tabs:

1. **Process Info**: Enter a PID to view detailed process information
2. **Create Process**: Specify a program path and arguments to create a new process
3. **Edit Process**: Modify process parameters like priority, nice value, or send signals
4. **Process List**: View running processes with CPU/memory usage (click Refresh to update)

### Command Line Interface (CLI)

If you need the command-line version:

```bash
# Build CLI version
make cli

# Show help
./build/process_inspector --help

# Show version
./build/process_inspector --version

# Create a new process
./build/process_inspector --create /bin/ls -la /tmp

# Display process information
./build/process_inspector --info <pid>

# Edit process parameters
./build/process_inspector --edit <pid> priority 10
./build/process_inspector --edit <pid> signal 15
```

### Examples

```bash
# Create a process running 'ps aux'
./build/process_inspector --create /bin/ps aux

# Get information about process 1234
./build/process_inspector --info 1234

# Set priority of process 1234 to nice value 5
./build/process_inspector --edit 1234 priority 5

# Send SIGTERM to process 1234
./build/process_inspector --edit 1234 signal 15
```

## Process Information Display

The tool displays comprehensive information from the Linux `/proc` filesystem:

- **Process Status**: Name, state, PID, PPID, UID, GID, memory usage
- **Command Line**: Full command line arguments
- **Memory Information**: Virtual memory, resident memory, shared memory
- **Scheduling Information**: Priority, policy, execution times
- **Resource Limits**: CPU time, file size, memory limits

## Process Editing Capabilities

### Supported Parameters

- **priority/nice**: Set process priority (-20 to 19)
- **signal**: Send signals to processes
- **affinity**: Set CPU affinity (placeholder)
- **limits**: Modify resource limits (placeholder)

### Privilege Requirements

Most process editing operations require appropriate privileges:
- Setting priority may require root privileges for other users' processes
- Sending signals requires permission to signal the target process
- Resource limit modifications may require root privileges

## Testing

The project includes comprehensive unit tests:

```bash
# Run all tests
make test

# Run individual test suites
./build/test_create
./build/test_info
./build/test_edit
```

### Test Coverage

- Process creation with various arguments
- Process information reading from `/proc`
- Process parameter editing and validation
- Error handling and edge cases
- Invalid input handling

## Development

### Code Style

The project follows C99 standard with:
- Consistent indentation (4 spaces)
- Comprehensive comments and documentation
- Error handling for all system calls
- Modular design with clear interfaces

### Debugging

Enable debug output:
```bash
export PROCESS_INSPECTOR_DEBUG=1
./build/process_inspector --info <pid>
```

### Static Analysis

```bash
# Run static analysis (requires cppcheck)
make analyze

# Memory checking (requires valgrind)
make memcheck
```

## Security Considerations

- Process editing operations are limited to safe parameters
- Input validation prevents buffer overflows
- Privilege escalation is not supported
- Signal handling is restricted to standard signals

## Limitations

- Linux-specific (uses `/proc` filesystem)
- Some operations require root privileges
- CPU affinity setting is not fully implemented
- Resource limit editing is not fully implemented

## Future Enhancements

See `docs/ROADMAP.md` for planned improvements including:
- Enhanced CPU affinity support
- Resource limit modification
- Process monitoring capabilities
- Configuration file support
- Additional process parameters

## License

This project is provided as educational material for learning Linux system programming concepts.

## Contributing

This is an educational project. Contributions should focus on:
- Code clarity and documentation
- Additional test cases
- Performance improvements
- Security enhancements

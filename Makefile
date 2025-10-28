# Makefile for process_inspector project
# Build rules for the Linux process inspection tool

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -g -O2
LDFLAGS = 

# GTK3 flags (for GUI)
GTK_CFLAGS = $(shell pkg-config --cflags gtk+-3.0)
GTK_LDFLAGS = $(shell pkg-config --libs gtk+-3.0)

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
TESTS_DIR = tests

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/process_create.c \
          $(SRC_DIR)/process_info.c \
          $(SRC_DIR)/process_edit.c \
          $(SRC_DIR)/utils.c

# Object files
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Test source files
TEST_SOURCES = $(TESTS_DIR)/test_create.c \
               $(TESTS_DIR)/test_info.c \
               $(TESTS_DIR)/test_edit.c

# Test object files
TEST_OBJECTS = $(TEST_SOURCES:$(TESTS_DIR)/%.c=$(BUILD_DIR)/test_%.o)

# Executable names
MAIN_TARGET = $(BUILD_DIR)/process_inspector
GUI_TARGET = $(BUILD_DIR)/process_inspector_gui
TEST_TARGETS = $(BUILD_DIR)/test_create \
               $(BUILD_DIR)/test_info \
               $(BUILD_DIR)/test_edit

# Default target (GUI)
all: $(GUI_TARGET)

# CLI target (if needed)
cli: $(MAIN_TARGET)

# GUI executable (now main)
$(GUI_TARGET): $(BUILD_DIR)/main.o $(BUILD_DIR)/process_create.o $(BUILD_DIR)/process_info.o $(BUILD_DIR)/process_edit.o $(BUILD_DIR)/utils.o
	@echo "Linking GUI executable..."
	$(CC) $^ -o $@ $(LDFLAGS) $(GTK_LDFLAGS)
	@echo "Build complete: $@"

# CLI executable
$(MAIN_TARGET): $(BUILD_DIR)/cli_main.o $(BUILD_DIR)/process_create.o $(BUILD_DIR)/process_info.o $(BUILD_DIR)/process_edit.o $(BUILD_DIR)/utils.o
	@echo "Linking CLI executable..."
	$(CC) $^ -o $@ $(LDFLAGS)
	@echo "Build complete: $@"

# GUI object file (with GTK flags)
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c
	@echo "Compiling GUI main..."
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(GTK_CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# CLI object file (without GTK flags)
$(BUILD_DIR)/cli_main.o: $(SRC_DIR)/cli_main.c
	@echo "Compiling CLI main..."
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<..."
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Test executables
test: $(TEST_TARGETS)
	@echo "Running tests..."
	@for test in $(TEST_TARGETS); do \
		echo "Running $$test..."; \
		$$test; \
		echo ""; \
	done

# Individual test targets
$(BUILD_DIR)/test_create: $(BUILD_DIR)/test_create.o $(BUILD_DIR)/process_create.o $(BUILD_DIR)/utils.o
	@echo "Linking $@..."
	$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/test_info: $(BUILD_DIR)/test_info.o $(BUILD_DIR)/process_info.o $(BUILD_DIR)/utils.o
	@echo "Linking $@..."
	$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/test_edit: $(BUILD_DIR)/test_edit.o $(BUILD_DIR)/process_edit.o $(BUILD_DIR)/utils.o
	@echo "Linking $@..."
	$(CC) $^ -o $@ $(LDFLAGS)

# Test object files
$(BUILD_DIR)/test_%.o: $(TESTS_DIR)/%.c
	@echo "Compiling test $<..."
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR)
	@echo "Clean complete"

# Install the executable (requires sudo for system-wide install)
install: $(MAIN_TARGET)
	@echo "Installing process_inspector..."
	sudo cp $(MAIN_TARGET) /usr/local/bin/
	@echo "Installation complete"

# Uninstall the executable
uninstall:
	@echo "Uninstalling process_inspector..."
	sudo rm -f /usr/local/bin/process_inspector
	@echo "Uninstallation complete"

# Debug build with additional flags
debug: CFLAGS += -DDEBUG -g3 -O0
debug: $(MAIN_TARGET)

# Release build with optimization
release: CFLAGS += -DNDEBUG -O3 -flto
release: $(MAIN_TARGET)

# Static analysis with cppcheck
analyze:
	@echo "Running static analysis..."
	cppcheck --enable=all --std=c99 --suppress=missingIncludeSystem \
		-I$(INCLUDE_DIR) $(SRC_DIR)/*.c
	@echo "Static analysis complete"

# Memory check with valgrind (if available)
memcheck: $(MAIN_TARGET)
	@echo "Running memory check..."
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes $(MAIN_TARGET) --help; \
	else \
		echo "Valgrind not available, skipping memory check"; \
	fi

# Format code with clang-format (if available)
format:
	@echo "Formatting code..."
	@if command -v clang-format >/dev/null 2>&1; then \
		find $(SRC_DIR) $(INCLUDE_DIR) $(TESTS_DIR) -name "*.c" -o -name "*.h" | \
		xargs clang-format -i -style="{BasedOnStyle: Google, IndentWidth: 4}"; \
		echo "Code formatting complete"; \
	else \
		echo "clang-format not available, skipping formatting"; \
	fi

# Show help
help:
	@echo "Available targets:"
	@echo "  all        - Build the GUI application (default)"
	@echo "  cli        - Build the CLI executable"
	@echo "  test       - Build and run all tests"
	@echo "  clean      - Remove all build artifacts"
	@echo "  install    - Install executable to /usr/local/bin (requires sudo)"
	@echo "  uninstall  - Remove executable from /usr/local/bin (requires sudo)"
	@echo "  debug      - Build with debug flags"
	@echo "  release    - Build with release optimization"
	@echo "  analyze    - Run static analysis with cppcheck"
	@echo "  memcheck   - Run memory check with valgrind"
	@echo "  format     - Format code with clang-format"
	@echo "  help       - Show this help message"

# Phony targets
.PHONY: all cli test clean install uninstall debug release analyze memcheck format help

# Dependencies
$(BUILD_DIR)/main.o: $(INCLUDE_DIR)/process_create.h $(INCLUDE_DIR)/process_info.h $(INCLUDE_DIR)/process_edit.h $(INCLUDE_DIR)/utils.h
$(BUILD_DIR)/process_create.o: $(INCLUDE_DIR)/process_create.h $(INCLUDE_DIR)/utils.h
$(BUILD_DIR)/process_info.o: $(INCLUDE_DIR)/process_info.h $(INCLUDE_DIR)/utils.h
$(BUILD_DIR)/process_edit.o: $(INCLUDE_DIR)/process_edit.h $(INCLUDE_DIR)/utils.h
$(BUILD_DIR)/utils.o: $(INCLUDE_DIR)/utils.h

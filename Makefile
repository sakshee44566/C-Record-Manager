CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = record_manager
SOURCES = main.c record_manager.c
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.c record_manager.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET) records.dat

# Run the program
run: $(TARGET)
	./$(TARGET)

# Install (copy to /usr/local/bin if on Linux)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	rm -f /usr/local/bin/$(TARGET)

.PHONY: all clean run install uninstall


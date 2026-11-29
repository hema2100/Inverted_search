# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -std=c11

# Source files
SRC = main.c cla_valid.c create.c insert_at_first.c display.c search.c save.c update.c memory_cleanup.c

# Output executable
TARGET = inverted_search


# Default target
all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Run the project
run: all
	./$(TARGET) file1.txt file2.txt file3.txt

# Clean generated files
clean:
	rm -f $(TARGET) *.o backup.txt

.PHONY: all run clean

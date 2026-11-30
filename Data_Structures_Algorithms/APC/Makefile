# Compiler used to build the APC program.
CC = gcc
# Enable common warnings and debugging information.
CFLAGS = -Wall -Wextra -g

# Name of the final executable.
TARGET = apc

SRCS = main.c apc.c add.c sub.c mul.c div.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

# Link all object files into the APC executable.
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile each source file into an object file.
%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

# Remove generated object files and the executable.
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
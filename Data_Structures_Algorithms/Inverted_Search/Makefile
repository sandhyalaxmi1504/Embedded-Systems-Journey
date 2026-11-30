CC = gcc
CFLAGS = -Wall -Wextra
TARGET = inverted_search

SOURCES = main.c \
          cla_validation.c \
		  insert_at_last.c \
		  print_list.c \
		  create_database.c \
		  display_database.c \
		  search_database.c \
		  save_database.c \
		  update_database.c \

OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
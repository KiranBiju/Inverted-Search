CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -g

TARGET = inverted_search

SRC = main.c \
      create_database.c \
      display_database.c \
      search_database.c \
      save_database.c \
      update_database.c

OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

%.o: %.c inverted_search.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

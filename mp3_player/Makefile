CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lm
TARGET = mp3_app
SRCS = src/main.c src/library.c src/queue.c src/storage.c src/mp3_info.c src/player.c

all: $(TARGET)

$(TARGET): $(SRCS) include/music.h include/mp3_info.h include/player.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
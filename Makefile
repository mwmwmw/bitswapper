CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = bitswapper
SOURCES = main.c wav.c bitflip.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

install: $(TARGET)
	@echo "Build complete! Run './$(TARGET) input.wav output.wav' to use"


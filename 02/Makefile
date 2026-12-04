CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = day02

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET) input.txt

clean:
	rm -f $(TARGET)

.PHONY: all run clean

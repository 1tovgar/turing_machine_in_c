CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g
OBJS = main.o turing.o
TARGET = tm_emulator

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) $(TARGET)
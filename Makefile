CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -Iinclude
TARGET  := tracker
SRCS    := src/main.c src/security.c src/expenses.c src/analytics.c

all: $(TARGET)

$(TARGET): $(SRCS) include/tracker.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o

.PHONY: all clean

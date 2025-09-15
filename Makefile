CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=gnu99 -O2
LDFLAGS = -lgmp

TARGET = partition_function
SRC = partition_function.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)

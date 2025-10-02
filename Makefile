CC = gcc
CFLAGS = -Wall -Wextra -g -pthread
SRC = src/main.c src/file_analyzer.c src/thread_pool.c
TARGET = analyzer

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

test: $(TARGET)
	$(CC) $(CFLAGS) -o tests/test_analyzer tests/test_analyzer.c src/file_analyzer.c src/thread_pool.c
	./tests/test_analyzer

clean:
	rm -f $(TARGET) tests/test_analyzer test1.txt

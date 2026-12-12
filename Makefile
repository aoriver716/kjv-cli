CC = gcc
CFLAGS = -std=c11 -g
TARGET = kjv.exe
SOURCES = parse.c text.c
HEADERS = parse.h text.h
TEST_TARGET = tests.exe
TEST_SOURCES = tests.c
TEST_HEADERS = tests.h
APP_MAIN = kjv.c

.PHONY: all clean

all: $(TARGET) $(TEST_TARGET)

$(TARGET): $(APP_MAIN) $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) $(APP_MAIN) -o $@

$(TEST_TARGET): $(TEST_SOURCES) $(SOURCES) $(HEADERS) $(TEST_HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) $(TEST_SOURCES) $(TEST_HEADERS) -o $@

clean:
	rm -f $(TARGET)

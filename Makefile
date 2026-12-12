CC = gcc
BASE_CFLAGS = -std=c11
DEBUG_CFLAGS = -g3 -O0
RELEASE_CFLAGS = -O2 -DNDEBUG
CFLAGS = $(BASE_CFLAGS) $(DEBUG_CFLAGS)
TARGET = kjv.exe
SOURCES = parse.c text.c
HEADERS = parse.h text.h
TEST_TARGET = tests.exe
TEST_SOURCES = tests.c
TEST_HEADERS = tests.h
APP_MAIN = kjv.c

.PHONY: all debug release clean

all: $(TARGET) $(TEST_TARGET)

debug:
	$(MAKE) CFLAGS="$(BASE_CFLAGS) $(DEBUG_CFLAGS)" TARGET=kjv-debug.exe TEST_TARGET=tests-debug.exe all

release:
	$(MAKE) CFLAGS="$(BASE_CFLAGS) $(RELEASE_CFLAGS)" TARGET=kjv-release.exe TEST_TARGET=tests-release.exe all

$(TARGET): $(APP_MAIN) $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) $(APP_MAIN) -o $@

$(TEST_TARGET): $(TEST_SOURCES) $(SOURCES) $(HEADERS) $(TEST_HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) $(TEST_SOURCES) $(TEST_HEADERS) -o $@

clean:
	rm -f kjv.exe kjv-debug.exe kjv-release.exe tests.exe tests-debug.exe tests-release.exe

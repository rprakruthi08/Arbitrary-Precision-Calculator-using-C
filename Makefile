CC      := gcc
CFLAGS  := -Wall -O2
SRCS    := main.c add.c sub.c mul.c div.c compare.c get_len.c insert_at_first.c insert_at_last.c print_list.c free.c
HEADERS := APC.h

ifeq ($(OS),Windows_NT)
	TARGET := apc.exe
	RM     := del /Q /F
else
	TARGET := apc
	RM     := rm -f
endif

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
ifeq ($(OS),Windows_NT)
	@if exist $(TARGET) $(RM) $(TARGET)
else
	$(RM) $(TARGET)
endif

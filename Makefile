CC = gcc
CFLAGS = -Wall -std=c99

TARGET = dragonshell

SRCS = dragonshell.c process.c builtincommands.c externalcommands.c
OBJS = dragonshell.o process.o builtincommands.o externalcommands.o
HEADERS = process.h builtincommands.h externalcommands.h

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) -c $(CFLAGS) $< -o $@

compile: $(OBJS)

clean:
	rm -f $(OBJS) $(TARGET)
	@echo Cleaned

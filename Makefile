CC = gcc
CFLAGS = -Wall -Wextra -std=c11
OBJS = main.o task.o file.o analysis.o
TARGET = DeadlineX.exe

all: $(TARGET)

# Linking object files menjadi executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile tiap file source menjadi object file
main.o: main.c task.h file.h analysis.h
	$(CC) $(CFLAGS) -c main.c

task.o: task.c task.h
	$(CC) $(CFLAGS) -c task.c

file.o: file.c file.h task.h
	$(CC) $(CFLAGS) -c file.c

analysis.o: analysis.c analysis.h task.h
	$(CC) $(CFLAGS) -c analysis.c

# Hapus file hasil kompilasi 
clean:
	del /Q $(TARGET) *.o tasks.txt 2>nul

.PHONY: all clean
CC = gcc
CFLAGS = -Wall -g

# The final executable name
TARGET = memory_sim

# Object files
OBJS = main.o memory_manager.o compression.o

# Rule to link everything
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Rules to compile individual files
main.o: main.c memory_system.h
	$(CC) $(CFLAGS) -c main.c

memory_manager.o: memory_manager.c memory_system.h
	$(CC) $(CFLAGS) -c memory_manager.c

compression.o: compression.c memory_system.h
	$(CC) $(CFLAGS) -c compression.c

# Clean up files
clean:
	rm -f *.o $(TARGET) sim_data.csv
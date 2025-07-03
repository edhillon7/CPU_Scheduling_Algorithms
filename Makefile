CC = g++
CFLAGS = -Iinclude
SRC = src/main.cpp src/FCFS.cpp src/SJF.cpp src/Priority.cpp src/RoundRobin.cpp
OBJ = $(SRC:.cpp=.o)
EXEC = cpu_scheduler

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)
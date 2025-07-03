This project implements CPU scheduling algorithms in C++:
 - **FCFS**: First-Come, First-Served
 - **SJF**: Shortest Job First (non-preemptive)
 - **Priority**: Priority-based scheduling (non-preemptive)
 - **Round Robin**: Time-sliced preemptive scheduling

 ## Setup
 - Requires `g++` and `make`.
 - Build: `make`
 - Run: `./cpu_scheduler`
 - Input: Number of processes, arrival time, burst time, priority, and algorithm choice.

 ## Directory Structure
 - `include/Process.h`: Process struct definition
 - `src/`: Source files (`main.cpp`, `FCFS.cpp`, `SJF.cpp`, `Priority.cpp`, `RoundRobin.cpp`)
 - `Makefile`: Build configuration
 - `.vscode/`: VS Code run configurations
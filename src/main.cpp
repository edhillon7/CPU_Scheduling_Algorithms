#include <iostream>
     #include <vector>
     #include "Process.h"

     // Function declarations
     void FCFS(std::vector<Process>& processes);
     void SJF(std::vector<Process>& processes);
     void PriorityScheduling(std::vector<Process>& processes);
     void RoundRobin(std::vector<Process>& processes, int quantum);

     void inputProcesses(std::vector<Process>& processes) {
         int n;
         std::cout << "Enter number of processes: ";
         std::cin >> n;
         processes.resize(n);
         for (int i = 0; i < n; ++i) {
             processes[i].pid = i + 1;
             std::cout << "Enter Arrival Time for Process " << processes[i].pid << ": ";
             std::cin >> processes[i].arrivalTime;
             std::cout << "Enter Burst Time for Process " << processes[i].pid << ": ";
             std::cin >> processes[i].burstTime;
             std::cout << "Enter Priority for Process " << processes[i].pid << ": ";
             std::cin >> processes[i].priority;
             processes[i].remainingTime = processes[i].burstTime;
         }
     }

     void displayResults(const std::vector<Process>& processes) {
         float avgWaitingTime = 0, avgTurnaroundTime = 0;
         std::cout << "\nPID\tAT\tBT\tPriority\tCT\tTAT\tWT\n";
         for (const auto& p : processes) {
             std::cout << p.pid << "\t" << p.arrivalTime << "\t" << p.burstTime << "\t"
                       << p.priority << "\t\t" << p.completionTime << "\t"
                       << p.turnaroundTime << "\t" << p.waitingTime << "\n";
             avgWaitingTime += p.waitingTime;
             avgTurnaroundTime += p.turnaroundTime;
         }
         avgWaitingTime /= processes.size();
         avgTurnaroundTime /= processes.size();
         std::cout << "\nAverage Waiting Time: " << avgWaitingTime << "\n";
         std::cout << "Average Turnaround Time: " << avgTurnaroundTime << "\n";
     }

     int main() {
         std::vector<Process> processes;
         inputProcesses(processes);
         int choice;
         std::cout << "\nSelect Scheduling Algorithm:\n";
         std::cout << "1. FCFS\n2. SJF\n3. Priority\n4. Round Robin\n";
         std::cout << "Enter choice (1-4): ";
         std::cin >> choice;

         if (choice == 4) {
             int quantum;
             std::cout << "Enter time quantum: ";
             std::cin >> quantum;
             RoundRobin(processes, quantum);
         } else if (choice == 1) {
             FCFS(processes);
         } else if (choice == 2) {
             SJF(processes);
         } else if (choice == 3) {
             PriorityScheduling(processes);
         } else {
             std::cout << "Invalid choice!\n";
             return 1;
         }

         displayResults(processes);
         return 0;
     }
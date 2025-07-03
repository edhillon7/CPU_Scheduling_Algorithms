#include <vector>
     #include <queue>
     #include <algorithm>
     #include "Process.h"

     void RoundRobin(std::vector<Process>& processes, int quantum) {
         std::sort(processes.begin(), processes.end(),
                   [](const Process& a, const Process& b) {
                       return a.arrivalTime < b.arrivalTime;
                   });

         std::queue<Process*> readyQueue;
         int currentTime = processes[0].arrivalTime;
         std::vector<bool> completed(processes.size(), false);
         int completedCount = 0;

         for (int i = 0; i < processes.size() && processes[i].arrivalTime <= currentTime; ++i) {
             readyQueue.push(&processes[i]);
         }

         while (completedCount < processes.size()) {
             if (readyQueue.empty()) {
                 currentTime++;
                 for (int i = 0; i < processes.size(); ++i) {
                     if (!completed[i] && processes[i].arrivalTime <= currentTime) {
                         readyQueue.push(&processes[i]);
                     }
                 }
                 continue;
             }

             Process* current = readyQueue.front();
             readyQueue.pop();

             int timeSlice = std::min(quantum, current->remainingTime);
             current->remainingTime -= timeSlice;
             currentTime += timeSlice;

             for (int i = 0; i < processes.size(); ++i) {
                 if (!completed[i] && processes[i].arrivalTime <= currentTime &&
                     processes[i].remainingTime > 0) {
                     readyQueue.push(&processes[i]);
                 }
             }

             if (current->remainingTime == 0) {
                 current->completionTime = currentTime;
                 current->turnaroundTime = current->completionTime - current->arrivalTime;
                 current->waitingTime = current->turnaroundTime - current->burstTime;
                 completed[current->pid - 1] = true;
                 completedCount++;
             } else {
                 readyQueue.push(current);
             }
         }
     }
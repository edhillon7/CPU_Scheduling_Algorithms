#include <vector>
     #include <algorithm>
     #include "Process.h"

     void PriorityScheduling(std::vector<Process>& processes) {
         std::sort(processes.begin(), processes.end(),
                   [](const Process& a, const Process& b) {
                       return a.arrivalTime < b.arrivalTime;
                   });

         int currentTime = 0;
         std::vector<Process> readyQueue;
         std::vector<bool> completed(processes.size(), false);
         int completedCount = 0;

         while (completedCount < processes.size()) {
             for (int i = 0; i < processes.size(); ++i) {
                 if (!completed[i] && processes[i].arrivalTime <= currentTime) {
                     readyQueue.push_back(processes[i]);
                     completed[i] = true;
                 }
             }

             if (readyQueue.empty()) {
                 currentTime++;
                 continue;
             }

             auto highest = std::min_element(readyQueue.begin(), readyQueue.end(),
                                            [](const Process& a, const Process& b) {
                                                return a.priority < b.priority;
                                            });

             for (auto& p : processes) {
                 if (p.pid == highest->pid) {
                     p.completionTime = currentTime + p.burstTime;
                     p.turnaroundTime = p.completionTime - p.arrivalTime;
                     p.waitingTime = p.turnaroundTime - p.burstTime;
                     break;
                 }
             }

             currentTime += highest->burstTime;
             readyQueue.erase(highest);
             completedCount++;
         }
     }
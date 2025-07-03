#include <vector>
     #include <algorithm>
     #include "Process.h"

     void FCFS(std::vector<Process>& processes) {
         std::sort(processes.begin(), processes.end(),
                   [](const Process& a, const Process& b) {
                       return a.arrivalTime < b.arrivalTime;
                   });

         int currentTime = 0;
         for (auto& p : processes) {
             if (currentTime < p.arrivalTime) {
                 currentTime = p.arrivalTime;
             }
             p.completionTime = currentTime + p.burstTime;
             p.turnaroundTime = p.completionTime - p.arrivalTime;
             p.waitingTime = p.turnaroundTime - p.burstTime;
             currentTime = p.completionTime;
         }
     }
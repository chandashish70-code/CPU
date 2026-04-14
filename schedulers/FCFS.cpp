#include "Scheduler.h"
#include <algorithm>

// ============================================================
// FCFS.cpp — First Come First Serve (Non-Preemptive)
// ============================================================
// Strategy: Sort by arrival time, execute each process to completion.
// Simple but may cause "convoy effect" for short jobs behind long ones.

class FCFS_Scheduler : public Scheduler {
public:
    void runScheduling() override {
        // Sort processes by arrival time (ties broken by PID)
        std::sort(processes.begin(), processes.end(),
            [](const Process& a, const Process& b) {
                return a.getArrivalTime() < b.getArrivalTime() ||
                       (a.getArrivalTime() == b.getArrivalTime() && a.getPid() < b.getPid());
            });

        int currentTime = 0;

        for (auto& p : processes) {
            // If CPU is idle before next process arrives, record idle slot
            if (currentTime < p.getArrivalTime()) {
                ganttChart.addSlot(-1, currentTime, p.getArrivalTime());
                currentTime = p.getArrivalTime();
            }

            // First time process gets CPU = response time
            p.setResponseTime(currentTime - p.getArrivalTime());
            p.setStarted(true);

            // Execute process to completion
            int endTime = currentTime + p.getBurstTime();
            ganttChart.addSlot(p.getPid(), currentTime, endTime);
            p.setCompletionTime(endTime);

            currentTime = endTime;
        }
    }
};

#include "Scheduler.h"
#include <algorithm>
#include <vector>
#include <climits>

// ============================================================
// SJF.cpp — Shortest Job First (Non-Preemptive)
// ============================================================
// Strategy: At each scheduling decision point, pick the ready process
// with the shortest burst time. Once started, runs to completion.

class SJF_Scheduler : public Scheduler {
public:
    void runScheduling() override {
        int n = (int)processes.size();
        std::vector<bool> completed(n, false);
        int currentTime = 0;
        int done = 0;

        while (done < n) {
            // Find shortest job that has arrived and is not yet completed
            int selected = -1;
            int minBurst  = INT_MAX;

            for (int i = 0; i < n; ++i) {
                if (!completed[i] && processes[i].getArrivalTime() <= currentTime) {
                    int bt = processes[i].getBurstTime();
                    if (bt < minBurst ||
                        (bt == minBurst && processes[i].getArrivalTime() < processes[selected].getArrivalTime())) {
                        minBurst = bt;
                        selected = i;
                    }
                }
            }

            if (selected == -1) {
                // No process is ready — CPU idle until next arrival
                int nextArrival = INT_MAX;
                for (int i = 0; i < n; ++i) {
                    if (!completed[i])
                        nextArrival = std::min(nextArrival, processes[i].getArrivalTime());
                }
                ganttChart.addSlot(-1, currentTime, nextArrival);
                currentTime = nextArrival;
                continue;
            }

            Process& p = processes[selected];

            // Record response time (first time on CPU)
            p.setResponseTime(currentTime - p.getArrivalTime());
            p.setStarted(true);

            int endTime = currentTime + p.getBurstTime();
            ganttChart.addSlot(p.getPid(), currentTime, endTime);
            p.setCompletionTime(endTime);

            currentTime = endTime;
            completed[selected] = true;
            ++done;
        }
    }
};

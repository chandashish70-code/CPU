#include "Scheduler.h"
#include <algorithm>
#include <vector>
#include <climits>

// ============================================================
// SRTF.cpp — Shortest Remaining Time First (Preemptive SJF)
// ============================================================
// Strategy: At every time unit, pick the process with the least
// remaining burst time. Preempts current process if a shorter one arrives.

class SRTF_Scheduler : public Scheduler {
public:
    void runScheduling() override {
        int n = (int)processes.size();
        std::vector<bool> completed(n, false);
        int currentTime = 0;
        int done = 0;

        // Find the time all processes have arrived
        int totalBurst = 0, firstArrival = INT_MAX;
        for (const auto& p : processes) {
            totalBurst  += p.getBurstTime();
            firstArrival = std::min(firstArrival, p.getArrivalTime());
        }
        int timeLimit = firstArrival + totalBurst + (int)processes.size();
        currentTime = firstArrival;

        while (done < n && currentTime <= timeLimit) {
            // Pick process with minimum remaining time that has arrived
            int selected = -1;
            int minRemain = INT_MAX;

            for (int i = 0; i < n; ++i) {
                if (!completed[i] && processes[i].getArrivalTime() <= currentTime) {
                    int rt = processes[i].getRemainingTime();
                    if (rt < minRemain) {
                        minRemain = rt;
                        selected  = i;
                    }
                }
            }

            if (selected == -1) {
                // CPU idle — advance to next process arrival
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

            // Record response time on first CPU access
            if (!p.hasStarted()) {
                p.setResponseTime(currentTime - p.getArrivalTime());
                p.setStarted(true);
            }

            // Execute for 1 time unit
            ganttChart.addSlot(p.getPid(), currentTime, currentTime + 1);
            p.setRemainingTime(p.getRemainingTime() - 1);
            currentTime++;

            // Check if process completed
            if (p.getRemainingTime() == 0) {
                p.setCompletionTime(currentTime);
                completed[selected] = true;
                ++done;
            }
        }
    }
};

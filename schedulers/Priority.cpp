#include "Scheduler.h"
#include <algorithm>
#include <vector>
#include <climits>

// ============================================================
// Priority.cpp — Priority Scheduling (Non-Preemptive & Preemptive)
// ============================================================
// Lower priority number = higher priority.
// Non-Preemptive: pick highest-priority ready process, run to completion.
// Preemptive     : at every tick, run the highest-priority ready process.

// ---- Non-Preemptive Priority ----
class Priority_NP_Scheduler : public Scheduler {
public:
    void runScheduling() override {
        int n = (int)processes.size();
        std::vector<bool> completed(n, false);
        int currentTime = 0;
        int done = 0;

        while (done < n) {
            int selected = -1;
            int bestPriority = INT_MAX;

            for (int i = 0; i < n; ++i) {
                if (!completed[i] && processes[i].getArrivalTime() <= currentTime) {
                    int pri = processes[i].getPriority();
                    // Among equal priority, earlier arrival wins
                    if (pri < bestPriority ||
                        (pri == bestPriority && processes[i].getArrivalTime() <
                                                processes[selected].getArrivalTime())) {
                        bestPriority = pri;
                        selected = i;
                    }
                }
            }

            if (selected == -1) {
                int nextArrival = INT_MAX;
                for (int i = 0; i < n; ++i)
                    if (!completed[i])
                        nextArrival = std::min(nextArrival, processes[i].getArrivalTime());
                ganttChart.addSlot(-1, currentTime, nextArrival);
                currentTime = nextArrival;
                continue;
            }

            Process& p = processes[selected];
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

// ---- Preemptive Priority ----
class Priority_P_Scheduler : public Scheduler {
public:
    void runScheduling() override {
        int n = (int)processes.size();
        std::vector<bool> completed(n, false);
        int currentTime = 0;
        int done = 0;

        int totalBurst = 0, firstArrival = INT_MAX;
        for (const auto& p : processes) {
            totalBurst  += p.getBurstTime();
            firstArrival = std::min(firstArrival, p.getArrivalTime());
        }
        int timeLimit = firstArrival + totalBurst + n;
        currentTime = firstArrival;

        while (done < n && currentTime <= timeLimit) {
            int selected = -1;
            int bestPriority = INT_MAX;

            for (int i = 0; i < n; ++i) {
                if (!completed[i] && processes[i].getArrivalTime() <= currentTime
                    && processes[i].getRemainingTime() > 0) {
                    int pri = processes[i].getPriority();
                    if (pri < bestPriority) {
                        bestPriority = pri;
                        selected = i;
                    }
                }
            }

            if (selected == -1) {
                int nextArrival = INT_MAX;
                for (int i = 0; i < n; ++i)
                    if (!completed[i])
                        nextArrival = std::min(nextArrival, processes[i].getArrivalTime());
                if (nextArrival == INT_MAX) break;
                ganttChart.addSlot(-1, currentTime, nextArrival);
                currentTime = nextArrival;
                continue;
            }

            Process& p = processes[selected];
            if (!p.hasStarted()) {
                p.setResponseTime(currentTime - p.getArrivalTime());
                p.setStarted(true);
            }

            // Execute 1 time unit
            ganttChart.addSlot(p.getPid(), currentTime, currentTime + 1);
            p.setRemainingTime(p.getRemainingTime() - 1);
            currentTime++;

            if (p.getRemainingTime() == 0) {
                p.setCompletionTime(currentTime);
                completed[selected] = true;
                ++done;
            }
        }
    }
};

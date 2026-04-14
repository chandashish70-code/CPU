#include "Scheduler.h"
#include <queue>
#include <algorithm>
#include <vector>

// ============================================================
// RoundRobin.cpp — Round Robin Scheduling (Preemptive)
// ============================================================
// Strategy: Each process gets a fixed time quantum. If not finished,
// it goes back to the end of the ready queue (circular scheduling).
// Provides fairness and good interactive response times.

class RoundRobin_Scheduler : public Scheduler {
private:
    int timeQuantum; // Configurable time slice

public:
    explicit RoundRobin_Scheduler(int tq = 2) : timeQuantum(tq) {}

    void setTimeQuantum(int tq) { timeQuantum = tq; }

    void runScheduling() override {
        int n = (int)processes.size();

        // Sort by arrival time for initial queue loading
        std::sort(processes.begin(), processes.end(),
            [](const Process& a, const Process& b) {
                return a.getArrivalTime() < b.getArrivalTime();
            });

        std::queue<int> readyQueue;  // Holds indices into processes[]
        std::vector<bool> inQueue(n, false);

        int currentTime = 0;
        int done = 0;
        int nextToArrive = 0; // Index into sorted processes for arrival tracking

        // Enqueue the first batch of processes that arrive at time 0
        while (nextToArrive < n && processes[nextToArrive].getArrivalTime() <= currentTime) {
            readyQueue.push(nextToArrive);
            inQueue[nextToArrive] = true;
            ++nextToArrive;
        }

        while (done < n) {
            if (readyQueue.empty()) {
                // CPU idle — jump to next arrival
                if (nextToArrive < n) {
                    int nextArrival = processes[nextToArrive].getArrivalTime();
                    ganttChart.addSlot(-1, currentTime, nextArrival);
                    currentTime = nextArrival;

                    // Enqueue all that arrive now
                    while (nextToArrive < n && processes[nextToArrive].getArrivalTime() <= currentTime) {
                        readyQueue.push(nextToArrive);
                        inQueue[nextToArrive] = true;
                        ++nextToArrive;
                    }
                }
                continue;
            }

            int idx = readyQueue.front();
            readyQueue.pop();
            Process& p = processes[idx];

            // Record response time on first CPU access
            if (!p.hasStarted()) {
                p.setResponseTime(currentTime - p.getArrivalTime());
                p.setStarted(true);
            }

            // Execute for min(timeQuantum, remainingTime)
            int execTime = std::min(timeQuantum, p.getRemainingTime());
            ganttChart.addSlot(p.getPid(), currentTime, currentTime + execTime);
            p.setRemainingTime(p.getRemainingTime() - execTime);
            currentTime += execTime;

            // Enqueue any new arrivals during this quantum
            while (nextToArrive < n && processes[nextToArrive].getArrivalTime() <= currentTime) {
                readyQueue.push(nextToArrive);
                inQueue[nextToArrive] = true;
                ++nextToArrive;
            }

            if (p.getRemainingTime() == 0) {
                // Process finished
                p.setCompletionTime(currentTime);
                ++done;
            } else {
                // Not done — re-enqueue at back
                readyQueue.push(idx);
            }
        }
    }
};

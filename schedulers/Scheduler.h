#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include "../models/Process.h"
#include "../utils/GanttChart.h"
#include "../utils/Metrics.h"

// ============================================================
// Scheduler.h — Abstract base class for all scheduling algorithms
// ============================================================

class Scheduler {
protected:
    std::vector<Process> processes; // Working copy of input processes
    GanttChart ganttChart;          // Execution timeline

public:
    virtual ~Scheduler() = default;

    // Load processes (makes a fresh copy so original is preserved)
    void loadProcesses(const std::vector<Process>& procs);

    // Pure virtual: each derived class implements its own algorithm
    virtual void runScheduling() = 0;

    // Run full pipeline: schedule -> compute metrics -> display results
    void run(const std::string& algorithmName);

    // Accessors for comparison feature
    GanttChart& getGanttChart();
    std::vector<Process>& getProcesses();
};

#endif // SCHEDULER_H

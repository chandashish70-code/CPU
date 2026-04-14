#ifndef GANTTCHART_H
#define GANTTCHART_H

#include <vector>
#include <string>

// ============================================================
// GanttChart.h — Stores and renders the CPU execution timeline
// ============================================================

struct GanttSlot {
    int pid;       // -1 means CPU idle
    int startTime;
    int endTime;
};

class GanttChart {
private:
    std::vector<GanttSlot> slots; // Ordered execution slots

public:
    void addSlot(int pid, int startTime, int endTime);
    void clear();
    void print() const;                    // Detailed box chart
    void printCompact() const;             // Arrow-style compact view
    const std::vector<GanttSlot>& getSlots() const;
};

#endif // GANTTCHART_H

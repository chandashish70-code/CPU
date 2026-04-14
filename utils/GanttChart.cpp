#include "GanttChart.h"
#include <iostream>
#include <iomanip>
#include <string>

// ============================================================
// GanttChart.cpp — Renders the CPU execution Gantt chart
// ============================================================

void GanttChart::addSlot(int pid, int startTime, int endTime) {
    // Merge consecutive slots for the same process (avoids clutter)
    if (!slots.empty() && slots.back().pid == pid) {
        slots.back().endTime = endTime;
    } else {
        slots.push_back({pid, startTime, endTime});
    }
}

void GanttChart::clear() {
    slots.clear();
}

const std::vector<GanttSlot>& GanttChart::getSlots() const {
    return slots;
}

// ---- Print detailed box-style Gantt Chart ----
void GanttChart::print() const {
    if (slots.empty()) {
        std::cout << "  [No execution data]\n";
        return;
    }

    const int BOX_WIDTH = 6; // Width per box

    // ---- Top border ----
    std::cout << "  ";
    for (const auto& s : slots) {
        std::cout << "+";
        std::cout << std::string(BOX_WIDTH, '-');
    }
    std::cout << "+\n";

    // ---- Process labels ----
    std::cout << "  ";
    for (const auto& s : slots) {
        std::string label = (s.pid == -1) ? "IDLE" : "P" + std::to_string(s.pid);
        int padding = BOX_WIDTH - (int)label.size();
        int left    = padding / 2;
        int right   = padding - left;
        std::cout << "|" << std::string(left, ' ') << label << std::string(right, ' ');
    }
    std::cout << "|\n";

    // ---- Bottom border ----
    std::cout << "  ";
    for (const auto& s : slots) {
        std::cout << "+";
        std::cout << std::string(BOX_WIDTH, '-');
    }
    std::cout << "+\n";

    // ---- Time labels ----
    std::cout << "  ";
    for (size_t i = 0; i < slots.size(); ++i) {
        std::string t = std::to_string(slots[i].startTime);
        std::cout << t;
        // Pad to align with box width
        int used = (int)t.size();
        std::cout << std::string(BOX_WIDTH + 1 - used, ' ');
    }
    // Print final end time
    std::cout << slots.back().endTime << "\n";
}

// ---- Print compact arrow-style Gantt Chart ----
void GanttChart::printCompact() const {
    if (slots.empty()) {
        std::cout << "  [No execution data]\n";
        return;
    }

    std::cout << "  ";
    for (size_t i = 0; i < slots.size(); ++i) {
        std::string label = (slots[i].pid == -1) ? "IDLE" : "P" + std::to_string(slots[i].pid);
        std::cout << "[" << label << " " << slots[i].startTime << "-" << slots[i].endTime << "]";
        if (i < slots.size() - 1) std::cout << " -> ";
    }
    std::cout << "\n";
}

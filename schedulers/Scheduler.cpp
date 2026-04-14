#include "Scheduler.h"
#include <iostream>
#include <iomanip>
#include <string>

// ============================================================
// Scheduler.cpp — Base scheduler pipeline
// ============================================================

void Scheduler::loadProcesses(const std::vector<Process>& procs) {
    processes = procs;
    // Reset all computed fields so algorithm starts fresh
    for (auto& p : processes) p.reset();
    ganttChart.clear();
}

GanttChart& Scheduler::getGanttChart()          { return ganttChart; }
std::vector<Process>& Scheduler::getProcesses() { return processes; }

// Run full pipeline and display results
void Scheduler::run(const std::string& algorithmName) {
    std::cout << "\nAlgorithm: " << algorithmName << "\n";
    std::cout << "================================\n";

    runScheduling();   // Execute algorithm (fills ganttChart + process metrics)

    Metrics::calculate(processes); // Compute TAT, WT

    // Display Gantt Chart
    std::cout << "\n  -- Gantt Chart (Box) --\n\n";
    ganttChart.print();

    std::cout << "\n  -- Gantt Chart (Compact) --\n\n";
    ganttChart.printCompact();

    // Display metrics table
    std::cout << "\n  -- Process Metrics --\n";
    Metrics::printTable(processes);

    // Display summary
    std::cout << "\n  -- Summary Statistics --\n";
    MetricsSummary ms = Metrics::getSummary(processes, ganttChart);
    Metrics::printSummary(ms);
    std::cout << "\n";
}

// Must include iomanip for setw used in run()
#include <iomanip>

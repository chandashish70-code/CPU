#ifndef METRICS_H
#define METRICS_H

#include <vector>
#include "../models/Process.h"
#include "GanttChart.h"

// ============================================================
// Metrics.h — Calculates and displays performance metrics
// ============================================================

struct MetricsSummary {
    double avgWaitingTime;
    double avgTurnaroundTime;
    double avgResponseTime;
    double cpuUtilization;   // (busy time / total time) * 100
    double throughput;       // processes / total time
};

class Metrics {
public:
    // Compute CT, TAT, WT, RT for all processes
    static void calculate(std::vector<Process>& processes);

    // Print per-process metrics table
    static void printTable(const std::vector<Process>& processes);

    // Compute and return aggregate summary
    static MetricsSummary getSummary(const std::vector<Process>& processes,
                                     const GanttChart& chart);

    // Print summary statistics
    static void printSummary(const MetricsSummary& summary);
};

#endif // METRICS_H
